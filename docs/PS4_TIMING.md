# PS4 timing

On PS4, `ultramodern::timer_clock_t` is `std::chrono::steady_clock`; Windows
and Linux retain the previous `high_resolution_clock` type. Runtime timer and
VI pacing use that clock, avoiding calendar-clock jumps. The OpenOrbis sysroot
declares `clock_gettime(CLOCK_MONOTONIC)`, and the compiled timer object imports
`clock_gettime`. `std::this_thread::sleep_for` / `sleep_until` provide the
sleep path through the POSIX threading runtime.

`timer.cpp` converts elapsed time to microseconds and then to N64 counter ticks
using the existing 46,875 ticks/ms scale. The host test checks monotonic
advancement, elapsed-time conversion to microseconds/milliseconds, and a
bounded sleep interval. The OpenOrbis platform probe now calls
`clock_getres(CLOCK_MONOTONIC)` and `nanosleep`; it compiled and linked.

The actual clock resolution and sleep jitter on the console are not recorded:
the probe has not been executed on PS4 hardware. Its runtime check is required
before reporting those measurements. Host timing results do not substitute for
console measurements.
