#!/bin/bash
# Resolve the PS4 crash-handler diagnostics (tools/resolve_crash.sh).
#
# The game's crash handler (ps4_game/main_ps4.cpp) writes to /data/gate_log.txt:
#     === CRASH: anchor=0x... rip=... rsp=... ===     (module base = anchor - link(crash_handler))
#     === CRASH: frame[NN]=0x... ===                  (unwinder frames; often only the handler itself)
#     === CRASH: stk[NNN]=0x... ===                   (256 raw stack words from rsp)
#
# The module loads at a per-run base (ASLR); the anchor gives it exactly.
# Frames/stack words are RUNTIME addresses. For every word:
#   - outside [base, base+module_size) -> classified by region (libkernel, stack,
#     heap, ...), never mapped onto an unrelated symbol;
#   - inside the module -> labelled with the ELF section that contains it plus
#     the nearest preceding symbol (offsets are module-relative, so the runtime
#     word is rebased before the lookup).
# Words in an executable section are the actual return-address candidates;
# words in .rodata/.data are pointers/data that happen to sit on the stack.
#
# Usage:
#   tools/resolve_crash.sh <crash-log-file> [elf]
#   (elf defaults to the persistent build at ~/stadiumPS4/ps4-game-build/ps4_game)
#
# ASCII only; run under WSL bash.
#
# WHY THE OLD SCRIPT PRINTED NOTHING:
# `set -euo pipefail` + `VAR=$(nm huge-elf | awk '{print $1; exit}')`. awk exits
# early, nm dies of SIGPIPE (status 141), pipefail propagates 141, and under
# `set -e` that assignment counts as a failed command -> the shell exits with no
# message at all. This version does not use `set -e` (every failure is checked
# explicitly) and never lets a pipeline abort the run.
set -uo pipefail

LOG="${1:-}"
ELF="${2:-~/stadiumPS4/ps4-game-build/ps4_game}"

die() { printf '!! %s\n' "$*" >&2; exit 1; }

[[ -n $LOG ]] || die "usage: resolve_crash.sh <crash-log-file> [elf]"
[[ -f $LOG ]] || die "log not found: $LOG"
[[ -f $ELF ]] || die "elf not found: $ELF"
command -v nm >/dev/null 2>&1 || die "nm (binutils) not found in PATH"

WORK=$(mktemp -d "${TMPDIR:-/tmp}/psr-resolve.XXXXXX") || die "mktemp failed"
trap 'rm -rf "$WORK"' EXIT

# FTP transfers may leave CR at end of line; strip it everywhere.
CR=$(printf '\r')

# ---------------------------------------------------------------- anchors
ANCHOR_RUNTIME=$(grep -m1 -oE 'CRASH: anchor=0x[0-9a-fA-F]+' "$LOG" 2>/dev/null \
    | sed -E 's/^CRASH: anchor=//' | tr -d "$CR")
if [[ -z ${ANCHOR_RUNTIME:-} ]]; then
    die "no 'CRASH: anchor=0x...' line in $LOG"
fi

nm --defined-only "$ELF" > "$WORK/nm.txt" 2> "$WORK/nm.err"
if [[ ! -s $WORK/nm.txt ]]; then
    sed -n '1,5p' "$WORK/nm.err" >&2
    die "nm produced no symbols for $ELF (stripped ELF?)"
fi

# crash_handler is a static function -> _ZL13crash_handleriP9__siginfoPv
# (void(int, __siginfo*, void*)). Fall back to any symbol containing the name so
# a signature change does not brick the tool; only that one symbol is probed.
ANCHOR_LINK=$(awk '$3=="_ZL13crash_handleriP9__siginfoPv" {print $1; f=1} f{exit}' "$WORK/nm.txt")
if [[ -z ${ANCHOR_LINK:-} ]]; then
    ANCHOR_LINK=$(awk '$3 ~ /crash_handler/ {print $1; f=1} f{exit}' "$WORK/nm.txt")
fi
if [[ -z ${ANCHOR_LINK:-} ]]; then
    die "crash_handler symbol not found in $ELF"
fi

