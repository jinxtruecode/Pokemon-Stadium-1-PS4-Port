# Auditoria GNM para PS4 — Fase 5.2

**Data da auditoria:** 2026-11-21  
**Escopo:** investigação estática da OpenOrbis v0.5.4 instalada e das referências públicas OpenGNM e `opengnm-psbc`.  
**Resultado resumido:** existe um caminho tecnicamente plausível para iniciar um smoke test GNM isolado, mas o SDK instalado não fornece um exemplo GNM executável nem um conjunto completo de tipos/helpers. A evidência pública de hardware mais específica é uma alegação de triângulo VS/PS no PS4 base, GFX7, firmware 9.00. Não foi encontrada comprovação de GNM no firmware 13.50 nem no PS4 Pro. Não recomendo integrar dependências ao port principal nesta fase.

## 1. Escopo, método e níveis de evidência

Foram inspecionados os headers e a biblioteca de importação da instalação OpenOrbis v0.5.4, as amostras locais, a documentação anterior do projeto e os repositórios públicos OpenGNM e `opengnm-psbc`. As referências externas foram fixadas nos commits identificados abaixo, em vez de se confiar em nomes móveis de branch.

Não foram alterados código, CMake, submodules, pins ou dependências. Não houve build, geração de SELF/PKG, instalação ou execução em console. O resultado de tela azul do teste VideoOut relatado pelo usuário é contexto, não evidência independente de GNM.

Classificação usada:

- **Observado localmente:** declaração, arquivo ou instrução efetivamente inspecionada na instalação.
- **Documentado pelo projeto externo:** afirmação dos autores; não reproduzida nesta auditoria.
- **Inferência:** interpretação derivada do código ou da documentação, sem contrato local suficiente.
- **Não confirmado:** não há evidência suficiente nas fontes consultadas.

## 2. OpenOrbis v0.5.4: inventário local

O target validado anteriormente no projeto é `x86_64-pc-freebsd12-elf`. A presente auditoria limita-se à inspeção estática dos arquivos da instalação em:

`~/.local/opt/openorbis-ps4-toolchain-v0.5.4/`

### 2.1 O que está instalado

| Componente | Evidência local | Conclusão |
|---|---|---|
| Header GNM | `include/orbis/GnmDriver.h` | Declara uma superfície parcial de `sceGnm*`, com comentários e protótipos incompletos para muitas funções. |
| Tipos GNM | `include/orbis/_types/gnm.h` | Contém `OrbisGnmDrawFlags`; não contém command buffer, shader registers, render target ou descritores de textura. |
| Import para link | `lib/libSceGnmDriver.so` | ELF shared object não stripped com símbolos exportados. É um import stub, não implementação GPU executável no host. |
| Memória direta | `include/orbis/libkernel.h`, `_types/kernel.h` e `docs/MD/PS4 Libraries/Libkernel.md` | Há APIs de alocação, mapeamento e liberação de direct memory e constantes de tipo/proteção. |
| Amostras | `samples/` | Busca por `sceGnm`, `GnmCommandBuffer`, `PM4`, `EOP` e referências equivalentes não encontrou sample GNM. |
| Helpers GNM | Headers locais em `include/orbis/` | Não foram encontrados `sceGnmCmd*`, `sceGnmDrawCmd*`, builder de PM4, helpers de render target ou de apresentação GNM. |
| Compilador de shader | `PATH` e arquivos da instalação | `glslangValidator`, `glslc`, `spirv-opt`, `spirv-as` e `dxc` não estão no `PATH`; não foi encontrado compilador GNM/PSSL na instalação. |

O sample Piglet é uma rota GLES/Piglet distinta; não comprova criação ou execução de command buffers GNM. A auditoria anterior sobre shader pipeline chega à mesma distinção em [`PS4_SHADER_PIPELINE.md`](PS4_SHADER_PIPELINE.md).

### 2.2 Imports e stubs

