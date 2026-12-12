# Fase 3 — Arquitetura de portabilidade para PS4

## Decisão

Manter o runner Windows/Linux, o código recompilado, `librecomp`,
`ultramodern` e RT64 nos locais atuais. A primeira port deve adicionar
adaptadores de plataforma em torno dos pontos de extensão já existentes, não
reorganizar o repositório nem criar um framework genérico de serviços.

Esta fase define a arquitetura e valida que o SDK permite compilar e ligar
algumas APIs nativas. Não adiciona adaptadores executáveis do jogo, altera o
CMake raiz, implementa SDL para PS4 ou cria um backend gráfico.

## Pontos de extensão existentes

`ultramodern` já expõe contratos concretos para:

- **Renderer:** `renderer::callbacks_t` fabrica um `RendererContext`; este
  recebe tarefas RDP, atualiza a tela e oferece shutdown, dimensões derivadas
  e opções de renderização. O tipo `WindowHandle`, porém, só tem ramos Win32,
  SDL/Linux/Android e Apple.
- **Entrada:** `input::callbacks_t` já fornece polling, estado dos quatro
  controles N64, rumble e identificação de dispositivo. É um bom seam para
  mapear `scePadReadState` para o formato N64, sem expor tipos da SCE ao
  runtime comum.
- **Áudio:** `audio_callbacks_t` já separa envio de samples, frequência e
  nível restante do buffer. O runner atual implementa o lado host com SDL.
- **Threads/eventos/erros:** há callbacks separados, mas a criação de threads,
  relógio, espera, sincronização e muitas rotinas do scheduler ainda usam
  diretamente `std::thread`, mutexes, condition variables, semáforos,
  `std::chrono` e `sleep`.
- **Launcher:** `recomp-ui` tem `LauncherPlatform`, mas a sua implementação
  disponível (`launcher_platform_sdl2.c`) cria janela/contexto OpenGL e chama
  SDL. É uma abstração existente para SDL2/SDL3, não uma implementação
  independente de plataforma adequada ao PS4.
- **RT64:** há uma RHI abstrata para GPU, mas as implementações fornecidas são
  Vulkan/D3D12 (e Metal em builds Apple); não há backend PS4.

Consequência: reutilizar os callbacks de entrada, áudio e renderer; não criar
interfaces duplicadas que apenas renomeiem esses contratos. A integração
principal que ainda falta é um adaptador de janela/superfície, pois o runner e
o `WindowHandle` assumem SDL/handle de desktop.

## Interfaces-alvo

Estas são fronteiras de responsabilidade, não novas classes que devam ser
implementadas como stubs nesta fase:

| Fronteira | Contrato necessário | Base recomendada |
|---|---|---|
| Ciclo de vida/sistema | inicializar serviços necessários uma vez, fornecer identificação/capacidades e encerrar em ordem; propagar falhas | composição no runner; encapsular inicialização de UserService/SaveData/Pad/AudioOut quando requerida |
| Recursos e armazenamento | abrir recursos do aplicativo como somente leitura; definir separadamente armazenamento mutável de configuração, saves e Transfer Pak; enumerar arquivos apenas quando a UI realmente exigir | caminhos explícitos por tipo de recurso; manter `std::filesystem`/streams para desktop; no PS4 mapear para caminhos autorizados e SaveData conforme permissões reais |
| Threads/sincronização | manter semântica de join, detach, mutex, condition variable, semaphore e fila; separar scheduler guest de nome/prioridade da thread nativa | manter primitivas C++ padrão onde suportadas; isolar somente operações nativas ainda Win32 ou prioridades/nome |
| Tempo | relógio monotônico e sleep com unidade/resolução explícita, usados pelo scheduler e timers | `steady_clock` como noção interna; adaptação para monotonicidade/espera do target onde necessário |
| Entrada | polling, snapshot de buttons/stick, conexão e rumble | implementar o callback já existente com `scePad*`, preservando o mapa N64 comum |
| Áudio | inicializar/fechar a saída, taxa/canais/formato, envio de buffer e nível restante; explicitar ownership e comportamento de bloqueio | implementar o callback de áudio existente com `sceAudioOut*`, após validar a API e a cadência em console |
| Superfície/present | criar a superfície, consultar dimensões/estado e coordenar o frame/present | fornecer um handle/contexto nativo para a RHI; manter apresentação fora da lógica HLE/RDP e não confundi-la com criação de GPU resources |
| Renderização | dispositivo, recursos, shaders, command lists, sincronização e swapchain | implementar `RT64::RenderInterface`/RHI separadamente; não inserir GNM no contrato de áudio/entrada/sistema |

