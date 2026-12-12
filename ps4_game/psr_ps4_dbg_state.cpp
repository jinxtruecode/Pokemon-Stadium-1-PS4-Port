/*
 * PS4 build glue: the debug-server state, without the debug server.
 *
 * include/debug_server.h declares the atomics that src/main/debug_server.cpp
 * defines on desktop, and src/main/rt64_render_context.cpp bumps some of them
 * (send_dl / update_screen counters). The PS4 build does not include the TCP
 * debug server, so this file provides the same symbols. It must not be linked
 * together with debug_server.cpp.
 */

#include <atomic>

#include "debug_server.h"

namespace pkmnstadium {
namespace dbg {

std::atomic<bool>     g_fast_forward{false};
std::atomic<bool>     g_enable_instant_present_request{false};
std::atomic<uint64_t> g_vi_ticks{0};
std::atomic<uint64_t> g_frame_count{0};

std::atomic<bool>     g_input_override_active{false};
std::atomic<uint16_t> g_buttons_override{0};
std::atomic<int>      g_stick_x_override{0};
std::atomic<int>      g_stick_y_override{0};

std::atomic<float>    g_audio_volume{0.0f};

std::atomic<uint64_t> g_send_dl_count{0};
std::atomic<uint64_t> g_update_screen_count{0};
std::atomic<uint64_t> g_send_dl_audio_count{0};
std::atomic<uint64_t> g_send_dl_gfx_count{0};
std::atomic<uint64_t> g_send_dl_other_count{0};

void start(int) {
    // No TCP debug server on the console build.
}

void shutdown() {
}

} // namespace dbg
} // namespace pkmnstadium
