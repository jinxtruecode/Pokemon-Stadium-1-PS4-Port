// ps4_perf.cpp — Conker-style performance log for the Stadium PS4 port.
//
// Timers, not sampling (the same reasoning as Conker's ps4_perf.cpp): the
// stages that matter time themselves. src/main/rt64_render_context.cpp wraps
// the RT64 display-list work of send_dl() with ps4_perf_begin/end
// (PS4_PERF_DISPLAY_LIST); every 5 s a reporter thread writes one line:
//
//   perf: game 6.5 fps | dl 174.7 ms (cpu 160.2)
//
// "game" is the display lists the game sent (its own frame rate); "dl" is the
// wall time per display list (waits included) and the thread's CPU time
// within it. The line lands in two places:
//   * the klog (sceKernelDebugOutText) — _listen_klog.ps1 captures it live;
//   * /data/psr_perf.log — pullable via FTP after the run (O_APPEND per line,
//     open/write/close, so a crash never loses what was already reported).
//
// Platform notes (all proven on hardware in this project):
//   * stdio (fprintf/fputs/printf) does NOT deliver on this libc — the only
//     reliable write primitive is raw open(2)/write(2) with a partial-write
//     loop (see main_ps4.cpp raw_write_all). The reporter therefore never
//     touches stdio for the file.
//   * clock_gettime is --wrap'ed by the link (ps4_clock_wrap.cpp) onto the
//     RDTSC fast path; calling it normally picks that up for free.
//     CLOCK_THREAD_CPUTIME_ID is 14 on FreeBSD/Orbis.
//   * std::thread is safe: the pthread_create wrapper (ps4_thread_wrap.cpp)
//     applies affinity 0x7F and a 2 MiB stack floor to every thread.
//   * The hot path (begin/end) allocates nothing and never logs: two
//     clock_gettime calls and relaxed atomic adds only. A freeze can be a
//     lock the log or the heap needs, so timing paths must not touch either.
//
// The reporter starts LAZY on the first ps4_perf_begin (not on set_enabled):
// send_dl begins timing immediately, and no boot-order coupling with
// main_ps4.cpp is needed. Enabled by default — the point of the log is to
// collect data on every boot without an interactive switch.

#include <atomic>
#include <cstdint>
#include <cstdio>   // snprintf
#include <cstring>
#include <thread>
#include <chrono>

#include <fcntl.h>
#include <time.h>
#include <unistd.h>

#include <orbis/libkernel.h>   // sceKernelDebugOutText (klog, live capture)

// RT64 interpreter per-opcode time histogram (lib/rt64/src/hle/rt64_interpreter.cpp).
// Fills ns[256] (accumulated nanoseconds) and count[256] (calls) for opcode i.
extern "C" void rt64_interp_opcode_snapshot(uint64_t* ns_out, uint64_t* count_out);

// RT64 State::fullSync() sub-stage timings (lib/rt64/src/hle/rt64_state.cpp).
// Index order: flush, submit, pipeline, tiles, render, uploads, other, total,
// tile-load, tile-upload, render-setup.
constexpr int FS_BUCKETS = 11;
extern "C" void rt64_fs_snapshot(uint64_t* out);
extern "C" void rt64_fs_counts_snapshot(uint64_t* load_out, uint64_t* upload_out);
// 8-byte words the TMEM load emulation has copied (lib/rt64/src/hle/rt64_rdp.cpp).
extern "C" uint64_t rt64_tmem_words_copied(void);
extern "C" uint64_t rt64_tmem_words_max(void);
extern "C" uint64_t rt64_tmem_huge_loads(void);
extern "C" uint64_t rt64_tmem_dxt_advances(void);

