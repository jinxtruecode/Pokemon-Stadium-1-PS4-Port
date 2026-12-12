# PS4 GTA4 Reference Audit — Fase 5.3B

**Data:** 2026-11-27
**Repositório auditado:** https://github.com/plastikman/gta4-ps4
**Repositório auxiliar:** https://github.com/plastikman/orbis-win
**Clonado em:** /tmp/ps4-gta4-reference-audit-20261127/

---

## 1. Preservação do projeto principal

| Atributo | Valor |
|---|---|
| Branch | main |
| Commit HEAD | d2029c67bc1282e8feef93a42b6036de8b68defd |
| Status | Sem alterações em arquivos rastreados |
| Submodule dirty | disasm (modified content — pré-existente) |
| Untracked | docs/PS4_CONKER_INTEGRATION_COMPARISON.md, docs/PS4_REFERENCE_PROJECT_AUDIT.md, docs/PS4_VULKAN_RADV_SMOKE_REPORT.md |

**Nenhuma operação destrutiva foi realizada. Nenhum commit ou push foi feito.**

---

## 2. GTA4-PS4 — Metadados do Clone

| Atributo | Valor |
|---|---|
| Repositório | https://github.com/plastikman/gta4-ps4.git |
| Branch clonada | ps4-port |
| Commit SHA exato | d73f8f547831424b265e9ca98dba29c935694d74 |
| Tag | v0.0.1 (também v0.1.0-ps4) |
| Autor do commit | Zak Peirce <plastikman@gmail.com> |
| Data do commit | Wed Nov 11 13:04:40 2026 -0800 |
| Mensagem | "Upload validated PS4 package artifact" |
| Localização local | /tmp/ps4-gta4-reference-audit-20261127/gta4-ps4/ |

| Repositório auxiliar | Valor |
|---|---|
| orbis-win URL | https://github.com/plastikman/orbis-win.git |
| Branch | main |
| Commit SHA | 79b1ddc89bf85fd373ea30470d805f087403e7a9 |
| Localização | /tmp/ps4-gta4-reference-audit-20261127/orbis-win/ |

---

## 3. Auditoria da Toolchain

### 3.1 O SDK Bundle: orbis-sdk-v1

**Origem:** https://github.com/orbis-ports/orbis-porting-kit, tag orbis-sdk-v1
**Tamanho:** ~92 MB (tarball)
**SHA-256 do tarball:** f4f079a4df334b46a76996f895283904283d6a006f97102aafaa53d4ecfc9622
**SHA-256 do BUNDLE.txt esperado pelo GTA4:** b86155980a3f47d48f2dec7b55559afc41dcb6039020358ec001f5a0b6ec5639
**Localização no CI:** ~/ps4-gladius/sdk/orbis-sdk-v1

> **IMPORTANTE:** Este bundle **não está disponível** em nosso ambiente atual.

Conteúdo documentado:

```
orbis-sdk-v1/
├── BUNDLE.txt                            # Manifesto com hashes de verificação
├── verify.sh                             # Verificação offline
├── env.sh                                # Variáveis de ambiente do SDK
├── toolchain/
│   └── orbis-sdk.cmake                   # Toolchain CMake principal
├── sdk/                                  # OpenOrbis SDK (mesma estrutura v0.5.4)
│   ├── bin/linux/create-fself            # Cria SELF assinado
│   ├── bin/linux/PkgTool.Core            # Empacotador .pkg
│   └── lib/crt1.o, libc.a, libc++.a ... # Runtime PS4
├── orbis-compat/                         # Overlay de compatibilidade
│   ├── include/                          # Headers Mesa PS4
│   ├── vkloader/CMakeLists.txt           # ps4-vkloader target
│   └── scripts/ps4/make-pkg.sh
└── mesa/build-orbis/src/amd/vulkan/
    └── libvulkan_radeon.a                # RADV compilado (~25 MB)
```

