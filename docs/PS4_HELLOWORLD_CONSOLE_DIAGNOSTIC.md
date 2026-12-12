# Diagnóstico do HelloWorld no PS4

## Contexto informado

O console é um PS4 desbloqueado no firmware 13.50 com HEN. O PKG instala, mas
ao iniciar o sistema mostra “Os dados do aplicativo estão corrompidos”. A
versão exata do HEN não foi informada.

## Conclusão

O PKG é estruturalmente consistente e o `PARAM.SFO` coincide com os valores
usados pelo HelloWorld oficial da OpenOrbis. Isso é compatível com a instalação
bem-sucedida, mas não valida o SELF nem as dependências necessárias ao iniciar
o processo.

O indício mais concreto no artefato é que o OELF e o SELF contêm, em
`DT_SCE_FILENAME`, o caminho absoluto do ELF no host:

```text
~/stadiumPS4/PokemonStadiumRecomp/ps4_test/build/ps4_test_cpp.elf
```

Esse valor foi embutido porque a regra CMake chama `create-fself` com
`-in=<caminho absoluto>`. O sample oficial usa um caminho relativo. É uma
diferença de formato/metadado do executável e um suspeito forte para rejeição no
lançamento; não foi possível provar que seja, isoladamente, a causa da mensagem
do console.

Há também uma diferença de conteúdo relevante: o PKG atual inclui somente
`eboot.bin`, `param.sfo` e `icon0.png`, enquanto o HelloWorld oficial da
OpenOrbis inclui módulos em `sce_module/` e `sce_sys/about/right.sprx`. O
binário C++ tem imports de libc/pthread. A ausência desses módulos pode causar
falha ao resolver dependências, embora a documentação de empacotamento da
OpenOrbis não os declare obrigatórios para todo aplicativo.

Por fim, existe um relato upstream muito semelhante: PKG instalado com sucesso
e falha ao iniciar; comentários relatam sucesso ao voltar ao `create-fself`
antigo ou à toolchain 0.5.2. Isso reforça a suspeita sobre o SELF produzido pela
toolchain 0.5.4, mas não identifica a causa raiz nem confirma o mesmo firmware
ou HEN.

**Não reconstruí nem alterei o PKG.** O único arquivo criado nesta investigação
é este diagnóstico.

## Evidências dos artefatos atuais

Artefatos em `ps4_test/build/`:

| Item | Caminho relativo ao repositório | Evidência |
|---|---|---|
| PKG | `ps4_test/build/pkg-output/IV0000-BREW00083_00-HELLOWORLD000000.pkg` | 6.619.136 bytes; SHA-256 `ffc97b2b15bce346c921033c1ff9b6f7bab88f13d0aaa8ee80b46dc1cc22f5e1` |
| SELF no staging | `ps4_test/build/PS4_PKG/eboot.bin` | 500.784 bytes; SHA-256 `8bafcf693ddf71f980a91969005e7a43428d8671853c0e25e68e1b736be71d4c` |
| SFO no staging | `ps4_test/build/PS4_PKG/sce_sys/param.sfo` | 504 bytes; SHA-256 `e49d54db94fbfdc6146f8e50fd0e0d2bbed14efcd897b865b67ac63cbb52b488` |
| ELF intermediário | `ps4_test/build/ps4_test_cpp.elf` | Entrada de `create-fself` |
| OELF | `ps4_test/build/ps4_test_cpp.oelf` | ELF64 x86-64, FreeBSD OSABI, tipo `ET_SCE_DYNEXEC (0xfe10)` |

O PKG passou por `pkg_validate`; os hashes e assinaturas estruturais listados
pelo validador foram aceitos. O SELF no staging é idêntico ao SELF extraído do
PKG e ao `eboot_ps4_test_cpp.bin` gerado pelo build. O fluxo usado está em
[`ps4_test/package.sh`](../ps4_test/package.sh); detalhes do empacotador e da
validação estão em [`PS4_PKG.md`](./PS4_PKG.md). Isso comprova consistência
entre esses arquivos, não validade de execução no firmware.

### PARAM.SFO

O SFO extraído do PKG preserva todos os campos semânticos do staging. O
empacotador acrescentou `PUBTOOLINFO` e `PUBTOOLVER`, comportamento observado
também no fluxo de empacotamento documentado.

| Campo | Valor | Avaliação |
|---|---|---|
| `TITLE_ID` | `BREW00083` | Igual ao HelloWorld oficial |
| `CONTENT_ID` | `IV0000-BREW00083_00-HELLOWORLD000000` | Igual ao oficial e consistente com o nome do PKG |
| `CATEGORY` | `gd` | Categoria de aplicativo digital, igual ao oficial |
| `APP_TYPE` | `1` | Igual ao oficial |
| `APP_VER`, `VERSION` | `1.00` | Igual ao oficial |
| `SYSTEM_VER` | `0` | Igual ao valor configurado pelo sample oficial |
| `ATTRIBUTE`, `DOWNLOAD_DATA_SIZE` | `0` | Igual ao oficial |
| `TITLE` | `OpenOrbis Toolchain Test` | Difere apenas no texto exibido |

