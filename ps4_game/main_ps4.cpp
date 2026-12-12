/*
 * Pokemon Stadium Recomp - PS4 (Orbis) entry point.
 *
 * Mirrors src/main/main.cpp (the desktop runner) with the desktop-only pieces
 * removed:
 *   - SDL window / audio device / controller  -> ultramodern PS4 adapters
 *   - TCP debug server, post-mortem, Ares worker, recomp-ui launcher, transfer
 *     pak launcher integration, audio probing  -> not built for Orbis
 *
 * Everything else is the same wiring the desktop runner uses: register the game
 * entry (with the 6MB expansion-RAM fix), register overlays and the RSP pre-task
 * hooks, register the libnaudio voice layouts, load and validate the ROM from
 * /app0/baserom.z64, call recomp::start with the callback set, and never return
 * from main (resident loop) with the GPU submit-done hygiene that keeps the
 * console from faulting on close (CE-34878-0).
 */

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cerrno>
#include <chrono>
#include <exception>
#include <typeinfo>
#include <cxxabi.h>
#include <filesystem>
#include <string_view>
#include <string>
#include <thread>
#include <unistd.h>
#include <semaphore.h>
#include <pthread.h>

#include <orbis/libkernel.h>
#include <orbis/GnmDriver.h>
#include <orbis/UserService.h>

#include "ultramodern/ps4_trace.hpp"
#include <cassert>                  // lightweightsemaphore.h uses assert unguarded
#include "lightweightsemaphore.h"   // the patched semaphore the runtime carries

#include "ultramodern/ultramodern.hpp"
#include "ultramodern/renderer_context.hpp"
#include "ultramodern/error_handling.hpp"
#include "ultramodern/events.hpp"
#include "ultramodern/threads.hpp"
#include "ultramodern/ultra_trace.hpp"
#include "ultramodern/platform/ps4.hpp"

#include "librecomp/game.hpp"
#include "librecomp/rsp.hpp"
#include "librecomp/audio_uaf_protect.hpp"
#include "librecomp/config.hpp"
#include "librecomp/platform/ps4.hpp"

#include "app_paths.h"
#include "pokestadium_render.h"
#include "transfer_pak.h"
#include "ps4_osd.h"
#include "ps4_osd_input.h"
#include "ps4_settings.h"

extern "C" void recomp_entrypoint(uint8_t* rdram, recomp_context* ctx);

// Provided by the generated lookup table (generated/lookup.cpp).
gpr get_entrypoint_address();

namespace pokestadium { void register_overlays(); }
namespace pokestadium::rsp { void register_pre_task_hooks(); }

extern RspUcodeFunc aspMain;
extern RspUcodeFunc gbTowerMain;
extern RspUcodeFunc gbTowerColorMain;
extern RspUcodeFunc njpgdspMain;

// ---------------------------------------------------------------- logging
// Dual: klog/stdout (ao vivo, quando a rede coopera) + /data/gate_log.txt
// (o canal autoritativo: puxavel via FTP apos o run, imune a queda).
#include <fcntl.h>
#include <signal.h>
#include <execinfo.h>   // orbis-compat: backtrace(3) over libc++'s unwinder

static int g_log_fd = -1;

