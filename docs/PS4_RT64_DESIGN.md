# Fase 3 — Arquitetura de RT64 para PS4

## Fronteiras existentes no RT64

O checkout inclui `RT64::RenderInterface` e interfaces RHI em
[`lib/rt64/src/rhi/rt64_render_interface.h`](../lib/rt64/src/rhi/rt64_render_interface.h)
e `rt64_render_interface_types.h`. Os contratos incluem:

- `RenderInterface::createDevice()` e capacidades.
- `RenderDevice`: buffers, texturas, shaders, samplers, descriptor sets,
  pipeline/layout, pools, framebuffer, fences, semaphores e capabilities.
- `RenderCommandQueue`: command lists, execução, wait fences e swapchain.
- `RenderCommandList`: dispatch/draw, binds, barriers, clear, cópias, resolve e
  acceleration-structure/ray-tracing operations.
- `RenderSwapChain`: acquire, present, resize, vsync, dimensão, refresh rate e
  texturas de apresentação.

Isso separa HLE RDP/RSP e render orchestration da implementação de GPU, mas não
torna qualquer API automaticamente compatível. O `RenderWindow` nos headers
também só cobre HWND, SDL, X11, Android e Apple; falta um tipo PS4.

## Backends e shader pipeline confirmados

- [`lib/rt64/src/vulkan/rt64_vulkan.cpp`](../lib/rt64/src/vulkan/rt64_vulkan.cpp)
  implementa Vulkan: formatos, extensões de dispositivo, recursos, pipelines,
  sincronização e swapchain.
- [`lib/rt64/src/d3d12/rt64_d3d12.cpp`](../lib/rt64/src/d3d12/rt64_d3d12.cpp)
  implementa D3D12/DXGI e seu alocador.
- O CMake RT64 gera SPIR-V para o caminho Vulkan e DXIL em Windows; Apple tem
  Metal em uma configuração separada. Os shaders do projeto são HLSL com
  compute/pixel/vertex e variantes, convertidos/embutidos por ferramentas de
  build. Esse pipeline não é formato GNM.
- O caminho atual do projeto seleciona SDL/Vulkan. O launcher recomp-ui tem
  janela OpenGL à parte. Nenhum desses caminhos apresenta buffer na saída PS4.

## Evidência do sysroot OpenOrbis v0.5.4

O sysroot realmente contém `orbis/GnmDriver.h`,
`orbis/_types/gnm.h`, `libSceGnmDriver.so`, libs GNM auxiliares,
`orbis/VideoOut.h` e `libSceVideoOut.so`. `GnmDriver.h` declara funções de
submissão de command buffers, draw, shaders e flip. Entretanto, diversas
declarações no próprio header têm comentário “Empty Comment” e protótipos sem
tipagem/descrição suficiente; o pacote não inclui um SDK GNMX completo,
documentação de formatos de shader ou implementação RT64. Logo, essa presença
é evidência de interfaces/imports GNM, não evidência de uma rota pronta ou de
compatibilidade de abstração.

Também existem EGL/GLES2 headers e `libScePigletv2VSH.so`; não foi encontrado
Vulkan loader/driver ou compilador de shader PS4 na instalação. Os headers
EGL/GLES isoladamente não comprovam que se possa criar contexto, importar
recursos ou implementar a semântica RHI do RT64 por esse caminho.

## Parte que pode ser preservada

- HLE de display lists GBI/RDP, interpretação de comandos e organização de
  workloads do jogo, desde que permaneçam independentes de backend.
- Formatos/descritores e contratos de alto nível RT64 onde suas semânticas
  cabem nas capacidades reais do PS4.
- `RendererContext` de N64ModernRuntime para enviar `OSTask`, atualizar tela,
  expor resolução e fechar contexto. É a seam correta entre runtime e renderer.
- Gestão comum de configuração e partes de ImGui apenas depois de fornecer
  backend real de render e input.

Cada feature RHI (ray tracing, compute, descriptor indexing, multisample,
barriers, formats e present timing) precisa de matriz de capacidades; não se
deve fingir suporte via no-op.

## Trabalho específico PS4 necessário

1. Definir o contrato de device e allocator sobre recursos/memória PS4
   disponíveis, incluindo alinhamento, pools, cache/coherency, tiling,
   registro e lifetime. Um alocador CPU genérico não substitui memória GPU.
2. Implementar buffers/textures/views, layouts/descriptors e render targets
   com formatos, swizzles, tiling e transições equivalentes às usadas pelo HLE.
3. Implementar command lists/queues, draw/dispatch e sincronização real
   (fences/semaphores/barriers) com submissão e conclusão do GPU.
4. Implementar device/surface/swapchain, acquire, resize/estado de display,
   flip e sincronização de vblank com VideoOut/GNM, sem misturar isso com o
   HLE nem com SDL.
5. Criar e validar um shader pipeline para as variantes realmente usadas pelo
   jogo, convertendo HLSL para shader binário compatível com o hardware/SDK.
   DXIL e SPIR-V desktop não são artefatos PS4.
6. Mapear erro/capabilities e desativar somente features genuinamente opcionais
   após verificar que o código HLE não depende delas.

GNM pode ser candidato de baixo nível a estudar porque aparece no sysroot; não
assumir que GNMX, se obtido separadamente, é diretamente implementável como
`RenderInterface` ou distribuível com esse toolchain. A primeira atividade de
uma fase gráfica seria um spike técnico independente: inicializar device,
criar um recurso de cor mínimo, submeter um clear e apresentar em VideoOut,
medindo sincronização e memória antes de portar shaders RT64.

## Conclusão

O RHI de RT64 oferece uma fronteira útil para preservar grande parte do
renderer HLE, mas o backend, a ABI de janela/superfície, alocação GPU,
sincronização, present e compilação de shaders exigem implementação e validação
específicas. Nesta fase nenhum código RT64, shader ou GNM foi modificado.