Campos do BUNDLE.txt:
- mesa-version = commit da mesa-ps4
- openorbis-sdk-tag = toolchain-llvm-18.tar.gz
- pairing = hash cruzado Mesa <-> orbis-compat
- gate = pass

> **Nota:** gate=unproven aparece em COMENTÁRIO no BUNDLE.txt, causando falso warning no cmake (orbis-sdk.cmake:47 usa regex whole-file, encontra o comentário antes do valor real).

### 3.2 Build System: ps4/build-clean.sh

Variáveis controladas:
- PS4_SDK_BUNDLE  default: $HOME/ps4-gladius/sdk/orbis-sdk-v1
- PS4_BUILD_DIR   default: $HOME/codex_scratch/gta4-ps4-clean/build
- PS4_BUILD_JOBS  default: 1 (máx: 4)
- PS4_DXC_ROOT    default: $HOME/codex_scratch/gta4-ps4-deps/dxc

Dependências verificadas:
- cmake >= 3.25, ninja, nasm >= 2.16, curl, sha256sum
- SDK bundle com BUNDLE.txt hash exato
- DXC com SHA-256 fixos: bin/dxc 3dfc856b..., lib/libdxcompiler.so d40e4a7b...
- zlib 1.3.1 headers (SHA-256: 17e88863...)

Sequência: verificar → baixar zlib → submodules → 8 patches → cmake → build

Saídas:
- $BUILD_DIR/glue/gta4-recomp/eboot.bin  — SELF PS4
- $BUILD_DIR/glue/gta4-recomp/gta4       — ELF não-strippado

### 3.3 Patches dos Submodules

Localização: ps4/patches/

| Arquivo | Linhas | Componente |
|---|---|---|
| FFmpeg.patch | 2727 | desabilita asm x86, adapta para PS4 |
| ReXGlue.patch | 30 | ajustes PS4 |
| sdl3.patch | 43 | adaptação Orbis |
| libmspack.patch | 36 | compat PS4 |
| spdlog.patch | 14 | log sem console stdout |
| glslang.patch | 13 | desabilita features incompatíveis |
| XenosRecomp.patch | 15 | build host |
| XenosRecomp-zstd.patch | 14 | dep de XenosRecomp |

> **Nenhum patch toca Mesa, RADV ou WSI.** RADV chega como biblioteca pré-compilada no bundle.

### 3.4 ps4/CMakeLists.txt — Variáveis Críticas

```cmake
if(NOT PS4) → FATAL_ERROR    # Exige toolchain orbis-sdk.cmake
-march=btver2 -mno-avx       # CPU AMD Jaguar
-Doff64_t=off_t              # Compat Orbis
-include orbis_cxx_compat.h  # Header de compat C++23

# Variáveis obrigatórias do toolchain:
ORBIS_COMPAT_DIR   # → orbis-sdk-v1/orbis-compat/
ORBIS_MESA_SRC     # → orbis-sdk-v1/mesa/
ORBIS_MESA_BUILD   # → orbis-sdk-v1/mesa/build-orbis/
PS4_ZLIB_INCLUDE_DIR
```

### 3.5 Integração Vulkan (glue/CMakeLists.txt)

```cmake
# ps4-vkloader vem de ORBIS_COMPAT_DIR/vkloader/
add_subdirectory("${ORBIS_COMPAT_DIR}/vkloader" ps4-vkloader)
```

O executável gta4 linka: rex::runtime, rexgpu-gta4-native, **ps4-vkloader**, SDL3::SDL3, z

---

## 4. Mesa/RADV

### 4.1 Repositório Mesa PS4

- URL: https://github.com/orbis-ports/mesa-ps4
- Base commit: 1a59cc147b54e3970814b37313e2f27357672e9d
- 48 patches adicionais: orbis-win/src/mesa-patches-ps4/0001-0048.patch

### 4.2 Como o RADV é Carregado

PS4 não possui loader Vulkan ICD. Mecanismo:
1. ps4-vkloader linkado ESTATICAMENTE no eboot
2. ps4-vkloader inclui libvulkan_radeon.a (RADV, ~25 MB)
3. Shim expõe vkGetInstanceProcAddr -> vk_icdGetInstanceProcAddr
4. pw_radv_load_env() carrega variáveis de /data/prospero-win/radv.env via setenv()