static void file_log_init() {
    // QA/T2: /data/gate_log.txt is opened O_TRUNC, so the NEXT boot erased the log
    // of a close-crash (CE-34878-0) before anyone could read it. Preserve the
    // previous run's file under a different name before truncating: a crash log
    // that names the signal + the process state is worth 10 KB of flash.
    // Pure file management (open/read/write/rename), no invented APIs.
    {
        const int prev = open("/data/gate_log.txt", O_RDONLY);
        if (prev >= 0) {
            // The crash block sits at the END of the file; scan the tail.
            char tail[4096];
            const off_t size = lseek(prev, 0, SEEK_END);
            ssize_t got = 0;
            if (size > 0) {
                const off_t from = (size > (off_t)sizeof(tail)) ? size - (off_t)sizeof(tail) : 0;
                (void)lseek(prev, from, SEEK_SET);
                got = read(prev, tail, sizeof(tail));
            }
            close(prev);
            if (got > 0) {
                const std::string_view text(tail, size_t(got));
                if (text.find("=== CRASH") != std::string_view::npos) {
                    // Keep only the previous run, and only when it actually recorded
                    // a crash: a clean run's log adds nothing and would age out the
                    // one that matters.
                    (void)remove("/data/gate_log_prev_crash.txt");
                    (void)rename("/data/gate_log.txt", "/data/gate_log_prev_crash.txt");
                }
            }
        }
    }
    g_log_fd = open("/data/gate_log.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    // Run marker: /data/psr_boot_trace.log is O_APPEND and accumulates every
    // boot, so a single banner per process makes the file readable as a sequence
    // of runs instead of an interleaved patchwork. pid distinguishes them.
    psr_trace_now("[boot] ===== NEW RUN (pid=%d) =====", (int)::getpid());
}

// stdout/stderr have no destination on the console (there is no TTY), so every
// diagnostic the runtime writes - asserts, std::terminate, the interpreter's
// opcode dumps, RT64/Mesa messages - was going nowhere and a crash arrived as a
// bare "signal=6". freopen CREATES the file but its fprintf output never lands
// (verified twice on hardware: both logs 0 bytes while gate_log.txt fills) - so
// the capture goes one level down: open + dup2 onto fd 1/2, the exact
// open+write primitive gate_log.txt already proves works, with stdio then
// writing to the file through the replaced descriptor. Unbuffered, so a
// message written immediately before an abort cannot sit in a lost buffer.
//
// Hardened for ANY descriptor layout: open() may hand back a descriptor that is
// already 0/1/2 (e.g. if a stream was closed before we run), so the target is
// never assumed to be free. dup2 is issued whenever the new fd differs from the
// target (a no-op is only possible when it matches, in which case the open()
// result already IS the target and must stay open). The temporary descriptor is
// only closed when it is above 2: closing a 0/1/2 here would tear down the other
// capture installed moments earlier.
// T1 (lote 6.M) — the Conker-PS4 stdio recipe, verbatim in behaviour:
//   * ONE file for both streams, opened O_TRUNC at boot;
//   * dup2 (NOT dup3) onto 1 and 2, then close the spare descriptor;
//   * both streams unbuffered.
// Why the old per-stream capture never delivered: the libc's freopen goes
// through dup3, which is a STUB on the PS4 and CLOSES the stream — so every
// freopen-based attempt ended with a dead fd. dup2 works, and with the same file
// on 1 and 2 the interleaving matches the console order.
// Synchronous capture: the historical, proven path. Kept as the fallback
// (and for PSR_ASYNC_STDIO=0). It dup2()s /data/psr_stdio.log straight onto
// fd 1/2, so every stdio write is a synchronous write(2) on the caller.
static void init_stdio_ps4_legacy() {
    const int fd = open("/data/psr_stdio.log", O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd >= 0) {
        // QA-6N-01: open() can legitimately return 0/1/2 (a closed stdin/stdout/
        // stderr at exec). In that case the descriptor IS the stream and must not
        // be closed — close(fd) would shut the stream we just installed. Only a
        // descriptor above 2 is spare. Either way both streams must end up on the
        // file, so mirror whichever descriptor we got.
        if (fd > 2) {
            (void)dup2(fd, 1);
            (void)dup2(fd, 2);
            close(fd);
        }
        else if (fd == 2) {
            (void)dup2(2, 1);   // stderr already is the file
        }
        else if (fd == 1) {
            (void)dup2(1, 2);   // stdout already is the file
        }
        else {                  // fd == 0: stdin, dup onto both streams
            (void)dup2(0, 1);
            (void)dup2(0, 2);
        }
    }
}

// ── Asynchronous stdio drain ────────────────────────────────────────────
// Hardware-measured symptom: a single hash-miss diagnostic that fprintf'ed
// ~280 lines froze the game for 1811 ms. Root cause: stderr was unbuffered
// and dup2()'ed straight onto /data/psr_stdio.log, so every fprintf became a
// synchronous write(2) on the guest thread holding the scheduler baton
// (~6.4 ms/write on the PS4). ANY other multi-line diagnostic ([geoseg],
// [jrdiag], [asset-wait], ...) can reproduce the same freeze.
//
// Fix: point fd 1/2 at a PIPE (a kernel RAM buffer) and let a dedicated
// thread move the bytes to /data/psr_stdio.log. The pipe's write end is
// O_NONBLOCK, so if the drainer ever falls behind the write is DROPPED
// instead of blocking the guest thread — a diagnostic can never stall the
// baton again. PSR_ASYNC_STDIO=0 restores the synchronous path.
static struct {
    int pipe_rd = -1;
    int log_fd = -1;
    int extra_wfd = -1;   // write end that lives on fd 0 (closed at exit)
    pthread_t thread{};
    bool started = false;
} g_stdio_drain;

static void* psr_stdio_drain_thread(void*) {
    char buf[64 * 1024];
    for (;;) {
        const ssize_t r = read(g_stdio_drain.pipe_rd, buf, sizeof(buf));
        if (r > 0) {
            ssize_t off = 0;
            while (off < r) {
                const ssize_t w = write(g_stdio_drain.log_fd, buf + off, size_t(r - off));
                if (w > 0) {
                    off += w;
                }
                else if (w < 0 && errno == EINTR) {
                    continue;
                }
                else {
                    break;  // disk gone; drop the rest of this chunk
                }
            }
        }
        else if (r < 0 && errno == EINTR) {
            continue;
        }
        else {
            break;  // EOF (all write ends closed) or unrecoverable error
        }
    }
    return nullptr;
}

static void psr_stdio_drain_atexit() {
    if (!g_stdio_drain.started) {
        return;
    }
    // Close every write end so the drainer sees EOF and flushes what is
    // still buffered in the pipe, then give it a moment before exit.
    (void)close(1);
    (void)close(2);
    if (g_stdio_drain.extra_wfd >= 0) {
        (void)close(g_stdio_drain.extra_wfd);
    }
    usleep(100000);
}

static void init_stdio_ps4() {
    const char* async_flag = std::getenv("PSR_ASYNC_STDIO");
    const bool async = !(async_flag != nullptr && async_flag[0] == '0' && async_flag[1] == '\0');
    if (async) {
        g_stdio_drain.log_fd = open("/data/psr_stdio.log", O_WRONLY | O_CREAT | O_TRUNC, 0666);
        int fds[2] = { -1, -1 };
        if (g_stdio_drain.log_fd >= 0 && ::pipe(fds) == 0) {
            // Keep the read end above fd 2 so the dup2() below cannot clobber it.
            if (fds[0] <= 2) {
                const int moved = ::fcntl(fds[0], F_DUPFD, 3);
                if (moved >= 0) {
                    ::close(fds[0]);
                    fds[0] = moved;
                }
            }
            g_stdio_drain.pipe_rd = fds[0];
            // Non-blocking write end: a full pipe drops the write instead of
            // blocking the guest thread. This is the whole point.
            const int fl = ::fcntl(fds[1], F_GETFL, 0);
            if (fl >= 0) {
                (void)::fcntl(fds[1], F_SETFL, fl | O_NONBLOCK);
            }
            if (fds[1] != 1) { (void)::dup2(fds[1], 1); }
            if (fds[1] != 2) { (void)::dup2(fds[1], 2); }
            if (fds[1] > 2) {
                ::close(fds[1]);
            }
            else if (fds[1] != 1 && fds[1] != 2) {
                g_stdio_drain.extra_wfd = fds[1];
            }
            if (::pthread_create(&g_stdio_drain.thread, nullptr,
                                 psr_stdio_drain_thread, nullptr) == 0) {
                (void)::pthread_detach(g_stdio_drain.thread);
                g_stdio_drain.started = true;
                (void)::atexit(psr_stdio_drain_atexit);
            }
            else {
                // No drainer: tear the pipe down and let the legacy path take
                // over, so the logs are never silently lost.
                ::close(g_stdio_drain.pipe_rd);
                g_stdio_drain.pipe_rd = -1;
                ::close(g_stdio_drain.log_fd);
                g_stdio_drain.log_fd = -1;
            }
        }
        else {
            if (g_stdio_drain.log_fd >= 0) {
                ::close(g_stdio_drain.log_fd);
                g_stdio_drain.log_fd = -1;
            }
            if (fds[0] >= 0) { ::close(fds[0]); }
            if (fds[1] >= 0) { ::close(fds[1]); }
        }
    }
    if (!g_stdio_drain.started) {
        init_stdio_ps4_legacy();
    }
    setvbuf(stdout, nullptr, _IONBF, 0);
    setvbuf(stderr, nullptr, _IONBF, 0);
}

static void file_log_str(const char* s) {
    if (g_log_fd >= 0) {
        (void)write(g_log_fd, s, strlen(s));
    }
}

static void ps4_log(const char* fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf) - 2, fmt, ap);
    va_end(ap);
    strcat(buf, "\n");
    sceKernelDebugOutText(0, buf);
    fputs(buf, stdout);
    fflush(stdout);
    file_log_str(buf);
}

