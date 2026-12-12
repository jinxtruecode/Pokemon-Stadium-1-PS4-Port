# PS4 GTA4 → Pokémon Stadium: Comparação de Infraestrutura

**Data:** 2026-11-27
**Propósito:** Comparar a stack Vulkan/RADV do GTA4-PS4 com a infraestrutura atual
do Pokémon Stadium Recomp, identificando o que pode ser reutilizado, o que exige
adaptação e o que não tem relação.

---

## 1. Estado Atual do Pokémon Stadium

| Componente | Status |
|---|---|
| Branch | main (commit d2029c67bc12) |
| OpenOrbis | v0.5.4 em ~/.local/opt/openorbis-ps4-toolchain-v0.5.4 |
| Toolchain PS4 | ps4_test/ps4-toolchain.cmake (usa Clang 18 local) |
| VideoOut CPU | Validado fisicamente (videoout_smoke.cpp) |
| Vulkan/RADV | BLOQUEADO — bundle orbis-sdk-v1 ausente |
| RT64 | Presente como submodule |
| N64ModernRuntime | Presente como submodule |
| N64Recomp | Presente como submodule |

Nosso toolchain atual (ps4-toolchain.cmake) usa diretamente nosso OpenOrbis v0.5.4
e NÃO tem acesso a orbis-compat, Mesa headers ou libvulkan_radeon.a.

---

## 2. Comparação por Camada

### 2.1 Toolchain e Build System

| Aspecto | GTA4-PS4 | Pokémon Stadium |
|---|---|---|
| Toolchain CMake | orbis-sdk.cmake (do bundle) | ps4-toolchain.cmake (custom) |
| Compilador | Clang 18 (via bundle) | Clang 18.1.3 (host) |
| Target triplet | x86_64-pc-freebsd12-elf | x86_64-pc-freebsd12-elf (igual) |
| CRT | bundle/sdk/lib/crt1.o | v0.5.4/lib/crt1.o |
| libc | musl (bundle) | musl (v0.5.4) |
| Linker script | bundle/sdk/link.x | v0.5.4/link.x |
| Stubs | bundle/sdk/lib/stubs/ | v0.5.4/lib/ |
| Vulkan | ps4-vkloader (bundle) | AUSENTE |
| Mesa headers | orbis-compat/include/ | AUSENTE |
| CPU flags | -march=btver2 -mno-avx | Não definido explicitamente |

Avaliação: **Reutilização CONCEITUAL possível.** Nosso toolchain cobre a base.
O bundle adiciona a camada Vulkan que nos falta.

### 2.2 Vulkan/RADV

| Aspecto | GTA4-PS4 | Pokémon Stadium |
|---|---|---|
| RADV | libvulkan_radeon.a do bundle | AUSENTE |
| Entry-point shim | ps4-vkloader (CMake target) | AUSENTE |
| vkCreateInstance | Funcional (Vulkan 1.3) | BLOQUEADO |
| WSI | wsi_orbis.c (VideoOut) | AUSENTE |
| Extensões | VK_EXT_headless_surface, VK_AMD_shader_core_properties | - |
| RT64 integração | Não usa RT64 (usa RADV diretamente) | RT64 precisa de backend |

Avaliação: **Lacuna principal.** A integração RADV+RT64 requer:
1. Obter o bundle orbis-sdk-v1
2. Criar target ps4-vkloader no nosso CMake
3. Integrar RT64 com backend Vulkan PS4

### 2.3 VideoOut / Apresentação

| Aspecto | GTA4-PS4 | Pokémon Stadium |
|---|---|---|
| sceVideoOutOpen | 0xFF (EVERYONE) | 0xFF (igual) |
| Formato | A8R8G8B8 = 0x80000000 | A8B8G8R8_SRGB (SDK default) |
| Tiling | Linear (PS4) | Linear (PS4) |
| Buffers | 3 (triple buffering) | 2 (testado, flickering possível) |
| Flip | sceVideoOutSubmitFlip | sceVideoOutSubmitFlip (igual) |
| Sincronização | sceVideoOutGetFlipStatus (numFlipPending) | sceVideoOutGetFlipStatus |
| CPU Smoke Test | Não aplicável (usa Vulkan) | Validado fisicamente |