Não há evidência de incompatibilidade do SFO com firmware 13.50. Em particular,
`SYSTEM_VER=0` é o valor usado pelo sample oficial; não encontrei um requisito
de versão mínima no SFO que explique a rejeição.

### Estrutura, caminhos e permissões

O GP4 atual, gerado por [`ps4_test/package.sh`](../ps4_test/package.sh), lista
somente:

```text
eboot.bin
sce_sys/param.sfo
sce_sys/icon0.png
```

O extrator do PKG encontrou o `eboot.bin` no PFS e o `keystone`; PARAM.SFO e
ICON0_PNG são entradas próprias do contêiner PKG. O ícone é PNG RGB de
512×512, sem alpha. Os arquivos no staging têm modo `0644`; os diretórios,
`0755`. O GP4 não define permissões especiais. Não há evidência de que o modo
POSIX dos arquivos seja a causa.

O pacote não contém:

```text
sce_module/libc.prx
sce_module/libSceFios2.prx
sce_sys/about/right.sprx
```

Esses três caminhos constam no Makefile do HelloWorld upstream e os dois PRX de
`sce_module/` existem na instalação local da toolchain 0.5.4. O ELF atual tem
imports de libc/pthread, incluindo `open`, `close`, `mmap`, `munmap`,
`pthread_mutex_*`, `pthread_rwlock_*` e `pthread_once`. A falta de módulos é,
portanto, uma diferença concreta que deve ser corrigida ou justificada antes
de declarar o runtime autocontido.

## SELF, ELF e `create-fself`

A regra de [`ps4_test/CMakeLists.txt`](../ps4_test/CMakeLists.txt) constrói o
ELF com o target `x86_64-pc-freebsd12-elf`, liga `libc`, `libkernel` e
`libc++`, e gera o SELF com:

```text
create-fself
  -in=~/stadiumPS4/PokemonStadiumRecomp/ps4_test/build/ps4_test_cpp.elf
  -out=~/stadiumPS4/PokemonStadiumRecomp/ps4_test/build/ps4_test_cpp.oelf
  --eboot=~/stadiumPS4/PokemonStadiumRecomp/ps4_test/build/eboot_ps4_test_cpp.bin
  --paid=0x3800000000000011
```

`--ptype`, `--sdkver` e `--fwversion` não são passados. O `create-fself` da
toolchain OpenOrbis 0.5.4 informa SDK padrão `16777297` (`0x01000051`); o
HelloWorld oficial usa o mesmo `--paid` e também deixa esses parâmetros no
padrão. O cabeçalho SELF observado tem magic `0x1d3d154f`, modo 1, endian 1,
atributos `0x12`, categoria 1, tipo de programa 1 e 8 segmentos. Esses valores
não mostram um erro óbvio de arquitetura/formato.

O problema específico é o nome embutido: o dynamic string table SCE registra o
caminho absoluto do build Linux como `DT_SCE_FILENAME`. A especificação
OpenOrbis descreve esse campo como o nome original do arquivo; o Makefile
upstream passa `-in` relativo, por exemplo
`hello_world/x64/Debug/hello_world.elf`. A string absoluta do host não existe no
console e deve ser removida de uma futura geração, passando um caminho relativo
ao ELF de entrada.

O programa atual também retorna de `main` imediatamente após imprimir e
verificar a soma. O HelloWorld oficial espera dois segundos e então permanece
em loop. Isso não explica por si só uma rejeição do SELF, mas torna o teste
difícil de observar se a execução chegar ao `main`.

## Comparação com o HelloWorld da OpenOrbis

Referência: [sample `hello_world` da OpenOrbis](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/tree/0a1aaf9dd4a92695538bdeb09fb056d06dd11725/samples/hello_world), com
[README](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/0a1aaf9dd4a92695538bdeb09fb056d06dd11725/samples/hello_world/README.md),
[Makefile](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/0a1aaf9dd4a92695538bdeb09fb056d06dd11725/samples/hello_world/Makefile) e
[código C++](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/0a1aaf9dd4a92695538bdeb09fb056d06dd11725/samples/hello_world/hello_world/main.cpp).

