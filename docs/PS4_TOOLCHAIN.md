# Fase 2 — Toolchain OpenOrbis

## Resultado

O ambiente compilou e linkou testes isolados para o formato PS4 usando o
[OpenOrbis PS4 Toolchain v0.5.4](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain).
O pacote OpenOrbis fornece o sysroot e ferramentas PS4; os compiladores, linker,
archiver e CMake são ferramentas Linux host configuradas para cross-compilar.
Não foi usado GCC nem biblioteca Linux para produzir os executáveis.

## Ambiente verificado

| Item | Resultado |
|---|---|
| Distribuição | Ubuntu 24.04.4 LTS (Noble) |
| WSL | WSL2; kernel reportado por `uname -a`: `6.6.87.2-microsoft-standard-WSL2`. `wsl --version` não foi consultado no host Windows. |
| Arquitetura | `x86_64` |
| CMake | 3.28.3 |
| Ninja | 1.11.1 |
| Clang/Clang++ | 18.1.3 |
| LLD | 18.1.3 |
| LLVM ar/ranlib | 18.1.3 |
| Git | 2.43.0 |
| .NET SDK/runtime | 8.0.134 / 8.0.34 |

Git e GCC já estavam disponíveis. CMake, Ninja, Clang e LLD foram instalados
para os testes; .NET 8 foi instalado para contornar a incompatibilidade do
empacotador precompilado descrita em [PS4_PKG.md](./PS4_PKG.md).

## Instalação OpenOrbis encontrada

Raiz do sysroot:

```text
~/.local/opt/openorbis-ps4-toolchain-v0.5.4
```

O pacote v0.5.4 não contém `clang`, `clang++`, `as`, `ld.lld` ou `llvm-ar`.
Os componentes efetivamente usados foram:

| Função | Arquivo usado |
|---|---|
| Compilador C | `/usr/bin/clang-18` |
| Compilador C++ | `/usr/bin/clang++-18` |
| Assembler | Assembler integrado do Clang |
| Linker | `/usr/bin/ld.lld-18` |
| Archiver / ranlib | `/usr/bin/llvm-ar-18` / `/usr/bin/llvm-ranlib-18` |
| Sysroot e linker script | `$OO_PS4_TOOLCHAIN` e `$OO_PS4_TOOLCHAIN/link.x` |
| Start-up | `$OO_PS4_TOOLCHAIN/lib/crt1.o` |
| Headers C | `$OO_PS4_TOOLCHAIN/include` |
| Headers C++ | `$OO_PS4_TOOLCHAIN/include/c++/v1` |
| Conversão para OELF/SELF | `$OO_PS4_TOOLCHAIN/bin/linux/create-fself` |
| Geração GP4 | `$OO_PS4_TOOLCHAIN/bin/linux/create-gp4` |
| Leitor OELF | `$OO_PS4_TOOLCHAIN/bin/linux/readoelf` |
| SFO e PKG | `$OO_PS4_TOOLCHAIN/bin/linux/PkgTool.Core` (com a limitação descrita em [PS4_PKG.md](./PS4_PKG.md)) |

Entre os arquivos encontrados no sysroot estão `libc.a`, `libc++.a`,
`libc++abi.a`, `libkernel.so`, `libSDL2.a`, `libSDL2_image.a` e bibliotecas
importadas `libSce*.so`, além de headers de libc, libc++ e APIs PS4. O build
mínimo liga `libc.a`, `libkernel.so` e, no C++, `libc++.a`; todos vêm do sysroot
OpenOrbis.

## Target, ABI e C++

O triple efetivamente selecionado e consultado no Clang foi:

```text
x86_64-pc-freebsd12-elf
```

O ELF intermediário é ELF64 little-endian, x86-64, PIE (`ET_DYN`). Depois de
`create-fself`, o OELF reporta ABI FreeBSD e tipo específico `0xfe10`. Isso
confirma a arquitetura/ABI esperadas pelo fluxo OpenOrbis; não é um executável
Linux apesar de o ELF de entrada ainda indicar `System V`.

O teste compilou com `-std=c++20`, incluiu `<vector>`, `<span>` e `<numeric>` e
linkou com a libc++ do sysroot. Portanto, C++20 e STL básica foram confirmados
para este teste; isso não certifica, por si só, toda a superfície C++20
necessária pelo jogo ou suas dependências.

## Referências consultadas

- [Repositório e documentação OpenOrbis](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain)
- Documentação distribuída com v0.5.4: `README.md`, `docs/MD/Building Homebrew.md`
  e `bin/linux/README.md`. O README descreve `create-fself` como gerador de
  `eboot.bin`/PRX, `create-gp4` como gerador GP4, `readoelf` como leitor do
  formato ELF modificado e LibOrbisPkg como ferramenta de SFO/PKG.