O ciclo de vida deve manter a ordem observada hoje: iniciar serviços e callbacks,
preparar renderer/runtime, iniciar scheduler e jogo; no encerramento, pedir quit,
persistir/join dos saves e threads que precisam terminar, desligar áudio e
renderer e, por fim, liberar serviços nativos. Detalhes de inicialização e
permissões PS4 ainda precisam de validação em hardware.

## Organização proposta, sem mover arquivos nesta fase

```text
src/
  main/                       # runner e composição atuais
  platform/
    common/                   # somente regras realmente comuns (mapeamentos,
                              # contratos de recursos e utilitários sem OS)
    desktop/                  # manter integração Windows/Linux existente;
                              # migração incremental, sem duplicar o runner
    ps4/
      lifecycle/              # inicialização/encerramento e capabilities
      storage/                # app resources, SaveData e paths aprovados
      input/                  # adaptador do callback N64 para ScePad
      audio/                  # adaptador audio_callbacks_t para SceAudioOut
      display/                # janela/superfície/present nativos
  graphics/
    ps4/                      # futuro backend RT64; não implementado
generated/                    # C recompilado atual, não mover
lib/N64ModernRuntime/         # runtime externo atual, não mover nesta fase
lib/rt64/                     # renderer/HLE externo atual, não mover
assets/                       # assets do jogo/launcher
ps4_test/                     # probes isolados de toolchain e SDK
```

`common/threading` não é proposto por padrão: as primitivas de alto nível já
são C++ padrão. Só extrair uma interface depois de comprovar a necessidade de
semântica não atendida no PS4. Similarmente, o filesystem deve começar por
resolver a diferença entre assets de pacote e dados mutáveis, não por espelhar
cada chamada de `std::filesystem`.

## Seleção CMake e proteção do host

A configuração futura deve expor `PSR_PLATFORM=WINDOWS|LINUX|PS4`, preservando
WINDOWS/LINUX como comportamento atual e escolhendo PS4 somente com a toolchain
da Fase 2. A seleção não deve se limitar a definir uma macro: ela precisa
selecionar fontes, bibliotecas e passos de build incompatíveis.

Não foi adicionada ainda uma opção `PSR_PLATFORM=PS4` ao CMake raiz: as fontes
atuais não são compiláveis como runner PS4, a UI exige SDL/OpenGL e RT64 não tem
backend PS4. Oferecer um seletor que pareça funcional antes de eliminar essas
dependências seria enganoso. A estratégia detalhada está em
[PS4_CMAKE_DESIGN.md](./PS4_CMAKE_DESIGN.md).

## Teste isolado nesta fase

[`ps4_test/src/platform_probe.cpp`](../ps4_test/src/platform_probe.cpp) compila
e linka chamadas POSIX de arquivos, relógio monotônico e pthread, e referências
às APIs/import libraries reais de Pad, AudioOut, VideoOut e GnmDriver do sysroot.
O ELF, OELF e SELF foram gerados pelo target `ps4_self`. O probe não inicializa
nem exercita áudio, controle, display ou GPU; não foi executado em PS4. Portanto,
ele valida apenas disponibilidade de headers/imports e linkedição, não a
funcionalidade dos serviços nem os contratos finais da aplicação.

## Bloqueios para a próxima etapa

1. Decidir a rota gráfica usando uma implementação de GNM/GNMX funcional e
   compatível; os arquivos presentes no sysroot não demonstram isso.
2. Isolar/remover do build PS4 as inclusões Win32 e a depuração de host no
   runner/runtime.
3. Decidir UX de seleção da ROM e diretórios de leitura/escrita permitidos.
4. Validar `scePad`, `sceAudioOut`, storage, serviços, thread/scheduler e
   apresentação em console.
5. Só então introduzir a seleção CMake e adaptadores reais, preservando builds
   Windows/Linux em CI.
