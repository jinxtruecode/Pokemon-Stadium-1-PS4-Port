#include "ps4_osd.h"

#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "ultramodern/ps4_trace.hpp"   // psr_trace_now: grava no klog quando a rede está ativa
#include "ultramodern/ultramodern.hpp"  // get_save_file_path
#include "librecomp/game.hpp"           // recomp::get_save_type
#include "librecomp/gbcart.hpp"         // librecomp::gbcart::has_pak, cart_rom_path

#include "ps4_settings.h"

namespace pokestadium {

namespace {

using ultramodern::platform::ps4::PadBinding;
using ultramodern::platform::ps4::PadN64Button;
using ultramodern::platform::ps4::PadSource;

// Janela de debounce para evitar toggles acidentais ao segurar L3+R3.
constexpr uint64_t kToggleDebounceMs = 400;

// Limite do log durável: acima disso, trunca no boot rotacionando a sessão.
constexpr long long kOsdLogMaxBytes = 2LL * 1024LL * 1024LL;

constexpr uint32_t kColorHeader = 0x00E0FF;  // ciano
constexpr uint32_t kColorOk     = 0x39FF6A;  // verde
constexpr uint32_t kColorWarn   = 0xFFC83A;  // amarelo
constexpr uint32_t kColorError  = 0xFF5A5A;  // vermelho
constexpr uint32_t kColorMuted  = 0x9AA4B2;  // cinza
constexpr uint32_t kColorSelect = 0xFFFFFF;  // branco

uint64_t steady_now_ms() {
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch())
            .count());
}

inline uint64_t source_bit(PadSource source) {
    return 1ull << static_cast<uint8_t>(source);
}

inline bool has_source(uint64_t sources, PadSource source) {
    return (sources & source_bit(source)) != 0;
}

// Trunca o /data/psr_osd.log uma única vez por processo, evitando que ele
// cresça indefinidamente entre boots.
void maybe_rotate_log() {
    static std::atomic<bool> checked{false};
    bool expected = false;
    if (!checked.compare_exchange_strong(expected, true)) {
        return;
    }
    std::ifstream in("/data/psr_osd.log", std::ios::binary | std::ios::ate);
    if (!in) {
        return;
    }
    const std::streamoff size = in.tellg();
    in.close();
    if (size > kOsdLogMaxBytes) {
        std::ofstream out("/data/psr_osd.log", std::ios::trunc);
    }
}

std::string binding_text(int player, PadN64Button button) {
    std::string text;
    for (int slot = 0; slot < ultramodern::platform::ps4::kPadBindingSlots; ++slot) {
        const auto source = static_cast<PadSource>(
            ultramodern::platform::ps4::get_pad_binding(player, button, slot).source);
        if (source == PadSource::None) {
            continue;
        }
        if (!text.empty()) {
            text += '/';
        }
        text += ultramodern::platform::ps4::pad_source_label(source);
    }
    return text.empty() ? "NONE" : text;
}

} // namespace

OSD& OSD::instance() {
    static OSD inst;
    return inst;
}

void OSD::open_menu_locked() {
    screen_ = OsdScreen::Main;
    selection_ = 0;
    remap_ = -1;
    prev_sources_ = 0;
    prev_valid_ = false;
    dirty_ = true;
    ps4_osd_log_line("[osd] menu open screen=MAIN");
}

void OSD::close_menu_locked() {
    remap_ = -1;
    dirty_ = true;
    ps4_osd_log_line("[osd] menu close screen=%d sel=%d",
                     static_cast<int>(screen_), selection_);
}

void OSD::handle_remap_input(uint64_t new_sources) {
    if (new_sources == 0 || remap_ < 0) {
        return;
    }

    // The touchpad is never a gameplay button, so it doubles as "cancel".
    if (has_source(new_sources, PadSource::Touchpad)) {
        ps4_osd_log_line("[osd] remap cancel by TOUCHPAD");
        remap_ = -1;
        dirty_ = true;
        return;
    }

    const auto button = static_cast<PadN64Button>(remap_);
    for (int i = 1; i < static_cast<int>(PadSource::Count); ++i) {
        const auto source = static_cast<PadSource>(i);
        if (!has_source(new_sources, source)) {
            continue;
        }
        ultramodern::platform::ps4::PadBinding binding{};
        binding.source = static_cast<uint8_t>(source);
        ultramodern::platform::ps4::set_pad_binding(edit_player_, button, 0, binding);
        // A fresh capture replaces the whole button, so the historical second
        // slot (Z's L2,R2 default) does not survive an explicit remap.
        ultramodern::platform::ps4::set_pad_binding(edit_player_, button, 1, PadBinding{});
        ps4_osd_log_line("[osd] bind P%d %s = %s", edit_player_ + 1,
                         ultramodern::platform::ps4::pad_n64_button_key(button),
                         ultramodern::platform::ps4::pad_source_key(source));
        remap_ = -1;
        dirty_ = true;
        settings::save();
        return;
    }
}

