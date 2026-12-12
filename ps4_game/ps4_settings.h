#ifndef PS4_SETTINGS_H
#define PS4_SETTINGS_H

#include <cstdint>

// Persistent, menu-editable settings for the PS4 build.
//
// The console has no launcher.cfg (the PKG ships only /app0/ebaserom assets) and
// /app0 is read-only, so the OSD menu keeps its own store under /data. Every
// change is applied live and written back immediately.

namespace pokestadium::settings {

enum class GraphicsOption : uint8_t {
    Supersampling = 0,
    Antialiasing,
    Filtering,
    Aspect,
    Count
};

int graphics_option_value_count(GraphicsOption option);
const char* graphics_option_label(GraphicsOption option);
int graphics_option_value(GraphicsOption option);
const char* graphics_option_value_label(GraphicsOption option, int value);
void graphics_option_cycle(GraphicsOption option, int direction);

// Nenhuma opção de gráficos é aplicada em runtime no PS4 (mudar filter,
// aspect, supersampling ou antialiasing ao vivo reconfigura o framebuffer no
// RADV backend e faz o overlay piscar / corrompe sprites 2D). Tudo é
// persistido e aplicado no próximo boot via apply_graphics_all().
bool graphics_option_is_live(GraphicsOption option);

// Restore the built-in PS4 -> N64 bindings (also persisted).
// `player` = 0..3 restaura só aquele jogador; -1 restaura todos.
void input_reset_defaults(int player = -1);

// Transfer Pak / GB Tower.
int cart_count();
const char* cart_label(int index);
const char* cart_path(int index);
int pak_selection(int port);                 // -1 = OFF, else index into carts
void pak_cycle(int port, int direction);
bool gb_audio_enabled();
void gb_audio_toggle();

// Read /data/psr_osd.cfg and apply input bindings, graphics, carts and GB audio.
// Must run once before recomp::start (after transfer_pak::initialize()).
void boot();

// Persist the current menu-managed state.
void save();

} // namespace pokestadium::settings

#endif // PS4_SETTINGS_H
