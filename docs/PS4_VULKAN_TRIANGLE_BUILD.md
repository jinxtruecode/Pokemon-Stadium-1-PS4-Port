# PS4 Vulkan Triangle Smoke Test — Relatório de Build e Empacotamento (Fase 5.3C)

**Data:** 2026-11-27  
**Commit de Referência:** `d2029c67bc1282e8feef93a42b6036de8b68defd`  
**Host:** Linux x86_64 (Ubuntu 24.04 LTS)  
**Status do Build:** Sucesso integral (ELF, SELF e PKG gerados e validados)  

---

## 1. Proveniência e Integridade do Bundle

O bundle `orbis-sdk-v1` foi baixado e validado em diretório externo sem interferir no ambiente OpenOrbis v0.5.4 existente no sistema (`~/.local/opt/openorbis-ps4-toolchain-v0.5.4`).

| Atributo | Valor Registrado | Status |
|---|---|---|
| Origem | `https://github.com/orbis-ports/orbis-porting-kit/releases/download/orbis-sdk-v1/orbis-sdk-v1.tar.gz` | Validado |
| Tarball SHA-256 | `f4f079a4df334b46a76996f895283904283d6a006f97102aafaa53d4ecfc9622` | **Idêntico** |
| BUNDLE.txt SHA-256 | `b86155980a3f47d48f2dec7b55559afc41dcb6039020358ec001f5a0b6ec5639` | **Idêntico** |
| Verificação interna (`verify.sh`) | 1932 arquivos conferidos contra SHA256SUMS, pareamento Mesa <-> orbis-compat verificado | **Aprovado** |
| Localização temporária | `/tmp/ps4-vulkan-triangle-20261127/orbis-sdk-v1` | Isolado |

---

## 2. Ferramentas e Ambiente de Compilação

| Ferramenta | Caminho no Host | Versão Identificada |
|---|---|---|
| Compilador C/C++ | `/usr/lib/llvm-18/bin/clang` | Clang 18.1.3 (1ubuntu1) |
| Linker | `/usr/lib/llvm-18/bin/ld.lld` | LLD 18.1.3 |
| Arquivador | `/usr/lib/llvm-18/bin/llvm-ar` | LLVM 18.1.3 |
| Gerador de Build | `/usr/bin/ninja` | 1.11.1 |
| CMake | `/usr/bin/cmake` | 3.28.3 |
| Shader Compiler | `/tmp/ps4-vulkan-triangle-20261127/tools/glslang/bin/glslangValidator` | Khronos 16.6.0 (SPIR-V 1.6) |
| SELF Converter | `orbis-sdk-v1/sdk/bin/linux/create-fself` | OpenOrbis FSELF |
| Package Builder | `orbis-sdk-v1/sdk/bin/linux/PkgTool.Core` | OpenOrbis PkgTool (.NET) |

---

## 3. Registro de Execução do Build