// ---------------------------------------------------------------- crash map
// sigaction POSIX (o sceKernelInstallExceptionHandler nao existe nos headers do
// bundle). O handler grava o sinal + endereco do fault no ARQUIVO (persiste
// mesmo que o processo morra em seguida) e re-levanta o sinal default.
static void raw_write_all(int fd, const char* s, size_t n) {
    // write(2) cru: e o UNICO primitivo de escrita que entrega nesta plataforma
    // (fprintf/fputs em fd 1/2 deixam o arquivo com 0 bytes mesmo com _IONBF).
    // Loop para o caso de escrita parcial; desiste no primeiro erro.
    while (fd >= 0 && n > 0) {
        const ssize_t w = write(fd, s, n);
        if (w <= 0) {
            return;
        }
        s += w;
        n -= size_t(w);
    }
}

// Cada linha do crash vai para os DOIS canais de arquivo, ambos por write():
//   - g_log_fd -> /data/gate_log.txt (canal autoritativo)
//   - fd 2     -> /data/psr_stdio.log (dup2 de 1 e 2 feito em main)
// n e o retorno de snprintf (pode exceder o buffer em caso de truncamento), por
// isso o clamp: nada aqui pode ler alem de kCrashBuf.
static constexpr int kCrashBuf = 256;

static void crash_emit(const char* buf, int n) {
    if (n <= 0) {
        return;
    }
    if (n > kCrashBuf - 1) {
        n = kCrashBuf - 1;
    }
    if (g_log_fd >= 0) {
        raw_write_all(g_log_fd, buf, size_t(n));
    }
    raw_write_all(2, buf, size_t(n));
}

// Ring dump for the crash handler: the last events the runtime recorded before
// the signal (ultra_trace.hpp is lock-free and allocation-free, so it is safe
// enough from a signal handler — and this file already dumps 256 stack words).
// Answers "what was the last libultra/OS boundary crossing?" when the process
// dies without a C++ frame to inspect.
static void crash_dump_ring(int max_events) {
    const uint64_t widx = recomp_ultra_trace_write_idx();
    const uint64_t first = widx > uint64_t(max_events) ? widx - uint64_t(max_events) : 0;
    char buf[kCrashBuf];
    // Mirror to the trace file as well: crash_emit only reaches gate_log.txt and
    // fd 2, and /data/psr_boot_trace.log is the file that actually gets pulled
    // off the console — gate9 had the ring only in gate_log.txt for this reason.
    psr_trace_now("[crash] RING ultra_trace %llu events, tail %llu..%llu",
                  (unsigned long long)widx, (unsigned long long)first, (unsigned long long)widx);
    int n = snprintf(buf, sizeof(buf),
                     "=== RING: ultra_trace %llu events, tail %llu..%llu ===\n",
                     (unsigned long long)widx, (unsigned long long)first, (unsigned long long)widx);
    crash_emit(buf, n);
    for (uint64_t i = first; i < widx; ++i) {
        recomp_ultra_trace_event ev{};
        (void)recomp_ultra_trace_get(i, &ev);
        psr_trace_now("[crash] ring #%llu %llums t%u %s pc=%08x a0=%08x",
                      (unsigned long long)ev.seq, (unsigned long long)ev.ms,
                      unsigned(ev.thread_id), ev.name,
                      unsigned(ev.pc), unsigned(ev.a0));
        n = snprintf(buf, sizeof(buf), "=== RING: #%llu %llums t%u %s pc=%08x a0=%08x ===\n",
                     (unsigned long long)ev.seq, (unsigned long long)ev.ms,
                     unsigned(ev.thread_id), ev.name, unsigned(ev.pc), unsigned(ev.a0));
        crash_emit(buf, n);
    }
}

// Re-entrancy guard: a fault inside the handler's own dump must not recurse.
// constant-init; set on entry, never cleared (we leave the process).
static volatile int g_crash_in_handler = 0;

static void crash_handler(int sig, siginfo_t* info, void* uctx) {
    if (__atomic_exchange_n(&g_crash_in_handler, 1, __ATOMIC_RELAXED) != 0) {
        // Faulted again while dumping: nothing more can be safely written.
        _exit(128 + sig);
    }
    char buf[kCrashBuf];
    const char* name = sig == SIGSEGV ? "SEGV" : sig == SIGBUS ? "BUS" : sig == SIGILL ? "ILL"
                     : sig == SIGFPE ? "FPE" : sig == SIGSYS ? "SYS" : sig == SIGABRT ? "ABRT" : "?";
    int n = snprintf(buf, sizeof(buf),
                     "\n=== CRASH: signal=%d (%s) fault_addr=%p code=%d ===\n",
                     sig, name, info ? info->si_addr : nullptr, info ? info->si_code : 0);
    sceKernelDebugOutText(0, buf);
    crash_emit(buf, n);
    psr_trace_now("[crash] signal=%d (%s) fault=%p code=%d", sig, name,
                  info ? info->si_addr : nullptr, info ? info->si_code : 0);
    if (g_log_fd >= 0) {
        fsync(g_log_fd);
    }
    // Tail of the always-on runtime ring: the last OS/libultra boundaries crossed
    // before the signal (T3). Before the stack dump, so it survives a big trace.
    crash_dump_ring(32);
    if (g_log_fd >= 0) {
        fsync(g_log_fd);
    }
    // The unwinder provably stops at the handler frame (1 frame returned on
    // hardware: the trampoline above has no .eh_frame). Two roads around it,
    // both calibrated against FreeBSD's ucontext the way the SDK's
    // orbis_boot.cpp documents: a user thread's mcontext has mc_cs = 0x43 and
    // mc_ss = 0x3b exactly three words apart, which fixes the layout. MC_RIP
    // sits at mc+20, MC_RSP at mc+23.
    if (uctx != nullptr) {
        const uint64_t* w = reinterpret_cast<const uint64_t*>(uctx);
        int mc = -1;
        for (int i = 21; i + 3 < 96; i++) {
            if (w[i] == 0x43u && w[i + 3] == 0x3bu) { mc = i - 21; break; }
        }
        if (mc >= 0) {
            const unsigned long long rip = w[mc + 20];
            const unsigned long long rsp = w[mc + 23];
            n = snprintf(buf, sizeof(buf),
                         "=== CRASH: anchor=%p rip=%016llx rsp=%016llx (mcontext at ctx[%d]) ===\n",
                         (void*)&crash_handler, rip, rsp, mc);
            crash_emit(buf, n);
            // RAW STACK DUMP: return addresses left on the stack by the aborting
            // call chain, as absolute addresses. Offline, resolve_crash.sh
            // subtracts the module base (anchor_runtime - anchor_link) and maps
            // every word that lands inside a text symbol onto it. 256 words =
            // 2 KiB below rsp, enough for a dozen frames even with red zones.
            const uint64_t* sp = reinterpret_cast<const uint64_t*>(rsp);
            for (int k = 0; k < 256; k++) {
                n = snprintf(buf, sizeof(buf), "=== CRASH: stk[%03d]=%016llx ===\n",
                             k, (unsigned long long)sp[k]);
                crash_emit(buf, n);
            }
            n = snprintf(buf, sizeof(buf), "=== CRASH: stack dumped (256 words from rsp) ===\n");
            crash_emit(buf, n);
        } else {
            n = snprintf(buf, sizeof(buf),
                         "=== CRASH: anchor=%p - mcontext calibration FAILED (no 0x43/0x3b pair in 96 words) ===\n",
                         (void*)&crash_handler);
            crash_emit(buf, n);
        }
    }
    if (g_log_fd >= 0) {
        fsync(g_log_fd);
    }
    // T2 (Conker fix): do NOT re-raise. On FW 13.5x the system's post-crash
    // coredump of a homebrew app never finished and hung the console
    // (CE-34878-0). Everything is already dumped above (gate_log + boot trace +
    // ring + 256-word stack). Reset to SIG_DFL for hygiene, then _exit quietly:
    // for a real crash the full dump is preserved; for the system's close/kill
    // path, leaving quietly is the correct behaviour.
    signal(sig, SIG_DFL);
    _exit(128 + sig);
}