void OSD::handle_menu_input(const ultramodern::platform::ps4::PadInputState& /*pad*/,
                            uint64_t new_sources) {
    const bool up      = has_source(new_sources, PadSource::DpadUp);
    const bool down    = has_source(new_sources, PadSource::DpadDown);
    const bool left    = has_source(new_sources, PadSource::DpadLeft);
    const bool right   = has_source(new_sources, PadSource::DpadRight);
    const bool confirm = has_source(new_sources, PadSource::Cross);
    const bool back    = has_source(new_sources, PadSource::Circle);

    if (new_sources != 0) {
        dirty_ = true;
    }

    if (back) {
        if (screen_ == OsdScreen::Main) {
            state_.visible.store(false, std::memory_order_relaxed);
            close_menu_locked();
            ps4_osd_log_line("[osd] close by CIRCLE");
        } else {
            screen_ = OsdScreen::Main;
            selection_ = 0;
            ps4_osd_log_line("[osd] screen=MAIN (back)");
        }
        return;
    }

    const int step = (down ? 1 : 0) - (up ? 1 : 0);

    switch (screen_) {
        case OsdScreen::Main: {
            constexpr int kCount = 4;
            selection_ = ((selection_ + step) % kCount + kCount) % kCount;
            if (confirm) {
                if (selection_ == 0) {
                    screen_ = OsdScreen::Input;
                    selection_ = 0;
                    ps4_osd_log_line("[osd] screen=INPUT");
                } else if (selection_ == 1) {
                    screen_ = OsdScreen::Graphics;
                    selection_ = 0;
                    ps4_osd_log_line("[osd] screen=GRAPHICS");
                } else if (selection_ == 2) {
                    screen_ = OsdScreen::Transfer;
                    selection_ = 0;
                    ps4_osd_log_line("[osd] screen=TRANSFER");
                } else {
                    state_.visible.store(false, std::memory_order_relaxed);
                    close_menu_locked();
                    ps4_osd_log_line("[osd] close by RESUME");
                }
            }
            break;
        }
        case OsdScreen::Input: {
            constexpr int kButtonCount = static_cast<int>(PadN64Button::Count);
            // Linha 0 = seletor de jogador; depois os botões; a última = reset.
            constexpr int kCount = kButtonCount + 2;
            selection_ = ((selection_ + step) % kCount + kCount) % kCount;
            if (selection_ == 0) {
                // LEFT/RIGHT (ou X) troca o perfil do jogador sendo editado.
                constexpr int kPlayers = ultramodern::platform::ps4::kPadPlayerCount;
                if (left) {
                    edit_player_ = ((edit_player_ - 1) % kPlayers + kPlayers) % kPlayers;
                    dirty_ = true;
                    ps4_osd_log_line("[osd] input profile P%d", edit_player_ + 1);
                } else if (right || confirm) {
                    edit_player_ = (edit_player_ + 1) % kPlayers;
                    dirty_ = true;
                    ps4_osd_log_line("[osd] input profile P%d", edit_player_ + 1);
                }
                break;
            }
            if (confirm) {
                if (selection_ >= 1 && selection_ <= kButtonCount) {
                    remap_ = selection_ - 1;
                    ps4_osd_log_line("[osd] remap start P%d %s", edit_player_ + 1,
                                     ultramodern::platform::ps4::pad_n64_button_key(
                                         static_cast<PadN64Button>(remap_)));
                } else {
                    settings::input_reset_defaults(edit_player_);
                    ps4_osd_log_line("[osd] input bindings reset to defaults (P%d)",
                                     edit_player_ + 1);
                }
            }
            break;
        }
        case OsdScreen::Graphics: {
            constexpr int kCount = static_cast<int>(settings::GraphicsOption::Count);
            selection_ = ((selection_ + step) % kCount + kCount) % kCount;
            const auto option = static_cast<settings::GraphicsOption>(selection_);
            if (left) {
                settings::graphics_option_cycle(option, -1);
            }
            if (right || confirm) {
                settings::graphics_option_cycle(option, +1);
            }
            break;
        }
        case OsdScreen::Transfer: {
            constexpr int kPakCount = 4;
            constexpr int kCount = kPakCount + 1; // + GB AUDIO
            selection_ = ((selection_ + step) % kCount + kCount) % kCount;
            if (selection_ < kPakCount) {
                if (left) {
                    settings::pak_cycle(selection_, -1);
                }
                if (right || confirm) {
                    settings::pak_cycle(selection_, +1);
                }
            } else {
                if (confirm || left || right) {
                    settings::gb_audio_toggle();
                }
            }
            break;
        }
    }
}

