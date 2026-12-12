#include "ps4_overlay_draw.h"

#include "ps4_osd.h"
#include "ps4_osd_input.h"

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <vector>

#include "rhi/rt64_render_hooks.h"
#include "rhi/rt64_render_interface_types.h"

// Overlay L3+R3 desenhado pelo render hook nativo da RHI do RT64.
//
// Não há Vulkan cru aqui: o RT64 invoca overlay_draw_hook dentro do command
// list de present, depois do VI renderer e antes da barreira para PRESENT.
// Desenhamos com RenderCommandList::clearColor(0, cor, rects, count), que usa
// vkCmdClearAttachments no render pass já aberto sobre o framebuffer do
// swapchain. Painel e texto (fonte 5x7) são rasterizados como retângulos,
// agrupados por cor para minimizar chamadas.

namespace pokestadium {
namespace {

// ── Fonte bitmap 5x7 (bit 4 = coluna mais à esquerda) ─────────────────
struct Glyph {
    char ch;
    uint8_t rows[7];
};

constexpr Glyph kGlyphs[] = {
    {' ', {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000}},
    {'A', {0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001}},
    {'B', {0b11110, 0b10001, 0b10001, 0b11110, 0b10001, 0b10001, 0b11110}},
    {'C', {0b01110, 0b10001, 0b10000, 0b10000, 0b10000, 0b10001, 0b01110}},
    {'D', {0b11100, 0b10010, 0b10001, 0b10001, 0b10001, 0b10010, 0b11100}},
    {'E', {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b11111}},
    {'F', {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b10000}},
    {'G', {0b01110, 0b10001, 0b10000, 0b10111, 0b10001, 0b10001, 0b01111}},
    {'H', {0b10001, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001}},
    {'I', {0b01110, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110}},
    {'J', {0b00111, 0b00010, 0b00010, 0b00010, 0b00010, 0b10010, 0b01100}},
    {'K', {0b10001, 0b10010, 0b10100, 0b11000, 0b10100, 0b10010, 0b10001}},
    {'L', {0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b11111}},
    {'M', {0b10001, 0b11011, 0b10101, 0b10101, 0b10001, 0b10001, 0b10001}},
    {'N', {0b10001, 0b11001, 0b10101, 0b10011, 0b10001, 0b10001, 0b10001}},
    {'O', {0b01110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110}},
    {'P', {0b11110, 0b10001, 0b10001, 0b11110, 0b10000, 0b10000, 0b10000}},
    {'Q', {0b01110, 0b10001, 0b10001, 0b10001, 0b10101, 0b10010, 0b01101}},
    {'R', {0b11110, 0b10001, 0b10001, 0b11110, 0b10100, 0b10010, 0b10001}},
    {'S', {0b01111, 0b10000, 0b10000, 0b01110, 0b00001, 0b00001, 0b11110}},
    {'T', {0b11111, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100}},
    {'U', {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110}},
    {'V', {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01010, 0b00100}},
    {'W', {0b10001, 0b10001, 0b10001, 0b10101, 0b10101, 0b10101, 0b01010}},
    {'X', {0b10001, 0b10001, 0b01010, 0b00100, 0b01010, 0b10001, 0b10001}},
    {'Y', {0b10001, 0b10001, 0b01010, 0b00100, 0b00100, 0b00100, 0b00100}},
    {'Z', {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b10000, 0b11111}},
    {'0', {0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110}},
    {'1', {0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110}},
    {'2', {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111}},
    {'3', {0b11111, 0b00010, 0b00100, 0b00010, 0b00001, 0b10001, 0b01110}},
    {'4', {0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010}},
    {'5', {0b11111, 0b10000, 0b11110, 0b00001, 0b00001, 0b10001, 0b01110}},
    {'6', {0b00110, 0b01000, 0b10000, 0b11110, 0b10001, 0b10001, 0b01110}},
    {'7', {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000}},
    {'8', {0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110}},
    {'9', {0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00010, 0b01100}},
    {':', {0b00000, 0b00100, 0b00100, 0b00000, 0b00100, 0b00100, 0b00000}},
    {'.', {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00110, 0b00110}},
    {'/', {0b00001, 0b00010, 0b00010, 0b00100, 0b01000, 0b01000, 0b10000}},
    {'-', {0b00000, 0b00000, 0b00000, 0b11111, 0b00000, 0b00000, 0b00000}},
    {'_', {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b11111}},
    {'(', {0b00010, 0b00100, 0b01000, 0b01000, 0b01000, 0b00100, 0b00010}},
    {')', {0b01000, 0b00100, 0b00010, 0b00010, 0b00010, 0b00100, 0b01000}},
    {'%', {0b11001, 0b11010, 0b00010, 0b00100, 0b01000, 0b01011, 0b10011}},
    {'+', {0b00000, 0b00100, 0b00100, 0b11111, 0b00100, 0b00100, 0b00000}},
    {'=', {0b00000, 0b00000, 0b11111, 0b00000, 0b11111, 0b00000, 0b00000}},
    {'[', {0b01110, 0b01000, 0b01000, 0b01000, 0b01000, 0b01000, 0b01110}},
    {']', {0b01110, 0b00010, 0b00010, 0b00010, 0b00010, 0b00010, 0b01110}},
    {'?', {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b00000, 0b00100}},
    {'<', {0b00010, 0b00100, 0b01000, 0b10000, 0b01000, 0b00100, 0b00010}},
    {'>', {0b01000, 0b00100, 0b00010, 0b00001, 0b00010, 0b00100, 0b01000}},
    {',', {0b00000, 0b00000, 0b00000, 0b00000, 0b00110, 0b00110, 0b01100}},
    {'!', {0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b00000, 0b00100}},
};

const Glyph* find_glyph(char ch) {
    if ((ch >= 'a') && (ch <= 'z')) {
        ch = static_cast<char>(ch - 'a' + 'A');
    }
    for (const Glyph& g : kGlyphs) {
        if (g.ch == ch) {
            return &g;
        }
    }
    return nullptr;
}

RT64::RenderColor rgb_to_color(uint32_t rgb) {
    return RT64::RenderColor(static_cast<float>((rgb >> 16) & 0xFF) / 255.0f,
                             static_cast<float>((rgb >> 8) & 0xFF) / 255.0f,
                             static_cast<float>(rgb & 0xFF) / 255.0f,
                             1.0f);
}

inline void emit_rect(std::vector<RT64::RenderRect>& out,
                      int l, int t, int r, int b,
                      uint32_t fbw, uint32_t fbh) {
    if (l < 0) l = 0;
    if (t < 0) t = 0;
    if (r > static_cast<int>(fbw)) r = static_cast<int>(fbw);
    if (b > static_cast<int>(fbh)) b = static_cast<int>(fbh);
    if ((r <= l) || (b <= t)) {
        return;
    }
    out.emplace_back(l, t, r, b);
}

void append_glyph(std::vector<RT64::RenderRect>& out, char ch,
                  int pen_x, int pen_y, int scale,
                  uint32_t fbw, uint32_t fbh) {
    const Glyph* glyph = find_glyph(ch);
    if (glyph == nullptr) {
        return;
    }

    for (int row = 0; row < 7; ++row) {
        const uint8_t bits = glyph->rows[row];
        int run_start = -1;
        // col == 5 fecha um eventual run aberto no fim da linha.
        for (int col = 0; col <= 5; ++col) {
            const bool set = (col < 5) && ((bits & (1u << (4 - col))) != 0);
            if (set && (run_start < 0)) {
                run_start = col;
            }
            else if (!set && (run_start >= 0)) {
                emit_rect(out,
                          pen_x + run_start * scale,
                          pen_y + row * scale,
                          pen_x + col * scale,
                          pen_y + (row + 1) * scale,
                          fbw, fbh);
                run_start = -1;
            }
        }
    }
}

struct TextBatch {
    uint32_t rgb = 0xFFFFFF;
    std::vector<RT64::RenderRect> rects;
};

struct OverlayCache {
    uint32_t version = 0xFFFFFFFFu;
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<RT64::RenderRect> background;
    std::vector<RT64::RenderRect> border;
    std::vector<TextBatch> text;
};

void rebuild_cache(const std::vector<OsdLine>& lines, uint32_t version,
                   uint32_t fbw, uint32_t fbh, OverlayCache& cache) {
    cache.version = version;
    cache.width = fbw;
    cache.height = fbh;
    cache.background.clear();
    cache.border.clear();
    cache.text.clear();

    if ((fbw < 32) || (fbh < 32) || lines.empty()) {
        return;
    }

    const int scale = std::max(2, static_cast<int>(fbh) / 360);
    const int advance = 6 * scale;
    const int line_height = 9 * scale;
    const int pad = 4 * scale;

    size_t max_chars = 0;
    for (const OsdLine& line : lines) {
        max_chars = std::max(max_chars, line.text.size());
    }
    max_chars = std::min<size_t>(max_chars, 64);

    const int margin = pad;
    const int panel_w = pad * 2 + static_cast<int>(max_chars) * advance;
    const int panel_h = pad * 2 + static_cast<int>(lines.size()) * line_height;
    const int x0 = margin;
    const int y0 = margin;
    const int x1 = std::min(static_cast<int>(fbw) - margin, x0 + panel_w);
    const int y1 = std::min(static_cast<int>(fbh) - margin, y0 + panel_h);
    if ((x1 <= x0) || (y1 <= y0)) {
        return;
    }

    cache.background.emplace_back(x0, y0, x1, y1);

    const int thickness = std::max(2, scale);
    cache.border.emplace_back(x0, y0, x1, y0 + thickness);
    cache.border.emplace_back(x0, y1 - thickness, x1, y1);
    cache.border.emplace_back(x0, y0, x0 + thickness, y1);
    cache.border.emplace_back(x1 - thickness, y0, x1, y1);

    int pen_y = y0 + pad;
    for (const OsdLine& line : lines) {
        TextBatch* batch = nullptr;
        for (TextBatch& candidate : cache.text) {
            if (candidate.rgb == line.rgb) {
                batch = &candidate;
                break;
            }
        }
        if (batch == nullptr) {
            cache.text.push_back(TextBatch{});
            cache.text.back().rgb = line.rgb;
            batch = &cache.text.back();
        }

        int pen_x = x0 + pad;
        const size_t chars = std::min<size_t>(line.text.size(), max_chars);
        for (size_t i = 0; i < chars; ++i) {
            append_glyph(batch->rects, line.text[i], pen_x, pen_y, scale, fbw, fbh);
            pen_x += advance;
        }
        pen_y += line_height;
    }
}

// ── Hook de desenho ───────────────────────────────────────────────────
void overlay_draw_hook(RT64::RenderCommandList* list,
                       RT64::RenderFramebuffer* framebuffer) {
    if ((list == nullptr) || (framebuffer == nullptr)) {
        return;
    }
    if (!ps4_osd_is_visible()) {
        return;
    }

    static std::atomic<uint32_t> draw_count{0};
    const uint32_t draws = draw_count.fetch_add(1, std::memory_order_relaxed) + 1;
    const uint32_t fbw = framebuffer->getWidth();
    const uint32_t fbh = framebuffer->getHeight();

    if (draws == 1) {
        // Confirmação durável de que o hook realmente executou no console.
        ps4_osd_log_line("[osd] hook first draw fb=%ux%u", fbw, fbh);
    }

    std::vector<OsdLine> lines;
    uint32_t version = 0;
    ps4_osd_snapshot(lines, version);

    static OverlayCache cache;
    if ((version != cache.version) || (fbw != cache.width) || (fbh != cache.height)) {
        rebuild_cache(lines, version, fbw, fbh, cache);
    }

    if (!cache.background.empty()) {
        const RT64::RenderColor color(0.02f, 0.03f, 0.08f, 1.0f);
        list->clearColor(0, color, cache.background.data(),
                         static_cast<uint32_t>(cache.background.size()));
    }
    if (!cache.border.empty()) {
        const RT64::RenderColor color(0.0f, 0.80f, 1.0f, 1.0f);
        list->clearColor(0, color, cache.border.data(),
                         static_cast<uint32_t>(cache.border.size()));
    }
    for (const TextBatch& batch : cache.text) {
        if (!batch.rects.empty()) {
            const RT64::RenderColor color = rgb_to_color(batch.rgb);
            list->clearColor(0, color, batch.rects.data(),
                             static_cast<uint32_t>(batch.rects.size()));
        }
    }
}

} // namespace

void ps4_overlay_register_hooks() {
    RT64::SetRenderHooks(nullptr, &overlay_draw_hook, nullptr);
}

} // namespace pokestadium
