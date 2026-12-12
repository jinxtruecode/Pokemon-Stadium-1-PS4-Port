# Fase 3 — Estratégia CMake PS4

## Estado atual

O CMake raiz não tem `PSR_PLATFORM`. Configura C/C++17/20 e adiciona
incondicionalmente RT64, N64ModernRuntime, `RecompiledFuncs` e o runner. O
runtime liga a `librecomp`, `ultramodern`, `rt64` e `ares_bridge`. Em seguida
`recomp-ui` injeta SDL2, backend ImGui/OpenGL3 e staging de assets.

Pontos que impedem tratar a toolchain da Fase 2 como configuração do jogo:

- `set(RT64_SDL_WINDOW_VULKAN TRUE)` seleciona a janela SDL/Vulkan Linux, não
  uma plataforma PS4.
- RT64 sempre gera fontes HLSL em SPIR-V, e em Windows também DXIL; DXIL/SPIR-V
  são formatos de desktop, não código shader GNM.
- `recomp-ui` chama `find_package(OpenGL REQUIRED)` fora de Windows e injeta
  `launcher_platform_sdl2.c`, ImGui SDL2/OpenGL3 e tinyfiledialogs.
- A ligação de SDL2, `opengl32`, WinMM, DbgHelp, COMDLG32, OLE32, AVRT e
  `dxcompiler.dll` é condicionada a Windows em partes do CMake raiz; a
  integração do launcher ainda exige OpenGL no caminho não-Windows.
- `-march=nehalem` é aplicado incondicionalmente ao runner e presume extensões
  SSE específicas. A baseline de CPU/documentação do target PS4 precisa ser
  validada, não herdada do host PC.
- `-fno-strict-aliasing` e C++20 são opções não específicas do Windows. `-fms-extensions`
  depende do Clang target. Flags MSVC, CRT estático `/MT`, PDB/`/Z7`,
  `/SUBSYSTEM:WINDOWS` e `/ENTRY:mainCRTStartup` devem permanecer restritos a
  Windows, como intenção atual do CMake.
- A opção `PSR_NO_CONSOLE` é uma semântica de janela Windows, não equivalente a
  saída de console PS4.
- O target também inclui Ares, ferramentas/debug e dependências cujo valor para
  o primeiro executável de console precisa ser separado do runtime necessário.

Há ainda um risco de baseline desktop que deve ser tratado antes de prometer
preservação de Linux: `src/main/main.cpp`, `src/main/debug_server.cpp` e
`src/main/post_mortem.cpp` incluem headers Win32/Winsock fora de uma guarda
visível no início dos arquivos. Alguns usos são condicionais, mas os includes
por si só impedem builds sem esses headers. `threads.cpp` só implementa nomes
nativos para `_WIN32`, `__linux__` e `__APPLE__`, sem ramo PS4. A fase de
implementação deve primeiro validar o build Windows/Linux de referência e
isolar esses includes/call sites sem alterar a semântica host.

O teste isolado em [`ps4_test/`](../ps4_test/) é atualmente a única integração
CMake PS4 validada. A toolchain usa `x86_64-pc-freebsd12-elf`, sysroot
OpenOrbis, `link.x` e `ld.lld`; não muda a configuração raiz.

## Design incremental

1. Introduzir `PSR_PLATFORM` como cache string validada (`WINDOWS`, `LINUX`,
   `PS4`) após configurar a toolchain do target. Para preservar compatibilidade,
   o valor default deve selecionar o OS host atual: Windows em `WIN32`, Linux
   em `CMAKE_SYSTEM_NAME=Linux`. Isso preserva a seleção de fontes pretendida,
   mas não afirma que os includes Win32 observados permitam compilar Linux no
   estado atual. Valor inválido deve ser erro fatal.
2. Manter a seleção do compilador independente: para PS4, usar o
   `ps4-toolchain.cmake` validado antes de `project()`; validar target, sysroot
   e linker script em vez de inferir PS4 apenas pelo host Linux.