void OSD::input_frame(const ultramodern::platform::ps4::PadInputState& pad,
                      int source_player, uint64_t now_ms) {
    const uint64_t sources = pad.sources;
    const bool combo_now = has_source(sources, PadSource::L3) &&
                           has_source(sources, PadSource::R3);

    std::lock_guard<std::mutex> lock(mutex_);

    const bool combo_edge = combo_now && !state_.combo_pressed;
    state_.combo_pressed = combo_now;

    if (combo_edge) {
        if (state_.visible.load(std::memory_order_relaxed) && remap_ >= 0) {
            // While capturing an input, L3+R3 cancels the capture instead of
            // closing the menu (otherwise the combo could never be bound).
            remap_ = -1;
            ps4_osd_log_line("[osd] remap cancel by L3+R3");
        }
        else if ((now_ms - state_.last_toggle_ms) >= kToggleDebounceMs) {
            const bool now_visible = !state_.visible.load(std::memory_order_relaxed);
            state_.visible.store(now_visible, std::memory_order_relaxed);
            state_.last_toggle_ms = now_ms;

            if (now_visible) {
                // Abre o editor de INPUT no jogador que apertou L3+R3.
                if (source_player >= 0 &&
                    source_player < ultramodern::platform::ps4::kPadPlayerCount) {
                    edit_player_ = source_player;
                }
                open_menu_locked();
            } else {
                close_menu_locked();
            }

            ps4_osd_log_line("[osd] toggle %s", now_visible ? "ON" : "OFF");
            psr_trace_now("[osd] menu %s by L3+R3", now_visible ? "ON" : "OFF");
        }
        else {
            ps4_osd_log_line("[osd] combo edge ignored (debounce %llums)",
                             static_cast<unsigned long long>(now_ms - state_.last_toggle_ms));
        }
    }

    const bool visible = state_.visible.load(std::memory_order_relaxed);
    if (visible) {
        const uint64_t new_sources = prev_valid_ ? (sources & ~prev_sources_) : 0;
        if (remap_ >= 0) {
            if (!combo_edge) {
                handle_remap_input(new_sources);
            }
        }
        else if (!combo_edge) {
            handle_menu_input(pad, new_sources);
        }
        // Rebuild only when something actually changed: the menu is drawn from
        // the snapshot, and doing this every frame on the game/input thread is
        // pure string churn.
        if (dirty_) {
            dirty_ = false;
            rebuild_lines_locked();
        }
    }

    prev_sources_ = sources;
    prev_valid_ = true;
}