Trecho do shim (pw_vulkan_radv_ps4.c, LGPL-2.1):

```c
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL
vkGetInstanceProcAddr(VkInstance instance, const char *name) {
    pw_radv_load_env();
    return vk_icdGetInstanceProcAddr(instance, name);
}
```

### 4.3 Winsys Orbis -> GNM (ac_orbis_drm.c)

Sem /dev/dri, sem KMS. Chamadas diretas:
- sceGnmSubmitCommandBuffers() — submete IB (PM4 packets)
- sceKernelAllocateDirectMemory() — alocação GPU
- sceKernelMapNamedDirectMemory() — mapear GPU VA
- sceKernelGetDirectMemorySize() — budget de memória
- IP version reportada: GFX7 (7.2) em ambos os modos

### 4.4 Memória GPU

Heaps reportadas:
- heap 0: 661 MB host (Onion — CPU-visible)
- heap 1: 1322 MB device-local (Garlic — GPU-only)
- Janela total: ~992 MB (arena + 1024 MB extensão)

Bug crítico corrigido (patch 0042): pool anunciada com dobro do tamanho real.
Freed VA ranges nunca devolvidas. Causava crashes após ~3-7 min.

### 4.5 WSI VideoOut

PS4 (linear) vs PS5 (tiled):

| Aspecto | PS4 | PS5 |
|---|---|---|
| Tiling | ORBIS_VIDEO_OUT_TILING_MODE_LINEAR | Tiled |
| Flip | sceVideoOutSubmitFlip() | sceAgcDcbSetFlip |
| Formato | 0x80000000 = A8R8G8B8 | Diferente |
| Cópias/frame | Nenhuma | 1 (DMA) |
| Código | ~170 linhas | ~350 linhas |

**Descoberta crítica de pixel format:**
- A8B8G8R8_SRGB (SDK define) = cores invertidas (azul aparece vermelho)
- Correto: A8R8G8B8 = 0x80000000 (NÃO está no header SDK)
- PS4 lê byte 0 como R

**Triple buffering obrigatório:**
- 2 buffers causam flickering
- acquire() aguarda numFlipPending via sceVideoOutGetFlipStatus()
- Nunca aguardar vblank diretamente

### 4.6 Resultado do Triângulo (console PS4 Pro, FW 9.60)

```
triangle: ok   vkCreateInstance
triangle: ok   vkCreateHeadlessSurfaceEXT
triangle: GPU 'PlayStation 4 Liverpool (RADV ORBIS) (RADV LIVERPOOL)',
              api 1.3.359, driver 0x06802063
triangle: queue family 0 renders and presents
triangle: ok   vkCreateDevice
triangle: surface 1920x1080, format 37, 4..0 images
triangle: ok   vkCreateSwapchainKHR → 4 images
triangle: ok   vkCreateGraphicsPipelines
triangle: frame 1024 presented
```

**Vulkan API exposta: 1.3** (não 1.1 como esperado para GFX7)

### 4.7 GPU Liverpool vs Gladius

| Chip | Device ID | CUs | SE |
|---|---|---|---|
| Liverpool (base PS4) | 0x9920 | 18 | 2 SE x 1 SA x 9 CU |
| Gladius (PS4 Pro Neo) | 0x9924 | 36 | 4 SE x 1 SA x 9 CU |

Para ativar Neo mode: param.sfo ATTRIBUTE bit 24 (0x00800000)

### 4.8 Extensões Vulkan Disponíveis

- VK_AMD_shader_core_properties
- VK_EXT_headless_surface (WSI para PS4)
- Vulkan 1.3 completo
- Ausentes: VK_EXT_map_memory_placed, VK_EXT_external_memory_host

---

## 5. Audio, Memória e Threads

### 5.1 sceAudioOut