Avaliação: **Descoberta crítica aplicável:** formato A8R8G8B8 = 0x80000000.
Nosso smoke test pode estar com cores invertidas se usar A8B8G8R8_SRGB.
**Triple buffering obrigatório** — verificar nossa implementação.

### 2.4 Memória GPU

| Aspecto | GTA4-PS4 | Pokémon Stadium |
|---|---|---|
| Alocação física | sceKernelAllocateDirectMemory | A implementar |
| Mapeamento | sceKernelMapNamedDirectMemory | A implementar |
| Anonymous mmap | Evitado (OOM com ~4.5 GB) | Usado atualmente |
| Budget total | 992 MB GPU | Não definido |
| Rescue path | malloc wrapped via --wrap | Não implementado |

Avaliação: **Padrão crítico a replicar.** Anonymous mmap para memória de jogo no PS4
consome flexible memory (~512 MB). N64 precisa de ~256 MB de RAM guest + RT64 buffers.
O padrão direct-memory do GTA4-PS4 é referência obrigatória.

### 2.5 Áudio

| Aspecto | GTA4-PS4 | Pokémon Stadium |
|---|---|---|
| API | sceAudioOut (igual) | sceAudioOut |
| Formato | FLOAT_STEREO, 256 amostras, 48 kHz | A definir |
| Downmix | 6ch BE → stereo LE (Xbox 360) | Mono/stereo N64 |
| Output | sceAudioOutOutput (bloqueante) | A implementar |
| Core affinity | Core 5 exclusivo | A definir |
| Prioridade | 448 | A definir |

Avaliação: **Reutilização DIRETA possível.** N64 usa áudio estéreo (mais simples
que 6ch Xbox 360). O padrão sceAudioOut do orbis_audio_driver.cpp é referência.

### 2.6 Threads e CPU

| Aspecto | GTA4-PS4 | Pokémon Stadium |
|---|---|---|
| Cores disponíveis | 7 (bit 0x00010000 em ATTRIBUTE) | 6 (default) |
| Audio core | Core 5 exclusivo | Não definido |
| Affinity | scePthreadSetaffinity | A implementar |
| Prioridade pthread | 448 (audio) | A definir |
| Profiler | 100 Hz CPU sampler | Não implementado |

Avaliação: **Padrão aplicável.** 7 cores requer flag em param.sfo.
Para N64, sem thread dedicada de áudio pesada, pode não ser necessário.

### 2.7 Exceções e Logs

| Aspecto | GTA4-PS4 | Pokémon Stadium |
|---|---|---|
| Stdout | freopen falha no PS4 | freopen falha no PS4 (igual) |
| Logs | UDP relay (orbis_netlog, porta 18194) | A implementar |
| Exception handler | sceKernelInstallExceptionHandler | sigaction (pode não funcionar no PS4) |
| Offset mcontext | +64 bytes (FreeBSD amd64) | A verificar |

Avaliação: **Risco identificado.** sigaction pode não funcionar no PS4.
GTA4-PS4 e Eden confirmam que sceKernelInstallExceptionHandler é o caminho correto.
RT64 precisa de handler para page faults (shader JIT).

---

## 3. Reutilização Conceitual vs Adaptação vs Sem Relação

### 3.1 REUTILIZAÇÃO DIRETA (mesmos padrões, sem código copiado)

| Componente | O que replicar | Referência |
|---|---|---|
| VideoOut pixel format | A8R8G8B8 = 0x80000000 | FINDINGS.md §2026-10-06 |
| Triple buffering | 3 buffers, aguardar numFlipPending | wsi_orbis.c |
| sceVideoOutOpen com 0xFF | user EVERYONE | orbis_audio_driver.cpp |
| sceAudioOut pattern | blocking output, 256 samples | orbis_audio_driver.cpp |
| Direct memory para GPU | sceKernelAllocateDirectMemory | memory_ps4.cpp |
| 7 cores via param.sfo | ATTRIBUTE bit 0x00010000 | HANDOFF-2026-11-02.md |
| setenv antes de vkCreateInstance | para variáveis RADV | pw_vulkan_radv_ps4.c |
| --whole-archive libvulkan_radeon.a | link correto do RADV | radv-prx-ps4.sh |

