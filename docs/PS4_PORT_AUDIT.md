# Auditoria de Portabilidade PS4

Data da auditoria: 2026-11-21
Escopo: somente leitura da arquitetura original. Nenhuma implementação PS4 ou alteração funcional foi feita nesta fase.

## 1. Arquitetura atual

`PokemonStadiumRecomp` transforma Pokémon Stadium US v1.0 em uma aplicação nativa de PC, não em uma emulação do console. O pipeline é:

1. `disasm/` contém o submódulo pret/pokestadium.
2. Uma cópia legal de `baserom.z64` é usada para reconstruir `disasm/build/pokestadium-us.elf`.
3. `N64Recomp` lê o ELF, usa `game.toml` e gera C estático em `generated/`.
4. `N64ModernRuntime` fornece substitutos das interfaces do N64: memória, PI, AI, VI, RDP/RSP, overlays, threads, áudio e controle.
5. `RecompiledFuncs` contém as funções recompiladas.
6. `PokemonStadiumRecomp` liga essas funções ao RT64, SDL, Dear ImGui e serviços do sistema hospedeiro.
7. `rsp/*.cpp` implementa microcódigos RSP e extensões específicas do jogo.

Revisões observadas:

| Componente | Revisão/estado |
|---|---|
| PokémonStadiumRecomp | `c99ed8e` (`main`) |
| disasm/ pret/pokestadium | `756f7e332ee3837ead17197276cebc071108e8c6` |
| recomp-ui | `4ed61d0dd826bb81f17d3b23e412b974114bf83f` |
| n64recomp.pin | `2b949c5c3f1c41dd76023e7626a6302a4a262a8a` |
| N64Recomp efetivamente checkout | `598ce20` antes do alinhamento; pin então obtido e colocado em HEAD `2b949c5` |
| N64ModernRuntime | `d4bf882` |
| RT64 | `821a867` |

O projeto não continha `baserom.z64`, `generated/` ou `lib/` no clone. Esses diretórios são ignorados ou provisionados separadamente. O projeto também não continha `n64recomp/`, `lib/N64ModernRuntime/` e `lib/rt64/` inicialmente; foram provisionados para a auditoria.

Observação: o `setup.sh` inicialmente criou `n64recomp/` no tip `598ce20`, divergindo do pin `2b949c5`. Foi necessário buscar o hash do pin explicitamente e fazer checkout. Em builds reproducíveis futuras, o setup deve validar e corrigir o checkout sem apenas avisar.

## 2. Fluxo completo de inicialização

O fluxo descrito por `src/main/main.cpp`, `recompui_launcher.cpp` e `register_overlays.cpp` é:

1. Inicializar a aplicação e registrar o perfil do jogo no `recomp`/`librecomp`.
2. Registrar overlays gerados, hooks RSP, tabelas de áudio e hardware de Transfer Pak.
3. Abrir o launcher Dear ImGui/SDL.
4. Resolver a ROM nesta ordem: argumento de linha de comando, `rom.cfg`, `baserom.z64` legado e seletor de arquivo Windows.
5. Validar a ROM pelo hash MD5 `ed1378bc12115f71209a77844965ba50`; a revisão US v1.0 é obrigatória.
6. Persistir a configuração em `launcher.cfg`, `rom.cfg` e arquivos de save próximos ao executável.
7. Criar o contexto RT64 e callbacks de renderer/audio.
8. Inicializar o runtime recompilado.
9. Iniciar um thread que chama `recomp::start_game()` após uma janela de inicialização para instalar o modo VI padrão.
10. Executar o loop de scheduling, VI, RSP, RDP/RT64 e entrega de áudio/entrada.

O aplicativo exige que o usuário forneça uma ROM. Não há ROM ou BIOS no repositório/clonado nem foi fornecida nesta auditoria.

## 3. Dependências externas

### N64Recomp

- Pin: `2b949c5c3f1c41dd76023e7626a6302a4a262a8a`.
- Responsável por gerar C estático a partir do ELF.
- Submódulos relevantes: ELFIO, fmt, rabbitizer, sljit/tcc relacionado, tomlplusplus.
- Requer ELF do pret, tabelas de relocação e `game.toml`.
- Reutilizável como lógica de recompilação, mas não é binário de PS4: precisa da toolchain C/C++, runtime e port da execução de overlays.

### N64ModernRuntime

- Companheiro em `lib/N64ModernRuntime`.
- Implementa `librecomp` e `ultramodern`.
- Inclui RDP/VI/AI/SP/PI/IPC emulado em software e interfaces de scheduler, threading, timer e renderer.
- Depende do submódulo `N64Recomp` e de miniz, o1heap e xxHash.
- Estado esperado pelo CMake do projeto como caminho local fixo: `lib/N64ModernRuntime`.