```cpp
// Estéreo float, 256 amostras/frame, 48 kHz
sceAudioOutInit()
sceAudioOutOpen(0xFF, ORBIS_AUDIO_OUT_PORT_TYPE_MAIN, 0, 256, 48000,
                ORBIS_AUDIO_OUT_PARAM_FORMAT_FLOAT_STEREO)
sceAudioOutOutput(handle, buffer)  // bloqueante, ~5.33 ms/frame
// Downmix: 6ch Xbox360 big-endian → stereo little-endian
```

### 5.2 Memória

- sceKernelAllocateDirectMemory() para memória física GPU/CPU
- malloc/free wrappados via linker --wrap para rescue com direct-memory
- Tabela: vaddr → (dmem_offset, length)

### 5.3 Threads e Affinity

```cpp
scePthreadSetaffinity(thread, 1 << audio_core)  // Core 5 para áudio
// Prioridade: 448 (normal=700, máx=256)
```

7 cores via param.sfo ATTRIBUTE bit 0x00010000

### 5.4 Exceções e Logs

- Sem stdout utilizável (freopen falha no PS4)
- Logs via UDP relay (orbis_netlog) + arquivo /data/Liberty Recompiled/logs/
- sceKernelInstallExceptionHandler em vez de sigaction
- Offset mcontext: +64 bytes (FreeBSD amd64)

---

## 6. Firmware e Hardware

### 6.1 Plataforma de Teste

| Atributo | GTA4-PS4 | orbis-win |
|---|---|---|
| Console | PS4 Pro CUH-7xxx | PS4 Pro CUH-7xxx |
| Firmware | 9.60 | 9.60 |
| Exploit | GoldHEN | GoldHEN |
| Boost mode | Sim | Sim |
| FW mínimo testado | 9.60 | 9.60 |

### 6.2 Compatibilidade com FW 13.50

**NENHUMA evidência encontrada.** Todo desenvolvimento e teste está em FW 9.60.

> AVISO: Não assumir compatibilidade com FW 13.50. GoldHEN, syscalls de direct-memory
> e comportamento de exceções podem diferir. FW 13.50 pode exigir exploit diferente.

### 6.3 Limitações Conhecidas

- Mapa de radar ausente
- GPU texture detiling desativado (causou hang)
- Hang de GPU no Neo mode com GTA IV
- Base PS4 não testada
- FPS: 17-26 FPS na cidade (CPU bound, Jaguar 2.13 GHz)

---

## 7. Inventário de Licenças

| Componente | Localização | Licença |
|---|---|---|
| gta4-ps4 principal | LICENSE/COPYING | GPL-3.0 |
| rexglue-sdk-main | glue/rexglue-sdk-main/LICENSE | MIT |
| rexglue binutils | tools/binutils/ | GPL-3.0 |
| Mesa/RADV | mesa-ps4 upstream | MIT |
| ac_orbis_drm.c | mesa-ps4 | MIT |
| wsi_orbis.c | mesa-ps4 | MIT |
| libvulkan_radeon.a | bundle pré-compilado | MIT |
| orbis-compat/vkloader | bundle | MIT (presumido) |
| orbis-win autoral | LICENSING.md | LGPL-2.1 |
| pw_vulkan_radv_ps4.c | src/native/ | LGPL-2.1-or-later |
| OpenOrbis SDK no bundle | sdk/ | MIT |
| DXC | externo | MIT (Microsoft) |
| zlib 1.3.1 | externo | zlib/libpng |

> GPL-3.0 do repositório GTA4-PS4 não pode ser incorporado a projeto proprietário.
> Mesa (MIT) e shim LGPL-2.1 são candidatos flexíveis para reutilização.

---

## 8. Respostas Objetivas

### 8.1 Conseguimos o ambiente RADV do GTA4-PS4?

**Não atualmente.** O bundle orbis-sdk-v1 não está instalado.
Para obter: baixar ~92 MB de orbis-ports/orbis-porting-kit tag orbis-sdk-v1
SHA-256: f4f079a4df334b46a76996f895283904283d6a006f97102aafaa53d4ecfc9622

