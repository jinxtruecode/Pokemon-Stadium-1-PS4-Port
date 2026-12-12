# Fase 3 — Inventário de dependências de plataforma

Este inventário cobre dependências diretas encontradas no runner e nos módulos
de execução de N64ModernRuntime. Os alvos N64Recomp e utilitários relacionados
que são ferramentas de geração/build são tratados como dependências de
compilação, não como APIs de runtime do jogo. C++ padrão (`std::vector`,
`std::unique_ptr`, `std::atomic`, alocadores e streams) foi agrupado por
subsistema para evitar listar toda ocorrência de biblioteca padrão como uma
integração separada.

## Runner, UI e integrações do jogo

| Local / função ou subsistema | Dependência e motivo | Classe | Reutilização / alternativa PS4 |
|---|---|---|---|
| [`src/main/main.cpp`](../src/main/main.cpp), `exe_dir`, criação de janela, callbacks e `main` | Inclui `windows.h`, `commdlg.h`, `dbghelp.h`; `GetModuleFileNameA`, APIs de crash/dialog; SDL2/SysWM para janela, eventos, áudio, controller e timer | Win32: compilação/diagnóstico; SDL: runtime | Os includes Win32 não estão guardados no início do TU e impedem compilação em targets sem esses headers. Isolar chamadas Win32; PS4 precisa de resolução de caminho permitida e superfície nativa. SDL convencional não está comprovado no SDK instalado. |
| [`src/main/main.cpp`](../src/main/main.cpp), `create_gfx`, `create_window`, `update_gfx`, `poll_inputs`, rotina de áudio | `SDL_InitSubSystem`, `SDL_CreateWindow`, `SDL_PollEvent`, `SDL_GameController*`, `SDL_OpenAudioDevice`, `SDL_QueueAudio`, `SDL_AudioCVT`, `SDL_GetPerformanceCounter` | runtime | Modelo de callbacks e mapeamento N64 reutilizáveis; backend SDL PC é dependência, não solução PS4. Adaptar input e áudio aos callbacks existentes e criar superfície separadamente. |
| [`src/main/input_bindings.cpp`](../src/main/input_bindings.cpp), avaliação e edição de mapeamentos | `SDL_GameController*`, `SDL_Joystick*`, eventos, scancode names; `std::filesystem`/fstream para `input.cfg`; mutex | runtime e persistência | Lógica de mapeamento N64 é reutilizável; substituir aquisição/eventos SDL por polling de `scePad`, mantendo persistência em armazenamento permitido. |
| [`src/main/recompui_launcher.cpp`](../src/main/recompui_launcher.cpp), leitura/escrita de configurações e launcher | `std::filesystem`/fstream, SDL audio/device/input, C ABI `recomp_launcher_run_window` | runtime | Config/profile e modelo podem ser reutilizados; a janela efetiva é fornecida pelo módulo `recomp-ui` SDL/OpenGL, não por interface agnóstica. |
| [`recomp-ui/src/common/launcher_platform.h`](../recomp-ui/src/common/launcher_platform.h) e `launcher_platform_sdl2.c` | SDL2 + contexto OpenGL 3.3, janela, metrics, present, fechamento | runtime/build | É um contrato de plataforma existente, mas o único backend usado aqui é SDL/GL. Requer backend PS4 próprio ou substituição do launcher; não é uma porta pronta. |
| [`src/main/audio_host_probe.cpp`](../src/main/audio_host_probe.cpp) | WASAPI, COM (`CoInitializeEx`, `CoCreateInstance`), MMDevice, `IAudioClient`, loopback, threads e eventos Win32 | diagnóstico opcional de host; sob `_WIN32` | Não faz parte do mecanismo comum necessário para gerar PCM. Excluir do target PS4; manter o bridge comum de samples e substituir apenas o host de áudio se necessário. |
| [`src/main/recomp_audio_debug.h`](../src/main/recomp_audio_debug.h), gravação de taps e tempo de diagnóstico | `QueryPerformanceCounter` em ramo Windows e escrita de WAV por `fopen/fwrite` | diagnóstico | Não é requisito de execução do jogo. Desativar/condicionar captura de host no build PS4; APIs padrão de arquivo permanecem sujeitas a paths autorizados. |
| [`src/main/post_mortem.cpp`](../src/main/post_mortem.cpp), filtro de crash e dump | Inclui `windows.h`, `dbghelp.h`, `tlhelp32.h`; Win32 context/thread enumeration, DbgHelp (`StackWalk64`/symbols), `FILE*`, mutex e relógio | diagnóstico/runtime de saída | Headers host no TU; serialização/diagnóstico em arquivo é reaproveitável; stack walk e filtro SEH são Windows-only. Substituir por diagnóstico compatível ou compilar fora do target PS4. |
| [`src/main/debug_server.cpp`](../src/main/debug_server.cpp), servidor JSON TCP e captura de threads | Includes Winsock/`windows.h`/DbgHelp/Toolhelp, `std::thread`, mutex, sockets e arquivos | diagnóstico runtime | Headers host no TU; ferramenta opcional, não dependência de jogo. Excluir no primeiro target PS4 ou portar sockets/debug separadamente; isolar headers também para qualquer target sem Winsock/Win32. |
| [`src/main/ares_worker.cpp`](../src/main/ares_worker.cpp) | `std::thread`, mutex/condition variable para manter oracle Ares em thread própria | diagnóstico/opcional | Ares não é caminho crítico do jogo; target console pode omitir o oracle quando a opção correspondente estiver desligada. |
| [`src/main/transfer_pak.cpp`](../src/main/transfer_pak.cpp) | `std::filesystem`, streams, leitura de ROM GB e escrita de save `.sav` | runtime, condicional ao recurso Transfer Pak | Lógica de protocolo pode ser reutilizada; path de ROM/save exige um fluxo de acesso legal e armazenamento permitido no console. |
| [`src/main/aspmain_replay.cpp`](../src/main/aspmain_replay.cpp), `rsp_aspmain_hook.cpp`, `aspmain_refint.cpp` e `post_mortem.cpp` | `FILE*`, streams, `malloc/free`, dumps de RDRAM/DMEM, replay e traces | diagnóstico/desenvolvimento | Não é requisito do renderer nem de gameplay normal; compilar por opção ou direcionar a armazenamento de diagnóstico validado. |
| [`CMakeLists.txt`](../CMakeLists.txt) | `RecompiledFuncs`, `librecomp`, `ultramodern`, `rt64`, `ares_bridge`, recomp-ui, ImGui/SDL/OpenGL; `-march=nehalem`, `-fms-extensions`, `NOMINMAX` | build/ligação | Código recompilado e várias libs C++ podem ser reutilizados após validação; fontes, toolchain, libs gráficas, CPU flags e glue precisam ser condicionais por plataforma. Detalhes em [PS4_CMAKE_DESIGN.md](./PS4_CMAKE_DESIGN.md). |

