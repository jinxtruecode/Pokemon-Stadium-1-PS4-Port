# HelloWorld PS4: conclusão do ciclo de execução

## Conclusão executiva

O smoke test HelloWorld está aprovado, no escopo limitado abaixo, para
geração/instalação do PKG, aceitação do SELF pelo loader, carregamento dos
PRXs necessários, execução do caminho C++20 e permanência do processo em
execução. A evidência de permanência mais forte é o teste de
exit-isolation2: o usuário informou que ficou ativo por mais de 52 segundos e
foi encerrado pelo menu do PS4.

Isso **não comprova encerramento gracioso**. O retorno normal de `main`
continua associado ao SIGSYS observado no caminho `_exit`; uma API explícita
de término não foi testada. Fechar o título pelo menu é um encerramento
solicitado pelo usuário, distinto da finalização C/C++ ou de um encerramento
solicitado pelo próprio aplicativo.

Esta consolidação não altera código nem inicia a Fase 5 ou o trabalho de
integração gráfica. O único arquivo criado nesta etapa é este relatório.

## Histórico dos experimentos

| Etapa | Alteração/observação | Resultado |
|---|---|---|
| HelloWorld original | O aplicativo retornava de `main` depois do cálculo e de `std::puts`. | O usuário observou SIGSYS no encerramento. O Klog identificou o processo `eboot.bin` e a falha no caminho de `_exit`. |
| Fix1 | `DT_SCE_FILENAME` passou de caminho absoluto do WSL a caminho relativo. | O PKG instalou, mas o erro de inicialização persistiu; a correção não resolveu a falha. |
| Fix2 | Incluiu `libc.prx` e `libSceFios2.prx` em `sce_module/`. | O erro inicial de ausência de PRX foi ultrapassado. O Klog confirmou os módulos carregados; o SIGSYS no encerramento continuou. |
| Exit-isolation | Substituiu `std::vector` por `std::array` e não retornou de `main`. | O usuário informou que a variante permaneceu aberta sem o SIGSYS observado no original. Como também mudou a estrutura de dados, não isolou somente o retorno. |
| Exit-isolation2 | Preservou `vector`, `span`, `accumulate`, cálculo e `puts` do original; substituiu o retorno por loop. | O usuário informou que permaneceu ativo por mais de 52 segundos, até fechá-lo pelo menu do PS4. Este é o teste mais controlado de permanência. |
| Exit-explicit | Investigou `sceKernelExitProcess`. | Não implementado: a OpenOrbis Toolchain v0.5.4 instalada não contém declaração ou binding verificável para essa API. Não foi criado protótipo por suposição. |

Relatórios detalhados: [diagnóstico inicial](./PS4_HELLOWORLD_CONSOLE_DIAGNOSTIC.md),
[Fix1](./PS4_HELLOWORLD_FIX1.md), [Fix2](./PS4_HELLOWORLD_FIX2_REPORT.md),
[SIGSYS](./PS4_HELLOWORLD_SIGSYS_REPORT.md),
[exit-isolation](./PS4_HELLOWORLD_EXIT_ISOLATION_REPORT.md),
[exit-isolation2](./PS4_HELLOWORLD_EXIT_ISOLATION2_REPORT.md),
[runtime de saída](./PS4_HELLOWORLD_EXIT_RUNTIME_REPORT.md) e
[API de saída explícita](./PS4_HELLOWORLD_EXIT_EXPLICIT_REPORT.md).

## Evidências por estágio

É importante separar validação do artefato no host de observações de execução
no console:

| Estágio | Evidência disponível | Avaliação |
|---|---|---|
| Geração do PKG | Os PKGs de teste passaram por `pkg_validate`; o empacotamento comparou o eboot de staging com o extraído. | Confirmado estruturalmente no host. |
| Instalação | O usuário informou que os PKGs foram instalados; em particular, o fix2 instalou embora inicialmente falhasse ao iniciar. | Instalação confirmada pelo usuário; não é prova de execução. |
| Início do SELF / `/app0/eboot.bin` | O Klog da tentativa original identificou o processo `eboot.bin`. A execução posterior de exit-isolation2 até a permanência relatada requer que o título tenha sido iniciado. | O loader aceitou o executável o suficiente para iniciar o processo. Não é uma certificação geral do SELF ou de outros firmwares. |
| Carregamento dos PRXs | No Klog do fix2 aparecem `/app0/sce_module/libc.prx` e `/app0/sce_module/libSceFios2.prx`; tentativas anteriores registraram `PRX_SCE_MODULE_LOAD_ERROR`. | Resolução desses módulos confirmada naquela execução do fix2. Não foi fornecido Klog separado da execução de exit-isolation2. |
| Execução do código C++20 | Exit-isolation2 foi compilado e inspecionado; o fluxo executa o cálculo e `puts` antes do loop. O usuário relatou que a variante permaneceu ativa por mais de 52 segundos. | Aprovado como smoke test C++20, com evidência de execução reportada pelo testador. Não foi fornecida captura de stdout/log que prove individualmente cada operação. |
| Permanência do processo | O usuário observou exit-isolation2 ativo por mais de 52 segundos. | Confirmada pelo relato de teste no PS4 para esse período e variante. Não representa saída normal nem prova de estabilidade indefinida. |
| Encerramento pelo menu | O usuário informou que encerrou o aplicativo pelo menu do PS4. | Confirmado como encerramento iniciado pelo usuário; não prova finalização graciosa do processo. |