### RT64

- Companheiro em `lib/rt64`.
- HLE do RDP/RSP e backend RHI próprio.
- Backends presentes no checkout: Vulkan e D3D12; Metal existe em outra configuração do RT64, mas não faz parte do CMake atual PSR.
- Usa DXC, SPIR-V Cross, Vulkan Headers/MemoryAllocator, ImGui, hlslpp, Dear ImGui, zstd, stb e SDL.

### SDL

- Windows: SDL 2.30.3 obtido por `FetchContent`.
- RT64: SDL2 encontrado no sistema ou vendored Windows.
- recomp-ui: backend SDL2 + OpenGL3.
- Subsistemas usados: janela, eventos, joystick/gamepad, áudio, temporização e compatibilidade de entrada.

### Dear ImGui

- RT64 já fornece `imgui.cpp`, backends e debug inspector.
- recomp-ui reutiliza essa cópia do host via `RECOMP_UI_HOST_IMGUI`.
- Launcher usa SDL2, OpenGL3, fontes TTF/TGA e tinyfiledialogs.

### Auxiliares

- concurrentqueue e SlotMap são referenciados pelo CMake do projeto, mas não estavam presentes no checkout.
- zlib/zstd, miniz, xxHash, o1heap e outros são dependências vendored ou submódulos.

## 4. APIs de sistema utilizadas

As chamadas de sistema aparecem em várias camadas:

- `src/main/main.cpp`: Win32, `std::filesystem`, SDL, SDL_SYSWM, Windows debug/audio/COM APIs.
- `post_mortem.cpp` e `debug_server.cpp`: `windows.h`, Win32 SEH e sockets/threads.
- `audio_host_probe.cpp`: WASAPI, COM, MMDeviceEnumerator e threads.
- `input_bindings.cpp`: SDL joystick/gamecontroller.
- `recompui_launcher.cpp`: `std::filesystem`, SDL, tinyfiledialogs e OpenGL.
- `N64ModernRuntime/ultramodern`: timers, scheduling, threads, fila de mensagens, callback de renderer e áudio.
- `N64ModernRuntime/librecomp`: ROM, saves, FlashRAM, cart ROM/save, PI, SI/Joybus e overlays.
- RT64: SDL window, Vulkan/D3D12, X11 no Linux, Win32/DXGI no Windows.

## 5. Dependências gráficas

### Arquitetura RHI

RT64 possui uma interface abstrata em `src/rhi/rt64_render_interface.h` com buffers, texturas, descritores, fences, semáforos, pipeline, swapchain e command lists. Porém o projeto não possui um backend PS4 ou GNM e o CMake atual registra apenas:

- Vulkan em `src/vulkan/rt64_vulkan.cpp`;
- D3D12 em `src/d3d12/rt64_d3d12.cpp`;
- Metal em builds Apple separadas.

A configuração Linux do projeto ativa:

```cmake
set(RT64_SDL_WINDOW_VULKAN TRUE)
```

O RT64 usa shaders HLSL compilados para DXIL no Windows e SPIR-V no build Vulkan/Linux. O CMake também requer DXC, Vulkan Headers, Vulkan Memory Allocator e SDL2.

O PS4 não possui uma API Vulkan padrão equivalente disponível como substituta simples. Adicionar uma macro Vulkan não implementa:

- janela/swapchain PS4;
- criação de GPU buffers/texturas;
- command buffers;
- sincronização;
- apresentação;
- formatos, tiling e memory pools do console.

Portar RT64 exige um backend GNM/GNMX real ou outra API suportada pela SDK utilizada, além de compilação de shaders para o formato PS4 e integração do RenderInterface.

### Reutilização possível

O RDP HLE, interpretação de display lists, gerenciamento de workloads, texturas, framebuffers e grande parte da camada render podem ser reaproveitados se não tiverem acoplamento direto ao backend.

### Reescrita/adaptação necessária

É necessário implementar um `RenderDevice`, `RenderCommandQueue`, `RenderSwapChain`, recursos, pipelines, semáforos e fences específicos do PS4, além da apresentação. Os cabeçalhos de janela RT64 também precisam aceitar um handle equivalente ao ambiente PS4.

## 6. Dependências de áudio

O runtime entrega áudio por callbacks e atualmente possui duas vias no host:

- SDL audio como caminho padrão;
- WASAPI em `audio_host_probe.cpp` como diagnóstico/substituição experimental.

