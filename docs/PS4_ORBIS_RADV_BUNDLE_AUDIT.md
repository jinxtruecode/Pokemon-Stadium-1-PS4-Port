# PS4 Orbis RADV Bundle Audit — orbis-sdk-v1

**Data:** 2026-11-27
**Bundle:** orbis-ports/orbis-porting-kit tag orbis-sdk-v1
**Status:** NÃO INSTALADO neste ambiente. Auditoria via documentação em orbis-win.

---

## 1. Origem e Obtenção

| Campo | Valor |
|---|---|
| Repositório | https://github.com/orbis-ports/orbis-porting-kit |
| Tag | orbis-sdk-v1 |
| Download | gh release download orbis-sdk-v1 --repo orbis-ports/orbis-porting-kit |
| Alternativa | curl -fL# -o orbis-sdk-v1.tar.gz https://github.com/orbis-ports/orbis-porting-kit/releases/download/orbis-sdk-v1/orbis-sdk-v1.tar.gz |
| Tamanho | ~92 MB |
| SHA-256 do tarball | f4f079a4df334b46a76996f895283904283d6a006f97102aafaa53d4ecfc9622 |
| SHA-256 do BUNDLE.txt esperado por GTA4 | b86155980a3f47d48f2dec7b55559afc41dcb6039020358ec001f5a0b6ec5639 |

---

## 2. Conteúdo do BUNDLE.txt

Campos documentados em orbis-win/docs/FINDINGS.md linha 30 e scripts/fetch-sdk.sh:

```
mesa-version    = <commit SHA de orbis-ports/mesa-ps4>
openorbis-sdk-tag = toolchain-llvm-18.tar.gz
pairing         = <hash cruzado verificando que Mesa e orbis-compat foram co-compilados>
gate            = pass
```

> **Bug documentado:** O campo gate=unproven aparece em COMENTÁRIO no BUNDLE.txt.
> orbis-sdk.cmake:47 usa regex whole-file (não anchored): captura o comentário antes
> do valor real e emite falso warning "BUNDLE.txt says gate=unproven". Workaround
> em scripts/build.sh: filtrar especificamente esse bloco de warning.

---

## 3. Componentes do Bundle

### 3.1 OpenOrbis SDK (sdk/)

Idêntico em estrutura ao OpenOrbis v0.5.4, mas baseado em LLVM 18:

```
sdk/
├── bin/linux/
│   ├── create-fself           # Converter ELF → SELF assinado (fake signed)
│   ├── PkgTool.Core           # Criar/validar .pkg (requer OpenSSL 1.1)
│   ├── llvm-nm                # Inspecionar símbolos
│   ├── llvm-ar                # Arquivador
│   ├── llvm-ranlib
│   ├── llvm-objcopy
│   ├── llvm-readelf
│   └── llvm-strip
└── lib/
    ├── crt1.o                 # PS4 CRT entry point + sce_process_param
    ├── link.x                 # Linker script canônico OpenOrbis
    ├── libc.a                 # musl libc
    ├── libc++.a               # libc++ (LLVM 18)
    ├── libc++abi.a
    ├── libunwind.a
    ├── libclang_rt.builtins-x86_64.a
    ├── libkernel.so           # Stub kernel PS4
    ├── libz.a                 # zlib estática (sem headers — ver nota)
    └── stubs/                 # Stubs de syscall (SceGnmDriver, SceVideoOut, etc.)
```

> **Nota sobre zlib:** O bundle inclui libz.a mas NÃO inclui zlib.h/zconf.h.
> GTA4-PS4 baixa zlib 1.3.1 headers separadamente (SHA-256: 17e88863...).

### 3.2 orbis-compat/ (overlay)