void OSD::rebuild_lines_locked() {
    std::vector<OsdLine> out;
    out.reserve(28);

    auto push = [&out](std::string text, uint32_t rgb) {
        out.push_back(OsdLine{std::move(text), rgb});
    };

    char buf[96];
    const char* marker = nullptr;

    switch (screen_) {
        case OsdScreen::Main: {
            push("POKESTADIUM OSD", kColorHeader);
            push("", kColorMuted);

            const char* items[4] = {
                "INPUT MAP", "GRAPHICS", "TRANSFER PAK / GB TOWER", "RESUME"};
            for (int i = 0; i < 4; ++i) {
                marker = (selection_ == i) ? "> " : "  ";
                std::snprintf(buf, sizeof(buf), "%s%s", marker, items[i]);
                push(buf, (selection_ == i) ? kColorSelect : kColorMuted);
            }

            push("", kColorMuted);
            if (save_.has_save) {
                std::snprintf(buf, sizeof(buf), "SAVE: OK %luB",
                              static_cast<unsigned long>(save_.nonzero_bytes));
                push(buf, kColorOk);
            } else {
                push("SAVE: NONE", kColorError);
            }

            for (int i = 0; i < 4; ++i) {
                if (!pak_[i].present) {
                    std::snprintf(buf, sizeof(buf), "PAK%d: --", i + 1);
                    push(buf, kColorMuted);
                } else if (pak_[i].enabled) {
                    std::snprintf(buf, sizeof(buf), "PAK%d: ON", i + 1);
                    push(buf, kColorOk);
                } else {
                    std::snprintf(buf, sizeof(buf), "PAK%d: OFF", i + 1);
                    push(buf, kColorWarn);
                }
            }

            push("", kColorMuted);
            push("L3+R3 CLOSE  X SELECT", kColorMuted);
            break;
        }

        case OsdScreen::Input: {
            push("INPUT MAP: N64 = PS4", kColorHeader);
            // Seletor de perfil: cada jogador tem o seu próprio mapa.
            marker = (selection_ == 0) ? "> " : "  ";
            std::snprintf(buf, sizeof(buf), "%sPLAYER = P%d", marker, edit_player_ + 1);
            push(buf, (selection_ == 0) ? kColorSelect : kColorWarn);

            constexpr int kButtonCount = static_cast<int>(PadN64Button::Count);
            for (int b = 0; b < kButtonCount; ++b) {
                const auto button = static_cast<PadN64Button>(b);
                const int row = b + 1;
                marker = (selection_ == row) ? "> " : "  ";
                if (remap_ == b) {
                    std::snprintf(buf, sizeof(buf), "%s%s = PRESS PS4 INPUT",
                                  marker,
                                  ultramodern::platform::ps4::pad_n64_button_label(button));
                } else {
                    std::snprintf(buf, sizeof(buf), "%s%s = %s",
                                  marker,
                                  ultramodern::platform::ps4::pad_n64_button_label(button),
                                  binding_text(edit_player_, button).c_str());
                }
                const uint32_t color = (remap_ == b) ? kColorWarn
                                      : (selection_ == row) ? kColorSelect
                                                            : kColorMuted;
                push(buf, color);
            }
            marker = (selection_ == kButtonCount + 1) ? "> " : "  ";
            std::snprintf(buf, sizeof(buf), "%sRESET DEFAULTS (P%d)", marker, edit_player_ + 1);
            push(buf, (selection_ == kButtonCount + 1) ? kColorSelect : kColorMuted);
            push("", kColorMuted);
            push("L/R PLAYER  X REMAP  TOUCHPAD CANCEL", kColorMuted);
            push("O BACK", kColorMuted);
            break;
        }

        case OsdScreen::Graphics: {
            push("GRAPHICS", kColorHeader);
            for (int i = 0; i < static_cast<int>(settings::GraphicsOption::Count); ++i) {
                const auto option = static_cast<settings::GraphicsOption>(i);
                marker = (selection_ == i) ? "> " : "  ";
                std::snprintf(buf, sizeof(buf), "%s%s = %s", marker,
                              settings::graphics_option_label(option),
                              settings::graphics_option_value_label(
                                  option, settings::graphics_option_value(option)));
                push(buf, (selection_ == i) ? kColorSelect : kColorMuted);
            }
            push("", kColorMuted);
            push("LEFT/RIGHT CHANGE  X TOGGLE", kColorMuted);
            push("O BACK", kColorMuted);
            break;
        }

        case OsdScreen::Transfer: {
            push("TRANSFER PAK / GB TOWER", kColorHeader);
            for (int port = 0; port < 4; ++port) {
                marker = (selection_ == port) ? "> " : "  ";
                const int sel = settings::pak_selection(port);
                std::snprintf(buf, sizeof(buf), "%sPAK%d = %s", marker, port + 1,
                              sel < 0 ? "OFF" : settings::cart_label(sel));
                push(buf, (selection_ == port) ? kColorSelect : kColorMuted);
                // Diagnóstico por porta: arquivo existe? tipo de cart?
                if (pak_[port].present) {
                    const char* type_label = "?";
                    switch (pak_[port].cart_type) {
                        case 0x00: type_label = "ROM"; break;
                        case 0x01: case 0x02: case 0x03: type_label = "MBC1"; break;
                        case 0x0F: case 0x10: case 0x11: case 0x12: case 0x13: type_label = "MBC3"; break;
                        case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: type_label = "MBC5"; break;
                        default: type_label = "other"; break;
                    }
                    std::snprintf(buf, sizeof(buf), "   ROM %s type=0x%02X(%s)",
                                  pak_[port].rom_exists ? "OK" : "MISSING",
                                  pak_[port].cart_type, type_label);
                    push(buf, pak_[port].rom_exists ? kColorOk : kColorError);
                }
            }
            marker = (selection_ == 4) ? "> " : "  ";
            std::snprintf(buf, sizeof(buf), "%sGB AUDIO = %s", marker,
                          settings::gb_audio_enabled() ? "ON" : "OFF");
            push(buf, (selection_ == 4) ? kColorSelect : kColorMuted);

            bool any_cart = false;
            for (int port = 0; port < 4; ++port) {
                if (settings::pak_selection(port) >= 0 || pak_[port].present) {
                    any_cart = true;
                }
            }
            push("", kColorMuted);
            push(any_cart ? "GB TOWER: READY" : "GB TOWER: NO CART",
                 any_cart ? kColorOk : kColorWarn);
            push("LEFT/RIGHT CHANGE  O BACK", kColorMuted);
            break;
        }
    }

    bool changed = (out.size() != lines_.size());
    if (!changed) {
        for (size_t i = 0; i < out.size(); ++i) {
            if ((out[i].rgb != lines_[i].rgb) || (out[i].text != lines_[i].text)) {
                changed = true;
                break;
            }
        }
    }
    if (changed) {
        lines_ = std::move(out);
        ++version_;
    }
}

