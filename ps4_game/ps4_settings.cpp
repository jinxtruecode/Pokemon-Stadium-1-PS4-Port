#include "ps4_settings.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "ultramodern/config.hpp"
#include "ultramodern/platform/ps4.hpp"
#include "librecomp/gbcart.hpp"

#include "ps4_osd.h"

extern "C" void pkmnstadium_gbtower_set_audio(int enabled);
extern "C" int pkmnstadium_gbtower_get_audio(void);

namespace pokestadium::settings {
namespace {

using ultramodern::platform::ps4::PadBinding;
using ultramodern::platform::ps4::PadN64Button;
using ultramodern::platform::ps4::PadSource;

constexpr const char* kConfigPath = "/data/psr_osd.cfg";
constexpr int kPortCount = 4;
constexpr int kN64ButtonCount = static_cast<int>(PadN64Button::Count);
constexpr int kOptionCount = static_cast<int>(GraphicsOption::Count);
constexpr size_t kMaxCarts = 24;

// ── config file helpers ───────────────────────────────────────────────
std::string trim(std::string value) {
    while (!value.empty() && std::isspace(static_cast<unsigned char>(value.front()))) {
        value.erase(value.begin());
    }
    while (!value.empty() && std::isspace(static_cast<unsigned char>(value.back()))) {
        value.pop_back();
    }
    return value;
}

std::string lower(std::string value) {
    for (char& ch : value) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return value;
}

// Config lida do disco. Os bindings de input são POR JOGADOR, então o parser
// acompanha a seção:
//   [input]   -> jogador 1 (compatível com o formato antigo, uma tabela só)
//   [input2]  -> jogador 2
//   [input3]  -> jogador 3
//   [input4]  -> jogador 4
// Todas as outras seções continuam achatadas numa única tabela chave=valor.
struct Config {
    std::unordered_map<std::string, std::string> values;
    std::unordered_map<std::string, std::string> input[ultramodern::platform::ps4::kPadPlayerCount];
};

Config read_cfg() {
    Config config;
    std::ifstream file(kConfigPath);
    if (!file) {
        return config;
    }
    int input_section = -1; // -1 = fora de uma seção [inputN]
    std::string line;
    while (std::getline(file, line)) {
        const size_t comment = line.find_first_of("#;");
        if (comment != std::string::npos) {
            line.resize(comment);
        }
        line = trim(line);
        if (line.empty()) {
            continue;
        }
        if (line.front() == '[') {
            std::string section = lower(trim(line.substr(1, line.find(']') - 1)));
            input_section = -1;
            if (section.rfind("input", 0) == 0) {
                const std::string suffix = section.substr(5);
                const int player = suffix.empty() ? 1 : std::atoi(suffix.c_str());
                if (player >= 1 && player <= ultramodern::platform::ps4::kPadPlayerCount) {
                    input_section = player - 1;
                }
            }
            continue;
        }
        const size_t eq = line.find('=');
        if (eq == std::string::npos) {
            continue;
        }
        std::string key = lower(trim(line.substr(0, eq)));
        std::string value = trim(line.substr(eq + 1));
        if (key.empty()) {
            continue;
        }
        if (input_section >= 0) {
            config.input[input_section][std::move(key)] = std::move(value);
        } else {
            config.values[std::move(key)] = std::move(value);
        }
    }
    return config;
}

// ── graphics option tables ────────────────────────────────────────────
struct ValueTable {
    const int* values;
    const char* const* labels;
    int count;
};

const int kSsValues[] = {1, 2, 4};
const char* const kSsLabels[] = {"OFF", "2X", "4X"};
const int kMsaaValues[] = {0, 2, 4, 8};
const char* const kMsaaLabels[] = {"OFF", "2X", "4X", "8X"};
const int kFilterValues[] = {0, 1, 2, 3};
const char* const kFilterLabels[] = {"DEFAULT", "NEAREST", "LINEAR", "SMOOTH"};
const int kAspectValues[] = {0, 1};
const char* const kAspectLabels[] = {"4:3", "16:9"};

const ValueTable kTables[kOptionCount] = {
    {kSsValues, kSsLabels, 3},
    {kMsaaValues, kMsaaLabels, 4},
    {kFilterValues, kFilterLabels, 4},
    {kAspectValues, kAspectLabels, 2},
};

const char* const kOptionKeys[kOptionCount] = {
    "supersampling", "antialiasing", "filter", "aspect",
};
const char* const kOptionLabels[kOptionCount] = {
    "SUPERSAMPLING", "ANTIALIASING", "TEXTURE FILTER", "ASPECT",
};

int g_sel[kOptionCount] = {1, 0, 0, 0};

int table_index_for_value(GraphicsOption option, int value) {
    const ValueTable& table = kTables[static_cast<int>(option)];
    for (int i = 0; i < table.count; ++i) {
        if (table.values[i] == value) {
            return i;
        }
    }
    return -1;
}

void derive_graphics_from_runtime() {
    const auto cfg = ultramodern::renderer::get_graphics_config();

    int ss = 2;
    if (cfg.ds_option == 1 || cfg.ds_option == 4) {
        ss = cfg.ds_option;
    }
    g_sel[static_cast<int>(GraphicsOption::Supersampling)] =
        std::max(0, table_index_for_value(GraphicsOption::Supersampling, ss));

    int msaa = 0;
    switch (cfg.msaa_option) {
        case ultramodern::renderer::Antialiasing::MSAA2X: msaa = 2; break;
        case ultramodern::renderer::Antialiasing::MSAA4X: msaa = 4; break;
        case ultramodern::renderer::Antialiasing::MSAA8X: msaa = 8; break;
        default: msaa = 0; break;
    }
    g_sel[static_cast<int>(GraphicsOption::Antialiasing)] =
        std::max(0, table_index_for_value(GraphicsOption::Antialiasing, msaa));

    int filter = cfg.filter_option;
    if (filter < 0 || filter > 3) filter = 0;
    g_sel[static_cast<int>(GraphicsOption::Filtering)] =
        std::max(0, table_index_for_value(GraphicsOption::Filtering, filter));

    // Default to widescreen Expand (16:9 Hor+ via RT64) unless the runtime
    // was explicitly configured Manual; a persisted OSD choice (applied in
    // boot() right after this) still wins.
    const int aspect =
        cfg.ar_option == ultramodern::renderer::AspectRatio::Manual ? 0 : 1;
    g_sel[static_cast<int>(GraphicsOption::Aspect)] =
        std::max(0, table_index_for_value(GraphicsOption::Aspect, aspect));
}

// Applies only the options that are safe to reconfigure while the game is
// drawing: the game aspect ratio (stretch 4:3 -> 16:9). Texture filter and
// extended-GBI HUD ratio require a texture/sampler rebuild or a framebuffer
// Nenhuma opção de gráficos é aplicada em runtime no PS4. Mudar filter,
// aspect, supersampling ou antialiasing via updateUserConfig(true) enquanto o
// jogo desenha reconfigura a apresentação do framebuffer no RADV backend e
// faz o overlay piscar / corrompe sprites 2D. Tudo é aplicado no boot via
// apply_graphics_all(); o menu apenas grava o valor escolhido.
void apply_graphics_live() {
    // Intencionalmente vazio: sem aplicação ao vivo de gráficos no PS4.
}

// Applies every option, used once at boot before the render context exists.
void apply_graphics_all() {
    auto cfg = ultramodern::renderer::get_graphics_config();

    cfg.ds_option = kTables[static_cast<int>(GraphicsOption::Supersampling)]
                        .values[g_sel[static_cast<int>(GraphicsOption::Supersampling)]];

    switch (kTables[static_cast<int>(GraphicsOption::Antialiasing)]
                .values[g_sel[static_cast<int>(GraphicsOption::Antialiasing)]]) {
        case 2:  cfg.msaa_option = ultramodern::renderer::Antialiasing::MSAA2X; break;
        case 4:  cfg.msaa_option = ultramodern::renderer::Antialiasing::MSAA4X; break;
        case 8:  cfg.msaa_option = ultramodern::renderer::Antialiasing::MSAA8X; break;
        default: cfg.msaa_option = ultramodern::renderer::Antialiasing::None;   break;
    }

    cfg.filter_option =
        kTables[static_cast<int>(GraphicsOption::Filtering)]
            .values[g_sel[static_cast<int>(GraphicsOption::Filtering)]];

    const bool wide =
        kTables[static_cast<int>(GraphicsOption::Aspect)]
            .values[g_sel[static_cast<int>(GraphicsOption::Aspect)]] == 1;
    cfg.ar_option = wide ? ultramodern::renderer::AspectRatio::Expand
                         : ultramodern::renderer::AspectRatio::Original;
    cfg.hr_option = wide ? ultramodern::renderer::HUDRatioMode::Clamp16x9
                         : ultramodern::renderer::HUDRatioMode::Original;

    // Keep the automatic high-precision framebuffer: forcing it off corrupts
    // Stadium's 2D menu sprites on this backend.
    cfg.hpfb_option = ultramodern::renderer::HighPrecisionFramebuffer::Auto;

    ultramodern::renderer::set_graphics_config(cfg);
}

// ── input bindings ────────────────────────────────────────────────────
std::string source_key(PadSource source) {
    return ultramodern::platform::ps4::pad_source_key(source);
}

PadSource source_from_key(const std::string& key) {
    PadSource source = PadSource::None;
    ultramodern::platform::ps4::pad_source_from_key(key.c_str(), &source);
    return source;
}

void load_input_bindings(const Config& config) {
    for (int player = 0; player < ultramodern::platform::ps4::kPadPlayerCount; ++player) {
        const auto& cfg = config.input[player];
        bool any = false;
        for (int b = 0; b < kN64ButtonCount; ++b) {
            const std::string key = lower(
                ultramodern::platform::ps4::pad_n64_button_key(static_cast<PadN64Button>(b)));
            if (cfg.count(key)) {
                any = true;
                break;
            }
        }
        if (!any) {
            continue;
        }

        ultramodern::platform::ps4::reset_pad_bindings_for(player);
        for (int b = 0; b < kN64ButtonCount; ++b) {
            const std::string key = lower(
                ultramodern::platform::ps4::pad_n64_button_key(static_cast<PadN64Button>(b)));
            auto it = cfg.find(key);
            if (it == cfg.end()) {
                continue;
            }
            int slot = 0;
            size_t start = 0;
            while (slot < ultramodern::platform::ps4::kPadBindingSlots) {
                const size_t comma = it->second.find(',', start);
                const std::string token = trim(it->second.substr(
                    start, comma == std::string::npos ? std::string::npos : comma - start));
                if (!token.empty() && lower(token) != "none") {
                    PadBinding binding{};
                    binding.source = static_cast<uint8_t>(source_from_key(lower(token)));
                    ultramodern::platform::ps4::set_pad_binding(
                        player, static_cast<PadN64Button>(b), slot, binding);
                    ++slot;
                }
                if (comma == std::string::npos) {
                    break;
                }
                start = comma + 1;
            }
            // A cfg key with a single source clears the stale second slot so Z's
            // default L2,R2 does not survive an explicit remap.
            if (slot == 1) {
                PadBinding none{};
                ultramodern::platform::ps4::set_pad_binding(
                    player, static_cast<PadN64Button>(b), 1, none);
            }
        }
    }
}

// ── carets ────────────────────────────────────────────────────────────
std::vector<std::string> g_carts;
int g_pak_sel[kPortCount] = {-1, -1, -1, -1};

bool is_gb_cart(const std::filesystem::path& path) {
    const std::string ext = lower(path.extension().string());
    return ext == ".gb" || ext == ".gbc";
}

void add_cart(const std::string& path) {
    if (path.empty() || g_carts.size() >= kMaxCarts) {
        return;
    }
    if (std::find(g_carts.begin(), g_carts.end(), path) == g_carts.end()) {
        g_carts.push_back(path);
    }
}

int find_cart(const std::string& path) {
    if (path.empty()) {
        return -1;
    }
    for (size_t i = 0; i < g_carts.size(); ++i) {
        if (g_carts[i] == path) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void discover_carts(const std::unordered_map<std::string, std::string>& cfg) {
    g_carts.clear();

    // Paths the user already persisted win and are always selectable.
    for (int port = 0; port < kPortCount; ++port) {
        auto it = cfg.find("pak" + std::to_string(port + 1) + "_rom");
        if (it != cfg.end()) {
            add_cart(it->second);
        }
    }

    // Carts currently mounted (env/launcher.cfg) are selectable too.
    for (int port = 0; port < kPortCount; ++port) {
        add_cart(librecomp::gbcart::cart_rom_path(port).string());
    }

    // Scan the usual drop folders. Non-recursive, shallow on purpose.
    const char* kDirs[] = {"/data/gbcarts", "/data/gb", "/data/GB", "/data", "/app0"};
    for (const char* dir : kDirs) {
        std::error_code ec;
        if (!std::filesystem::is_directory(dir, ec)) {
            continue;
        }
        for (std::filesystem::directory_iterator it(dir, ec), end; it != end && !ec; it.increment(ec)) {
            std::error_code fec;
            if (!it->is_regular_file(fec)) {
                continue;
            }
            if (is_gb_cart(it->path())) {
                add_cart(it->path().string());
            }
        }
    }

    std::sort(g_carts.begin(), g_carts.end());
}

std::filesystem::path save_path_for(const std::string& rom) {
    std::filesystem::path path(rom);
    path.replace_extension(".sav");
    return path;
}

void apply_pak(int port) {
    const int sel = g_pak_sel[port];
    if (sel < 0 || sel >= static_cast<int>(g_carts.size())) {
        librecomp::gbcart::set_cart(port, {}, {});
        g_pak_sel[port] = -1;
        ps4_osd_log_line("[osd] pak%d cleared (OFF)", port + 1);
        return;
    }
    const std::string& rom = g_carts[static_cast<size_t>(sel)];
    std::error_code ec;
    bool exists = std::filesystem::exists(rom, ec);
    librecomp::gbcart::set_cart(port, std::filesystem::path(rom), save_path_for(rom));
    int hp = librecomp::gbcart::has_pak(port) ? 1 : 0;
    ps4_osd_log_line(
        "[osd] pak%d set -> %s (exists=%d, has_pak_immediate=%d)", port + 1,
        rom.c_str(), exists ? 1 : 0, hp);
}

void apply_transfer_settings(const std::unordered_map<std::string, std::string>& cfg) {
    for (int port = 0; port < kPortCount; ++port) {
        const std::string p = "pak" + std::to_string(port + 1);
        auto it = cfg.find(p + "_rom");
        if (it != cfg.end()) {
            // Explicit user choice (an empty value means OFF).
            const std::string& rom = it->second;
            if (rom.empty()) {
                librecomp::gbcart::set_cart(port, {}, {});
                g_pak_sel[port] = -1;
            } else {
                int index = find_cart(rom);
                if (index < 0) {
                    add_cart(rom);
                    index = find_cart(rom);
                }
                g_pak_sel[port] = index;
                apply_pak(port);
            }
        } else {
            // No persisted choice: reflect whatever env/launcher.cfg mounted.
            g_pak_sel[port] = find_cart(librecomp::gbcart::cart_rom_path(port).string());
        }
    }
}

} // namespace

// ── public API ────────────────────────────────────────────────────────

int graphics_option_value_count(GraphicsOption option) {
    const int index = static_cast<int>(option);
    if (index < 0 || index >= kOptionCount) {
        return 0;
    }
    return kTables[index].count;
}

const char* graphics_option_label(GraphicsOption option) {
    const int index = static_cast<int>(option);
    return (index >= 0 && index < kOptionCount) ? kOptionLabels[index] : "?";
}

int graphics_option_value(GraphicsOption option) {
    const int index = static_cast<int>(option);
    return (index >= 0 && index < kOptionCount) ? g_sel[index] : 0;
}

const char* graphics_option_value_label(GraphicsOption option, int value) {
    const int index = static_cast<int>(option);
    if (index < 0 || index >= kOptionCount) {
        return "?";
    }
    const ValueTable& table = kTables[index];
    if (value < 0 || value >= table.count) {
        return "?";
    }
    return table.labels[value];
}

void graphics_option_cycle(GraphicsOption option, int direction) {
    const int index = static_cast<int>(option);
    if (index < 0 || index >= kOptionCount) {
        return;
    }
    const int count = kTables[index].count;
    g_sel[index] = ((g_sel[index] + direction) % count + count) % count;
    if (graphics_option_is_live(option)) {
        apply_graphics_live();
    }
    save();
}

bool graphics_option_is_live(GraphicsOption option) {
    // Nenhuma opção de gráfico é segura para mudar em runtime neste backend.
    (void)option;
    return false;
}

void input_reset_defaults(int player) {
    ultramodern::platform::ps4::reset_pad_bindings_for(player);
    save();
}

int cart_count() {
    return static_cast<int>(g_carts.size());
}

const char* cart_label(int index) {
    static std::string label;
    if (index < 0 || index >= static_cast<int>(g_carts.size())) {
        label = "OFF";
        return label.c_str();
    }
    std::filesystem::path path(g_carts[static_cast<size_t>(index)]);
    label = path.stem().string();
    if (label.size() > 20) {
        label.resize(20);
    }
    return label.c_str();
}

const char* cart_path(int index) {
    if (index < 0 || index >= static_cast<int>(g_carts.size())) {
        return "";
    }
    return g_carts[static_cast<size_t>(index)].c_str();
}

int pak_selection(int port) {
    if (port < 0 || port >= kPortCount) {
        return -1;
    }
    return g_pak_sel[port];
}

void pak_cycle(int port, int direction) {
    if (port < 0 || port >= kPortCount) {
        return;
    }
    const int count = static_cast<int>(g_carts.size()) + 1; // OFF + carts
    int current = g_pak_sel[port] + 1;                      // 0 = OFF
    current = ((current + direction) % count + count) % count;
    g_pak_sel[port] = current - 1;
    apply_pak(port);
    save();
}

bool gb_audio_enabled() {
    return pkmnstadium_gbtower_get_audio() != 0;
}

void gb_audio_toggle() {
    pkmnstadium_gbtower_set_audio(gb_audio_enabled() ? 0 : 1);
    save();
}

void boot() {
    const Config config = read_cfg();
    const auto& cfg = config.values;

    // Graphics: persisted values win; anything absent mirrors the runtime.
    derive_graphics_from_runtime();
    bool any_graphics = false;
    for (int i = 0; i < kOptionCount; ++i) {
        auto it = cfg.find(kOptionKeys[i]);
        if (it == cfg.end()) {
            continue;
        }
        const int value = std::atoi(it->second.c_str());
        const int index = table_index_for_value(static_cast<GraphicsOption>(i), value);
        if (index >= 0) {
            g_sel[i] = index;
            any_graphics = true;
        }
    }
    // Always apply: derive_graphics_from_runtime() mirrors current runtime
    // defaults (supersampling/msaa/filter) and now defaults aspect to Expand
    // (16:9), so applying is what makes the widescreen default take effect on
    // first boot. Persisted values above still win when present.
    (void)any_graphics;
    apply_graphics_all();

    load_input_bindings(config);

    discover_carts(cfg);
    apply_transfer_settings(cfg);

    auto audio = cfg.find("gb_audio");
    if (audio != cfg.end()) {
        pkmnstadium_gbtower_set_audio(std::atoi(audio->second.c_str()) != 0 ? 1 : 0);
    }

    ps4_osd_log_line(
        "[osd] settings: ss=%s msaa=%s filter=%s aspect=%s carts=%d "
        "pak=%d/%d/%d/%d gb_audio=%d",
        graphics_option_value_label(GraphicsOption::Supersampling,
                                    g_sel[static_cast<int>(GraphicsOption::Supersampling)]),
        graphics_option_value_label(GraphicsOption::Antialiasing,
                                    g_sel[static_cast<int>(GraphicsOption::Antialiasing)]),
        graphics_option_value_label(GraphicsOption::Filtering,
                                    g_sel[static_cast<int>(GraphicsOption::Filtering)]),
        graphics_option_value_label(GraphicsOption::Aspect,
                                    g_sel[static_cast<int>(GraphicsOption::Aspect)]),
        cart_count(), g_pak_sel[0], g_pak_sel[1], g_pak_sel[2], g_pak_sel[3],
        gb_audio_enabled() ? 1 : 0);
}

void save() {
    std::ofstream file(kConfigPath, std::ios::trunc);
    if (!file) {
        ps4_osd_log_line("[osd] WARN: cannot write %s", kConfigPath);
        return;
    }

    file << "# PokemonStadium PS4 OSD settings - edited by the in-game L3+R3 menu.\n";
    file << "# Values are applied live and re-read at boot.\n\n";

    file << "[graphics]\n";
    for (int i = 0; i < kOptionCount; ++i) {
        const ValueTable& table = kTables[i];
        file << kOptionKeys[i] << '=' << table.values[g_sel[i]] << '\n';
    }

    file << "\n[input]\n";
    for (int player = 0; player < ultramodern::platform::ps4::kPadPlayerCount; ++player) {
        if (player > 0) {
            file << "\n[input" << (player + 1) << "]\n";
        }
        for (int b = 0; b < kN64ButtonCount; ++b) {
            const auto button = static_cast<PadN64Button>(b);
            file << ultramodern::platform::ps4::pad_n64_button_key(button) << '=';
            bool first = true;
            for (int slot = 0; slot < ultramodern::platform::ps4::kPadBindingSlots; ++slot) {
                const auto source = static_cast<PadSource>(
                    ultramodern::platform::ps4::get_pad_binding(player, button, slot).source);
                if (source == PadSource::None) {
                    continue;
                }
                if (!first) {
                    file << ',';
                }
                first = false;
                file << ultramodern::platform::ps4::pad_source_key(source);
            }
            file << '\n';
        }
    }

    file << "\n[transfer]\n";
    for (int port = 0; port < kPortCount; ++port) {
        const int sel = g_pak_sel[port];
        file << "pak" << (port + 1) << "_rom=";
        if (sel >= 0 && sel < static_cast<int>(g_carts.size())) {
            file << g_carts[static_cast<size_t>(sel)];
        }
        file << '\n';
        file << "pak" << (port + 1) << "_save=";
        if (sel >= 0 && sel < static_cast<int>(g_carts.size())) {
            file << save_path_for(g_carts[static_cast<size_t>(sel)]).string();
        }
        file << '\n';
    }
    file << "gb_audio=" << (gb_audio_enabled() ? 1 : 0) << '\n';
}

} // namespace pokestadium::settings