# ANCHOR_RUNTIME keeps its 0x prefix; ANCHOR_LINK is bare hex from nm.
BASE=$(( ANCHOR_RUNTIME - 0x$ANCHOR_LINK )) \
    || die "cannot compute base from anchor=$ANCHOR_RUNTIME link=0x$ANCHOR_LINK"
if [[ -z ${BASE:-} ]] || (( BASE <= 0 )); then
    die "base computation underflowed: anchor=$ANCHOR_RUNTIME link=0x$ANCHOR_LINK"
fi

# Module extent = max(vaddr + memsz) over the PT_LOADs, module-relative.
# Without readelf the resolver falls back to the highest symbol address.
MODEND=""
if command -v readelf >/dev/null 2>&1; then
    MODEND=$(readelf -lW "$ELF" 2>/dev/null | awk '
        function h2d(h,   i,n,d,v) {
            sub(/^0[xX]/, "", h); n = length(h); v = 0
            for (i = 1; i <= n; i++) {
                d = index("0123456789abcdef", tolower(substr(h, i, 1))) - 1
                if (d < 0) return -1
                v = v * 16 + d
            }
            return v
        }
        $1 == "LOAD" { v = h2d($3); m = h2d($6); if (v >= 0 && m > 0 && v + m > max) max = v + m }
        END { if (max > 0) printf "%d", max }
    ')
fi

# Section table: "name 0xstart 0xend flags" (module-relative).
SECS="$WORK/secs.txt"
: > "$SECS"
if command -v readelf >/dev/null 2>&1; then
    readelf -SW "$ELF" 2>/dev/null \
        | sed -E 's/^ *\[ *[0-9]+\] +//' \
        | awk 'NF >= 6 && $3 ~ /^[0-9a-fA-F]+$/ && $5 ~ /^[0-9a-fA-F]+$/ {
                   a = strtonum("0x" $3); s = strtonum("0x" $5)
                   f = ($7 ~ /^[A-Za-z]+$/) ? $7 : (($6 ~ /^[A-Za-z]+$/) ? $6 : "")
                   if (s > 0 && a > 0) printf "%s 0x%x 0x%x %s\n", $1, a, a + s, f
               }' > "$SECS"
fi

# ------------------------------------------------- address records
# Lines of the form "<label> 0x<hex>"; the handler prints rip/rsp/stk/frame as
# bare %016llx, hence the 0x inserted by sed.
ADDRS="$WORK/addrs.txt"
: > "$ADDRS"

grep -oE 'rip=[0-9a-fA-F]+' "$LOG" 2>/dev/null | head -1 \
    | sed -E 's/^rip=([0-9a-fA-F]+)$/rip 0x\1/' | tr -d "$CR" >> "$ADDRS"
grep -oE 'rsp=[0-9a-fA-F]+' "$LOG" 2>/dev/null | head -1 \
    | sed -E 's/^rsp=([0-9a-fA-F]+)$/rsp 0x\1/' | tr -d "$CR" >> "$ADDRS"
grep -oE 'frame\[[0-9]+\]=[0-9a-fA-F]+' "$LOG" 2>/dev/null \
    | sed -E 's/^frame\[[0-9]+\]=([0-9a-fA-F]+)$/frame 0x\1/' | tr -d "$CR" >> "$ADDRS"
grep -oE 'stk\[[0-9]+\]=[0-9a-fA-F]+' "$LOG" 2>/dev/null \
    | sed -E 's/^stk\[([0-9]+)\]=([0-9a-fA-F]+)$/stk[\1] 0x\2/' | tr -d "$CR" >> "$ADDRS"

if [[ ! -s $ADDRS ]]; then
    die "no rip= / frame[] / stk[] records in $LOG"
fi