### 8.2 Compatível com nosso OpenOrbis v0.5.4?

**Parcialmente.** Bundle contém mesma estrutura OpenOrbis + orbis-compat + RADV.
A combinação Mesa + orbis-compat é INSEPARÁVEL: "a Mesa built against one header
tree and linked against another is a struct-layout bug that compiles cleanly
and fails at runtime." (fetch-sdk.sh)

### 8.3 Aplicação Vulkan independente sem LibertyRecomp?

**Sim.** examples/triangle do bundle é Vulkan puro. Requer:
1. bundle orbis-sdk-v1
2. cmake -DCMAKE_TOOLCHAIN_FILE=$sdk/toolchain/orbis-sdk.cmake
3. linkar ps4-vkloader (de orbis-compat/vkloader/)
4. vkCreateHeadlessSurfaceEXT como WSI

### 8.4 Podemos usar a WSI VideoOut?

**Sim.** wsi_orbis.c em mesa-ps4 implementa sceVideoOutOpen/SubmitFlip.
Formato correto: A8R8G8B8 = 0x80000000. Triple buffering obrigatório.

### 8.5 O que é necessário para triângulo Vulkan real?

1. bundle orbis-sdk-v1 (~92 MB)
2. Clang 18+ (nosso 18.1.3 é compatível)
3. CMake 3.25+, Ninja
4. Correção: -DORBIS_KIT_DIR=$BUNDLE/orbis-compat
5. Console PS4 com GoldHEN em FW compatível
6. PkgTool.Core para empacotamento

### 8.6 Menor prova de conceito a implementar depois?

```
ps4_vulkan_triangle/
├── CMakeLists.txt    # orbis-sdk.cmake + ps4-vkloader
├── main.c            # vkCreateInstance → surface → device → pipeline → flip
└── shaders/          # SPIR-V pré-compilado
```

### 8.7 Candidatos a reutilização

| Arquivo/conceito | Licença | Uso |
|---|---|---|
| examples/triangle do bundle | MIT | Template direto |
| orbis-compat/vkloader/CMakeLists.txt | MIT | Replicar no ps4_test |
| pw_vulkan_radv_ps4.c (shim) | LGPL-2.1 | Adaptar (LGPL permite link) |
| orbis_audio_driver.cpp | MIT (ReXGlue) | Comparar com nosso impl |
| memory_ps4.cpp (direct-memory) | MIT (ReXGlue) | Referência para RT64 |
| Mesa patch 0001 (Gladius detection) | MIT | Aplicar ao Mesa fonte |
| Mesa patch 0042 (VA retire) | MIT | Crítico para estabilidade |

---

## 9. Referências Auditadas

```
gta4-ps4:
  ps4/BUILD.md
  ps4/build-clean.sh
  ps4/CMakeLists.txt
  glue/CMakeLists.txt
  glue/rexglue-sdk-main/gta4-recomp/CMakeLists.txt (linhas 448-513)
  glue/rexglue-sdk-main/src/audio/orbis/orbis_audio_driver.cpp
  glue/rexglue-sdk-main/src/core/memory_ps4.cpp
  glue/rexglue-sdk-main/src/core/orbis_link_compat.cpp
  toolchains/ps4-openorbis.cmake
  ps4/HANDOFF-2026-11-02.md
  README.md

orbis-win:
  docs/PLAN.md
  docs/FINDINGS.md
  docs/BUILDING-FROMSOURCE.md
  docs/HARDWARE-STATUS.md
  docs/LICENSING.md
  src/mesa-patches-ps4/README.md
  src/native/pw_vulkan_radv_ps4.c
  scripts/radv-prx-ps4.sh
  scripts/fetch-sdk.sh
  patches/0001-orbis-gladius-neo-detection.patch
  patches/0012-radv-wsi-cursor-composite.patch
```

*Auditoria realizada em 2026-11-27. Nenhum código do projeto principal foi modificado.*