| Aspecto | PKG investigado | Sample oficial |
|---|---|---|
| TITLE_ID e CONTENT_ID | `BREW00083` / `IV0000-BREW00083_00-HELLOWORLD000000` | Mesmos valores |
| SFO principal | `gd`, versão `1.00`, `SYSTEM_VER=0` | Mesmos valores |
| Target e bibliotecas | x86-64 FreeBSD; libc, kernel, libc++ | Iguais |
| `create-fself --paid` | `0x3800000000000011` | Igual |
| Caminho `-in` | Absoluto do host | Relativo ao diretório do sample |
| Conteúdo adicional | Só eboot, SFO e ícone | Inclui `sce_module/libc.prx`, `libSceFios2.prx` e `sce_sys/about/right.sprx` |
| Comportamento | Retorna de `main` | Aguarda e permanece em execução |

O README upstream descreve o sample e o processo de build, mas não especifica
uma matriz de validação para firmware 13.50. É um comparativo canônico de
configuração, não uma certificação para esse firmware.

A documentação geral [Building Homebrew](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/0a1aaf9dd4a92695538bdeb09fb056d06dd11725/docs/MD/Building%20Homebrew.md)
lista `eboot.bin`, `sce_sys/param.sfo` e `sce_sys/icon0.png` como conteúdo
mínimo de um pacote. Portanto, os PRX adicionais são uma diferença em relação
ao sample C++ oficial e às dependências dele, não uma exigência universal do
formato PKG.

## Firmware 13.50 e HEN

- O console instala o PKG e o SFO coincide com o sample oficial; isso reduz a
  probabilidade de incompatibilidade básica de metadados/contêiner, mas não
  valida o executável no início do processo.
- O SDK embutido é o padrão antigo `0x01000051`, e o SFO não declara firmware
  mínimo (`SYSTEM_VER=0`). Não há evidência nos metadados de que firmware 13.50
  seja alto demais ou baixo demais.
- Não atribuo a falha ao HEN sem evidência adicional. Há um relato histórico
  [OpenOrbis issue #42](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/issues/42)
  sobre HEN com toolchain 0.2 e patch de libc via Mira Loader; ele não demonstra
  uma limitação do HEN em firmware 13.50 nem se aplica diretamente à versão
  0.5.4.

Um relato mais próximo é [OpenOrbis issue #283](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/issues/283):
o autor relata instalação bem-sucedida e erro ao iniciar; o log mostra
`processSpawn()` com `0x80aa001a`. Comentários relatam que voltar à toolchain
0.5.2 ou usar o `create-fself` antigo resolveu o caso. O relato não identifica
firmware/HEN nem prova a causa raiz, mas torna a geração do SELF pela versão
recente uma hipótese importante a testar antes de alterar o jailbreak.

## Diagnóstico provável e correções propostas

1. **SELF com `DT_SCE_FILENAME` absoluto — suspeito principal.** Regenerar em um
   diretório de build isolado, passando um caminho relativo em `-in`; confirmar
   no OELF/SELF que o campo não contém `/home/...`.
2. **Testar a regressão relatada do `create-fself`.** Depois de corrigir o
   caminho, comparar o resultado da ferramenta 0.5.4 com o `create-fself`
   anterior/0.5.2 mantendo o mesmo ELF, SFO e conteúdo do pacote.
3. **Restaurar a paridade de dependências do sample.** Empacotar os módulos
   correspondentes da mesma instalação OpenOrbis e `sce_sys/about/right.sprx`;
   validar os imports efetivos antes de concluir que são dispensáveis.
4. **Manter o processo vivo no smoke test.** Assim, a mensagem e o comportamento
   do aplicativo podem ser observados; o retorno imediato não deve ser
   confundido com falha de inicialização.
5. **Evitar colisão com o sample instalado.** Para reteste, usar um TITLE_ID
   livre e manter esse valor coerente no CONTENT_ID, no SFO e no nome do PKG.

## Procedimento de reteste após autorização

1. Preservar o PKG original e seu SHA-256; não sobrescrever nem remover a
   instalação atual.
2. Gerar um pacote de diagnóstico em outro diretório e com TITLE_ID livre.
   Usar entrada relativa para `create-fself`, manter os parâmetros de
   autenticação iguais ao sample, e incluir os módulos referenciados acima.
3. Validar o novo OELF/SELF, conferir `DT_SCE_FILENAME`, comparar o eboot do
   staging com o extraído e executar `pkg_validate`.
4. Instalar o novo pacote no mesmo PS4 com firmware 13.50 e HEN, sem alterar
   payloads. Registrar a versão exata do HEN, a mensagem/código de erro e o
   log de kernel referente a `processSpawn`/`do_execve`, se disponível.
5. Se o pacote com `create-fself` 0.5.4 falhar, repetir com o gerador anterior
   mantendo os demais arquivos idênticos. Só se ambos falharem com os artefatos
   corrigidos deve-se investigar diferenças do HEN ou do loader do firmware.

Nenhum desses retestes foi executado. Aguardarei autorização antes de modificar
ou reconstruir qualquer PKG/SELF.