static void install_crash_handlers() {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = crash_handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    const int signals[] = {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGSYS, SIGABRT};
    for (int s : signals) {
        sigaction(s, &sa, nullptr);
    }
}

// ---------------------------------------------------------------- paths
// The packaged build lives in /app0 (read-only); everything the game writes at
// runtime goes to the save-data mount registered below, so the "exe dir" for
// runtime files is /app0 (extras.c only opens logs there, best effort).
namespace pkmnstadium {
std::filesystem::path exe_dir() {
    return std::filesystem::path("/app0");
}

std::filesystem::path app_file(const std::string& name) {
    return exe_dir() / name;
}
} // namespace pkmnstadium

extern "C" const char* psr_app_file_c(const char* name, char* out, unsigned long out_size) {
    if (out == nullptr || out_size == 0) {
        return "";
    }
    const std::string path = pkmnstadium::app_file(name != nullptr ? name : "").string();
    std::snprintf(out, out_size, "%s", path.c_str());
    return out;
}

// ---------------------------------------------------------------- RSP ucode
// Same selection the desktop runner makes, minus the diagnostic capture
// wrappers (main.cpp's aspMain_capture/audcmd_record are desktop-only probes).
static bool rdram_be_word_matches(uint8_t* rdram, uint32_t vaddr, uint32_t expected) {
    constexpr uint32_t kRdramSize = 0x800000u;
    if (rdram == nullptr) {
        return false;
    }
    const uint32_t paddr = vaddr & 0x1FFFFFFFu;
    if (paddr > kRdramSize - sizeof(uint32_t)) {
        return false;
    }
    const uint32_t actual = (uint32_t(rdram[(paddr + 0) ^ 3]) << 24) |
                            (uint32_t(rdram[(paddr + 1) ^ 3]) << 16) |
                            (uint32_t(rdram[(paddr + 2) ^ 3]) << 8) |
                            (uint32_t(rdram[(paddr + 3) ^ 3]) << 0);
    return actual == expected;
}

static RspUcodeFunc* get_rsp_microcode(uint8_t* rdram, const OSTask* task) {
    // Same boot-signature detection the desktop runner uses (task_boot_matches):
    // the microcode boot block lives at t.ucode_boot and its size selects the
    // GB Tower variant.
    const uint32_t boot = uint32_t(task->t.ucode_boot);
    if ((boot != 0) && (uint32_t(task->t.ucode_boot_size) == 0xA40u) &&
        rdram_be_word_matches(rdram, boot + 0, 0x401A6000u) &&
        rdram_be_word_matches(rdram, boot + 4, 0xC800207Cu)) {
        return gbTowerMain;
    }
    if ((boot != 0) && (uint32_t(task->t.ucode_boot_size) == 0x9E4u) &&
        rdram_be_word_matches(rdram, boot + 0, 0x401A6000u) &&
        rdram_be_word_matches(rdram, boot + 4, 0xC800207Cu)) {
        return gbTowerColorMain;
    }

    switch (task->t.type) {
        case M_AUDTASK:   return aspMain;
        case M_NJPEGTASK: return njpgdspMain;
        default:
            ps4_log("[PSR] unknown RSP task type %u", uint32_t(task->t.type));
            return nullptr;
    }
}

// ---------------------------------------------------------------- callbacks
static ultramodern::gfx_callbacks_t::gfx_data_t create_gfx() {
    // No client graphics API to initialise: the RT64 render context owns the
    // Vulkan device and the headless Orbis swap chain.
    return {};
}

static ultramodern::renderer::WindowHandle create_window(ultramodern::gfx_callbacks_t::gfx_data_t) {
    // The Orbis RenderWindow is an opaque void*; RT64 creates its own
    // VK_EXT_headless_surface, so there is no native window to hand over.
    return {};
}

static void update_gfx(void*) {
    // No window events to pump on the console.

    // Heartbeat SEMPRE (independe do overlay): 1 linha/s em /data/psr_osd.log
    // com o andamento da thread de vídeo e do núcleo GB do GB Tower.
    static uint32_t gfx_frames = 0;
    pokestadium::ps4_heartbeat(gfx_frames++);

    // Overlay L3+R3: coleta informações no máximo 2x/s e SÓ quando visível.
    // (Antes gather_info rodava todo frame, relendo o save de 128 KB.)
    if (!pokestadium::ps4_osd_is_visible()) {
        return;
    }

    using clock = std::chrono::steady_clock;
    static clock::time_point last_gather{};
    static bool have_gathered = false;
    const clock::time_point now = clock::now();
    if (have_gathered && ((now - last_gather) < std::chrono::milliseconds(500))) {
        return;
    }
    last_gather = now;
    have_gathered = true;

    pokestadium::SaveInfo save;
    pokestadium::PakInfo pak[4];
    pokestadium::ps4_osd_gather_info(save, pak);
    pokestadium::OSD::instance().render_frame(save, pak);
}

static void error_message_box(const char* msg) {
    ps4_log("[PSR] error: %s", msg != nullptr ? msg : "(null)");
}

static std::string get_game_thread_name(const OSThread*) {
    return "Game";
}

