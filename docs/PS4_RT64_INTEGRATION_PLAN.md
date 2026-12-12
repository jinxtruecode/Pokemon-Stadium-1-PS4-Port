# PS4 — Fase 5.3D: Plano de Prontidão para Integração RT64 → RADV → VideoOut

**Data:** 2026-11-28 · **Autor:** Agent CTO (análise: agente RT64 sobre `lib/rt64` @ `821a867`)
**Escopo:** plano técnico, sem implementação · **Base empírica:** Fase 5.3E (triângulo RADV comprovado em console)

---

## 1. Veredito de prontidão

**O RT64 é integrável à rota RADV/PS4 sem reescrita.** O backend Vulkan
(`src/vulkan/rt64_vulkan.cpp`) é Vulkan-general completo: sem timeline
semaphores, sem dynamic rendering, sem JIT de shader no target, DXC apenas no
host. O RADV do PS4 (Vulkan 1.3.359) excede o pedido do RT64 (API 1.2) e
exponde as 3 device-extensions requeridas.

## 2. O que o RT64 exige (e o que o RADV/PS4 já provou oferecer)

| Requisito do RT64 | Referência | Status no RADV/PS4 |
|---|---|---|
| API Vulkan 1.2 | `rt64_vulkan.cpp:4080` | ✅ 1.3.359 (5.3E) |
| `VK_KHR_surface` + surface de plataforma | `:49-63` | ⚠️ precisa de branch `__ORBIS__` → `VK_EXT_headless_surface` (provado no triângulo) |
| `VK_KHR_swapchain`, `VK_EXT_scalar_block_layout`, `VK_EXT_descriptor_indexing` | `:69-79` | ✅ esperado no RADV; Gate B1 validará |
| Features (descriptor indexing parcial/variável/runtime array; scalar block) | `:3518-3544, :3596-3606` | ✅ core no RADV moderno; Gate B2 validará |
| `volk` loader | `:4069`; `volkInitializeCustom` em `contrib/volk/volk.h:82` | ✅ ideal p/ RADV estático (sem libvulkan dinâmico) |
| Swapchain B8G8R8A8_UNORM + FIFO | `:2041-2069` | ✅ exatamente o que o wsi_orbis entregou no 5.3E |
| `RenderWindow` por plataforma | `rhi/rt64_render_interface_types.h:38-66` | ⚠️ nova 5ª branch PS4 (handle opaco/surface pré-criado) |
| SDL (janela/eventos, sem rendering) | `rt64_application_window.cpp` | ⚠️ substituir por sceVideoOut/scePad (adapters já existem no ultramodern) |
| Shaders SPIR-V embutidos + re-spirv patching (spec constants) | `render/rt64_raster_shader.cpp:101-138` | ✅ sem JIT/W^X no target — sem risco SIGSYS |
| DXC (host) p/ gerar SPIR-V | `CMakeLists.txt:61-119` | ✅ ferramenta de host, não entra no PKG |
| VMA + heaps DEVICE_LOCAL/UPLOAD/READBACK | `rt64_vulkan.cpp:770-797` | ✅ com o risco de heap inflado (§4) |
| NFD (FileDialog) no boot | `rt64_application.cpp:64` | ⚠️ stub necessário |
| Threads `hardware_concurrency` | `:70, :307-320` | ⚠️ capar para 2× Jaguar (7 núcleos) |

## 3. Plano de integração — Fases A–F com gates (resumo operacional)

| Fase | Trabalho | Gate de saída |
|---|---|---|
| **A** — librt64 cross-compile | Toolchain PS4, `RT64_STATIC=ON`, branch `__ORBIS__` em `RenderWindow`, stub NFD, sem SDL/X11 | A1: `librt64.a` linka limpo; A2: `volkInitializeCustom` + `shaderFormat==SPIRV` |
| **B** — device RADV | Instância 1.2 + headless surface branch; `createDevice()` | B1: device criado (3 ext. requeridas); B2: caps anotadas — **`dedicatedVideoMemory` vs direct memory real** |
| **C** — surface+swapchain no RT64 | Branch PS4 em `VulkanSwapChain` (`:1920-1992`); aceitar `VkSurfaceKHR` pré-criado; tamanho fixo 1080p | C2: **frame de cor sólida no HDMI pelo RT64** |
| **D** — RHI ponta a ponta | Harness `examples/rt64_render_interface.cpp` com janela PS4 | D1: rasterização RT64 visível |
| **E** — frame N64 sintético | `RT64::Application` com Core sintético → `updateScreen` → PresentQueue | E2: ciclo contínuo N frames @60 Hz sem erro/OOM |
| **F** — display list real | Conectar `send_dl` do wrapper (hooks PSR já no checkout); **cap do `texturePoolSize`**; MSAA condicionado | F2 (soak): 5 min de jogo, sem OOM, fps estável |

## 4. Riscos priorizados da integração

1. **[Alto] Heap DEVICE_LOCAL inflado → OOM:** `texturePoolSize = max(vram*2/3, 512MB)` (`rt64_application.cpp:322-325`); se o RADV reportar VRAM fictícia grande, o pool excede a direct memory real (lição GTA4: OOM ~4,5 GB). Mitigação: cap explícito via userConfig/patch na Fase B2/F.
2. **[Médio] Extensões de instância por plataforma:** Xlib requerida no Linux — branch `__ORBIS__` obrigatória (`:49-63`).
3. **[Médio] Threads sem cap em CPU Jaguar** (quantidade × custo de spawn).
4. **[Baixo] Conservative raster no-op no Vulkan** (`rt64_raster_shader.cpp:331-340`) — item visual já resolvido no PC via per-PSO; revisitar após Fase F.
5. **[Baixo] `-Werror` do Clang cross** — ajustes de flags esperados.

## 5. Pré-requisitos para iniciar a Fase A

1. Re-download + verificação do bundle `orbis-sdk-v1` (hashes já registrados) — volátil em `/tmp`.
2. Decisão de layout: `lib/rt64` ganha branch `ps4/orbis-window` (fases A–C) — **requer autorização** (regra 10).
3. Toolchain file dedicado `rt64-ps4.cmake` derivado de `ps4_test/ps4-toolchain.cmake`, sem tocar no existente.
4. Nota de licença: `cmake/orbis-tls.ld` do bundle é GPL-3.0 (deriva de OpenOrbis link.x) — direcionar linker, não linkar; sem impacto na imagem gerada, mas registrar no dossiê de licenças.

## 6. Próxima decisão recomendada

Autorizar a **Fase 6.A** (build cross de `librt64.a` + gates A1/A2), condicionada ao re-download do bundle. As fases B–F permanecem gated, cada uma com autorização própria.