void OSD::render_frame(const SaveInfo& save, const PakInfo pak[4]) {
    if (!is_visible()) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(mutex_);
        save_ = save;
        for (int i = 0; i < 4; ++i) {
            pak_[i] = pak[i];
        }
        dirty_ = false;
        rebuild_lines_locked();
    }

    // Log limitado a 1x/5s (o render_frame já é chamado no máximo 2x/s).
    static uint64_t last_log_ms = 0;
    const uint64_t now = steady_now_ms();
    if ((now - last_log_ms) >= 5000) {
        last_log_ms = now;
        ps4_osd_log_line(
            "[osd] save=%s bytes=%lu nonzero=%lu | pak0=%s pak1=%s pak2=%s pak3=%s",
            save.has_save ? "ok" : "none",
            static_cast<unsigned long>(save.save_bytes),
            static_cast<unsigned long>(save.nonzero_bytes),
            pak[0].present ? (pak[0].enabled ? "on" : "off") : "no",
            pak[1].present ? (pak[1].enabled ? "on" : "off") : "no",
            pak[2].present ? (pak[2].enabled ? "on" : "off") : "no",
            pak[3].present ? (pak[3].enabled ? "on" : "off") : "no");
    }
}

void OSD::snapshot(std::vector<OsdLine>& out_lines, uint32_t& out_version) {
    std::lock_guard<std::mutex> lock(mutex_);
    out_lines = lines_;
    out_version = version_;

    // Garante que o overlay sempre tenha algo para desenhar (mesmo antes do
    // primeiro render_frame, que roda no máximo ~500 ms depois do toggle).
    if (out_lines.empty()) {
        out_lines.push_back({"POKESTADIUM OSD", kColorHeader});
    }
}

// ── heartbeat de diagnóstico ──────────────────────────────────────────
// Grava 1 linha/s em /data/psr_osd.log com o andamento do núcleo GB (GB Tower)
// + um snapshot do anel de I/O do Transfer Pak a cada 5 s. Serve para
// distinguir "núcleo GB parou" de "núcleo GB roda mas a imagem não avança"
// quando a tela do Game Boy congela.
extern "C" int pkmnstadium_gbtower_heartbeat(char* out, int cap);
extern "C" int pkmnstadium_gbtower_debug_dump(char* out, int cap);
extern "C" void pkmnstadium_frag9_poke32(uint8_t* rdram, uint32_t link_offset, uint32_t value);
extern "C" uint32_t pkmnstadium_frag9_peek32(uint8_t* rdram, uint32_t link_offset);
extern "C" unsigned char* recomp_runtime_get_rdram(void);

