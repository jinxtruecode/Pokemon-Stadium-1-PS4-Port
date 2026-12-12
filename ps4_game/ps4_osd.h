#ifndef PS4_OSD_H
#define PS4_OSD_H

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

#include "ultramodern/platform/ps4.hpp"

// Fonte única da tag de build. Aparece tanto no log "[PSR] build: ..." quanto
// no marcador "=== osd build ... ===" gravados em /data/psr_osd.log. Antes de
// existir esta macro, o marcador do OSD era um literal hardcoded que NUNCA
// mudava, o que fez o diagnóstico achar (erradamente) que o console rodava um
// build antigo. Bump este valor a cada build que precise ser verificado.
#define PSR_BUILD_TAG "osd-menu-36"

namespace pokestadium {

// Estado compartilhado entre a thread de input (dona do menu) e a thread de
// present do RT64 (dona do desenho).
struct OSDState {
    std::atomic<bool> visible{false};
    bool combo_pressed = false;  // latch do combo L3+R3 (borda de subida)
    uint64_t last_toggle_ms = 0; // debounce do toggle
};

// Informações de save para exibição no overlay.
struct SaveInfo {
    bool has_save = false;
    size_t save_bytes = 0;
    size_t nonzero_bytes = 0;   // bytes != 0xFF (dados reais)
    std::string path;
};

// Informações do Transfer Pak por porta.
struct PakInfo {
    bool present = false;
    bool enabled = false;
    std::string rom_path;
    std::string save_path;
    bool rom_exists = false;   // arquivo .gb/.gbc realmente existe no FS?
    uint8_t cart_type = 0;     // byte 0x147 do header do cart (00=ROM only, 01-03=MBC1, etc.)
};

// Uma linha de texto do overlay. rgb no formato 0xRRGGBB.
struct OsdLine {
    std::string text;
    uint32_t rgb = 0xFFFFFF;
};

enum class OsdScreen : uint8_t {
    Main = 0,
    Input,
    Graphics,
    Transfer,
};

// Singleton do overlay: estado compartilhado entre input (detecção/menu) e
// render (exibição).
class OSD {
public:
    static OSD& instance();

    // Chamado pelo input a cada frame com o estado bruto (mesclado) dos pads.
    // `source_player` é o índice do pad que disparou L3+R3 (-1 se nenhum), usado
    // para abrir o editor de INPUT no perfil daquele jogador.
    void input_frame(const ultramodern::platform::ps4::PadInputState& pad,
                     int source_player, uint64_t now_ms);

    // Chamado no máximo ~2x/s (e só quando visível): atualiza as informações
    // exibidas (save/Transfer Pak) e o log durável.
    void render_frame(const SaveInfo& save, const PakInfo pak[4]);

    bool is_visible() const { return state_.visible.load(std::memory_order_relaxed); }

    // Enquanto o menu está aberto o jogo não deve receber o pad.
    bool captures_game_input() const { return is_visible(); }

    // Cópia thread-safe das linhas exibíveis + versão (incrementa quando muda).
    void snapshot(std::vector<OsdLine>& out_lines, uint32_t& out_version);

private:
    OSD& operator=(const OSD&) = delete;
    OSD(const OSD&) = delete;
    OSD() = default;

    void rebuild_lines_locked();
    void handle_menu_input(const ultramodern::platform::ps4::PadInputState& pad,
                           uint64_t new_sources);
    void handle_remap_input(uint64_t new_sources);
    void close_menu_locked();
    void open_menu_locked();

    OSDState state_;
    std::mutex mutex_;
    std::vector<OsdLine> lines_;
    uint32_t version_ = 0;

    // Cache das informações exibidas, atualizado por render_frame.
    SaveInfo save_;
    PakInfo pak_[4];

    // Menu.
    OsdScreen screen_ = OsdScreen::Main;
    int selection_ = 0;
    int remap_ = -1;             // índice do botão N64 em captura, -1 = nenhum
    // Jogador cujo perfil de input está sendo editado (0..3). Aberto no
    // jogador que apertou L3+R3.
    int edit_player_ = 0;
    uint64_t prev_sources_ = 0;
    bool prev_valid_ = false;
    bool dirty_ = true;          // reconstruir lines_ no próximo input_frame
};

// Coleta informações de save e Transfer Pak do estado atual do jogo.
void ps4_osd_gather_info(SaveInfo& save_out, PakInfo pak_out[4]);

// Cópia thread-safe do snapshot atual (linhas + versão).
void ps4_osd_snapshot(std::vector<OsdLine>& out_lines, uint32_t& out_version);

// Heartbeat de diagnóstico (1 linha/s no psr_osd.log): prova se a thread de
// vídeo e o núcleo GB do GB Tower ainda avançam. Chamado do callback de gfx,
// independente do overlay estar visível.
void ps4_heartbeat(uint32_t frame);

// Escreve uma linha no log durável /data/psr_osd.log (open+append+flush+close).
// Rotaciona o arquivo (trunca) na primeira chamada se ele passar de 2 MB.
void ps4_osd_log_line(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

// Marca de build/deploy gravada uma vez no boot em /data/psr_osd.log.
void ps4_osd_boot_marker();

} // namespace pokestadium

#endif // PS4_OSD_H
