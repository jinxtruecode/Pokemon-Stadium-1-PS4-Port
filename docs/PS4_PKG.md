# Fase 2 — PKG mínimo

O script [`ps4_test/package.sh`](../ps4_test/package.sh) empacota o SELF C++20
gerado no teste independente. O pacote não contém ROM, BIOS ou conteúdo
comercial.

## Conteúdo e metadados

O staging usado segue a estrutura documentada pela OpenOrbis:

```text
PS4_PKG/
├── eboot.bin
└── sce_sys/
    ├── icon0.png
    └── param.sfo
```

- `eboot.bin`: saída SELF do teste C++20.
- `param.sfo`: categoria `gd`, `TITLE_ID=BREW00083`,
  `CONTENT_ID=IV0000-BREW00083_00-HELLOWORLD000000`, título
  `OpenOrbis Toolchain Test`, versão `1.00`.
- `icon0.png`: PNG RGB, 512×512, sem canal alpha, gerado pelo teste.
- `create-gp4` gera o projeto de pacote; a ferramenta de PKG constrói o arquivo.

O pacote gerado está em:

```text
ps4_test/build/pkg-output/IV0000-BREW00083_00-HELLOWORLD000000.pkg
```

## Ferramenta e limitação encontrada

A release OpenOrbis inclui `create-gp4` e `PkgTool.Core`. A ferramenta
precompilada `bin/linux/PkgTool.Core`, baseada em .NET Core 3.0.3, não conseguiu
executar a etapa `pkg_build` neste Ubuntu 24.04: falhou com
`No usable version of libssl was found` por incompatibilidade com o OpenSSL do
sistema. As operações de SFO também requerem
`DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1` neste host.

Para não instalar uma versão antiga de OpenSSL, o PKG de validação foi
construído com o código upstream de
[LibOrbisPkg](https://github.com/maxton/LibOrbisPkg), commit
`643477263b2644e0803e0f58b8726ea4e3f3b7d4`, compilado localmente para .NET 8
após retargetear os dois projetos de `netcoreapp3.0` para `net8.0`. Essa
compilação é um workaround de host: não modifica o SDK OpenOrbis nem o código
do jogo. O clone/artefato temporário não é distribuído neste repositório.

Para selecionar um `PkgTool.Core.dll` compatível:

```bash
export OO_PKGTOOL_DLL=/caminho/para/PkgTool.Core.dll
OO_PS4_TOOLCHAIN="$HOME/.local/opt/openorbis-ps4-toolchain-v0.5.4"
cmake --build ps4_test/build --target ps4_pkg
```

Sem `OO_PKGTOOL_DLL`, o script tenta o `PkgTool.Core` da release OpenOrbis e
está sujeito à falha de .NET/OpenSSL acima.

### Alternativa validada na Fase 5

O `PkgTool.Core.dll` distribuído no diretório `bin/windows` também funcionou
neste host sem retargetear nem recompilar os projetos. Definindo
`DOTNET_ROLL_FORWARD=Major`, o .NET 8 instalado executa o assembly
`netcoreapp3.0`; o script `ps4_test/graphics_smoke/package.sh` aplica essa
opção quando `OO_PKGTOOL_DLL` está definido. O PKG gráfico de teste foi
construído, validado e extraído por esse caminho.

## Validação de integridade

O build executou `pkg_validate --verbose`, que aceitou as verificações de hashes
e assinaturas listadas pelo validador. Além disso, o script:

1. lista os entries do PKG e localiza `PARAM_SFO` e `ICON0_PNG`;
2. extrai o conteúdo do pacote;
3. compara `eboot.bin` extraído byte a byte com o staging;
4. compara `icon0.png` extraído byte a byte com o staging;
5. compara os campos originais de `param.sfo` com os campos extraídos.

O empacotador adiciona `PUBTOOLINFO` e `PUBTOOLVER` ao SFO; por isso a
verificação compara os campos semânticos originais, não os bytes integrais do
SFO antes e depois. A execução final passou em todas essas comparações. O
`pkg_extract` também mostrou um `sce_sys/keystone` gerado pelo empacotador.

Resumo do artefato validado:

```text
Tamanho: 6,619,136 bytes
SHA-256: ffc97b2b15bce346c921033c1ff9b6f7bab88f13d0aaa8ee80b46dc1cc22f5e1
```

Esse PKG foi validado estruturalmente e extraído, mas não foi instalado ou
executado em um console PS4. A criação do pacote não comprova instalação ou
execução no hardware.