## N64ModernRuntime

| Arquivo/subsistema | Uso direto encontrado | Classe | Reutilização / alternativa PS4 |
|---|---|---|---|
| `ultramodern/src/events.cpp`, `threads.cpp`, `timer.cpp`, `mesgqueue.cpp`, `threadqueue.cpp`, `scheduler_tick.cpp` | Threads C++, atomics, mutexes, condition variables/semafóros, filas, `std::chrono` e sleeps para scheduler, VI/RSP/RDP/AI e temporizadores | runtime | Semântica do scheduler guest é central e deve ser preservada. Primitivas padrão podem ser reaproveitadas se a libc++/pthreads no target satisfizerem comportamento/limites; não trocar o scheduler por um stub. |
| `ultramodern/src/threads.cpp` e `task_win32.cpp` | `SetThreadDescription`/prioridade por Win32; `prctl` em Linux; shim `sleep()` via Win32 `Sleep` | runtime opcional/plataforma | A rotina de nomes/prioridade precisa de ramo PS4 ou fallback C++ neutro; `task_win32.cpp` só define implementação sob `_WIN32`, mas está listado no target CMake. |
| `ultramodern/src/timer.cpp` | `high_resolution_clock` para ticks N64 e `Sleep` direto em Windows; `std::this_thread::sleep_for/until` nos demais | runtime | Retain conversão de ticks N64 e o relógio monotônico; validar `high_resolution_clock` e sleeps no PS4 e preferir explicitamente base monotônica. |
| `ultramodern/src/audio.cpp` | Callbacks `queue_samples`, `get_frames_remaining`, `set_frequency`; mutex/chrono e filas; serialização de diagnóstico | runtime | Adaptador host separável já existe. SceAudioOut deve fornecer buffer/estado reais; não substituir o callback do runtime nem assumir que chamar `SDL` é suficiente. |
| `ultramodern/include/ultramodern/input.hpp` e `src/input.cpp` | Callback de polling, leitura de botões/stick, rumble e conexão por porta N64 | runtime/contrato | Interface reutilizável existente; falta implementação nativa PS4. |
| `ultramodern/include/ultramodern/renderer_context.hpp`, `src/renderer_context.cpp`, `src/events.cpp` | callbacks criam `RendererContext`; `WindowHandle` tem ramos Win32, SDL/Linux/Android e Apple; eventos passam handle ao thread gráfico | runtime/contrato | Reutilizar callback e contrato de renderer; adicionar uma representação de handle/superfície PS4 só junto do backend real, não converter window handle em stub. |
| `librecomp/src/pi.cpp`, saves e ROM DMA | `std::filesystem`, streams, diretórios, thread de persistência; `windows.h`/DbgHelp apenas para backtrace de diagnóstico | runtime mais diagnóstico Windows | DMA/semântica de save reutilizáveis. Paths de save devem ser resolvidos por armazenamento PS4 permitido; backtrace Windows não deve bloquear compilação do runtime. |
| `librecomp/src/files.cpp`, `recomp.cpp`, `mods.cpp`, `mod_manifest.cpp` | streams, filesystem, backup/copy/remove, leitura de ROM/mods; `LoadLibraryExW`/`VirtualProtect` vs `dlopen`/`mmap`; `_wfopen_s` no Windows | runtime e recursos de mod | ROM/config/save permanecem necessários. Mods com código dinâmico e patch de funções são independentes da inicialização básica e devem ser condicionais/omitidos se o PS4 não suportar a mesma capacidade autorizada. |
| `librecomp/src/gbcart.cpp`, `sp.cpp`, `rsp.cpp`, `overlays.cpp` | arquivos de ROM/save, dumps de RAM e diretórios de diagnóstico; `std::vector`, alocação dinâmica e heap de RDRAM | runtime + diagnósticos | A lógica de cart/overlays pode ser reaproveitada, mas seus caminhos devem ser explícitos. Alocação do runtime/guest e memória GPU têm políticas diferentes; não substituir alocadores globalmente. |
| `librecomp/src/mod_manifest.cpp` | `_wfopen_s` em Windows e `fopen` nos outros targets para abrir ZIP | runtime de mods | Portabilidade já é condicional; manter e testar `std::filesystem::path::value_type`/codificação para PS4. |
| CMake `ultramodern`/`librecomp` | C++20; arquivos de `ultramodern`/`librecomp`; third-party concurrentqueue, miniz, o1heap e alvo N64Recomp | build | Validação de cada biblioteca/feature é necessária. N64Recomp ferramentas e dependências de gerador não devem ser confundidas com APIs de runtime; evitar compilar ferramentas host no target PS4. |