3. Condicionar fontes/alvos por feature real, não apenas por nomes de OS:
   - common runtime e C recompilado quando comprovadamente portáveis;
   - fontes host-only de UI, debug, `audio_host_probe`, D3D12 e Ares oracle fora
     do primeiro target PS4;
   - futura plataforma PS4 compilada apenas quando adaptadores nativos reais
     forem adicionados;
   - RT64 PS4 bloqueado até RHI/backend/shader pipeline reais existirem.
4. Manter os blocos desktop e links atuais intactos no primeiro passo. Nunca
   reutilizar alvos `SDL2::SDL2`, OpenGL, Vulkan, X11, DXGI ou D3D12 na seleção
   PS4 por conveniência.
5. Separar ferramenta host de ferramenta target. `create-fself`, `create-gp4`
   e PkgTool são executáveis host/build; não podem ser linkados ao runner.
   `libSce*` e sysroot OpenOrbis são dependências de target.
6. Adicionar validações de configure para proibir libs/frameworks de desktop
   em `PSR_PLATFORM=PS4`; manter CTest/probes no subprojeto isolado até o jogo
   e runtime construírem de verdade.

Esboço para a fase de implementação (não aplicado nesta fase):

```cmake
set(PSR_PLATFORM "" CACHE STRING "Target platform: WINDOWS, LINUX, or PS4")
set_property(CACHE PSR_PLATFORM PROPERTY STRINGS WINDOWS LINUX PS4)

# Determine the backward-compatible host default, normalize and validate.
# For PS4, require the OpenOrbis toolchain file before add_subdirectory().
# Select source groups and native libraries only after each adapter exists.
```

Não adicionei esse seletor ao CMake raiz: hoje ele deixaria o usuário escolher
PS4 para depois tentar compilar includes Win32/SDL/OpenGL e fontes RT64 sem
backend. Nesta fase a arquitetura fica documentada sem prejudicar targets
desktop.

## Matriz de componentes

| Dependência | Windows | Linux | PS4 design |
|---|---|---|---|
| C recompilado/runtime guest | manter | manter | incluir após validar intrinsics, alocação e runtime |
| `ultramodern`/`librecomp` | C++20 + host | C++20 + host | preservar lógica; adaptar filesystem, Win32 debug, sleep e event loop |
| SDL2 | DLL/fetch e runtime | pacote de sistema + runtime | não presumir; APIs nativas requerem implementação |
| RT64 D3D12 | fonte/link D3D12, DXGI, DXC | — | não incluir |
| RT64 Vulkan | não via default atual | SDL/Vulkan, SPIR-V | não incluir; SDK instalado não fornece Vulkan PS4 |
| `recomp-ui` | SDL2/OpenGL3/tinyfiledialogs | SDL2/OpenGL/tinyfiledialogs | não incluir intacto; launcher requer superfície/render/input/files |
| WASAPI, COM, WinMM, DbgHelp | host/diagnóstico | — | excluir/condicionar |
| X11/Xrandr | — | apenas caminho RT64 sem SDL Vulkan | excluir |
| SCE Pad/AudioOut/VideoOut/GnmDriver | — | — | usar apenas em adaptadores reais e testados |
| `-march=nehalem` | build atual | build atual | remover/substituir por flags justificadas pelo target |
| Geração SELF/PKG | tools host | tools host | executar em build host após ELF target; pacote final fora desta fase |

## Sequência recomendada

Primeiro adicionar compilações condicionais e adaptadores de filesystem/input/
audio/lifecycle com testes unitários de lógica comum. Depois compilar/linkar
runtime sem runner gráfico para validar dependências transitivas. Só quando
existir caminho gráfico real devem ser ativados o runner e o empacotamento do
jogo. A estratégia não solicita nem faz alteração em pins ou submódulos.