static void vi_callback() {
    // Frames are counted by the render context; nothing to do per VI here.
}

// ------------------------------------------- graceful close (CE-34878-0 fix)
// O kernel espera o handshake sceGnmSubmitDone no suspend/close ("Can't suspend
// pid. submitDone() is not called" -> CPU_FAULT_SUBMITDONE_TIMEOUT_IN_SUSPEND,
// que o usuario ve como CE-34878-0 em TODO fechamento).
//
// Raiz provada por desassembly do bundle que o jogo linka
// (orbis-sdk-v1/mesa/build-orbis/src/amd/vulkan/libvulkan_radeon.a):
//   * ac_orbis_drm.c.o NAO referencia sceGnmSubmitDone (o Mesa do Conker,
//     ac_ps4_drm.c, chama submit_done() apos CADA submit e CADA flip — por
//     isso o Conker fecha limpo);
//   * wsi_orbis.c.o so chama sceGnmSubmitDone dentro de
//     wsi_orbis_scanout_present() atras do gate `enabled`:
//         enabled == -1 (data) -> getenv("ORBIS_SUBMIT_DONE") uma vez, cache;
//         enabled == 1 -> sceGnmAreSubmitsAllowed() + sceGnmSubmitDone()
//                         (cronometrado: os_time_get_nano em volta) por present;
//         enabled == 0 -> presente segue SEM sinalizar.
//     Sem ORBIS_SUBMIT_DONE o jogo nunca sinaliza: o handshake envelhece e o
//     suspend do fechamento estoura o timeout. Sempre.
//
// Fix: armar a env var antes de qualquer getenv do Mesa. O setenv abaixo usa
// overwrite=0 ANTES de load_psr_flags(), entao /data/psr_flags.txt ainda pode
// sobrescrever (ORBIS_SUBMIT_DONE=0) para um A/B sem rebuild. O Gate F do
// probe (24e741b) provou no hardware que o handshake fresco fecha sem fault;
// aqui ele e renovado a cada present (~30-60x/s), fresco no suspend.
// (O watchdog com sceSystemServiceGetStatus continua proibido: o import
// libSceSystemService e suspeito de morte no loader em FW 13.50 — o jogo
// nunca chegou ao main com ele linkado.)

static void sem_self_test() {
    // Boot test #8 answered this on hardware:
    //   [sem] self-test: init=0 post=-1 trywait=-1(errno=22) trywait_empty=-1
    //                    (errno=22) destroy=-1 => FAIL
    // sem_init returns 0 and EVERY later operation returns EINVAL: the musl
    // sem_t of this bundle is smaller than the FreeBSD sem_t the kernel
    // implements (same class of bug as pthread_once_t). The line stays in the
    // trace as the proof of the mismatch and as a canary if the bundle is ever
    // fixed; the runtime no longer depends on sem_t (see the __ORBIS__ branch of
    // thirdparty/concurrentqueue/lightweightsemaphore.h).
    sem_t s;
    errno = 0;
    const int rc_init = sem_init(&s, 0, 0);
    if (rc_init != 0) {
        psr_trace_now("[sem] self-test (raw sem_t): sem_init FAILED rc=%d errno=%d", rc_init, errno);
        return;
    }
    errno = 0;
    const int rc_post = sem_post(&s);
    errno = 0;
    const int rc_try = sem_trywait(&s);
    const int err_try = (rc_try == 0) ? 0 : errno;
    errno = 0;
    const int rc_empty = sem_trywait(&s);
    const int err_empty = (rc_empty == 0) ? 0 : errno;
    const int rc_destroy = sem_destroy(&s);
    psr_trace_now("[sem] self-test (raw sem_t, kernel object vs musl decl): "
                  "init=%d post=%d trywait=%d(errno=%d) "
                  "trywait_empty=%d(errno=%d, expect -1/EAGAIN) destroy=%d "
                  "=> %s", rc_init, rc_post, rc_try, err_try,
                  rc_empty, err_empty, rc_destroy,
                  (rc_post == 0 && rc_try == 0 && rc_empty == -1 && rc_destroy == 0)
                      ? "OK" : "FAIL");
}

// Proves the PATCHED semaphore (pthread mutex+condvar, the __ORBIS__ branch of
// lightweightsemaphore.h) before the game ever builds one. This is the test
// that has to pass for the boot to be trustworthy:
//   1. atomic path — a token signalled with no waiter must be visible to
//      tryWait();
//   2. blocking path — no token, a second thread signals 100 ms later, and
//      wait() must come back. A sem_t built on this bundle never wakes (EINVAL)
//      and this would time out at 2 s instead;
//   3. expiry path (G-1) — NO signal at all, wait(300 ms) must return after the
//      timeout. This is the one test of the CONDITION VARIABLE convention, which
//      the kernel does not document: our shim builds an absolute CLOCK_REALTIME
//      deadline, and if the libkernel expects a different clock or a relative
//      timeout, the wait either never wakes (hang) or wakes at once (atomic path
//      eating the token). Neither shows up in test 2, because that one is
//      satisfied by a real signal.
// Returns false if any of them fails — the caller must not start the game.
static bool lightweight_sem_self_test() {
    moodycamel::LightweightSemaphore sem(0);

    sem.signal();
    const bool atomic_ok = sem.tryWait();

    using clock = std::chrono::steady_clock;
    const auto t0 = clock::now();
    std::thread signaller([&sem] {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        sem.signal();
    });
    const bool woke = sem.wait(2000000 /* usec == 2 s */);
    const long long blocked_ms = (long long)std::chrono::duration_cast<std::chrono::milliseconds>(
        clock::now() - t0).count();
    signaller.join();

    const bool blocked_ok = atomic_ok && woke && blocked_ms >= 50 && blocked_ms < 2000;
    if (blocked_ok) {
        psr_trace_now("[sem] patched-lightweight test: PASS (blocked=%lldms tryWait=%d)",
                      blocked_ms, atomic_ok ? 1 : 0);
    }
    else {
        psr_trace_now("[sem] patched-lightweight test: FAIL woke=%d tryWait=%d elapsed=%lldms "
                      "(expected the waiter to return ~100ms after the signal)",
                      woke ? 1 : 0, atomic_ok ? 1 : 0, blocked_ms);
    }

    // G-1: expiry, with no signal anywhere. The token count is 0 and nobody
    // signals, so a correct CLOCK_REALTIME deadline returns ~300 ms later with
    // no token; returning immediately means the spin path consumed a token that
    // does not exist, and not returning at all means the kernel/dispatch clock
    // convention differs from what the shim builds.
    const auto t1 = clock::now();
    const bool got_token = sem.wait(300000 /* usec == 300 ms */);
    const long long returned_ms = (long long)std::chrono::duration_cast<std::chrono::milliseconds>(
        clock::now() - t1).count();
    const bool expiry_ok = !got_token && returned_ms >= 250 && returned_ms < 1500;
    psr_trace_now("[sem] patched-lightweight expiry: %s (returned=%lldms, token=%d)",
                  expiry_ok ? "PASS" : "FAIL", returned_ms, got_token ? 1 : 0);

    if (!blocked_ok || !expiry_ok) {
        psr_trace_now("[sem] GATE: patched semaphore FAILED (blocked=%d expiry=%d) "
                      "- the game will NOT start",
                      blocked_ok ? 1 : 0, expiry_ok ? 1 : 0);
        return false;
    }
    psr_trace_now("[sem] GATE: patched semaphore OK (blocked + expiry) - boot proceeds");
    return true;
}