namespace {

constexpr clockid_t THREAD_CPU_CLOCK = 14;  // FreeBSD CLOCK_THREAD_CPUTIME_ID

// Stage ids: values match Conker's ps4_platform.h enum so cross-referencing
// the two projects' logs stays trivial. Only PS4_PERF_DISPLAY_LIST is fed by
// the runtime today; the rest exist so future hooks (audio, present, VI)
// slot in without renumbering.
enum {
    PS4_PERF_DISPLAY_LIST = 0,
    PS4_PERF_AUDIO,
    PS4_PERF_WORKLOAD,
    PS4_PERF_PRESENT,
    PS4_PERF_SHADER,
    PS4_PERF_UI,
    PS4_PERF_VI,
    PS4_PERF_COUNT
};

struct Stage {
    std::atomic<uint64_t> count{ 0 };
    std::atomic<uint64_t> wall_ns{ 0 };
    std::atomic<uint64_t> cpu_ns{ 0 };
};

Stage stages[PS4_PERF_COUNT];
std::atomic<bool> enabled{ true };
std::atomic<bool> reporter_started{ false };

// The item each thread is timing (a thread times one stage at a time).
thread_local uint64_t begin_wall = 0;
thread_local uint64_t begin_cpu = 0;

uint64_t read_clock(clockid_t clock) {
    timespec ts{};
    if (clock_gettime(clock, &ts) != 0)
        return 0;
    return static_cast<uint64_t>(ts.tv_sec) * 1000000000ull + static_cast<uint64_t>(ts.tv_nsec);
}

// Raw write-all: the ONLY primitive that delivers on this platform
// (fprintf/fputs leave 0-byte files even unbuffered — see main_ps4.cpp).
// Loops over partial writes; gives up on the first hard error.
void raw_write_all(int fd, const char* s, size_t n) {
    while (fd >= 0 && n > 0) {
        const ssize_t w = write(fd, s, n);
        if (w <= 0)
            return;
        s += w;
        n -= static_cast<size_t>(w);
    }
}

void emit_line(const char* line, size_t n) {
    // 1) klog — the live listener path (_listen_klog.ps1 on the host).
    sceKernelDebugOutText(0, line);
    // 2) file — authoritative pull-via-FTP path, append per report.
    const int fd = open("/data/psr_perf.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd >= 0) {
        raw_write_all(fd, line, n);
        close(fd);
    }
}

// Emit the per-opcode time breakdown for the window that just ended: the top
// opcodes by accumulated time, with call count. This is what names the
// dominant command (e.g. a texture-load opcode eating most of the frame)
// instead of only reporting the frame total.
void report_opcodes() {
    static uint64_t last_ns[256] = {};
    static uint64_t last_count[256] = {};
    uint64_t ns[256], count[256];
    rt64_interp_opcode_snapshot(ns, count);

    // Deltas since the previous report. Compute the count delta BEFORE
    // overwriting last_count, or the per-opcode call counts are garbage.
    uint64_t dns[256];
    uint64_t dcnt[256];
    uint64_t total = 0;
    for (int i = 0; i < 256; i++) {
        dns[i] = ns[i] - last_ns[i];
        dcnt[i] = count[i] - last_count[i];
        last_ns[i] = ns[i];
        last_count[i] = count[i];
        total += dns[i];
    }
    if (total < 1000000ull)   // < 1 ms in the window: nothing to attribute
        return;

    // Top 5 opcodes by delta time (simple selection, 5 passes).
    char line[512];
    int len = snprintf(line, sizeof(line) - 2, "perf-op: total %.1f ms/5s |",
                       static_cast<double>(total) / 1e6);
    for (int k = 0; k < 5; k++) {
        int best = -1;
        uint64_t best_ns = 0;
        for (int i = 0; i < 256; i++) {
            if (dns[i] > best_ns) {
                best_ns = dns[i];
                best = i;
            }
        }
        if (best < 0 || best_ns == 0)
            break;
        len = snprintf(line + len, sizeof(line) - static_cast<size_t>(len) - 2,
                       " 0x%02X %.1fms/%llu", best,
                       static_cast<double>(best_ns) / 1e6,
                       (unsigned long long)dcnt[best]);
        if (len < 0)
            break;
        // Advance past what snprintf wrote, then clear so the next pass
        // finds the next-best opcode.
        len = static_cast<int>(strlen(line));
        dns[best] = 0;
    }
    if (len > 0) {
        line[len] = '\n';
        line[len + 1] = '\0';
        emit_line(line, static_cast<size_t>(len) + 1);
    }
}

void report_fs() {
    static uint64_t last[FS_BUCKETS] = {};
    uint64_t cur[FS_BUCKETS];
    rt64_fs_snapshot(cur);

    uint64_t d[FS_BUCKETS];
    uint64_t total = 0;
    for (int i = 0; i < FS_BUCKETS; i++) {
        d[i] = cur[i] - last[i];
        last[i] = cur[i];
    }
    total = d[7];   // FS_TOTAL
    if (total < 1000000ull)   // < 1 ms in the window
        return;

    char line[512];
    int len = snprintf(line, sizeof(line) - 2,
                       "perf-fs: total %.1f ms/5s | flush %.1f submit %.1f pipe %.1f tiles %.1f render %.1f up %.1f other %.1f",
                       static_cast<double>(total) / 1e6,
                       static_cast<double>(d[0]) / 1e6,
                       static_cast<double>(d[1]) / 1e6,
                       static_cast<double>(d[2]) / 1e6,
                       static_cast<double>(d[3]) / 1e6,
                       static_cast<double>(d[4]) / 1e6,
                       static_cast<double>(d[5]) / 1e6,
                       static_cast<double>(d[6]) / 1e6);
    if (len > 0) {
        if (len > static_cast<int>(sizeof(line)) - 2)
            len = static_cast<int>(sizeof(line)) - 2;
        line[len] = '\n';
        line[len + 1] = '\0';
        emit_line(line, static_cast<size_t>(len) + 1);
    }

    // Fine split of the tiles span: the RDRAM->TMEM emulation copy vs the
    // texture hash/cache work vs the render-target setup, with call counts so
    // the per-operation cost is visible (e.g. 4000 loads x 30 us).
    static uint64_t last_load_count = 0, last_upload_count = 0;
    uint64_t load_count = 0, upload_count = 0;
    rt64_fs_counts_snapshot(&load_count, &upload_count);
    const uint64_t dload = load_count - last_load_count;
    const uint64_t dupload = upload_count - last_upload_count;
    last_load_count = load_count;
    last_upload_count = upload_count;
    len = snprintf(line, sizeof(line) - 2,
                   "perf-tile: load %.1fms/%llu upload %.1fms/%llu setup %.1fms",
                   static_cast<double>(d[8]) / 1e6, (unsigned long long)dload,
                   static_cast<double>(d[9]) / 1e6, (unsigned long long)dupload,
                   static_cast<double>(d[10]) / 1e6);
    if (len > 0) {
        if (len > static_cast<int>(sizeof(line)) - 2)
            len = static_cast<int>(sizeof(line)) - 2;
        // TMEM copy volume: words per load op says whether a load op is
        // walking an underflowed row count (huge words at huge cost) or the
        // copy loop itself is just slow (few words, huge cost).
        static uint64_t last_words = 0;
        const uint64_t words = rt64_tmem_words_copied();
        const uint64_t dwords = words - last_words;
        last_words = words;
        static uint64_t last_huge = 0;
        const uint64_t huge = rt64_tmem_huge_loads();
        const uint64_t dhuge = huge - last_huge;
        last_huge = huge;
        static uint64_t last_dxt = 0;
        const uint64_t dxt = rt64_tmem_dxt_advances();
        const uint64_t ddxt = dxt - last_dxt;
        last_dxt = dxt;
        len += snprintf(line + len, sizeof(line) - static_cast<size_t>(len) - 2,
                        " | words %llu (%.0f/load) max %llu huge %llu dxt %llu",
                        (unsigned long long)dwords,
                        dload > 0 ? static_cast<double>(dwords) / static_cast<double>(dload) : 0.0,
                        (unsigned long long)rt64_tmem_words_max(),
                        (unsigned long long)dhuge,
                        (unsigned long long)ddxt);
        if (len < 0)
            len = 0;
        if (len > static_cast<int>(sizeof(line)) - 2)
            len = static_cast<int>(sizeof(line)) - 2;
        line[len] = '\n';
        line[len + 1] = '\0';
        emit_line(line, static_cast<size_t>(len) + 1);
    }
}

void reporter() {
    uint64_t last_count = 0, last_wall = 0, last_cpu = 0;
    uint64_t last_audio_count = 0, last_audio_wall = 0;
    for (;;) {
        std::this_thread::sleep_for(std::chrono::seconds(5));
        if (!enabled.load(std::memory_order_relaxed))
            continue;

        const uint64_t count = stages[PS4_PERF_DISPLAY_LIST].count.load();
        const uint64_t wall = stages[PS4_PERF_DISPLAY_LIST].wall_ns.load();
        const uint64_t cpu = stages[PS4_PERF_DISPLAY_LIST].cpu_ns.load();
        const uint64_t n = count - last_count;

        char line[512];
        int len;
        if (n > 0) {
            const double fps = static_cast<double>(n) / 5.0;
            const double ms = static_cast<double>(wall - last_wall) / 1e6 / static_cast<double>(n);
            const double cpu_ms = static_cast<double>(cpu - last_cpu) / 1e6 / static_cast<double>(n);
            len = snprintf(line, sizeof(line) - 2,
                           "perf: game %.1f fps | dl %.1f ms (cpu %.1f)",
                           fps, ms, cpu_ms);
        } else {
            len = snprintf(line, sizeof(line) - 2,
                           "perf: game 0.0 fps | dl -- ms (cpu --) [no new display lists in window]");
        }
        last_count = count;
        last_wall = wall;
        last_cpu = cpu;

        // Audio shows up in the same window when the SP task thread is fed.
        const uint64_t ac = stages[PS4_PERF_AUDIO].count.load();
        const uint64_t aw = stages[PS4_PERF_AUDIO].wall_ns.load();
        if (ac > last_audio_count) {
            snprintf(line + len, sizeof(line) - static_cast<size_t>(len) - 2,
                     " | audio %.1f/s %.1f ms",
                     static_cast<double>(ac - last_audio_count) / 5.0,
                     static_cast<double>(aw - last_audio_wall) / 1e6 / static_cast<double>(ac - last_audio_count));
            last_audio_wall = aw;
        }
        last_audio_count = ac;

        if (len > 0) {
            line[len] = '\n';
            line[len + 1] = '\0';
            emit_line(line, static_cast<size_t>(len) + 1);
        }

        // Second line: where the interpreter time actually went, by opcode.
        report_opcodes();
        // Third line: how G_RDPFULLSYNC splits internally (GPU render vs
        // readback vs CPU bookkeeping).
        report_fs();
    }
}

// LAZY, idempotent reporter start: the first timed stage boots the reporter.
// exchange() guarantees exactly one thread wins and spawns the thread.
void ensure_reporter() {
    if (!reporter_started.exchange(true, std::memory_order_acq_rel)) {
        std::thread(reporter).detach();
    }
}

} // namespace

extern "C" void ps4_perf_begin(int stage) {
    (void)stage;
    if (!enabled.load(std::memory_order_relaxed))
        return;
    ensure_reporter();
    begin_wall = read_clock(CLOCK_MONOTONIC);
    begin_cpu = read_clock(THREAD_CPU_CLOCK);
}

extern "C" void ps4_perf_end(int stage) {
    if (stage < 0 || stage >= PS4_PERF_COUNT || begin_wall == 0)
        return;
    const uint64_t wall = read_clock(CLOCK_MONOTONIC);
    const uint64_t cpu = read_clock(THREAD_CPU_CLOCK);
    Stage& s = stages[stage];
    s.count.fetch_add(1, std::memory_order_relaxed);
    s.wall_ns.fetch_add(wall - begin_wall, std::memory_order_relaxed);
    if (cpu >= begin_cpu)
        s.cpu_ns.fetch_add(cpu - begin_cpu, std::memory_order_relaxed);
    begin_wall = 0;
}

extern "C" int ps4_perf_enabled(void) {
    return enabled.load() ? 1 : 0;
}

extern "C" void ps4_perf_set_enabled(int on) {
    enabled.store(on != 0);
    if (on)
        ensure_reporter();
}
