# Correção 1 do HelloWorld PS4: caminho do `DT_SCE_FILENAME`

## Escopo

Foi aplicada exclusivamente a primeira correção autorizada: o `create-fself`
agora recebe o nome relativo do ELF, em vez do caminho absoluto do WSL. A regra
está em [`ps4_test/CMakeLists.txt`](../ps4_test/CMakeLists.txt): usa
`$<TARGET_FILE_NAME:...>` como entrada e executa a ferramenta no diretório de
build.

Os artefatos foram gerados em:

```text
/tmp/ps4-helloworld-fix1-20261121-1343/build/
```

O build não substituiu os arquivos de `ps4_test/build/`. Não foram alterados
TITLE_ID, CONTENT_ID, PARAM.SFO, a versão da toolchain ou o conteúdo do
aplicativo. Não foram adicionados módulos PRX. Nenhuma instalação ou execução
no console foi feita.

## Comando de geração do SELF

O build isolado executou o `create-fself` da OpenOrbis Toolchain v0.5.4 com o
diretório binário como working directory e o nome relativo como entrada:

```sh
cd /tmp/ps4-helloworld-fix1-20261121-1343/build &&
/usr/bin/cmake -E env \
  OO_PS4_TOOLCHAIN=~/.local/opt/openorbis-ps4-toolchain-v0.5.4 \
  ~/.local/opt/openorbis-ps4-toolchain-v0.5.4/bin/linux/create-fself \
  -in=ps4_test_cpp.elf \
  -out=/tmp/ps4-helloworld-fix1-20261121-1343/build/ps4_test_cpp.oelf \
  --eboot=/tmp/ps4-helloworld-fix1-20261121-1343/build/eboot_ps4_test_cpp.bin \
  --paid=0x3800000000000011
```

## Validação do OELF e SELF

O `DT_SCE_FILENAME` foi lido do dynamic string table SCE do OELF, não inferido
somente do comando:

```text
DT_SCE_FILENAME=ps4_test_cpp.elf
```

A string correspondente também está presente no SELF, e a sequência
`~/` não aparece no SELF nem no valor de `DT_SCE_FILENAME`.
As verificações binárias passaram.

Cabeçalhos observados:

| Artefato | Resultado |
|---|---|
| OELF | ELF64 little-endian, OSABI FreeBSD (9), x86-64 (62), `ET_SCE_DYNEXEC` (`0xfe10`), 9 program headers |
| SELF | Magic `0x1d3d154f`, 8 segmentos, 500.720 bytes |
| ELF embutido no SELF | OSABI FreeBSD (9), `ET_SCE_DYNEXEC` (`0xfe10`), x86-64 (62), 9 program headers |

Esses resultados validam a estrutura e a alteração do nome embutido; não
comprovam que o console aceitará ou executará o aplicativo.

## PKG e PARAM.SFO

Novo PKG:

```text
/tmp/ps4-helloworld-fix1-20261121-1343/build/pkg-output/IV0000-BREW00083_00-HELLOWORLD000000.pkg
```

O empacotamento manteve os mesmos metadados. O hash do `param.sfo` novo é
idêntico ao original. Os campos impressos pelo empacotador incluem:

```text
TITLE_ID=BREW00083
CONTENT_ID=IV0000-BREW00083_00-HELLOWORLD000000
APP_VER=1.00
SYSTEM_VER=0
CATEGORY=gd
APP_TYPE=1
```

`pkg_validate` foi executado no novo pacote e aceitou os limites, hashes,
assinaturas e digests listados pelo validador (`[OK]`). O script de
empacotamento também extraiu o PKG e confirmou que o `eboot.bin` extraído é
idêntico ao SELF usado no staging. O tamanho do PKG continua 6.619.136 bytes.

## Comparação de hashes

SHA-256 antes e depois; os caminhos “original” são os artefatos preservados em
`ps4_test/build/`, e os caminhos novos estão no diretório isolado acima.

| Artefato | Original | Novo | Resultado |
|---|---|---|---|
| ELF `ps4_test_cpp.elf` | `5c90b287fe56b731efffb01e4d76f8429a3f83409f84836c19e02058c4052542` | `5c90b287fe56b731efffb01e4d76f8429a3f83409f84836c19e02058c4052542` | Idêntico |
| OELF `ps4_test_cpp.oelf` | `f79061893a8c015d817fda9934e27c2be356fdf2f0d1cf26f53d4aa17553c77f` | `cbccc8e09d38126954727d03fa8441272b6a996c70ad10fdfdb94d8810b51d33` | Mudou |
| SELF `eboot_ps4_test_cpp.bin` / `eboot.bin` | `8bafcf693ddf71f980a91969005e7a43428d8671853c0e25e68e1b736be71d4c` | `8cfa40c67c18df837cb646a105ce695752d14deb6651125d474d31388cf48087` | Mudou; 500.784 → 500.720 bytes |
| `sce_sys/param.sfo` | `e49d54db94fbfdc6146f8e50fd0e0d2bbed14efcd897b865b67ac63cbb52b488` | `e49d54db94fbfdc6146f8e50fd0e0d2bbed14efcd897b865b67ac63cbb52b488` | Idêntico |
| `sce_sys/icon0.png` | `96d5f54c31b071a72bba1f05fcbf70c23df2a2c6b9edb2a25d8f44f05f827e63` | `96d5f54c31b071a72bba1f05fcbf70c23df2a2c6b9edb2a25d8f44f05f827e63` | Idêntico |
| PKG | `ffc97b2b15bce346c921033c1ff9b6f7bab88f13d0aaa8ee80b46dc1cc22f5e1` | `8c4e9f0d00833ddcad61167fe92f2700e8de20a2615e0165663d229abcdac1ee` | Mudou; 6.619.136 bytes em ambos |

O ELF de entrada, o PARAM.SFO e o ícone permaneceram idênticos. As diferenças
no OELF, SELF e PKG decorrem da nova geração com o nome de entrada relativo e
da incorporação desse SELF no pacote. O SHA-256 do PKG original continuou
`ffc97b2b15bce346c921033c1ff9b6f7bab88f13d0aaa8ee80b46dc1cc22f5e1`.

## Resultado e próximo passo

A correção autorizada foi implementada e validada estruturalmente; o novo PKG
passou em `pkg_validate`. Isso não determina ainda se a alteração resolve a
mensagem de dados corrompidos no PS4. A diferença de módulos PRX identificada
no diagnóstico anterior continua sem alteração e fora do escopo desta correção.

O próximo passo é aguardar autorização para instalar e testar este PKG no
console, mantendo o pacote original preservado.