```
orbis-compat/
├── include/                   # Headers PS4-specific sobrepondo OpenOrbis
│   ├── signal.h               # Declaração void* em vez de caddr_t para ptrace
│   └── ...                    # Outros overrides documentados
├── vkloader/                  # Vulkan entry-point shim (target ps4-vkloader)
│   └── CMakeLists.txt
├── build/
│   └── liborbis-compat.a      # Biblioteca de compatibilidade
├── cmake/                     # Módulos CMake auxiliares
└── scripts/ps4/
    ├── make-pkg.sh             # Empacotador
    ├── log-receiver.py         # Receptor UDP de logs (orbis_netlog, porta 18194)
    └── check-env-knobs.sh      # Verificador de variáveis de ambiente RADV
```

### 3.3 Mesa/RADV (mesa/)

```
mesa/
├── build-orbis/
│   └── src/amd/vulkan/
│       └── libvulkan_radeon.a    # RADV compilado para PS4 (~25 MB)
└── mesa-ps4/                     # Fonte (nem sempre presente no bundle)
    ├── src/amd/common/
    │   ├── ac_orbis_drm.c        # Winsys PS4: GNM em vez de DRM
    │   └── ac_gpu_info.c         # Topologia GPU Liverpool/Gladius
    └── src/amd/vulkan/
        └── wsi/
            └── wsi_orbis.c       # WSI VideoOut PS4
```

### 3.4 toolchain/orbis-sdk.cmake

Toolchain CMake que define:
- CMAKE_C_COMPILER, CMAKE_CXX_COMPILER → clang/clang++ com target x86_64-pc-freebsd12-elf
- Flags: -march=btver2 -mno-avx -fPIC -funwind-tables -pie
- Linker script: sdk/link.x
- CRT: sdk/lib/crt1.o
- Libs: libc++, libc++abi, libunwind, libc, libm, libclang_rt.builtins
- Stubs: libkernel, libSceGnmDriver, libSceVideoOut, libSceAudioOut, etc.
- Define: PS4=1, ORBIS_COMPAT_DIR, ORBIS_MESA_SRC, ORBIS_MESA_BUILD

---

## 4. Mesa PS4 (orbis-ports/mesa-ps4)

### 4.1 Repositório

- URL: https://github.com/orbis-ports/mesa-ps4
- Branch: orbis (fork de mesa/mesa)
- Base commit inspecionada: 1a59cc147b54e3970814b37313e2f27357672e9d

### 4.2 ac_orbis_drm.c — Winsys PS4

Substitui drivers/dri/drm. Funcionalidades principais:

```c
// Sem DRM kernel driver. Submissão direta via GNM:
sceGnmSubmitCommandBuffers(numBuffers, buffers, sizes, ...)

// Alocação de memória GPU:
sceKernelAllocateDirectMemory(start, end, len, alignment,
                               memoryType, &directMemoryOffset)
sceKernelMapNamedDirectMemory(&virtualAddr, len, prot, flags,
                               directMemoryOffset, 0, name)

// Informações do hardware:
sceKernelGetDirectMemorySize() → budget total
sceKernelIsNeoMode() → Liverpool=0, Gladius(Pro)=1

// Fences via fence-slots (não drmSyncobjWait):
sceGnmInsertWaitSemaphoreToken(...)
sceGnmWaitSemaphoreToken(...)
```

Topologia hardcoded (pre-patch 0001):
- num_shader_engines = 2 (Liverpool)
- device_id = 0x9920 (Liverpool)

Topologia com patch 0001:
- sceKernelIsNeoMode() ? CHIP_GLADIUS(0x9924, 36CU, 4SE) : CHIP_LIVERPOOL(0x9920, 18CU, 2SE)

### 4.3 wsi_orbis.c — VideoOut WSI

```c
// Abertura do VideoOut
sceVideoOutOpen(0xFF,                          // user (0xFF = EVERYONE)
                ORBIS_VIDEO_OUT_BUS_TYPE_MAIN,
                0, &bufferAttributes)

// Configuração de buffers
sceVideoOutSetFlipRate(handle, 0)              // 60 Hz
sceVideoOutAddFlipEvent(handle, &equeue, NULL)
sceVideoOutRegisterBuffers(handle, 0, buffers, numBuffers, &attributes)

// Apresentação
sceVideoOutSubmitFlip(handle, bufferIndex, flipMode, flipArg)
sceVideoOutGetFlipStatus(handle, &flipStatus)
// acquire() aguarda flipStatus.numFlipPending < threshold
```