`libSceGnmDriver.so` exporta, entre outros, `sceGnmDrawIndexAuto`, `sceGnmSetVsShader`, `sceGnmSubmitCommandBuffers` e `sceGnmSubmitDone`. Na biblioteca instalada, os corpos inspecionados de `sceGnmDrawIndexAuto` (endereço `0x40e6`), `sceGnmSetVsShader` (`0x4514`), `sceGnmSubmitCommandBuffers` (`0x46b8`) e `sceGnmSubmitDone` (`0x46cc`) terminam em salto para o próprio endereço seguinte, formando um loop.

**Conclusão observada:** o arquivo local permite a resolução de símbolos durante o link, mas esses corpos não implementam as operações. O binário no console teria de resolver os imports para a implementação de firmware. Link bem-sucedido não comprova chamada funcional, execução de GPU ou compatibilidade de firmware.

### 2.3 Assinaturas GNM locais relevantes

| API e assinatura declarada | Comentário disponível no header | Limite constatado |
|---|---|---|
| `int32_t sceGnmAreSubmitsAllowed(void)` | Retorna `1` se uma submissão não fará `sceGnmSubmitDone()` stall e `0` se fará. | Consulta de elegibilidade; não é uma fence de conclusão. |
| `int32_t sceGnmDrawIndex(uint32_t* cmd, uint32_t numdwords, uint32_t indexcount, const void* indexaddr, OrbisGnmDrawFlags flags)` | `numdwords` deve ser 10 e haver 10 DWORDs disponíveis. | Builder de um draw indexado; sem tipos de pipeline ou descritor. |
| `int32_t sceGnmDrawIndexAuto(uint32_t* cmd, uint32_t numdwords, uint32_t indexcount, OrbisGnmDrawFlags flags)` | `numdwords` deve ser 7 e haver 7 DWORDs disponíveis. | Builder de draw auto-indexado. |
| `int32_t sceGnmDrawIndirect(uint32_t* cmd, uint32_t numdwords, uint32_t dataoffset, uint32_t stage, uint8_t vertexoffusersgpr, uint8_t instanceoffusersgpr, OrbisGnmDrawFlags flags)` | 9 DWORDs disponíveis; recebe offset do argumento, stage e offsets de SGPR. | Declaração parcial de draw indireto. |
| `int32_t sceGnmDrawInitDefaultHardwareState350(uint32_t* cmd, uint32_t numdwords)` | 256 DWORDs disponíveis. | Variante `350` é declarada; as variantes base, `175` e `200` aparecem como `void sceGnm...();`. |
| `int32_t sceGnmSetEmbeddedVsShader(uint32_t* cmd, uint32_t numdwords, int32_t shaderid, uint32_t shadermodifier)` | 29 DWORDs; ID 0 é fullscreen quad. | Apenas IDs descritos pelo header. |
| `int32_t sceGnmSetEmbeddedPsShader(uint32_t* cmd, uint32_t numdwords, int32_t shaderid)` | 40 DWORDs; IDs 0/1 descritos como shaders vazios. | Um shader vazio não prova saída de pixel. |
| `int32_t sceGnmSetVsShader(uint32_t* cmd, uint32_t numdwords, const void* vsregs, uint32_t shadermodifier)` | 29 DWORDs. | Tipo dos registers não está definido pelo header local. |
| `int32_t sceGnmSetPsShader(uint32_t* cmd, uint32_t numdwords, const void* psregs)` | “Set the pixel shader”. | Tipo dos registers não está definido pelo header local. |
| `int32_t sceGnmSubmitCommandBuffers(uint32_t count, void* dcbaddrs[], uint32_t* dcbbytesizes, void* ccbaddrs[], uint32_t* ccbbytesizes)` | Submete DCBs e opcionalmente CCBs. | Nomes indicam tamanhos em bytes, mas sem documentação local de alinhamento, endereços GPU ou regras de filas. |
| `int32_t sceGnmSubmitAndFlipCommandBuffers(uint32_t count, void* dcbaddrs[], uint32_t* dcbbytesizes, void* ccbaddrs[], uint32_t* ccbbytesizes, uint32_t videohandle, uint32_t displaybufidx, uint32_t flipmode, uint64_t fliparg)` | Submete DCB/CCB e faz flip de buffer de VideoOut registrado. | Prototipado, mas sem contrato local sobre sincronização/completion. |
| `int32_t sceGnmSubmitDone(void)` | Informa ao driver que todos os command buffers do frame foram submetidos. | O comentário não afirma que a GPU terminou de executar o frame nem que a CPU bloqueia até conclusão. |
| `void sceGnmFlushGarlic(void)` | “Empty Comment”. | Não é possível determinar alcance, ordenação ou uso obrigatório somente pelo header. |
| `void sceGnmInsertWaitFlipDone();` | “Empty Comment”. | Sem parâmetros especificados no header e sem semântica documentada. |