// std::terminate (uncaught exception, or terminate() called directly) is
// invisible on this platform: libc++'s default handler writes to fd 2, which
// never delivers, and the process dies without the reason. Registered at boot
// (Conker-PS4 pattern, docs/reference/conker-ps4/port_ps4_crashlog.cpp): record
// the TYPE + what() to the trace, then abort() as usual so the SIGABRT handler
// still dumps the ring and the stack.
[[noreturn]] static void psr_terminate_handler() {
    const std::type_info* type = abi::__cxa_current_exception_type();
    if (type == nullptr) {
        psr_trace_now("[crash] std::terminate called with no active exception");
        std::abort();
    }
    int status = 0;
    char* demangled = abi::__cxa_demangle(type->name(), nullptr, nullptr, &status);
    // what() is copied INSIDE the catch: the exception object (and the string
    // what() points at) is destroyed when the catch block ends.
    char what[256];
    std::snprintf(what, sizeof(what), "(not a std::exception)");
    try {
        if (std::exception_ptr current = std::current_exception()) {
            std::rethrow_exception(current);
        }
    }
    catch (const std::exception& e) {
        std::snprintf(what, sizeof(what), "%s", e.what());
    }
    catch (...) {
    }
    psr_trace_now("[crash] uncaught exception %s: %s",
                  (status == 0 && demangled != nullptr) ? demangled : type->name(), what);
    std::free(demangled);
    std::abort();
}

// DYN-05: the console has no shell/env, so the runtime's PSR_* flags were
// unreachable (PSR_DYN_JIT, PSR_INTERP_TIER, PSR_SECADDR_*, PSR_THREAD_PIN,
// PSR_JIT_TIER, PSR_FRAG_*, PSR_TCC_* ...). Read /data/psr_flags.txt — one
// KEY=VALUE per line, blank lines and '#' comments ignored — and setenv() each
// BEFORE anything reads the environment. Upload the file over FTP to flip a flag
// for the next boot. Format:
//     PSR_DYN_JIT=0
//     PSR_INTERP_TIER=1
//     # comments and blank lines are ignored
// PSR-FLAGS-INSTR (Fase 1, diagnóstico): o parser abaixo falhava em silêncio -
// um open() negado, um arquivo vazio ou um formato inesperado produziam o mesmo
// efeito de "nenhuma flag" e não havia como distinguir os casos no console. A
// instrumentação só REGISTRA o que o parser viu (errno do open, bytes lidos,
// contagem por categoria e a lista do que foi setado). Nenhum default, nenhum
// comportamento novo: o conjunto efetivo de flags continua sendo exatamente o
// do arquivo.
static void load_psr_flags() {
    const int fd = open("/data/psr_flags.txt", O_RDONLY);
    if (fd < 0) {
        psr_trace_now("[flags] INSTR open(/data/psr_flags.txt) failed errno=%d (%s)"
                      " -> 0 flags, runtime defaults only",
                      errno, strerror(errno));
        return;  // no file: all defaults
    }
    char buf[4096];
    ssize_t total = 0;
    while (total < static_cast<ssize_t>(sizeof(buf)) - 1) {
        const ssize_t n = read(fd, buf + total,
                               sizeof(buf) - 1 - static_cast<size_t>(total));
        if (n <= 0) {
            break;
        }
        total += n;
    }
    close(fd);
    buf[total] = '\0';

    int applied = 0;
    int lines = 0;         // segmentos processados
    int blank = 0;         // linha vazia
    int comments = 0;      // linha iniciada por '#'
    int malformed = 0;     // sem '=' / chave vazia
    int setenv_failed = 0; // setenv() != 0
    char* line = buf;
    while (line != nullptr && *line != '\0') {
        ++lines;
        char* nl = strchr(line, '\n');
        if (nl != nullptr) {
            *nl = '\0';
        }
        char* s = line;
        while (*s == ' ' || *s == '\t' || *s == '\r') {
            ++s;
        }
        if (*s == '\0') {
            ++blank;
        }
        else if (*s == '#') {
            ++comments;
        }
        else {
            char* eq = strchr(s, '=');
            if (eq != nullptr && eq != s) {
                *eq = '\0';
                char* key = s;
                char* val = eq + 1;
                char* ke = key + strlen(key);
                while (ke > key && (ke[-1] == ' ' || ke[-1] == '\t' || ke[-1] == '\r')) {
                    *--ke = '\0';
                }
                char* ve = val + strlen(val);
                while (ve > val && (ve[-1] == ' ' || ve[-1] == '\t' || ve[-1] == '\r')) {
                    *--ve = '\0';
                }
                if (key[0] == '\0') {
                    ++malformed;
                }
                else if (setenv(key, val, 1) == 0) {
                    ++applied;
                    psr_trace_now("[flags] INSTR set %s=%s", key, val);
                }
                else {
                    ++setenv_failed;
                }
            }
            else {
                ++malformed;
            }
        }
        line = (nl != nullptr) ? (nl + 1) : nullptr;
    }
    if (applied > 0) {
        psr_trace_now("[flags] applied %d PSR_* flag(s) from /data/psr_flags.txt",
                      applied);
    }
    psr_trace_now("[flags] INSTR summary bytes=%ld truncated=%d lines=%d"
                  " applied=%d blank=%d comments=%d malformed=%d setenv_failed=%d",
                  static_cast<long>(total),
                  (total >= static_cast<ssize_t>(sizeof(buf)) - 1) ? 1 : 0,
                  lines, applied, blank, comments, malformed, setenv_failed);
}