O projeto tem correções específicas de sincronização AI/RSP, virtualização de `AI_LEN`, warp de taxa e buffers. A implementação já observada envolve amostragem do N64, conversão, fila, threads e relação com `osAiGetLength`.

No PS4 será necessário mapear callback/estado do runtime para uma API real da SDK: inicialização, buffer circulante, 48 kHz ou conversão, canais, latência, sincronização e shutdown.

Não é suficiente apenas manter chamadas SDL: elas devem ser substituídas ou fornecidas por uma porta SDL PS4 verificada.

## 7. Dependências de controle

O projeto usa SDL2 Controller/Joystick e um sistema próprio de mapeamento N64 em `src/main/input_bindings.cpp`.

O mapeamento atual para PC documenta:

| N64 | PC |
|---|---|
| A/B | botões A/B |
| Start | Start |
| L/R | LB/RB |
| Z | LT/RT |
| D-Pad | D-Pad |
| Analógico | left stick |
| C-buttons | right stick |

O PS4 precisa mapear DualShock 4 para esse sistema sem depender de SDL convencional. Recomendada separação:

- `×`, `○`, `□`, `△`, L1/R1, L2/R2, Options;
- D-Pad;
- sticks esquerdo/direito;
- clique dos sticks e L3/R3, quando a SDK permitir, permanecem opcionais.

O N64 suporta até quatro portas; o sistema deve sustentar até quatro controles, sujeito às capacidades da SDK homebrew disponível.

## 8. Dependências de interface

O launcher recomp-ui é fortemente acoplado a:

- SDL2;
- `SDL_INIT_*`;
- janela SDL;
- eventos SDL;
- OpenGL3;
- Dear ImGui;
- tinyfiledialogs;
- sistema de arquivos;
- fontes/PNG/TGA locais.

O OpenGL deve ser considerado incompatível ou não comprovado no PS4 até confirmar suporte real na SDK/OpenOrbis. A alternativa viável é:

- manter a lógica e o modelo de dados do launcher;
- substituir a plataforma SDL/OpenGL por uma plataforma PS4;
- renderizar Dear ImGui por meio do mesmo backend GNM/GNMX ou por uma implementação 2D própria.

Não remover o launcher antes de confirmar a alternativa gráfica. A lógica de arquivo, cartucho GB, controle e persistência pode ser separada da janela.

## 9. Sistema de arquivos

Usos atuais:

- `std::filesystem` para localizar executável, diretório atual e caminho de configuração;
- `std::ifstream/std::ofstream` para ROM, saves, `rom.cfg`, `launcher.cfg`;
- seletores de arquivo Windows;
- assets próximos ao executável;
- saves Transfer Pak.

Em PS4:

- o usuário precisa de uma interface ou configuração pré-definida para selecionar sua ROM legal;
- caminhos devem apontar para diretórios permitidos pela SDK e privilégios do aplicativo;
- não há garantia de que `baserom.z64` no diretório de trabalho seja gravável;
- persistência deve usar a API aprovada de usuário/save data;
- o TITLE ID e package devem autorizar os caminhos usados.

## 10. Componentes incompatíveis ou não comprovados

| Componente | Estado | Risco |
|---|---|---|
| ELF Linux/Windows | Não é executável PS4 | Bloqueador |
| Toolchain PS4/OpenOrbis | Não verificada nesta fase | Bloqueador |
| FORMATO de SELF/PKG | Não verificado nesta fase | Bloqueador |
| RT64 Vulkan | Implementação Vulkan PC/Linux, não PS4 | Bloqueador gráfico |
| RT64 D3D12 | Exclusivo Windows | Incompatível |
| RT64 X11/Win32 | APIs de janela PC | Incompatível |
| SDL2 convencional | Sem porta PS4 confirmada | Não comprovado |
| SDL2 OpenGL | OpenGL do host | Não comprovado |
| WASAPI/WinMM/COM | Windows específico | Incompatível |
| Win32 file picker | Windows específico | Adaptar |
| Win32 debug/SEH | Windows específico | Adaptar |
| `-march=nehalem` | presume SSE4.2 em x86-64 | Pode ser incompatível com cobertura PS4; remover/adaptar após toolchain |
| FMT/ELFIO/rabbitizer | Compilação do recompiler, não runtime final | Revisar separadamente |
| Ares bridge | opcional, depende de submódulo específico | Fora da primeira port |
| TCC overlay/libtcc | possível nas versões pinadas do recompiler/runtime | Não comprovado em PS4 |
| Debug TCP | usa rede/threads/sockets do host | Adaptar ou desativar |
| ROM carregada em arquivo | necessário mecanismo legal próprio | Adaptar |
| tinyfiledialogs | Windows/Linux/SDL e diálogos nativos | Reescrever/substituir |