Outras APIs importantes para compute (`sceGnmSetCsShader`, `sceGnmDispatchDirect/Indirect`), hardware state base, markers, workloads e várias variantes de draw aparecem como `void nome();` com comentário “Empty Comment”. Em C++, essas declarações sem parâmetros não podem ser chamadas com argumentos; em C, também não fornecem protótipo tipado. O header não declara `sceGnmInsertWaitFlipDone2`, command-buffer builders, APIs `sceGnmDrawCmd*` ou uma API de EOP.

## 3. Command buffers, submission e sincronização

### 3.1 Unidade e escrita dos comandos

As APIs locais que têm protótipo completo recebem `uint32_t* cmd`; os comentários de draw/set-shader especificam capacidade em DWORDs. Portanto, **para essas funções específicas**, `numdwords` é contado em DWORDs (4 bytes). O header não fornece um container, cursor, callback de crescimento, reserva de espaço, cálculo de capacidade total nem regras de alinhamento/base para um DCB completo.

Também não documenta:

- se um command buffer deve residir em Garlic ou outro tipo de memória;
- alinhamento mínimo para DCB/CCB ou para cada pacote;
- como converter o endereço virtual mapeado em endereço consumido pela GPU;
- protocolo para encadear vários DCBs/CCBs ou persistir/reutilizar buffers;
- garantias de cache/coerência entre CPU e GPU;
- procedimento de patching de endereços/relocações.

A assinatura de `sceGnmSubmitCommandBuffers` recebe arrays de endereços e tamanhos `uint32_t*`; `dcbbytesizes`/`ccbbytesizes` sugerem bytes, e o sample externo calcula o tamanho por diferença de ponteiros em bytes. Tratar isso como indício forte, não como contrato completo do SDK local.

### 3.2 Submit, conclusão e EOP

O único contrato local para `sceGnmSubmitDone` é “todos os command buffers foram submetidos”. Não usar apenas seu retorno como prova de conclusão de GPU. `sceGnmAreSubmitsAllowed` tampouco é fence: seu comentário trata de possibilidade de stall em `SubmitDone`.

O caminho de EOP encontrado está no código externo OpenGNM, não no SDK local: o sample prepara um endereço de label em Garlic com leitura/escrita GPU, emite `sceGnmDrawCmdEventWriteEop` usando `GNM_CACHE_FLUSH_AND_INV_TS_EVENT` e `GNM_DATA_SEL_SEND_DATA64`, submete o DCB, chama `sceGnmSubmitDone` e observa o valor do label. Isso é uma estratégia de referência útil para um teste de completion, mas não comprova o contrato do firmware 13.50 nem substitui validação de cache, alinhamento e ordenação no console alvo.

Não foi encontrada no SDK local uma assinatura de `sceGnmDrawCmdEventWriteEop`, uma estrutura de PM4 correspondente ou documentação independente que permita reproduzir essa sequência sem importar helpers externos ou validar o pacote manualmente.

### 3.3 Flip

O header local declara submission com flip e VideoOut. A sincronização de apresentação demonstrada localmente pertence a VideoOut (`sceVideoOutSubmitFlip`, eventos de flip e equeue), não à conclusão de trabalho GNM. Manter separados no plano:

1. conclusão GPU verificável (por exemplo, marcador EOP validado); e
2. conclusão/apresentação do flip VideoOut.

