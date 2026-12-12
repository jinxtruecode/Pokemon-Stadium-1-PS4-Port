# Auditoria de referencias Vulkan/RADV para PS4

Data da inspecao: 2026-11-21

## Escopo e metodo

Foram inspecionados os snapshots `main` abaixo, clonados em
`/tmp/ps4-recomp-reference-audit-20261121/`. A revisao foi estatica: arquivos de
documentacao, configuracao, codigo e patches foram lidos; scripts/builds dos
projetos de referencia nao foram executados. A tentativa de configurar o sample
do ps4-kit esta documentada em [PS4_VULKAN_RADV_SMOKE_REPORT.md](./PS4_VULKAN_RADV_SMOKE_REPORT.md).

| Projeto | Commit inspecionado | Licenca observada | Evidencia e limite |
|---|---|---|---|
| Conker-PS4 | `661f3aac8ace230e605a7529c4d225dc522d9f90` | `ps4/ps4_wsi.cpp` tem cabecalho GPL-2.0-or-later; nao foi encontrado LICENSE raiz | WSI Vulkan sobre VideoOut e patches para RT64, N64ModernRuntime, SDL2 e outros componentes. README afirma teste em PS4 modelo original/launch model, sem firmware numerado. |
| ps4-kit | `79d173b6b764376945252c0124d595ffca1cab06` | LICENSE raiz MIT; Mesa conserva sua licenca. A procedencia/licenca do WSI continua em aberto no proprio projeto | RADV/Mesa 26.0.8, WSI Vulkan sobre VideoOut e sample `kit-test` com draw e apresentacao. O README chama o sample de medido no console. |
| HENkaku-PS4 | `945f186a441dd01beddf1b9e389dd44cbbf33c69` | GPL-2.0-or-later | `port/mesa/ac_ps4_drm.c` carrega `libSceGnmDriver.sprx`, resolve simbolos GNM e submete command buffers. README nao declara firmware especifico. |
| G-Diffuser-PS4 | `5e501c7df55fb2ffde80b1cd8e4ae5cc9f911daf` | Nenhum LICENSE raiz encontrado | README afirma teste no PS4 original/launch model, sem firmware especifico. `tests/vk_shader_test.cpp` e um teste host de shader; nao comprova renderizacao Vulkan no console. |
| OpenGNM | `4b295ca54c82c83acf308d1c646a2dfa9ae57350` | LICENSE MIT | Implementacao/API GNM; `VULKAN_PS4_PLAN.md` e um plano para Vulkan, nao um ICD/driver Vulkan utilizavel. |
| opengnm-psbc | `28697f007862427ebec54388ec972ce6e3545912` | LICENSE MIT, com licencas adicionais em componentes de terceiros | Compilador de shaders. O README afirma validacao fisica VS+PS em PS4 com firmware 9.00; isso nao demonstra um ICD, WSI ou aplicacao Vulkan. |

As referencias foram identificadas por branch e commit; claims de README foram
tratados como declaracoes dos autores, nao como validacao reproduzida nesta
auditoria.

## Comparacao tecnica

### ps4-kit

- `README.md` descreve toolchain Clang 21/libc++ 21, patches de Mesa 26.0.8 e
  `gpu/ps4_vk_wsi.*`.
- `samples/kit-test/bench_gpu.cpp` exercita criacao de instancia/device,
  `VK_EXT_headless_surface`, swapchain, shaders, pipeline, command buffers e
  `vkQueuePresentKHR`.
- `gpu/ps4_vk_wsi.cpp` implementa a WSI sobre VideoOut; `gpu/build-mesa.sh`
  construi Mesa/RADV para esse ambiente.
- `docs/gpu-thread-performance.md` usa a anotacao literal "base PS4, .90".
  Esta auditoria nao converte essa abreviacao em uma versao de firmware.

Esse e o sample mais direto para uma prova de conceito, mas depende do sysroot,
Clang/libc++ 21 e Mesa do kit. A configuracao nao pode ser substituida com
seguranca pelo OpenOrbis local sem uma validacao de compatibilidade.

### Conker-PS4 e HENkaku-PS4

Conker fornece uma WSI Vulkan sobre VideoOut, incluindo filas de apresentacao e
sincronizacao com trabalho GPU. O arquivo `ps4/ps4_wsi.cpp` declara GPL-2.0-or-
later e comenta sua linhagem. O README afirma teste em modelo original; nao
informa uma versao exata de firmware.

HENkaku tem uma winsys RADV mais ampla: `port/mesa/ac_ps4_drm.c` resolve
dinamicamente funcoes de `libSceGnmDriver.sprx` e implementa submissao GNM. Isso
e evidencia de codigo, mas nao demonstra que o snapshot compile com o toolchain
local. O projeto e GPL-2.0-or-later.

### G-Diffuser-PS4

O README afirma que o projeto foi testado no modelo original de PS4. A revisao
do teste `vk_shader_test.cpp` mostra validacao/geracao de shaders no host; esse
teste nao e evidencia isolada de uma sessao Vulkan/RADV no console. Nao foi
encontrado LICENSE raiz, portanto a reutilizacao de codigo nao esta autorizada
por uma licenca verificavel neste snapshot.

### OpenGNM e opengnm-psbc

OpenGNM e uma camada GNM, nao uma implementacao Vulkan. O documento
`VULKAN_PS4_PLAN.md` descreve trabalho planejado. opengnm-psbc compila shaders
para formatos GNM e declara validacao de vertex/pixel shaders no firmware 9.00;
nao fornece o conjunto de funcoes Vulkan, gerenciamento de device, WSI ou
swapchain necessario para substituir RADV.

## Licencas e reutilizacao

O README do ps4-kit declara MIT, mas
`docs/merge-notes/wsi.md` diz que a WSI mesclada nao tem cabecalho de licenca e
que seu esqueleto pode derivar de arquivos Resonance GPL-2.0 e Cemu MPL-2.0. O
documento afirma que a resposta depende de esclarecimento do autor. Essa duvida
impede copiar, adaptar ou distribuir a WSI como se sua licenca MIT estivesse
confirmada.

Conker/HENkaku sao GPL-2.0-or-later; G-Diffuser nao tem LICENSE raiz visivel.
OpenGNM/opengnm-psbc tem LICENSE MIT. Nenhum codigo desses projetos foi copiado
para o repositorio nesta etapa.

## Ambiente e conclusao

O host tem CMake 3.28.3, Ninja 1.11.1, Clang/Clang++ 18.1.3 e LLD 18.1.3; nao
tem Clang 21, Meson, `glslangValidator`, sysroot do ps4-kit nem o OpenOrbis em
`/opt/pacbrew/ps4/openorbis`. O OpenOrbis v0.5.4 instalado em
`~/.local/opt/openorbis-ps4-toolchain-v0.5.4` nao foi usado
como substituto, pois a compatibilidade com ps4-kit nao foi estabelecida.

As referencias demonstram que Vulkan/RADV foi implementado por terceiros para
PS4. Elas nao demonstram que o ambiente local atual consiga compilar a stack,
nem eliminam a pendencia legal do WSI do ps4-kit. A prova de conceito nao foi
implementada; os bloqueios estao detalhados em
[PS4_VULKAN_RADV_SMOKE_REPORT.md](./PS4_VULKAN_RADV_SMOKE_REPORT.md).