O pin `N64Recomp` ainda possui uma referência a submódulo Ares indisponível em clone normal nesta fase. A auditoria não considerou o Ares parte do caminho crítico.

## 11. Estimativa de dificuldade

| Componente | Dificuldade | Justificativa |
|---|---|---|
| Funções recompiladas N64 | Média/alta | C++/C portável em grande parte, mas pressupõe x86 e runtime de overlays |
| N64Recomp toolchain | Média | funciona na preparação; impacto no runtime deve ser separado da compilação |
| Librecomp/overlays | Alta | memória plana, fragmentos, self-modifying/recompilação, jal/jr e eviction |
| Ultramodern threads/timers | Alta | scheduler, áudio, sincronização e callbacks dependem do host |
| RT64 HLE não-gráfico | Média/alta | precisa preservar lógica RDP/RSP e corrigir sem Linux/Windows |
| RT64 RHI | Muito alta | maior risco; backend gráfico PS4 real necessário |
| Shaders RT64 | Alta | converter/dump/compilar DXIL/SPIR-V para o formato de shader PS4 |
| SDL | Alta | janela/eventos/controle/tempo/audio não podem ser presumidos |
| Launcher | Média/alta | lógica reutilizável, plataforma de janela/render e arquivos reescrever |
| DualShock 4 | Média | API real necessária; mapeamento é de baixo-médio risco |
| Áudio | Média/alta | API disponível + sincronização RSP/AI são críticas |
| Sistema de arquivos | Média | resolver paths/permissions/save data |
| Toolchain/SELF/PKG | Alta | metadados e formato dependem da SDK disponível |
| Teste no console real | Muito alta | sem evidência até executar hardware |

## Maior bloqueio técnico

O maior bloqueio é **RT64 com backend gráfico específico para PS4**. O projeto hoje possui HLE e RHI, mas não um backend GNM/GNMX e não possui evidência de Vulkan PS4, window handle PS4, shaders, apresentação ou alocação de GPU. A toolchain/SELF/PKG é o segundo bloqueio, mas é um problema posterior ao primeiro executável/linkagem.

O segundo bloqueio estrutural é a separação de N64ModernRuntime/ultramodern dos APIs Windows/Linux. As partes de lógica do N64 podem ser reutilizadas; threads, renderer callbacks, timers, áudio e sistema de arquivos exigem adapters verificados.

## O que pode ser reutilizado diretamente

- Código recompilado e `game.toml`;
- lógica de overlays em `librecomp`;
- lógica RDP/RSP/HLE de RT64;
- modelos de scheduling/mensagem na medida em que forem agnósticos;
- mapeamento de controles N64;
- lógica do launcher: perfis, cartuchos, slots, saves e configuração;
- Transfer Pak e emulação GB incorporada ao jogo;
- assets visuais e fontes que não dependam diretamente de SDL/OpenGL.

## O que precisa de adaptação

- CMake e seleção de plataforma;
- toolchain, linker, target triple, sysroot e geração de SELF;
- caminhos de ROM/save/config;
- threading/timers/scheduler;
- callbacks de áudio;
- callbacks de renderer;
- sistema de entrada DualShock 4;
- ciclo de vida da janela/apresentação;
- debug/logging.

## O que precisa ser reescrito

- backend gráfico RT64 RHI para GNM/GNMX ou API gráfica disponível;
- compilação e embedding de shaders PS4;
- apresentação/swapchain PS4;
- plataforma SDL/windowing ou substituto de plataforma;
- launcher renderer/tinyfiledialogs;
- WASAPI/Win32/COM/MMDevice;
- file picker Windows;
- empacotamento PKG.

## Primeira implementação viável

1. Confirmar uma toolchain OpenOrbis/SDK existente e documentar suas bibliotecas, headers, target triple e geração SELF/PKG.
2. Criar apenas um mínimo C/C++ x86-64 ELF-to-SELF PS4 ligado às bibliotecas da SDK.
3. Separar CMake por `PSR_PLATFORM`, mantendo o PC intacto.
4. Portar primeiro `ultramodern`/`librecomp` independentemente do jogo completo, substituindo somente sistema de arquivos, threads, timers e logs necessários.
5. Compilar `RecompiledFuncs` sem a renderização completa.
6. Implementar um backend gráfico mínimo para a SDK PS4 antes de portar o backend RT64 completo.
7. Só então integrar RT64 HLE ao backend mínimo e portar/validar audio e controle.
8. Preservar o launcher por último como módulo separado, ou adotar uma UI 2D específica PS4 depois que o renderer esteja validado.