O processo foi automatizado pelo script [scripts/build.sh](file://~/stadiumPS4/PokemonStadiumRecomp/ps4_test/ps4_vulkan_triangle/scripts/build.sh):

```bash
./ps4_test/ps4_vulkan_triangle/scripts/build.sh
```

### 3.1 Etapas de Compilação Executadas
1. **Compilação de shaders:**
   `glslangValidator -V triangle.vert --vn triangle_vert_spv -o triangle_vert_spv.h`  
   `glslangValidator -V triangle.frag --vn triangle_frag_spv -o triangle_frag_spv.h`
2. **Compilação do Shim Vulkan:**
   `clang -c vkloader.c -o ps4-vkloader/vkloader.c.obj`  
   `clang -c vkthunks.c -o ps4-vkloader/vkthunks.c.obj`  
   `llvm-ar qc ps4-vkloader/libps4-vkloader.a ...`
3. **Compilação da Aplicação:**
   `clang --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -D__PS4__ ... -c src/triangle.c`
4. **Linkagem Estática com RADV:**
   Linkagem contra `libps4-vkloader.a`, `libvulkan_radeon.a` (Mesa estático), `liborbis-compat.a`, `libz.a`, `crt1.o` e stubs (`-lSceGnmDriver -lSceVideoOut -lc -lkernel -lc++`).
5. **Geração do SELF Assinado:**
   `create-fself -in=triangle -out=triangle.oelf --eboot eboot.bin --paid 0x3800000000000011`

---

## 4. Empacotamento e Validação do PKG

* **Title ID Utilizado:** `BREW00083` (Title ID de testes previamente estabelecido).
* **Content ID Gerado:** `IV0000-BREW00083_00-BREW000830000000`.
* **Compatibilidade OpenSSL 1.1:** O `PkgTool.Core` requer os símbolos de `libssl.so.1.1` e `libcrypto.so.1.1` em conjunto com a variável `DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1`. A biblioteca foi resolvida automaticamente pelo pipeline do script em `${HOME}/.cache/orbis-ports/openssl11/lib`.

### 4.1 Relatório do `pkg_validate`
O comando `PkgTool.Core pkg_validate --verbose` foi executado sobre o pacote gerado, obtendo **aprovação em todos os 28 testes de estrutura e criptografia**:
* `[OK] (Limit) PKG Size @ 0x418` (alinhamento a 0x8000 confirmado)
* `[OK] (Hash) Content Digest @ 0x2920`
* `[OK] (Hash) Game Digest @ 0x2940` (digest da imagem PFS)
* `[OK] (Hash) Header Digest @ 0x2960`
* `[OK] (Hash) Major Param Digest @ 0x29A0`
* `[OK] (Hash) Param Digest @ 0x29C0`
* `[OK] (Hash) ICON0_PNG digest @ 0x2DE0`
* `[OK] (Hash) PFS Signed Digest @ 0x460`
* `[OK] (Signature) PKG Header Signature @ 0x1000`
* `[OK] (Signature) Debug RIF Signature @ 0x3AF0`

---

## 5. Artefatos Finais Gerados

Todos os arquivos compilados e empacotados foram alocados fora do repositório, em `/tmp/ps4-vulkan-triangle-20261127/`:

| Artefato | Caminho do Arquivo | Tamanho | SHA-256 |
|---|---|---|---|
| **ELF** | `/tmp/ps4-vulkan-triangle-20261127/build/triangle` | 26 MB | `a582976208a2c0f29c0e0dd9720a31a380773980ff521660ff2ef3be0c60979e` |
| **SELF (eboot)** | `/tmp/ps4-vulkan-triangle-20261127/build/eboot.bin` | 25 MB | `1d7b4dfeeb35ed8f7213d84135b9603f228c6e776939a04a79fbb46edfd94d7b` |
| **PKG** | `/tmp/ps4-vulkan-triangle-20261127/pkg/IV0000-BREW00083_00-BREW000830000000.pkg` | 27 MB | `75c105d6d7abe77536c3abe5e384929399fdb07dbef56d3d08042923265d7464` |

---

## 6. Status do Teste Físico e Limitações do Console

### 6.1 Status Atual
* **Compilação e Linkagem:** Validada com sucesso (100%).
* **Integridade Estrutural do Pacote:** Validada com sucesso (100%).
* **Execução Física no Console:** **Pendente de teste em hardware real com GoldHEN.**

### 6.2 Bloqueador Técnico: Firmware 13.50
O console do usuário opera na versão oficial de **Firmware 13.50**.
1. O driver Mesa RADV necessita de acesso irrestrito às syscalls da GPU (`SceGnmDriver`) e do subsistema de memória direta (`sceKernelAllocateDirectMemory`), funções habilitadas em consoles destravados via **GoldHEN**.
2. Os testes do projeto de referência (GTA4-PS4) foram executados e homologados exclusivamente nos **Firmwares 9.00 e 9.60**.
3. **Não existe exploit de kernel ou GoldHEN público para Firmware 13.50.** Em firmware oficial 13.50 sem jailbreak, o instalador de pacotes (`Package Installer`) não está disponível e o sistema recusa a instalação de pacotes fake-signed (`fself`).
4. **Conclusão:** O teste físico em hardware real fica condicionado à disponibilização de um console em firmware compatível com GoldHEN.

> **CORREÇÃO (2026-11-28):** as afirmações acima estão desatualizadas/incorretas.
> O console do projeto opera o FW 13.50 **com GoldHEN v2.4b18.14** (o jailbreak
> público Slopkit+Relapse cobre 13.02–13.52 desde 2026-09-19; o GoldHEN
> adicionou suporte ao 13.50 em 2026-09-21). O teste físico foi **executado com
> sucesso**: 1024/1024 frames apresentados na GPU Liverpool via RADV
> (Vulkan 1.3.359) — ver `PS4_VULKAN_TRIANGLE_PHYSICAL_TEST_REPORT.md`.
> Nota de packaging: o PKG original deste build falhou no lançamento por falta
> de `sce_module/*.prx` (`PRX_SCE_MODULE_LOAD_ERROR`, 0xa0020102); o `build.sh`
> deste diretório foi corrigido para incluir os PRXs (libc.prx, libSceFios2.prx).