### 3.2 ADAPTAÇÃO NECESSÁRIA (conceito aplicável, implementação diferente)

| Componente | Diferença | Adaptação necessária |
|---|---|---|
| ps4-vkloader | GTA4 usa como subdir do bundle | Precisamos criar CMakeLists.txt próprio |
| Exception handler | GTA4 usa sceKernelInstallExceptionHandler | Adaptar RT64 para PS4 |
| Memória do jogo | GTA4 usa ~4.5 GB (Xbox 360), N64 usa ~256 MB | Escala diferente, padrão similar |
| Audio core affinity | GTA4 tem áudio complexo (XMA 6ch) | N64 mais simples, pode omitir |
| CPU Jaguar flags | GTA4 tem -march=btver2 explícito | Adicionar ao nosso toolchain |
| Logs UDP | GTA4 usa porta 18194 | Reutilizar o log-receiver.py do bundle |

### 3.3 SEM RELAÇÃO DIRETA (específico do GTA4/LibertyRecomp)

| Componente | Por que não aplicável |
|---|---|
| ReXGlue SDK | Específico para recompilação Xbox 360 |
| XenosRecomp | Compilador shader Xenos (Xbox 360) |
| XMA decoder / FFmpeg | Áudio Xbox 360 (N64 usa RSP para áudio) |
| LibertyRecomp gerado | Código recompilado de GTA IV |
| DXC shader compiler | Para HLSL do GTA IV (N64 usa GLSL/SPIR-V) |
| rbx::runtime (ReXGlue) | Runtime Xbox 360 |
| sceNpManager, sceSaveData | Serviços online Sony (opcional para N64) |
| Render thread hand-off pattern | Arquitetura específica do GTA IV |
| Neo mode / Gladius patches | Relevante SE nossa plataforma é Pro |

---

## 4. RADV + RT64: Viabilidade de Integração

### 4.1 Arquitetura atual RT64

RT64 é uma biblioteca de rendering que funciona como backend Vulkan:
- Recebe draw calls do N64ModernRuntime
- Gerencia recursos Vulkan (buffers, textures, pipelines)
- Submete command buffers
- Apresenta frames

No PC: RT64 chama vkGetInstanceProcAddr via loader Vulkan padrão.

### 4.2 Integração no PS4

No PS4, não existe loader Vulkan. O mecanismo é:

```
N64ModernRuntime → RT64 → Vulkan API
                                 ↓
                     ps4-vkloader (shim estático)
                                 ↓
                     libvulkan_radeon.a (RADV Mesa)
                                 ↓
                     ac_orbis_drm.c → sceGnmSubmitCommandBuffers
                                 ↓
                     wsi_orbis.c → sceVideoOutSubmitFlip
```

**A integração é possível SEM importar LibertyRecomp.** RT64 não sabe ou precisa
saber de onde vêm as implementações Vulkan.

### 4.3 Mudanças necessárias no CMake

```cmake
# No CMakeLists do ps4_test ou target PS4:
if(PS4)
    # 1. Usar toolchain do bundle (ou equivalente)
    # 2. Adicionar vkloader
    add_subdirectory("${ORBIS_COMPAT_DIR}/vkloader" ps4-vkloader)
    target_link_libraries(pokemon_stadium PRIVATE ps4-vkloader)
    # 3. Linkar com --whole-archive
    target_link_options(pokemon_stadium PRIVATE
        "LINKER:--whole-archive"
        "${ORBIS_MESA_BUILD}/src/amd/vulkan/libvulkan_radeon.a"
        "LINKER:--no-whole-archive"
    )
endif()
```

### 4.4 Risco: Compatibilidade de Headers

> CRÍTICO: Mesa deve ser compilada contra os mesmos headers usados pelo eboot.
> Usar libvulkan_radeon.a do bundle com headers diferentes do orbis-compat é
> struct-layout bug que compila e falha em runtime.

