# Comparacao estatica: patches Conker-PS4 e componentes locais

Data: 2026-11-21

## Estado local preservado

O repositorio principal esta no commit `d2029c67bc1282e8feef93a42b6036de8b68defd`
(`Add PS4 platform services tests and related build scripts`). O estado
principal reporta o submodulo `disasm` modificado; ele nao foi tocado.

O checkout independente `lib/N64ModernRuntime` tambem ja estava sujo, com
arquivos modificados e novos adaptadores PS4 em `librecomp/` e `ultramodern/`,
alem de submodulos/dependencias locais modificados. Esse estado foi preservado.
Os componentes locais inspecionados estao nas revisoes:

| Componente local | Revisao |
|---|---|
| N64Recomp | `2b949c5c3f1c41dd76023e7626a6302a4a262a8a` |
| N64ModernRuntime | `d4bf8828514c567df42ff049e1e90505bdcdb734` |
| RT64 | `821a8676963a1b486ca693ebaf8dd606f6c31c64` |
| recomp-ui | `4ed61d0dd826bb81f17d3b23e412b974114bf83f` |

## Bases dos patches Conker

Conker-PS4 foi inspecionado no commit
`661f3aac8ace230e605a7529c4d225dc522d9f90`. Seu arquivo `patches/BASE.txt`
registra bases diferentes das revisoes locais:

| Dependencia no Conker | Base registrada |
|---|---|
| N64Recomp | `ffb39cdad1da5de07eaaa48bd1db4a89a7986771` |
| N64ModernRuntime | `cdf5abbd5026fef5c364c676e4667c45e42b6863` |
| RT64 | `43373749dac9bbc1b653e6a02aed40a9e1783bed` |
| plume | `d890ac8` |
| RecompFrontend | `b1a1477c6556aeb7ed45defbfb5924f721efebc1` |
| SDL2 | `release-2.32.10` |
| FreeType | `VER-2-13-3` |

As referencias de RecompFrontend e recomp-ui identificam projetos distintos;
nao sao substitutos diretos.

## Superficie dos patches e verificacao de aplicabilidade

| Patch Conker | Alteracoes declaradas | Resultado da comparacao |
|---|---:|---|
| `rt64-ps4.patch` | 9 arquivos; 143 adicoes, 10 remocoes | `git apply --check` falha em `CMakeLists.txt`, `src/hle/rt64_present_queue.cpp` e `src/hle/rt64_workload_queue.cpp` na revisao local. |
| `n64modernruntime-ps4.patch` | 5 arquivos; 75 adicoes, 2 remocoes | `git apply --check` falha nos contextos de `librecomp/src/recomp.cpp`, `renderer_context.hpp`, `events.cpp`, `save_states.cpp` (arquivo ausente) e `threads.cpp`. O checkout local ja tem alteracoes PS4 preexistentes. |
| `recompfrontend-ps4.patch` | 8 arquivos; 23 adicoes, 5 remocoes | Aplica-se a RecompFrontend/recompui, nao ao recomp-ui local. |
| `plume-ps4.patch` | 3 arquivos; 168 adicoes, 3 remocoes | Modifica uma dependencia/fork Plume; nao e uma alteracao isolada de RT64. |
| `sdl2-ps4.patch` | 6 arquivos; 136 adicoes, 2 remocoes | Acrescenta audio PS4 e ajustes SDL; a base Conker e SDL2 2.32.10. O projeto local usa SDL2 2.30.3 no caminho Windows e SDL2 do sistema em Linux. |
| `cbfd-ps4.patch` | 6 arquivos; 110 adicoes, 2 remocoes | Inclui frontend, saves e codigo especifico de Conker; nao e aplicavel ao Pokemon Stadium. |
| `sljit-ps4.patch` | 1 arquivo; 1 linha alterada | Ajuste pontual dependente de base, nao avaliado como patch de renderer. |

Os dois `git apply --check` foram apenas verificacoes sem escrita. Nenhum patch
foi aplicado.

## Diferencas arquiteturais relevantes

- O CMake raiz local seleciona C++20 para o projeto, configura RT64 como
  subdiretorio e ativa `RT64_SDL_WINDOW_VULKAN` para o caminho Linux. O proprio
  RT64 declara C++17 e implementa backends desktop Vulkan/D3D12/Metal; a busca
  nas fontes e no CMake nao encontrou backend PS4/GNM.
- O `N64ModernRuntime` local ja possui uma camada de plataforma PS4 preexistente
  para audio, filesystem, input, system e SaveData. Isso nao equivale a uma
  winsys RADV nem a um backend GNM no RT64.
- O Conker modifica filas de apresentacao/workload, criacao de threads,
  caminhos, frontend e SDL, e adiciona uma WSI VideoOut. Nao e apenas uma
  alteracao de target CMake.
- A toolchain Conker/ps4-kit documentada usa Clang 21/libc++ 21 e sysroot
  especifico; a instalacao local OpenOrbis v0.5.4/Clang 18 nao foi demonstrada
  compativel.
- O README do Conker afirma teste em um PS4 modelo original/launch model, mas
  nao publica uma versao numerada de firmware. Isso e evidencia declarada pelo
  projeto, nao uma validacao deste ambiente.

## Conclusao

Os patches do Conker nao sao aplicaveis diretamente as revisoes locais; o
resultado de `git apply --check` confirma incompatibilidade de contexto para
RT64 e N64ModernRuntime. A WSI `ps4/ps4_wsi.cpp` tem cabecalho
GPL-2.0-or-later. Nao foi copiada nem portada.

Recomendacao: tratar Conker como referencia de arquitetura, nao como patchset
para cherry-pick. Primeiro desbloquear e validar uma prova Vulkan/RADV isolada,
incluindo licenca da WSI e toolchain, antes de avaliar adaptacao do RT64 ou
alterar o runtime principal.