O uso de evento de flip não deve ser interpretado como prova de que um command buffer GNM terminou, nem `SubmitDone` como prova de que o buffer está seguro para reutilização, sem confirmar as semânticas no target.

## 4. Direct memory e recursos GPU

### 4.1 APIs locais

`libkernel.h` declara:

```c
int32_t sceKernelAllocateDirectMemory(
    off_t searchStart, off_t searchEnd, size_t length, size_t align,
    int32_t type, off_t* physicalAddrDest);
int32_t sceKernelMapDirectMemory(
    void** virtualAddrDest, size_t length, int32_t protections,
    int32_t flags, off_t physicalAddr, size_t align);
int32_t sceKernelReleaseDirectMemory(off_t physicalAddr, size_t length);
```

`Libkernel.md` descreve o resultado da alocação como endereço físico e o mapeamento como criação de endereço virtual. Os headers definem `ORBIS_KERNEL_WC_GARLIC = 0x3`, `ORBIS_KERNEL_WB_GARLIC = 0xA`, permissões CPU (READ/WRITE/RW) e GPU (`GPU_READ = 0x10`, `GPU_WRITE = 0x20`, `GPU_RW = 0x30`).

**Limite:** as referências locais não estabelecem se o ponteiro virtual mapeado pode ser usado diretamente como endereço GPU em toda operação GNM, nem fornecem alinhamentos de superfície/command buffer. O cast de ponteiro a GPU address no teste OpenGNM é evidência do padrão daquele sample, não uma garantia geral do SDK.

### 4.2 Render targets, superfícies e tiling

Não há tipos ou helpers de render target em `include/orbis/`; a busca por `GnmRenderTarget`, `sceGnmCreateRenderTarget` e `sceGnmDrawCmdSetRenderTarget` não encontrou declarações locais. Assim, OpenOrbis oferece apenas as primitivas de memória e algumas chamadas GNM, não a receita completa de alocação de um recurso GPU.

OpenGNM fornece externamente descritores de render target, cálculo de tamanho/alinhamento e helpers de superfície/tile mode. Suas guias descrevem, por exemplo, endereço de base alinhado a 256 bytes para o descritor e alinhamentos calculados para recursos. Esses valores dependem da API/descriptor escolhidos e não devem ser promovidos a requisitos universais de `sceVideoOutRegisterBuffers` ou de qualquer render target sem teste. Em especial, um buffer de scanout registrado no VideoOut não passa automaticamente a ser um render target GNM válido.

## 5. Shaders e formato de artefato

### 5.1 Instalação OpenOrbis

Não foi encontrado compilador GLSL/HLSL/SPIR-V/PSSL na instalação ou no `PATH` (`glslangValidator`, `glslc`, `spirv-opt`, `spirv-as`, `dxc`). Os exemplos Piglet e binários precompilados não são um pipeline GNM. O header local também não define as estruturas completas de stage registers necessárias para `sceGnmSetVsShader`/`sceGnmSetPsShader`.

### 5.2 `opengnm-psbc`