Formato correto: A8R8G8B8 = 0x80000000 (NÃO definido no SDK, descoberto empiricamente)

Triple buffering: 3 buffers, acquire() aguarda numFlipPending

### 4.4 Patches Mesa (orbis-win/src/mesa-patches-ps4/)

48 patches totais:

| Range | Descrição |
|---|---|
| 0001 | Gladius/Neo detection em ac_orbis_drm.c |
| 0002-0003 | CPU aliases e diagnóstico de hang |
| 0004 | Raster config 4-SE para Neo Pro |
| 0005-0006 | Probe de hardware ID via compute shader |
| 0007-0008 | Fence-slot timeout e retenção de IB |
| 0009-0012 | Dump de shaders e índices em hang fatal |
| 0013-0014 | Topologia GPU (shader engines, CU masks) |
| 0015-0019 | Descriptor set tracing |
| 0020-0026 | Diagnóstico avançado de descriptors |
| 0027-0032 | WSI diagnostics, acquire tracing |
| 0033-0036 | Queue submit e pipeline tracing |
| 0037-0040 | WSI handoff e scaling |
| 0041 | Resync com árvore Mesa enviada (tree resync) |
| 0042 | VA retire e honest heap sizes (CRÍTICO) |
| 0043-0048 | Diagnósticos adicionais |

> Patches 0041-0042 são os mais importantes para produção:
> 0041 = resync com shipped binaries; 0042 = corrige memory window exhaustion.

---

## 5. Vulkan Entry-Point Shim (vkloader)

### 5.1 Funcionalidade

No PS4, não existe Vulkan ICD loader dinâmico. O vkloader:
1. É compilado como biblioteca estática linkada no eboot
2. Linka libvulkan_radeon.a via --whole-archive
3. Expõe vkGetInstanceProcAddr e vkGetDeviceProcAddr
4. Redireciona para ICD interno do RADV:
   - vkGetInstanceProcAddr → vk_icdGetInstanceProcAddr
   - vkGetDeviceProcAddr → vk_common_GetDeviceProcAddr

### 5.2 Dependências de Link (do radv-prx-ps4.sh)

```sh
-Wl,--whole-archive libvulkan_radeon.a -Wl,--no-whole-archive
libz.a                    # shader disk cache (deflate/inflate/crc32)
-lSceGnmDriver            # command buffers GPU
-lSceVideoOut             # WSI VideoOut
```

Wraps de memória para PRX:
- malloc, calloc, realloc, free, memalign, aligned_alloc, posix_memalign
- strdup, strndup, asprintf, vasprintf
- Operadores C++: new, delete

### 5.3 Workaround de Símbolos Fracos

```sh
# Mesa usa weak symbols para funcionalidades opcionais
# No PRX, lld trata weak symbol como import obrigatório
# Workaround: resolver todos para 0 via linker script
llvm-nm -g archive | awk '$1 == "w" {print $2}' | sort | \
    awk '{print "PROVIDE_HIDDEN(" $0 " = 0);"}'
```

---

## 6. Variáveis de Ambiente RADV

Lidas via setenv() antes de vkCreateInstance:

| Variável | Efeito |
|---|---|
| RADV_DEBUG=info | Dump de radeon_info (NÃO funciona no PS4 — sem stdout) |
| ORBIS_TESS_WORKGROUPS | Configuração de tessellation |
| ORBIS_TF_BASE_BIAS | Configuração de transform feedback |
| ORBIS_NUM_SE | Override número de shader engines |
| ORBIS_PROBE_HW_ID=1 | Habilita probe de HW_ID via compute shader |
| ORBIS_MEASURED_CU_MASK=1 | Aplica CU bitmap medido ao spi_cu_en |
| ORBIS_DUMP_HUNG=1 | Dump de IB em hang fatal |
| ORBIS_FOLLOW_HUNG=1 | Descriptor walk em hang fatal |
| ORBIS_TRACE_GTA_DESC=1 | Trace de descriptor updates |