Solução: usar o bundle completo como unidade atômica (fetch-sdk.sh).

---

## 5. VideoOut CPU Smoke Test (nosso) vs VideoOut via RADV

| Aspecto | Nosso Smoke Test (CPU) | Via RADV (próximo passo) |
|---|---|---|
| O que renderiza | Gradiente em memória CPU | Vulkan pipeline + shaders |
| Submissão | sceVideoOutSubmitFlip diretamente | wsi_orbis.c (via RADV) |
| Formato | A8B8G8R8_SRGB (pode estar invertido) | A8R8G8B8 (correto) |
| Buffers | 2 (pode flickerar) | 3 (triple buffering) |
| Validado no console | Sim (fisicamente) | Não (ainda) |

**Ação recomendada:** Corrigir formato para 0x80000000 no smoke test existente
e validar que cores aparecem corretas. Esta é uma ação de código local que
não requer o bundle.

---

## 6. Plano de Próximas Fases (Recomendação, não implementação)

### Fase 5.4A — Obter o Bundle (pre-requisito)

```sh
# Sem modificar projeto principal
mkdir -p ~/ps4-gladius/sdk
cd ~/ps4-gladius/sdk
curl -fL# -o orbis-sdk-v1.tar.gz \
    https://github.com/orbis-ports/orbis-porting-kit/releases/download/orbis-sdk-v1/orbis-sdk-v1.tar.gz
# Verificar: sha256 = f4f079a4df334b46a76996f895283904283d6a006f97102aafaa53d4ecfc9622
tar -xzf orbis-sdk-v1.tar.gz
./orbis-sdk-v1/verify.sh ./orbis-sdk-v1
```

### Fase 5.4B — Triângulo Vulkan Mínimo

Target independente em ps4_test/:
- Novo diretório: ps4_test/vulkan_triangle/
- CMakeLists.txt usando orbis-sdk.cmake + ps4-vkloader
- main.c com vkCreateInstance → surface → device → pipeline → 1024 frames
- Baseado em examples/triangle do bundle (MIT)

### Fase 5.4C — Integração RT64

Depois do triângulo validado no console:
- Configurar RT64 para usar ps4-vkloader como backend Vulkan
- Implementar WSI headless para RT64 no PS4
- Testar frame N64 estático

---

## 7. Questões Abertas Críticas

| Questão | Status | Impacto |
|---|---|---|
| FW 13.50 tem GoldHEN? | Desconhecido | BLOQUEADOR se não tiver |
| Nossas syscalls direct-memory funcionam em FW 13.50? | Desconhecido | Risco moderado |
| sceGnmSubmitCommandBuffers disponível em FW 13.50? | Desconhecido | BLOQUEADOR para RADV |
| Nosso CPU test funciona em FW 13.50? | Validado fisicamente | Ponto de partida |
| sigaction vs sceKernelInstallExceptionHandler no PS4? | Risco identificado | Afeta RT64 JIT |
| Formato de pixel correto no nosso smoke test? | Suspeito | Verificar sem bundle |

---

## 8. Resumo Executivo

| Pergunta | Resposta |
|---|---|
| Mesmo ambiente RADV disponível? | NÃO — bundle ausente |
| Bundle compatível com nosso OpenOrbis? | PARCIALMENTE — estrutura SDK igual, orbis-compat/Mesa ausentes |
| Vulkan independente do LibertyRecomp? | SIM — examples/triangle prova isso |
| WSI VideoOut usável? | SIM — wsi_orbis.c é MIT, funcional |
| Pré-requisito para triângulo? | Bundle orbis-sdk-v1 (~92 MB) |
| Menor prova de conceito? | ps4_test/vulkan_triangle usando bundle + ps4-vkloader |
| Candidatos MIT para reutilização? | examples/triangle, orbis-compat/vkloader, Mesa patches 0001+0042 |
| Risco FW 13.50? | ALTO — zero evidência de compatibilidade |

---

*Comparação realizada em 2026-11-27. Nenhum código foi modificado.*
