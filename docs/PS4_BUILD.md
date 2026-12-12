# Fase 2 — Compilação de teste PS4

O projeto independente em [`ps4_test/`](../ps4_test/) valida somente a
toolchain; não inclui nem altera código do jogo, RT64 ou N64ModernRuntime.
Os binários são gerados no diretório ignorado `ps4_test/build/`.

## Configuração e build

Na raiz do repositório:

```bash
export OO_PS4_TOOLCHAIN="$HOME/.local/opt/openorbis-ps4-toolchain-v0.5.4"

cmake -S ps4_test -B ps4_test/build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/ps4_test/ps4-toolchain.cmake" \
  -DOO_PS4_TOOLCHAIN="$OO_PS4_TOOLCHAIN"
cmake --build ps4_test/build --parallel
```

O CMake seleciona `x86_64-pc-freebsd12-elf`, usa o sysroot OpenOrbis e chama
`ld.lld-18` diretamente com:

```text
-m elf_x86_64 -pie --script <sysroot>/link.x --eh-frame-hdr -L<sysroot>/lib
```

O build não busca headers ou bibliotecas do host: os modos `CMAKE_FIND_ROOT_PATH`
restringem headers, bibliotecas e pacotes ao sysroot. Os comandos efetivos
linkam `-lc -lkernel` para C e `-lc -lkernel -lc++` para C++, além do
`<sysroot>/lib/crt1.o`. A compilação usa `-fPIC`, `-funwind-tables` e
`-D_POSIX_C_SOURCE=200809L`; esta última define as declarações POSIX esperadas
pelos headers do sysroot.

## Testes e resultados

- `src/main.c`: `main`, mensagem por `puts` e retorno zero; compilado em C17.
- `src/main.cpp`: teste C++20 de `std::vector`, `std::span` e
  `std::accumulate`; retorna sucesso se a soma for 17.
- `src/platform_probe.cpp`: compila e liga chamadas POSIX de filesystem,
  relógio monotônico e pthread, além de referenciar os imports reais de Pad,
  AudioOut, VideoOut e GnmDriver do sysroot. Se executado em PS4, pode testar
  arquivo em um caminho fornecido como argumento e exercita timer/thread; não
  inicializa serviços de áudio, controle, vídeo ou GPU.
- Os três alvos compilaram e linkaram com sucesso.
- `create-fself` produziu OELF e `eboot.bin` para cada alvo.

Artefatos observados:

| Teste | ELF | OELF | SELF (`eboot_*.bin`) |
|---|---|---|---|
| C | `build/ps4_test_c.elf` | `build/ps4_test_c.oelf` | `build/eboot_ps4_test_c.bin` |
| C++20 | `build/ps4_test_cpp.elf` | `build/ps4_test_cpp.oelf` | `build/eboot_ps4_test_cpp.bin` |
| APIs de plataforma | `build/ps4_test_platform.elf` | `build/ps4_test_platform.oelf` | `build/eboot_ps4_test_platform.bin` |

O probe de plataforma compilou e linkou com `libpthread.a`, `librt.a`,
`libScePad.so`, `libSceAudioOut.so`, `libSceVideoOut.so` e
`libSceGnmDriver.so`, além das bibliotecas base do sysroot. Isso prova que os
headers/import libraries permitem compilar e linkar as referências examinadas;
não prova que as APIs stub/imports realizam operações funcionais em hardware.

O comando usado para cada SELF foi equivalente a:

```bash
OO_PS4_TOOLCHAIN="$OO_PS4_TOOLCHAIN" \
  "$OO_PS4_TOOLCHAIN/bin/linux/create-fself" \
  -in=ps4_test_c.elf \
  -out=ps4_test_c.oelf \
  --eboot=eboot_ps4_test_c.bin \
  --paid=0x3800000000000011
```

O `--paid` acima é somente o identificador fornecido ao teste mínimo, não uma
chave de assinatura ou configuração de distribuição. A validação verificou os
cabeçalhos ELF do OELF (`ELF64`, x86-64, FreeBSD, tipo `0xfe10`) e a assinatura
SELF `4f 15 3d 1d`. O comando `file` identifica o `eboot.bin` como `data`, o que
é esperado para o contêiner SELF e não é evidência suficiente isoladamente.

Os executáveis não foram executados nem no Linux nem em um PS4. A compilação e
os metadados confirmam a geração do formato, não a execução em hardware.
