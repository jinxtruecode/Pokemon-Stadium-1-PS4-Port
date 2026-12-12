// ps4_clock_wrap.cpp — --wrap=clock_gettime: CLOCK_MONOTONIC via RDTSC.
//
// The Orbis kernel (FreeBSD 9) has no userspace time page, so CLOCK_MONOTONIC is
// a system call on every read — and the runtime's steady_clock (scheduler_tick,
// the perf log, every std::chrono use) pays it constantly. The Conker-PS4 port
// answers CLOCK_MONOTONIC from the CPU timestamp counter: anchor the TSC once
// (sceKernelGetTscFrequency + one real clock_gettime for the offset), then use
// the invariant TSC of the PS4's Jaguar cores with a 32.32 fixed-point ns/tick
// multiplier. Every other clock (CLOCK_REALTIME, ...) still goes to the real
// syscall. The anchor is constant-initialised state; no guard.
//
// sceKernelGetTscFrequency is present in the bundle: orbis/libkernel.h:229 and a
// defined T symbol in sdk/lib/libkernel.so (the -lkernel stub).

#include <cstdint>
#include <ctime>
#include <orbis/libkernel.h>

extern "C" int __real_clock_gettime(clockid_t clk, struct timespec* ts);

namespace {
inline uint64_t rdtsc_now() {
    uint32_t lo = 0, hi = 0;
    __asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi));
    return (uint64_t(hi) << 32) | lo;
}

// 0 = uninitialised, 2 = anchoring in progress, 1 = ready, -1 = failed.
int g_anchor_state = 0;         // constant-init
uint64_t g_tsc_anchor = 0;
uint64_t g_ns_anchor = 0;
uint64_t g_ns_per_tsc_q32 = 0;  // 32.32 fixed point: nanoseconds per TSC tick

void anchor_once() {
    if (__atomic_load_n(&g_anchor_state, __ATOMIC_ACQUIRE) == 1) {
        return;
    }
    int expected = 0;
    if (!__atomic_compare_exchange_n(&g_anchor_state, &expected, 2, false,
                                     __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        // Another thread is anchoring (or already failed): use the real clock for
        // this call instead of spinning; the anchor is established in one go.
        return;
    }

    struct timespec ts;
    if (__real_clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        __atomic_store_n(&g_anchor_state, -1, __ATOMIC_RELEASE);
        return;
    }
    // Read the TSC right after the clock sample so the anchor offset is tight.
    const uint64_t tsc = rdtsc_now();
    const uint64_t freq = sceKernelGetTscFrequency();
    if (freq == 0) {
        __atomic_store_n(&g_anchor_state, -1, __ATOMIC_RELEASE);
        return;
    }
    g_tsc_anchor = tsc;
    g_ns_anchor = uint64_t(ts.tv_sec) * 1000000000ull + uint64_t(ts.tv_nsec);
    g_ns_per_tsc_q32 = (1000000000ull << 32) / freq;
    __atomic_store_n(&g_anchor_state, 1, __ATOMIC_RELEASE);
}
}  // namespace

extern "C" int __wrap_clock_gettime(clockid_t clk, struct timespec* ts) {
    if (clk != CLOCK_MONOTONIC) {
        return __real_clock_gettime(clk, ts);
    }
    anchor_once();
    if (__atomic_load_n(&g_anchor_state, __ATOMIC_ACQUIRE) != 1) {
        return __real_clock_gettime(clk, ts);  // anchor not ready/failed
    }
    const uint64_t delta = rdtsc_now() - g_tsc_anchor;
    // ns = delta * (ns/tick in 32.32) >> 32, via 128-bit to avoid overflow.
    const uint64_t ns = uint64_t(((__uint128_t)delta * g_ns_per_tsc_q32) >> 32);
    const uint64_t total = g_ns_anchor + ns;
    ts->tv_sec = time_t(total / 1000000000ull);
    ts->tv_nsec = long(total % 1000000000ull);
    return 0;
}