int main() {
    // Faint-freeze mitigation: persist Mesa/RADV's disk shader cache. On the
    // Orbis filesystem $HOME is not writable, so mesa silently disables its
    // disk cache and EVERY boot recompiles every graphics pipeline from
    // SPIR-V. A pipeline the game meets for the first time stalls the render
    // worker 1-2 s mid-gameplay - the user-visible case is the Pokemon faint
    // effect (a blend mode nothing else in Stadium uses): 1-2 s freeze, then
    // back to 30 fps. Pointing XDG_CACHE_HOME at /data makes RADV reuse
    // compiled pipelines across boots, so that stall becomes one-time per
    // install instead of once per session. overwrite=0: the flags file can
    // still override for A/B (empty string would re-disable the cache).
    setenv("XDG_CACHE_HOME", "/data/mesa-cache", 0);
    // Fase 2 - defaults medidos como bons, armados com overwrite=0: se
    // /data/psr_flags.txt existir, ele VENCE cada chave (A/B continua
    // funcionando); se faltar ou estiver ilegivel, o boot cai neste conjunto em
    // vez dos defaults internos do runtime.
    //
    // ORBIS_SUBMIT_DONE (CE-34878-0, ver o bloco acima de sem_self_test): o Mesa
    // empacotado so sinaliza o handshake de close/suspend do kernel
    // (sceGnmSubmitDone) pelo caminho de present quando esta flag existe; sem ela
    // TODO Close Application estoura.
    //
    // RT64_TMEM_RING_DISABLE: o ring de TMEM e diagnostico write-only no PS4 - o
    // unico leitor (src/main/debug_server.cpp) nao e compilado aqui - e cada
    // loadTile/loadBlock/loadTLUT grava 12 campos e calcula FNV-1a sobre ate
    // 4 KiB de RDRAM no caminho do RDP. Desligado por default: custo zero.
    //
    // PSR_RT64_*: reproduzem o perfil de custo/aparencia validado no console.
    // PSR_RDRAM_MEMTYPE=0 e PSR_RT64_DOWNSAMPLE=1 sao neutros (memtype 0x0 ja e
    // o default; RES_MULT ja forca downsample=1) e ficam explicitos de proposito.
    //
    // PSR_INTERP_TIER NAO entra: o default do runtime e o piso de correcao
    // LIGADO (overlays.cpp, "A missed function is thus safe (slow), not fatal").
    // Desliga-lo por default removeria a rede de seguranca de qualquer miss; quem
    // quiser o A/B usa o arquivo de flags, que vence este default.
    static const char* const kDefaultPsrFlags[][2] = {
        { "ORBIS_SUBMIT_DONE",      "1"    },
        { "RT64_TMEM_RING_DISABLE", "1"    },
        { "PSR_RT64_RES_MULT",      "3"    },
        { "PSR_RT64_DOWNSAMPLE",    "1"    },
        { "PSR_RT64_MSAA",          "None" },
        { "PSR_RDRAM_MEMTYPE",      "0"    },
    };
    int default_flags_armed = 0;
    for (const auto& kv : kDefaultPsrFlags) {
        if (setenv(kv[0], kv[1], 0) == 0) {
            ++default_flags_armed;
        }
    }
    psr_trace_now("[flags] INSTR defaults armed=%d (overwrite=0; file wins if present)",
                  default_flags_armed);
    // DYN-05: apply /data/psr_flags.txt first, so EVERY later getenv() (the whole
    // runtime) sees the FTP-uploaded flags.
    load_psr_flags();
    // T1: FIRST instruction — both streams into one file, dup2, unbuffered.
    // Everything RT64/RADV/Mesa prints from here on lands in
    // /data/psr_stdio.log (the previous per-stream files are retired).
    init_stdio_ps4();
    file_log_init();
    fprintf(stderr, "=== psr stdio capture alive (dup2 1+2 -> /data/psr_stdio.log, unbuffered) ===\n");
    install_crash_handlers();
    std::set_terminate(psr_terminate_handler);  // uncaught exception -> trace, then abort
    sem_self_test();               // raw sem_t: documents the kernel/musl mismatch
    if (!lightweight_sem_self_test()) {
        // G-1 gate: the patched semaphore is what every guest handoff rides on.
        // Booting on top of a semaphore whose expiry path is wrong would only
        // produce another misleading stall, so the run stops here with the
        // reason already written to /data/psr_boot_trace.log and gate_log.
        ps4_log("[PSR] SEMAPHORE GATE FAILED (see [sem] lines in psr_boot_trace.log) - not starting the game");
        sceKernelDebugOutText(0, "[PSR] SEMAPHORE GATE FAILED - not starting the game\n");
        return 1;
    }
    {
        char boot_line[128];
        snprintf(boot_line, sizeof(boot_line), "=== game run start %ld ===\n", (long)time(nullptr));
        file_log_str(boot_line);
        sceKernelDebugOutText(0, boot_line);
    }
    ps4_log("================================================================");
    ps4_log("  Pokemon Stadium Recomp - PS4 (Orbis)");
    ps4_log("================================================================");
    // Marca de build/deploy: confirma no gate_log E no psr_osd.log qual
    // binário está realmente instalado/rodando no console.
    ps4_log("[PSR] build: " PSR_BUILD_TAG);
    pokestadium::ps4_osd_boot_marker();

    // ---- storage (save data mount) ------------------------------------
    int32_t user_id = 0;
    int32_t user_rc = sceUserServiceInitialize(nullptr);
    if ((user_rc == 0) || (user_rc == ORBIS_USER_SERVICE_ERROR_ALREADY_INITIALIZED)) {
        if (sceUserServiceGetInitialUser(&user_id) != 0) {
            user_id = 0;
        }
    }
    else {
        ps4_log("[PSR] sceUserServiceInitialize failed: 0x%08X", uint32_t(user_rc));
    }
    ps4_log("[PSR] user id: %d", user_id);

    bool storage_mounted = false;
    try {
        recomp::initialize_ps4_storage(user_id, "PokemonStadiumRecomp", 1024);
        ps4_log("[PSR] save data mounted");
        storage_mounted = true;
    }
    catch (const std::exception& e) {
        ps4_log("[PSR] save data mount failed: %s", e.what());
    }

    if (!storage_mounted) {
        // Fallback so progress still persists when sceSaveDataMount2 is
        // unavailable. Homebrew/FPKG installs can return
        // SCE_SAVE_DATA_ERROR_NOT_FOUND (0x809F0008) even with the CREATE2
        // mount mode, and then config_path stays empty, "saves" becomes a
        // relative path under the read-only /app0 and every flush fails. /data
        // is writable by the app and survives reboots and reinstalls, and
        // recomp::init_saving() creates the "saves" subfolder under it.
        constexpr const char* kFallbackSavePath = "/data/PokemonStadiumRecomp";
        std::error_code dir_ec;
        std::filesystem::create_directories(kFallbackSavePath, dir_ec);
        recomp::register_config_path(kFallbackSavePath);
        ps4_log("[PSR] save fallback path: %s (mkdir_ec=%d)", kFallbackSavePath,
                dir_ec.value());
    }

    // ---- config / game registration -----------------------------------
    // config_path was registered above: the MOUNTED SAVE DATA when the mount
    // succeeds, or the /data fallback when it fails (recomp::initialize_ps4_
    // storage() registers the mount path from librecomp/src/platform/ps4.cpp).
    // It must not be overwritten with /app0 here - registering /app0 made every
    // save and the mods scan land on the read-only package mount, so saves
    // silently failed. /app0 is only the read-only asset root (the ROM, see
    // below); console logs go to it best-effort from extras.c.
    recomp::Version project_version{0, 1, 0, "ps4"};

    pkmnstadium::transfer_pak::initialize();

    // OSD menu settings (graphics/input/Transfer Pak) persisted in
    // /data/psr_osd.cfg. Applied after transfer_pak::initialize() so the menu
    // can override env-mounted carts, and before recomp::start so the first
    // render context honors the saved graphics options.
    pokestadium::settings::boot();

    recomp::GameEntry game{};
    game.rom_hash = 0x6E46EACF8F27011DULL; // XXH3_64bits of baserom.z64 (US v1.0)
    game.internal_name = "POKEMON STADIUM";
    game.game_id = u8"pokestadium.us.1.0";
    game.mod_game_id = "pokestadium";
    game.save_type = recomp::SaveType::Flashram;
    game.is_enabled = true;
    game.has_compressed_code = false;
    game.entrypoint_address = get_entrypoint_address();
    game.entrypoint = recomp_entrypoint;

    // Force gExpansionRAMStart before Util_InitMainPools picks the 6MB pool
    // (same one-time runtime fact the desktop runner forces).
    game.on_init_callback = [](uint8_t* rdram, recomp_context*) {
        constexpr uint32_t paddr = 0x00068B90u;
        rdram[(paddr + 0) ^ 3] = 0;
        rdram[(paddr + 1) ^ 3] = 0;
        rdram[(paddr + 2) ^ 3] = 0;
        rdram[(paddr + 3) ^ 3] = 1;
        ps4_log("[PSR] on_init: forced gExpansionRAMStart=1 (POOL_END_6MB)");
    };

    recomp::register_game(game);
    ps4_log("[PSR] game registered");

    pokestadium::register_overlays();
    ps4_log("[PSR] overlays registered");

    pokestadium::rsp::register_pre_task_hooks();
    ps4_log("[PSR] rsp pre-task hooks registered");

    // libnaudio voice layouts (see the desktop runner for the derivation).
    {
        librecomp::audio_uaf::VoiceLayout layout{};
        layout.n_syn_var_vaddr = 0x80078584u;
        layout.alloc_list_offset = 0x0Cu;
        layout.lame_list_offset = 0x14u;
        layout.voice_em_motion_offset = 0x84u;
        layout.voice_dc_table_offset = 0x20u;
        layout.voice_em_motion_stopped_value = 0u;
        layout.max_voice_count = 64u;
        layout.voice_dc_state_offset = 0x0Cu;
        layout.voice_dc_sample_offset = 0x30u;
        layout.voice_dc_lastsam_offset = 0x34u;
        layout.voice_dc_first_offset = 0x38u;
        librecomp::audio_uaf::register_voice_layout(layout);
    }
    {
        librecomp::audio_uaf::SecondaryVoiceTableLayout sec{};
        sec.count_vaddr = 0x800FC7CCu;
        sec.array_ptr_vaddr = 0x800FC7D0u;
        sec.voice_size = 0x150u;
        sec.max_voice_count = 64u;
        sec.chain_step_count = 2u;
        sec.chain_offsets[0] = 0x90u;
        sec.chain_offsets[1] = 0x2Cu;
        sec.silence_field_offset = 0x38u;
        sec.silence_value = 0u;
        librecomp::audio_uaf::register_secondary_voice_table(sec);
    }
    ps4_log("[PSR] audio voice layouts registered");

    // ---- ROM ----------------------------------------------------------
    const std::filesystem::path rom_path = "/app0/baserom.z64";
    std::u8string game_id = game.game_id;
    if (!std::filesystem::exists(rom_path)) {
        ps4_log("[PSR] FATAL: ROM not found at %s", rom_path.string().c_str());
        for (;;) {
            sceGnmSubmitDone();
            sleep(1);
        }
    }
    const recomp::RomValidationError rom_err = recomp::select_rom(rom_path, game_id);
    if (rom_err != recomp::RomValidationError::Good) {
        ps4_log("[PSR] FATAL: ROM validation failed (%d) for %s", int(rom_err), rom_path.string().c_str());
        for (;;) {
            sceGnmSubmitDone();
            sleep(1);
        }
    }
    ps4_log("[PSR] ROM ok");

    // ---- boot ---------------------------------------------------------
    std::thread([game_id]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        recomp::start_game(game_id);
        ps4_log("[PSR] start_game fired");
    }).detach();

    recomp::rsp::callbacks_t rsp_callbacks{ .get_rsp_microcode = get_rsp_microcode };
    ultramodern::renderer::callbacks_t renderer_callbacks{ .create_render_context = pokestadium::renderer::create_render_context };
    ultramodern::audio_callbacks_t audio_callbacks = ultramodern::platform::ps4::audio_callbacks();
    ultramodern::input::callbacks_t input_callbacks = ultramodern::platform::ps4::input_callbacks();
    ultramodern::gfx_callbacks_t gfx_callbacks{
        .create_gfx = create_gfx,
        .create_window = create_window,
        .update_gfx = update_gfx,
    };
    ultramodern::events::callbacks_t events_callbacks{ .vi_callback = vi_callback };
    ultramodern::error_handling::callbacks_t error_handling_callbacks{ .message_box = error_message_box };
    ultramodern::threads::callbacks_t threads_callbacks{ .get_game_thread_name = get_game_thread_name };

    ps4_log("[PSR] starting recomp::start");
    recomp::start(
        project_version,
        {}, // window handle: created by create_window (none on Orbis)
        rsp_callbacks,
        renderer_callbacks,
        audio_callbacks,
        input_callbacks,
        gfx_callbacks,
        events_callbacks,
        error_handling_callbacks,
        threads_callbacks);

    // ---- resident loop ------------------------------------------------
    ps4_log("[PSR] recomp::start returned; entering resident loop");
    for (;;) {
        sceGnmSubmitDone();
        sleep(1);
    }
}