O projeto separado [opengnm-psbc](https://github.com/PS4-OpenGNM/opengnm-psbc/tree/28697f007862427ebec54388ec972ce6e3545912) descreve:

- **Entrada:** SPIR-V.
- **Pipeline:** Mesa NIR + ACO, com geração de ISA GCN.
- **Saída:** container de shader PS4/PS5 (`GnmShaderFileHeader`, estruturas por estágio e código GCN), extensão `.sb`.
- **Targets declarados:** GFX7 / PS4 base, GFX8 / PS4 Pro e GFX10.3 / PS5.
- **Licença declarada pelo repositório:** MIT; o repositório inclui componentes Mesa vendorizados, cujas notices/licenças devem ser preservadas e auditadas antes de qualquer integração.
- **Teste automatizado visível:** `tests/verify_sb.py` verifica a estrutura, magic/header e CRC32 dos arquivos gerados. Isso não é execução em GPU.

O README e a seção “Phase 7: Hardware validation” do `OPENGNM_PSBC_PLAN.md` afirmam que VS/PS gerados com target `-4` renderizaram um triângulo por 600 frames em um PS4 base GFX7 no firmware 9.00. A alegação é mais forte que um teste de formato, mas é **documentação do próprio projeto**: a listagem de `tests/` contém shaders de teste e o verificador de estrutura, não o app PS4 de hardware citado. Não foi reproduzido nesta auditoria.

**Avaliação:** é um candidato plausível para investigar shaders VS/PS em um protótipo isolado. Não é parte da OpenOrbis instalada; não prova PS4 Pro, firmware 13.50, compute, texturas, samplers ou compatibilidade com os shaders e recursos do RT64.

## 6. OpenGNM: versão, atividade, licença e limitações

Revisão fixada no commit `4b295ca54c82c83acf308d1c646a2dfa9ae57350`, que coincide com o SHA da branch `main` consultada nesta auditoria e com o commit citado na auditoria anterior. Portanto, **não foi identificado avanço do OpenGNM desde aquela revisão**.

| Aspecto | Evidência pública consultada |
|---|---|
| Licença | MIT, declarada no repositório e metadados GitHub. |
| Implementação | Biblioteca C com backend Orbis (encaminha chamadas reais a `libSceGnmDriver`) e backend genérico (constrói/captura PM4, mas submission é no-op). |
| Escopo anunciado | Superfície `sceGnm*`/`sceGpa*`, builders PM4, descritores/sizing, helpers de shader e memória. |
| Testes host | O README/documentação anuncia testes para cálculo de superfície, construção de pacotes, validação e helpers; são testes de CPU e não execução GPU. |
| Hardware anunciado | Um hardware smoke de submission/EOP; README anuncia PS4 hardware runs, sem firmware/modelo específico nessa página. |
| Atividade no snapshot | API GitHub informa 34 stars, 4 forks, 1 issue aberto, criação em 2026-07-21 e último push em 2026-07-24. Números são fotografia do dia e não medida de qualidade. |
| Estado do projeto | README se declara “Feature-complete”; essa é uma afirmação dos autores, não uma certificação independente. |

O README anuncia uma superfície de 207 funções; `docs/backends.md` contabiliza 74 externs de firmware, 14 wrappers, 172 retail stubs e 11 validate stubs. As categorias não são explicadas como uma contagem sem sobreposição, portanto não se deve interpretar esses números como 207 operações GPU disponíveis em retail. O README atual anuncia 88 testes host; a página `docs/backends.md` ainda diz “54+”, outra diferença documental que reduz a confiança em métricas não fixadas por execução independente.

### 6.1 Discrepância crítica: documentação versus `hardware_smoke.c`

A documentação `docs/examples/hardware-smoke.md` diz que o hardware smoke exercita um pipeline completo com render target, binding, clear/fill e submit-and-flip. A fonte [`tests/hardware_smoke.c`](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/tests/hardware_smoke.c) não implementa essa sequência:

- `fill_status()` preenche os pixels na CPU e `present_status()` os apresenta via VideoOut;
- `main()` inicializa default state, emite draw auto-indexado com contagem zero e escreve um label EOP;
- não há criação/binding de render target, shader VS/PS customizado, clear GPU de cor ou triangle draw;
- o resultado visível (tela verde, barra e dígito) vem de `fill_status()` na CPU.

Logo, o smoke é evidência declarada de submission/EOP e VideoOut, não de renderização GNM. A descrição de “complete rendering pipeline” no documento está em conflito direto com a fonte.

Há ainda uma diferença de unidade a tratar antes de reutilizar esse código: `hardware_smoke.c` define `kCommandDwords = 4096` e passa esse valor a `sceGnmCmdInit(mapped, kCommandDwords, ...)`; porém `src/commandbuffer.c` implementa o segundo argumento como `bytesize` e calcula `numdwords = bytesize / sizeof(uint32_t)`. Assim, o buffer fica com capacidade de 1024 DWORDs, não 4096. Isso não prova, por si só, que o stream escrito exceda a capacidade ou que o relato de hardware falhe; é uma discrepância real entre nome/valor e unidade, reduz a margem do buffer e precisa ser corrigida/medida antes de usar o sample como baseline de implementação. A guia de command buffers usa `sizeof(cmdMem)`, em bytes.

## 7. Evidência de firmware e hardware

| Console/GPU/firmware | Evidência consultada | Força e limite |
|---|---|---|
| PS4 base, GFX7, FW 9.00 | `opengnm-psbc` README/plan afirmam triângulo VS+PS por 600 frames; OpenGNM relata um hardware smoke sem firmware/modelo explícito. | Evidência autodeclarada; fonte do app de triângulo não está no diretório `tests/` do PSBC e não foi reproduzida. |
| PS4 Pro, GFX8/NEO | `opengnm-psbc` declara target GFX8/NEO. | Suporte de compilação alegado; não encontrei confirmação de execução física em Pro. |
| FW 11.x | Buscas de código GitHub pelos termos GNM/FW 11.00 não retornaram evidência pertinente. | Não confirmado; resultado negativo de busca não prova inexistência. |
| FW 12.x | Nenhuma evidência pertinente de GNM nos repositórios e buscas consultados. Um resultado de busca referente a `libSceGnmDriver` era código PS5 não relacionado ao GNM de PS4. | Não confirmado. |
| PS4, FW 13.50 | Não há declaração/teste de compatibilidade nos documentos dos dois projetos examinados; buscas exatas no GitHub por `13.50` + `sceGnm`/`GnmDriver` não retornaram evidência pertinente. | Não confirmado. |
| Ambiente do usuário | O usuário relata que o VideoOut CPU smoke apresentou azul no hardware. | Não valida submission GNM, EOP, render target ou shader. |

Uma observação de falha de `sceGnmSetVsShader` no firmware 9.00 aparece na documentação/código do OpenGNM para um contexto específico de GPU work pump; o projeto aplica emissão PM4 local em alguns wrappers. Isso não permite extrapolar uma regra universal para todos os firmwares ou para chamadas diretas em outro contexto.

**Conclusão de compatibilidade:** nenhuma fonte consultada comprova GNM no firmware 13.50. Não afirmar compatibilidade com 11.x, 12.x, 13.50 ou com PS4 Pro com base no target GFX8, exports, build host ou linker.

## 8. Avaliação de maturidade e recomendação de dependências

### OpenGNM

**Maturidade para pesquisa isolada: intermediária; para integração de produção neste projeto: insuficiente.** Há uma implementação extensa, documentação e um backend host útil para validar geração de pacotes. Em contrapartida, a documentação do hardware smoke não corresponde ao código, a cobertura pública de hardware não especifica firmware/modelo e as funções retail stub não equivalem a APIs funcionais. O próprio backend Orbis depende dos imports e comportamento do firmware.

**Recomendação:** se houver autorização para experimentar, fixar o commit `4b295ca54c82c83acf308d1c646a2dfa9ae57350` em um diretório/target totalmente isolado. Não adicioná-lo ao port principal antes dos smoke tests 1–5 abaixo. O backend genérico não é substituto para hardware.

### `opengnm-psbc`

**Maturidade para produzir um primeiro shader VS/PS: promissora, mas ainda experimental para este alvo.** Tem pipeline de compilação detalhado e verificações de container; o relato de triângulo em FW 9.00 é relevante, porém não reproduzido nem aplicável automaticamente a GFX8 ou firmware 13.50. O repositório informa MIT, 2 stars, 8 forks e último push em 2026-10-23 no snapshot consultado.

**Recomendação:** tratá-lo como ferramenta externa opcional somente depois de demonstrar os estágios de command buffer, EOP, memória e render target. Revisar a licença e as notices do Mesa antes de qualquer uso/distribuição. Não integrar agora.

## 9. Plano de seis smoke tests graduais

Os critérios abaixo são gates sugeridos para um futuro protótipo isolado. Nenhum teste foi implementado ou executado nesta auditoria. Registrar no relatório de execução: firmware/modelo, hashes de artefatos, valores de retorno, logs e observação visual; parar no primeiro gate reprovado.

| # | Objetivo, APIs e pré-requisitos | Aprovação mensurável | Falha / condição para parar |
|---|---|---|---|
| **1. Import e disponibilidade GNM** | Target mínimo independente; importar `libSceGnmDriver`; chamar somente `sceGnmAreSubmitsAllowed()` com a assinatura local. Não emitir comandos nem escrever em memória GPU. Requer autorização posterior para SELF/console. | O processo carrega, a API retorna um dos valores documentados (0 ou 1), log registra modelo/firmware e o processo permanece estável por 30 s. Isso prova apenas resolução/chamada da API de consulta. | Import ausente, crash, retorno fora do domínio documentado ou resultado sem interpretação. Não avançar para submit. |
| **2. Construção e submission mínima** | Um DCB pequeno, explícito e validado; memória adequada e endereço consumido pela GPU confirmado; `sceGnmSubmitCommandBuffers` seguido de `sceGnmSubmitDone`. Usar PM4/helper somente após revisar assinatura, limites e unidade; não copiar cegamente o `kCommandDwords` do smoke upstream. Sem render target ou shader. | Uma submissão retorna conforme o comportamento documentado/validado para cada API, sem travar ou encerrar o app. Não interpretar `SubmitDone` como completion GPU nem reutilizar memória submetida antes de comprovar completion. | Retorno ambíguo, hang, crash ou necessidade de parâmetros/tipos não confirmados. |
| **3. Marcador EOP e conclusão GPU** | Buffer de marcador separado, endereço e permissões GPU confirmados, sentinel CPU definido antes da submissão; emitir EOP, submeter e observar o marker com deadline de 5 s e espera que não seja busy-spin. Confirmar coerência/cache na estratégia escolhida. | O marcador muda exatamente para o valor esperado antes do deadline em 100/100 submissões, sem falso positivo de valor anterior. | Timeout, valor parcial/inconsistente, falha de coerência ou qualquer dependência de polling sem deadline. Parar; não testar renderização. |
| **4. Escrita GPU e surface/render target** | Só após 1–3. Alocar recursos com sizing/alinhamento calculados; construir descritor de color RT; emitir uma operação GPU de fill/clear cuja API/pacote esteja verificado (o SDK local não a fornece). Validar readback após EOP, antes de envolver flip. | Pixels/amostras de controle no buffer assumem valores esperados após completion; dimensões, pitch e superfície permanecem dentro das alocações em várias repetições. | Não há clear/fill documentado/validado, endereços/tamanho são ambíguos, ou readback não pode ser tornado coerente. Não avançar para shader. |
| **5. Triângulo VS/PS sem apresentação** | Shader SPIR-V→`.sb` direcionado a GFX7 ou GFX8 explicitamente; carregar e validar metadata/binary; bind de VS/PS, dados/fetch shader, viewport/scissor e draw em RT fora do caminho de flip. `opengnm-psbc` é candidato não integrado. | Readback depois de EOP mostra pixels do triângulo e fundo em posições conhecidas em 100/100 submissões concluídas. Registrar target de GPU e firmware. | Binary rejeitado, shader hang/crash, pixels inesperados ou dependência de estado não explicado. Não inferir suporte a compute/texturas. |
| **6. Integração GNM → VideoOut** | Só após 1–5. Registrar buffers compatíveis como RT, emitir draw, assegurar completion GPU antes de flip/reuso, alternar os buffers e sincronizar flips com VideoOut. Revalidar formato/pitch do scanout sem presumir que o buffer VideoOut serve como RT. | Imagem gerada pela GPU visível e estável; 600 flips consecutivos sem frame corrompido, deadlock ou erro; EOP e apresentação são observados separadamente. | Tela incorreta, corrida ao reutilizar buffer, flip sem completion ou qualquer necessidade de assumir formato/alinhamento. |

Os tempos, quantidades e verificações acima são critérios propostos para o futuro ensaio, não propriedades atribuídas ao firmware.

## 10. Decisão e próxima etapa recomendada

**É tecnicamente possível iniciar o Smoke Test 1**, após autorização para criar/buildar um target isolado e executar no console. O teste pode limitar-se à carga do import e à consulta `sceGnmAreSubmitsAllowed()`. Isso não valida inicialização completa GNM, submission, completion ou renderização. O SDK local não mostra uma API de inicialização de contexto GNM completa; não inventar uma.

**Ainda não é recomendável iniciar um teste de triângulo ou integrar o OpenGNM ao port principal.** Os gates pendentes são: validar o import no firmware alvo, determinar um DCB válido e o endereço GPU correto, obter completion EOP mensurável, calcular/validar render target e provar um shader GFX compatível.

Nenhuma alteração deve ser feita no runtime principal, RT64, OpenGNM vendorizado, dependências, pins ou worktrees até aprovação dos resultados intermediários. Esta auditoria encerra-se sem build, pacote, instalação ou teste de console.

## 11. Referências

### OpenOrbis local

- `~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/GnmDriver.h` — linhas 14–16 (`sceGnmAreSubmitsAllowed`), 43–52 (draw index), 78–80 (state 350), 183–200 (embedded shaders), 207–252 (shader binding, submit/flip, submit done); vários protótipos com comentário “Empty Comment”.
- `~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/_types/gnm.h` — `OrbisGnmDrawFlags`.
- `~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/libkernel.h` — linhas 49, 305–307 e 371 (alocar, mapear e liberar direct memory).
- `~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/_types/kernel.h` — linhas 96, 113–122 (tipos de memória e proteções).
- `~/.local/opt/openorbis-ps4-toolchain-v0.5.4/docs/MD/PS4 Libraries/Libkernel.md` — seção “Direct memory”, linhas 154–184.
- `~/.local/opt/openorbis-ps4-toolchain-v0.5.4/lib/libSceGnmDriver.so` — disassembly das funções citadas na seção 2.2.
- Busca local em `samples/` por `sceGnm`, `GnmCommandBuffer`, `PM4` e `EOP`: nenhum resultado.
- `~/stadiumPS4/PokemonStadiumRecomp/docs/PS4_GNM_COMPATIBILITY.md` e `docs/PS4_SHADER_PIPELINE.md` — auditorias anteriores consultadas.

### OpenGNM e shader compiler

- [OpenGNM no commit auditado](https://github.com/PS4-OpenGNM/opengnm/tree/4b295ca54c82c83acf308d1c646a2dfa9ae57350) — README, LICENSE e metadados.
- [Backend Orbis/Generic](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/docs/backends.md) — firmware externs, forwarding, retail stubs e backend genérico.
- [Fonte do hardware smoke](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/tests/hardware_smoke.c) — funções `fill_status`, `present_status`, `init_video`, `main` e submission/EOP.
- [Documentação do hardware smoke](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/docs/examples/hardware-smoke.md) — descrição que diverge da fonte.
- [Implementação `sceGnmCmdInit`](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/src/commandbuffer.c) e [guia de command buffers](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/docs/guides/command-buffers.md).
- [Guia de render targets](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/docs/guides/render-targets.md), [pipeline](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/docs/guides/rendering-pipeline.md) e [shaders](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/docs/guides/shaders.md).
- [Metadados GitHub OpenGNM](https://api.github.com/repos/PS4-OpenGNM/opengnm) — atividade, licença, branch e contagens no snapshot.
- [README do `opengnm-psbc`](https://github.com/PS4-OpenGNM/opengnm-psbc/blob/28697f007862427ebec54388ec972ce6e3545912/README.md), [plano e resultado de hardware](https://github.com/PS4-OpenGNM/opengnm-psbc/blob/28697f007862427ebec54388ec972ce6e3545912/OPENGNM_PSBC_PLAN.md), [diretório de testes](https://github.com/PS4-OpenGNM/opengnm-psbc/tree/28697f007862427ebec54388ec972ce6e3545912/tests) e [metadados GitHub](https://api.github.com/repos/PS4-OpenGNM/opengnm-psbc).
- Buscas públicas GitHub por `13.50` + `sceGnm`/`GnmDriver` e `FW 11.00` + `sceGnm`: sem resultado pertinente na pesquisa de código consultada. Isso é uma busca limitada, não prova de inexistência de testes privados ou não indexados.