void ps4_heartbeat(uint32_t frame) {
    static uint32_t last_frame = 0;
    static uint32_t tick = 0;
    static uint64_t last_ms = 0;

    // 1 linha por segundo (o callback de gfx roda ~60x/s).
    const uint64_t now = steady_now_ms();
    if (last_ms != 0 && (now - last_ms) < 1000) {
        return;
    }
    last_ms = now;

    char gb[192] = {0};
    pkmnstadium_gbtower_heartbeat(gb, static_cast<int>(sizeof(gb)));
    ps4_osd_log_line("[hb] t=%llums frame=%u dframe=%u %s",
                     static_cast<unsigned long long>(now), frame, frame - last_frame, gb);
    last_frame = frame;

    // Dump profundo do estado do emulador GB (página 0 do mapa de memória, ponteiro
    // da ROM, bytes em 0x0100, gate do frame-step e itinerário dos checkpoints).
    char dump[2600] = {0};
    pkmnstadium_gbtower_debug_dump(dump, static_cast<int>(sizeof(dump)));
    char* line = dump;
    while (line != nullptr && *line != '\0') {
        char* nl = std::strchr(line, '\n');
        if (nl != nullptr) {
            *nl = '\0';
        }
        ps4_osd_log_line("[hbd] %s", line);
        line = (nl != nullptr) ? nl + 1 : nullptr;
    }

    // Snapshot do anel de I/O do cart (sobrescreve): mostra os últimos acessos de
    // 32 bytes do Transfer Pak, incluindo banco de ROM / registrador.
    if ((++tick % 5u) == 0u) {
        librecomp::gbcart::ring_dump("/data/psr_gbcart.log", 4000);
    }
}

void ps4_osd_gather_info(SaveInfo& save_out, PakInfo pak_out[4]) {
    // ---- Save ----
    if (recomp::get_save_type() == recomp::SaveType::Flashram) {
        auto save_path = ultramodern::get_save_file_path();
        save_out.path = save_path.string();
        std::ifstream sf(save_path, std::ios::binary | std::ios::ate);
        if (sf) {
            save_out.save_bytes = static_cast<size_t>(sf.tellg());
            sf.seekg(0, std::ios::beg);
            // Conta bytes != 0xFF (dados reais vs flash apagado)
            size_t nonzero = 0;
            uint8_t buf[4096];
            while (sf) {
                sf.read(reinterpret_cast<char*>(buf), sizeof(buf));
                std::streamsize got = sf.gcount();
                for (std::streamsize i = 0; i < got; ++i) {
                    if (buf[i] != 0xFF) ++nonzero;
                }
            }
            save_out.nonzero_bytes = nonzero;
            save_out.has_save = true;
        }
    }

    // ---- Transfer Pak (4 portas) ----
    for (int i = 0; i < 4; ++i) {
        pak_out[i].present = librecomp::gbcart::has_pak(i);
        if (pak_out[i].present) {
            pak_out[i].enabled = true;  // has_pak => configurado e ativo
            pak_out[i].rom_path = librecomp::gbcart::cart_rom_path(i).string();
            pak_out[i].save_path = librecomp::gbcart::cart_save_path(i).string();

            // Diagnóstico: o arquivo realmente existe? Que tipo de cart é?
            std::error_code ec;
            pak_out[i].rom_exists = std::filesystem::exists(pak_out[i].rom_path, ec);
            if (pak_out[i].rom_exists) {
                std::ifstream rf(pak_out[i].rom_path, std::ios::binary);
                if (rf) {
                    rf.seekg(0x147);
                    uint8_t type = 0;
                    rf.read(reinterpret_cast<char*>(&type), 1);
                    pak_out[i].cart_type = type;
                }
            }
        }
    }
}

void ps4_osd_log_line(const char* fmt, ...) {
    maybe_rotate_log();

    char buffer[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer) - 2, fmt, args);
    va_end(args);

    std::ofstream f("/data/psr_osd.log", std::ios::app);
    if (!f) {
        return;
    }
    f << buffer << "\n";
    f.flush();
    f.close();
}

void ps4_osd_boot_marker() {
    static std::atomic<bool> done{false};
    if (done.exchange(true)) {
        return;
    }
    ps4_osd_log_line("=== osd build " PSR_BUILD_TAG " epoch=%ld ===",
                     static_cast<long>(time(nullptr)));
}

void ps4_osd_snapshot(std::vector<OsdLine>& out_lines, uint32_t& out_version) {
    OSD::instance().snapshot(out_lines, out_version);
}

} // namespace pokestadium
