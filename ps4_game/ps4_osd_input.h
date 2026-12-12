#ifndef PS4_OSD_INPUT_H
#define PS4_OSD_INPUT_H

#include <cstdint>

#include "ultramodern/platform/ps4.hpp"

namespace pokestadium {

// Chamado pelo input do PS4 a cada frame para processar o combo L3+R3 e o menu.
// `source_player` = porta do pad que apertou L3+R3 (-1 = nenhuma).
void ps4_osd_process_input(const ultramodern::platform::ps4::PadInputState& pad,
                           int source_player, uint64_t now_ms);

// Retorna se o overlay/menu está visível (e portanto deve capturar o pad).
bool ps4_osd_is_visible();
bool ps4_osd_captures_game_input();

} // namespace pokestadium

#endif // PS4_OSD_INPUT_H
