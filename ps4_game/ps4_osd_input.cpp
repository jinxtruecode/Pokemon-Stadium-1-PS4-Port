#include "ps4_osd_input.h"
#include "ps4_osd.h"

#include <cstdint>

namespace pokestadium {

void ps4_osd_process_input(const ultramodern::platform::ps4::PadInputState& pad,
                           int source_player, uint64_t now_ms) {
    OSD::instance().input_frame(pad, source_player, now_ms);
}

bool ps4_osd_is_visible() {
    return OSD::instance().is_visible();
}

bool ps4_osd_captures_game_input() {
    return OSD::instance().captures_game_input();
}

} // namespace pokestadium