## APIs PS4 observadas no sysroot v0.5.4

Foram encontrados headers/import libraries, sem usar wrappers de outra
plataforma:

| Área | Headers/imports observados | O que isso prova — e o que não prova |
|---|---|---|
| Controle | `include/orbis/Pad.h`, `_types/pad.h`, `lib/libScePad.so`; declara `scePadInit/Open/ReadState/Close/SetVibration` | A API está declarada e o import pode ser linkado; o probe de fase 3 confirma compilação/ligação, não conexão ou polling em console. |
| Áudio | `include/orbis/AudioOut.h`, `_types/audio_out.h`, `lib/libSceAudioOut.so`; declara `sceAudioOutInit/Open/Output/Close` | Header/import disponível; formato, buffers, timing e permissões não foram validados em hardware. |
| Display/GPU | `include/orbis/VideoOut.h`, `lib/libSceVideoOut.so`; `include/orbis/GnmDriver.h`, `_types/gnm.h`, `lib/libSceGnmDriver.so` e libs GNM auxiliares | Há headers/imports SCE e símbolos GNM; muitos protótipos do header são marcados como comentário vazio, e isso não constitui SDK de desenvolvimento GNM/GNMX completo nem backend compatível com RT64. |
| Armazenamento/usuário | `include/orbis/SaveData.h`, `UserService.h`, `libSceSaveData.so`, `libSceUserService.so` | APIs são declaradas no pacote; política de montagem, privilégios, caminhos e fluxo UX precisam de validação de app/console. |
| POSIX/C++ | `pthread.h`, `time.h`, `dirent.h`, `fcntl.h`, C++ libc++ headers, `libpthread.a`, `librt.a`, libc/libc++ | Os cabeçalhos e as referências do probe compilam/linkam. Isso não certifica comportamento/limites de todas as operações no runtime. |
| Gráficos alternativos | Headers EGL/GLES2 e `libScePigletv2VSH.so` presentes; nenhum Vulkan loader/driver ou shader compiler PS4 identificado no sysroot instalado | A presença de cabeçalhos não garante contexto/display funcional; não há prova de Vulkan em PS4 nem de que Piglet seja caminho compatível com RT64. |

## Dependências de build vs execução

- **Host/build:** CMake, Ninja, Clang/Clang++, LLD, llvm-ar/ranlib e `create-fself`
  executam no Linux host; a toolchain injeta target/sysroot PS4. N64Recomp gera C
  estático e é uma ferramenta, não a camada de apresentação do executável.
- **Ligação/runtime:** libc/libc++/kernel e imports `libSce*` vêm do sysroot; o
  ELF/SELF não pode depender de `libSDL2`, OpenGL Linux, X11, Vulkan host,
  WASAPI, COM ou DLLs Windows.
- **Conteúdo empacotado:** ROM do usuário, saves e arquivos de configuração são
  conteúdo/runtime e exigem decisão explícita de acesso/permissões; não são
  dependências de compilação.
- **Diagnóstico:** Ares oracle, TCP debug server, minidumps, WAV probes e dumps
  não são requisito de uma build mínima; removê-los do target console por
  seleção explícita é preferível a simular suas APIs.