Assim, a instalação bem-sucedida, o início de `eboot.bin`, o carregamento de
PRXs, a execução do código e a permanência são observações distintas. A
primeira, por si só, não comprova as seguintes.

## Evidência independente: `orbis-ports/orbis-compat`

O README do projeto
[orbis-ports/orbis-compat](https://github.com/orbis-ports/orbis-compat), em
especial sua [seção de execução no console](https://github.com/orbis-ports/orbis-compat/blob/master/README.md#0-build-something-and-put-it-on-a-console),
descreve uma experiência semelhante:

- retornar de `main()` é relatado como crash `CE-34878-0`;
- o log observado pelo autor contém `SIGSYS` dentro de `_exit`;
- o sample `hello` termina em idle loop;
- o texto recomenda fechar o título pelo menu do botão PS;
- o README menciona OpenOrbis v0.5.4 no procedimento de build e registra
  verificação em hardware em 17/09/2026, incluindo `hello`.

Essa é evidência independente e corroborativa, não documentação oficial da
Sony nem uma certificação universal da OpenOrbis. O README não estabelece que
o console, firmware, HEN, PKG ou configuração sejam idênticos aos deste teste.
O repositório está arquivado desde 21/09/2026 e informa que foi sucedido por
outro SDK. Nenhum código foi copiado ou integrado; a referência foi usada
somente para comparação documental.

## Classificação técnica

| Capacidade | Classificação | Limite da conclusão |
|---|---|---|
| Gerar e validar o PKG | **Aprovado** | `pkg_validate` e comparação dos arquivos extraídos passaram para os artefatos testados. |
| Instalar o PKG | **Aprovado** | Instalação relatada pelo usuário no console de teste. |
| Carregar o SELF e iniciar `eboot.bin` | **Aprovado para este HelloWorld** | Evidência de processo no Klog e de execução reportada; não generalizar a outros binários. |
| Resolver os PRXs necessários | **Aprovado para os módulos observados** | O Klog confirma libc e Fios2 no teste fix2; não foi fornecido log separado para exit-isolation2. |
| Executar o smoke test C++20 | **Aprovado no escopo testado** | Exit-isolation2 preserva as operações C++ originais antes do loop e permaneceu ativo segundo o usuário; a captura detalhada da saída não foi fornecida. |
| Permanecer em execução | **Aprovado por mais de 52 segundos** | Observação do usuário para exit-isolation2; loop diagnóstico sem renderização, não teste de estabilidade prolongada. |
| Retornar normalmente de `main` | **Falha observada; causa raiz ainda não resolvida** | SIGSYS correlacionado ao caminho `_exit`; não foi identificada a instrução/syscall responsável. |
| Encerramento gracioso por API | **Não investigado / não testado** | `sceKernelExitProcess` não pôde ser confirmado na toolchain local; não há variante construída. |
| Finalizadores C/C++ e encerramento solicitado pelo próprio jogo | **Não investigado** | Encerrar pelo menu do PS4 não valida esses caminhos. |

## Consequência para o runtime do jogo

Durante a execução normal, o runtime do jogo deverá manter um loop principal
ativo, processando o ciclo de atualização do aplicativo, em vez de retornar
de `main`. A investigação de encerramento gracioso pode ser retomada
separadamente quando houver uma API e um binding verificáveis ou evidência
adicional do runtime do firmware.

O encerramento do aplicativo não é requisito para iniciar o trabalho de
integração gráfica. Esta conclusão não inicia a Fase 5, não altera o backend
gráfico e não autoriza qualquer mudança no port principal.