# ---------------------------------------------------------------- resolve
# Values are kept as their original hex TEXT (64-bit values exceed awk's 2^53
# double precision, so numeric formatting would corrupt them); the numeric form
# is only used for range tests, where imprecision above 0x1p63 is irrelevant.
awk -v base="$BASE" -v modend="${MODEND:-0}" \
    -v anchor_rt="${ANCHOR_RUNTIME#0x}" -v anchor_lk="$ANCHOR_LINK" \
    -v nmf="$WORK/nm.txt" -v secf="$SECS" '
    function h2d(h,   i,n,d,v) {
        sub(/^0[xX]/, "", h); n = length(h); v = 0
        for (i = 1; i <= n; i++) {
            d = index("0123456789abcdef", tolower(substr(h, i, 1))) - 1
            if (d < 0) return -1
            v = v * 16 + d
        }
        return v
    }
    # 8 printable ASCII bytes, read from the hex text least-significant byte
    # first (the console is little-endian, so that is the memory byte order).
    function ascii_hex(h,   i, s, b, p) {
        sub(/^0[xX]/, "", h)
        while (length(h) < 16) h = "0" h
        if (length(h) > 16) h = substr(h, length(h) - 15)
        s = ""
        for (i = 0; i < 8; i++) {
            p = length(h) - i * 2 - 1
            b = h2d(substr(h, p, 2))
            if (b < 32 || b > 126) return ""
            s = s sprintf("%c", b)
        }
        return s
    }
    # nearest preceding symbol for a MODULE-RELATIVE address; sets NBEST/NTYPE,
    # returns the offset inside that symbol or -1.
    function nearest(rel,   i, ba) {
        ba = -1; NBEST = ""; NTYPE = "?"
        for (i = 0; i < nsym; i++) {
            if (sym_addr[i] <= rel && sym_addr[i] > ba) {
                ba = sym_addr[i]; NBEST = sym_name[i]; NTYPE = sym_type[i]
            }
        }
        if (ba < 0) return -1
        return rel - ba
    }
    # containing section for a MODULE-RELATIVE address; sets SECNAME/SECX.
    function section_of(rel,   i) {
        SECNAME = "?"; SECX = 0
        for (i = 0; i < nsec; i++) {
            if (sec_start[i] <= rel && rel < sec_end[i]) {
                SECNAME = sec_name[i]
                SECX = (sec_flags[i] ~ /X/) ? 1 : 0
                return i
            }
        }
        return -1
    }
    function region(v) {
        if (v == 0) return "null"
        if (v >= 18446744064000000000) return "sign-extended 32-bit value / all-ones"
        if (v >= 34359738368) return "system region (>= 0x800000000: libkernel / syscall stub / JIT)"
        if (v >= 30064771072) return "stack or heap (0x700000000..0x7ffffffff)"
        if (v >= 8589934592) return "heap / mmap (0x200000000..0x6ffffffff)"
        if (v >= 268435456) return "low mmap / mapped data (0x10000000..0x1ffffffff)"
        if (v >= limit) return sprintf("above module end (+0x%x past base+0x%x)", v - limit, modend)
        if (v >= base) return "inside module"
        return "below module base (system low / small int)"
    }
    # one " -> ..." tail for an address inside the module
    function describe(v,   off, s) {
        off = nearest(v - base)
        section_of(v - base)
        s = sprintf("base+0x%x  [%s]%s", v - base, SECNAME, (SECX ? " CODE" : " data"))
        if (off >= 0) s = s sprintf("  %s +0x%x  [%s]", NBEST, off, NTYPE)
        else          s = s "  (no symbol below)"
        if (SECX && off > 65536) s = s "  (intra-section gap: no symbol for this address)"
        return s
    }
    # Counters MUST be initialised: an uninitialised variable used as an array
    # subscript is the string "" (not 0), so index 0 would never be written.
    BEGIN { nsym = 0; nsec = 0; nstk = 0; nf = 0; maxsym = 0 }
    FILENAME == nmf {                 # pass 1: symbol table
        if (NF < 3) next
        a = h2d($1); if (a < 0) next
        sym_addr[nsym] = a; sym_type[nsym] = $2; sym_name[nsym] = $3
        if (a > maxsym) maxsym = a
        nsym++
        next
    }
    FILENAME == secf {                # pass 2: section table
        sec_name[nsec] = $1
        sec_start[nsec] = h2d($2)
        sec_end[nsec] = h2d($3)
        sec_flags[nsec] = $4
        nsec++
        next
    }
    {                                 # pass 3: addresses from the log
        label = $1
        raw = $2
        v = h2d(raw)
        if (v < 0) next
        if (label == "frame") { nf++; frame_raw[nf] = raw; frame_num[nf] = v; next }
        if (label == "rip")   { rip_raw = raw; rip = v; has_rip = 1; next }
        if (label == "rsp")   { rsp_raw = raw; has_rsp = 1; next }
        if (label ~ /^stk/) {
            if (!(raw in stk_cnt)) {
                nstk++
                stk_raw[nstk] = raw
                stk_num[nstk] = v
                stk_label[nstk] = label
                stk_cnt[raw] = 0
            }
            stk_cnt[raw]++
            next
        }
    }
    END {
        if (modend <= 0) { modend = maxsym; ext_src = "max symbol; readelf unavailable" }
        else ext_src = "readelf PT_LOAD"
        limit = base + modend

        printf "anchor runtime 0x%s  link 0x%s  ->  module base 0x%x\n", anchor_rt, anchor_lk, base
        printf "module extent  base+0x0 .. base+0x%x  (%s)\n", modend, ext_src
        # A module base is always page aligned. If it is not, the log and the ELF
        # come from different builds (crash_handler moved), and every symbol
        # lookup below is shifted by a constant - the numbers lie.
        if (base % 4096 != 0) {
            printf "!! WARNING: base 0x%x is NOT page aligned - this ELF does not match the log\n", base
            print  "!!          (crash_handler moved between builds). Resolve with the exact binary"
            print  "!!          that produced the log; the symbol names below are shifted."
        }
        printf "\n"

        print "=== crash context ==="
        if (has_rip) {
            if (rip >= base && rip < limit)
                printf "  rip %s -> %s\n", rip_raw, describe(rip)
            else
                printf "  rip %s -> OUTSIDE module: %s\n", rip_raw, region(rip)
        } else {
            print "  rip: not present in log"
        }
        if (has_rsp) printf "  rsp %s (stack pointer, not resolved)\n", rsp_raw
        print ""

        print "=== unwinder frames ==="
        if (nf == 0) print "  none in log (backtrace() returns 1 frame on this platform)"
        for (i = 1; i <= nf; i++) {
            v = frame_num[i]
            if (v >= base && v < limit)
                printf "  frame %s -> %s\n", frame_raw[i], describe(v)
            else
                printf "  frame %s -> OUTSIDE module: %s\n", frame_raw[i], region(v)
        }
        print ""

        # ---- stack words inside the module
        print "=== stack words inside the module ==="
        ninside = 0; ncode = 0; ndata = 0
        for (i = 1; i <= nstk; i++) {
            v = stk_num[i]
            if (v < base || v >= limit) continue
            ninside++
            section_of(v - base)
            if (SECX) ncode++; else ndata++
            line = sprintf("  %-9s %s -> %s", stk_label[i], stk_raw[i], describe(v))
            if (stk_cnt[stk_raw[i]] > 1) line = line sprintf("  x%d", stk_cnt[stk_raw[i]])
            if (ninside <= 96) print line
        }
        if (ninside == 0) {
            print "  none"
        } else {
            printf "  (%d distinct word(s): %d in executable sections = return-address candidates, %d in data sections)\n", \
                   ninside, ncode, ndata
        }
        print ""

        # ---- stack words outside the module, classified
        print "=== stack words outside the module (classified) ==="
        nout = 0
        for (i = 1; i <= nstk; i++) {
            v = stk_num[i]
            if (v >= base && v < limit) continue
            nout++
            if (nout > 72) continue
            s = ascii_hex(stk_raw[i])
            if (s != "")
                line = sprintf("  %-9s %s -> ascii string \"%s\"", stk_label[i], stk_raw[i], s)
            else
                line = sprintf("  %-9s %s -> %s", stk_label[i], stk_raw[i], region(v))
            if (stk_cnt[stk_raw[i]] > 1) line = line sprintf("  x%d", stk_cnt[stk_raw[i]])
            print line
        }
        if (nout == 0) print "  none"
        else printf "  (%d distinct word(s) outside the module)\n", nout
    }
' "$WORK/nm.txt" "$SECS" "$ADDRS" > "$WORK/out.txt"

if [[ ! -s $WORK/out.txt ]]; then
    die "resolver produced no output (unexpected)"
fi

# Demangle the symbol names, when binutils' c++filt is around.
if command -v c++filt >/dev/null 2>&1; then
    c++filt < "$WORK/out.txt"
else
    cat "$WORK/out.txt"
fi
