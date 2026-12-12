#ifndef PS4_OVERLAY_DRAW_H
#define PS4_OVERLAY_DRAW_H

namespace pokestadium {

// Registra o overlay L3+R3 como render hook nativo da RHI do RT64.
//
// Deve ser chamado UMA vez ANTES de RT64::Application::setup(): o hook de
// desenho é invocado pelo RT64 dentro do command list de present, logo após o
// VI renderer desenhar o jogo no framebuffer do swapchain e antes da barreira
// para PRESENT. Isso garante ordem e sincronização corretas (diferente do
// antigo caminho Vulkan cru na thread do jogo).
void ps4_overlay_register_hooks();

} // namespace pokestadium

#endif // PS4_OVERLAY_DRAW_H