Lidas de /data/prospero-win/radv.env no PS4 (via setenv por pw_radv_load_env()).

> PROBLEMA: getenv() no PS4 retorna NULL para variáveis de ambiente normais.
> A solução é setenv() early em main() ANTES de vkCreateInstance,
> porque RADV é linkado estaticamente e compartilha o mesmo environ.
> Isso FALHA em PRX (compartilhamento via dlopen): a PRX tem seu próprio environ.

---

## 7. Relação com nosso OpenOrbis v0.5.4

| Aspecto | OpenOrbis v0.5.4 local | orbis-sdk-v1 bundle |
|---|---|---|
| Estrutura sdk/ | Idêntica | Idêntica |
| Compilador LLVM | 18 (nosso 18.1.3) | 18 (pinado) |
| CRT (crt1.o) | Presente | Presente |
| libc (musl) | Presente | Presente |
| libc++ | Mais antigo | LLVM 18 |
| orbis-compat/ | AUSENTE | Presente |
| Mesa headers | AUSENTE | Presente |
| libvulkan_radeon.a | AUSENTE | Presente (~25 MB) |
| vkloader/ | AUSENTE | Presente |
| libz.a | AUSENTE | Presente (sem headers) |
| Vulkan ICD | AUSENTE | Funcional |

**Conclusão:** Nosso OpenOrbis v0.5.4 cobre apenas a parte SDK. O bundle adiciona
orbis-compat + Mesa + RADV + vkloader. São componentes distintos e inseparáveis.

---

## 8. Uso do Bundle como Ambiente Independente

**É possível** usar o bundle sem substituir nossa instalação atual:

Opção A — Bundle em diretório separado:
```sh
mkdir -p ~/ps4-gladius/sdk
cd ~/ps4-gladius/sdk
wget https://github.com/orbis-ports/orbis-porting-kit/releases/download/orbis-sdk-v1/orbis-sdk-v1.tar.gz
sha256sum -c <(echo "f4f079... orbis-sdk-v1.tar.gz")
tar -xzf orbis-sdk-v1.tar.gz
# Bundle disponível em ~/ps4-gladius/sdk/orbis-sdk-v1
# Nossa instalação em ~/.local/opt/openorbis-ps4-toolchain-v0.5.4 permanece intacta
```

Opção B — Projetos distintos:
- PokemonStadiumRecomp continua usando ~/.local/opt/openorbis-ps4-toolchain-v0.5.4
- Novo target ps4_vulkan_triangle usa SDK bundle via PS4_SDK_BUNDLE

**NÃO é necessário substituir** a instalação existente. Os diretórios são independentes.

---

## 9. Referências

Arquivos principais auditados:
- /tmp/ps4-gta4-reference-audit-20261127/orbis-win/scripts/fetch-sdk.sh
- /tmp/ps4-gta4-reference-audit-20261127/orbis-win/scripts/radv-prx-ps4.sh
- /tmp/ps4-gta4-reference-audit-20261127/orbis-win/docs/FINDINGS.md
- /tmp/ps4-gta4-reference-audit-20261127/orbis-win/docs/PLAN.md
- /tmp/ps4-gta4-reference-audit-20261127/orbis-win/src/mesa-patches-ps4/README.md
- /tmp/ps4-gta4-reference-audit-20261127/orbis-win/src/native/pw_vulkan_radv_ps4.c
- /tmp/ps4-gta4-reference-audit-20261127/orbis-win/patches/0001-orbis-gladius-neo-detection.patch
- /tmp/ps4-gta4-reference-audit-20261127/orbis-win/patches/0012-radv-wsi-cursor-composite.patch
- /tmp/ps4-gta4-reference-audit-20261127/gta4-ps4/ps4/build-clean.sh
- /tmp/ps4-gta4-reference-audit-20261127/gta4-ps4/glue/CMakeLists.txt

*Auditoria realizada em 2026-11-27. Nenhum código do projeto principal foi modificado.*
