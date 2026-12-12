# Auditoria técnica: GPU Smoke Test PS4

Data: 2026-11-21  
Toolchain local examinada: OpenOrbis PS4 Toolchain v0.5.4 em
`~/.local/opt/openorbis-ps4-toolchain-v0.5.4`

## 1. Resumo executivo

Há suporte local para abrir VideoOut, registrar buffers de scanout, submeter
um flip e esperar eventos. O sample `samples/graphics` demonstra esse caminho
por **renderização na CPU**: ele escreve pixels em memória direta e apresenta
os buffers pelo VideoOut. É uma referência útil para validar a saída de vídeo,
mas não demonstra renderização GNM.

A toolchain também contém `GnmDriver.h`, `libSceGnmDriver.so` e funções
declaradas para montar/submeter command buffers. Os símbolos existem para
linkedição, mas os `.so` são stubs de link que entram em loop; não implementam
o driver do console. O header GNM é parcial: várias funções não têm protótipo
de argumentos, e a instalação não fornece os descritores/render-target
helpers de alto nível nem um compilador GNM.

Não foi encontrada evidência local de um comando público de clear de color
render target que dispense shaders. A saída verde do teste de hardware do
projeto externo `opengnm` é escrita pela CPU nos buffers VideoOut; o teste
submete também um command buffer GNM com draw de zero índices e marcador EOP,
mas não cria nem renderiza em um render target. Portanto, essa referência
corrobora VideoOut e submissão/EOP, não comprova o clear GNM que este teste
pretende realizar.

**Conclusão:** a arquitetura é tecnicamente plausível, mas ainda há um
bloqueio no estágio de renderização GNM: será necessário validar o layout do
render target e usar um shader binário PS4 conhecido/gerado por pipeline
compatível, ou demonstrar um mecanismo documentado de clear sem shader. A
recomendação é usar `opengnm` como **referência útil que exige adaptação e
validação significativa**, não integrá-lo diretamente nesta etapa.

Nenhum código, configuração, submodule, build, PKG ou artefato foi alterado
ou gerado. Não foi executado teste físico no PS4.

## 2. Ambiente e método

| Item | Observado |
|---|---|
| OpenOrbis | v0.5.4, no caminho indicado acima |
| Clang disponível | `/usr/bin/clang-18`, versão 18.1.3 |
| Linker disponível | `/usr/bin/ld.lld-18`, LLD 18.1.3 |
| CMake / Ninja | 3.28.3 / 1.11.1 |
| Shader tools no host/PATH | `glslangValidator`, `glslc`, `spirv-opt` e `spirv-as` não encontrados |
| SDK graphics libraries | `libSceVideoOut.so`, `libSceGnmDriver.so`, variantes auxiliares e `libScePrecompiledShaders.so` |
| Verificação de execução | Não houve build, link smoke ou teste no console nesta auditoria |

O comando `clang` sem sufixo não está no PATH; o executável disponível é
`clang-18`, como também seleciona o toolchain file local. A evidência de
disponibilidade de header ou símbolo abaixo não é prova de que a função foi
executada no firmware 13.50.

## 3. Tabela de disponibilidade solicitada

Na coluna “Console comprovado”, `Parcial` significa apenas que há um relato
externo de hardware para algum componente do caminho; não houve teste deste
projeto no console durante esta auditoria.

| Recurso | Header/API | Import/link | Exemplo disponível | Console comprovado |
|---|---|---|---|---|
| VideoOut | **Confirmado** — `orbis/VideoOut.h` | **Confirmado** — símbolos em `libSceVideoOut.so` (stub de link) | **Confirmado** — sample local, com preenchimento CPU | **Parcial** — sample externo relata VideoOut em hardware; não testado aqui |
| GNM | **Parcial** — `orbis/GnmDriver.h`; protótipos incompletos | **Confirmado** — símbolos em `libSceGnmDriver.so` (stub de link) | **Parcial** — código externo de submit/EOP; nenhum sample GNM local | **Parcial** — `opengnm` relata submit/EOP em hardware; sem teste local |
| GPU memory | **Confirmado** — APIs em `orbis/libkernel.h` | **Confirmado** — símbolos em `libkernel.so` (stub de link) | **Confirmado** — alocação/mapeamento no sample VideoOut e código externo | **Parcial** — relato externo; não testado aqui |
| Render target | **Não encontrado** no header OpenOrbis instalado | **Não encontrado** como helper local | **Parcial** — helpers descritos por `opengnm`; o fonte do smoke test não os usa | **Não testado** |
| Command buffer | **Parcial** — GNM aceita arrays de dwords; helper `GnmCommandBuffer` não está no SDK local | **Confirmado** para submit, via stub `libSceGnmDriver.so` | **Parcial** — submit externo de draw zero/EOP | **Parcial** — relato externo de submit/EOP, sem renderização |
| Shader pipeline | **Parcial** — funções de binding; sem tipos/container/compiler GNM completo local | **Parcial** — setters linkáveis; compilador não fornecido | **Parcial** — PSBC externo aceita SPIR-V e gera shader binário | **Parcial** — PSBC relata triangle em PS4 FW 9.00; não valida FW 13.50 |
| Present | **Confirmado** — `sceVideoOutSubmitFlip` e `sceGnmSubmitAndFlipCommandBuffers` | **Confirmado** — VideoOut/GNM symbols linkáveis (stubs) | **Confirmado** — sample local e teste externo | **Parcial** — apenas relato externo de VideoOut; não testado aqui |

## 4. Auditoria de VideoOut

### Headers, assinaturas e bibliotecas

O header principal é
`include/orbis/VideoOut.h`; os tipos e constantes estão em
`include/orbis/_types/video.h`. A biblioteca de link é
`lib/libSceVideoOut.so`, usada pelo sample com `-lSceVideoOut`.

| API local | Assinatura declarada | Biblioteca / dependência | Uso no fluxo |
|---|---|---|---|
| `sceVideoOutOpen` | `int32_t sceVideoOutOpen(OrbisUserServiceUserId, int32_t, int32_t, const void *)` | `-lSceVideoOut` | Abre handle; o sample usa usuário `ORBIS_VIDEO_USER_MAIN` e barramento `MAIN` |
| `sceVideoOutGetResolutionStatus` | `int32_t sceVideoOutGetResolutionStatus(int32_t, OrbisVideoOutResolutionStatus *)` | `-lSceVideoOut` | Lê resolução/estado quando necessário |
| `sceVideoOutSetBufferAttribute` | `void sceVideoOutSetBufferAttribute(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)` | `-lSceVideoOut` | Inicializa o descritor de formato, tiling, aspecto, dimensões e pitch |
| `sceVideoOutRegisterBuffers` | `int32_t sceVideoOutRegisterBuffers(int32_t, int32_t, void * const *, int32_t, const OrbisVideoOutBufferAttribute *)` | `-lSceVideoOut` | Registra um ou mais buffers para scanout |
| `sceVideoOutSubmitFlip` | `int32_t sceVideoOutSubmitFlip(int32_t, int32_t, uint32_t, int64_t)` | `-lSceVideoOut` | Submete o índice de buffer para apresentação |
| `sceVideoOutAddFlipEvent` / `sceVideoOutGetFlipStatus` | Declaradas em `VideoOut.h` | `-lSceVideoOut` + event queue de `-lkernel` | Permitem observar flips |
| `sceVideoOutSetFlipRate`, `sceVideoOutUnregisterBuffers`, `sceVideoOutClose` | Declaradas em `VideoOut.h` | `-lSceVideoOut` | Configuração e encerramento do handle |

O sample cria uma event queue por `sceKernelCreateEqueue`,
associa-a com `sceVideoOutAddFlipEvent`, submete o flip e aguarda com
`sceKernelWaitEqueue`, consultando `sceVideoOutGetFlipStatus`. Isso fornece
um caminho local de sincronização da apresentação; não substitui uma fence
que comprove que os comandos GNM terminaram de escrever o frame.

`VideoOut.md` descreve o usuário principal como `0xFF`, o barramento principal
como `0`, flip vsync como `1` e o formato
`ORBIS_VIDEO_OUT_PIXEL_FORMAT_A8B8G8R8_SRGB` como `0x80002200`. O sample local
usa `0xFF`/barramento `0`, mas passa `0x80000000` ao configurar o formato.
O teste externo usa `0` como usuário e a constante de formato
`0x80002200`. Essa diferença entre amostras deve ser resolvida antes de
escolher os valores do smoke test. A documentação local também deixa
desconhecidos os dois últimos argumentos de `sceVideoOutOpen`; o sample passa
zero para ambos.

### O que o sample realmente demonstra

`samples/graphics/README.md` descreve explicitamente “CPU rendering”.
`samples/_common/graphics.cpp` abre VideoOut, aloca memória direta via
`sceKernelAllocateDirectMemory`, mapeia-a com
`sceKernelMapDirectMemory`, registra dois buffers e usa
`sceVideoOutSubmitFlip`. `Scene2D::DrawPixel` escreve os pixels na CPU. O
Makefile liga libc, kernel, libc++ e VideoOut — **não liga GNM**. O sample
hardcodeia 1920×1080 em `main.cpp`, embora exista API para consultar a
resolução.

As APIs de memória declaradas em `orbis/libkernel.h` incluem:

```c
int32_t sceKernelAllocateDirectMemory(off_t, off_t, size_t, size_t, int32_t, off_t *);
int32_t sceKernelMapDirectMemory(void **, size_t, int32_t, int32_t, off_t, size_t);
int32_t sceKernelReleaseDirectMemory(off_t, size_t);
```

O sample arredonda o tamanho e usa alinhamento `0x200000` para seu pool de
display. O teste externo usa `2 MiB` para uma alocação Garlic de comandos e
`64 KiB` para buffers VideoOut. São valores usados por esses exemplos, não
requisitos universais provados pela documentação local. A alocação, proteção,
tiling, pitch e alinhamento finais precisam corresponder ao render target e
à configuração efetivamente suportada pelo console.

## 5. Auditoria de GNM

### Headers, imports e modelo de execução

O header local é `include/orbis/GnmDriver.h`; `_types/gnm.h` contém apenas
`OrbisGnmDrawFlags`, não os descritores de shader, textura, render target ou
command buffer encontrados em uma camada de nível mais alto.

Algumas declarações utilizáveis que aparecem no header:

```c
int32_t sceGnmDrawIndexAuto(uint32_t *cmd, uint32_t numdwords,
                            uint32_t indexcount, OrbisGnmDrawFlags flags);
int32_t sceGnmSetVsShader(uint32_t *cmd, uint32_t numdwords,
                          const void *vsregs, uint32_t shadermodifier);
int32_t sceGnmSetPsShader(uint32_t *cmd, uint32_t numdwords,
                          const void *psregs);
int32_t sceGnmSubmitCommandBuffers(uint32_t count, void *dcbaddrs[],
                                   uint32_t *dcbbytesizes,
                                   void *ccbaddrs[], uint32_t *ccbbytesizes);
int32_t sceGnmSubmitDone(void);
```

Há também `sceGnmSubmitAndFlipCommandBuffers`, que recebe handle VideoOut,
índice do buffer, modo de flip e argumento do flip. O header documenta os
espaços de alguns comandos: `sceGnmDrawIndexAuto` usa 7 dwords,
`sceGnmSetVsShader` 29, `sceGnmSetPsShader350` 40 e
`sceGnmDrawInitDefaultHardwareState350` 256. Em contraste, muitas outras
declarações aparecem como `void sceGnm...();` com comentário “Empty Comment”.
Em C isso não confirma uma lista vazia de argumentos. Esses protótipos não
bastam para chamar com segurança a API real sem cruzar assinaturas e ABI
contra uma referência independente.

O modelo local é de geração de comandos em memória fornecida pelo aplicativo
e submissão ao driver; não foi encontrado um objeto “context” semelhante a
um contexto OpenGL/Vulkan nem uma chamada pública `sceGnmClear*` para color
render targets. Os símbolos GNM que incluem “embedded shader” oferecem
somente IDs limitados: o comentário local lista um VS fullscreen e PS
“empty”/“empty RG”; não demonstra um pixel shader que escreva uma cor
arbitrária.

`libSceGnmDriver.so` exporta os símbolos para linkedição, mas sua implementação
local de `sceGnmSubmitCommandBuffers` é um stub que salta para si próprio.
`libSceVideoOut.so` tem o mesmo tipo de stub para `sceVideoOutOpen`.
Portanto:

- import/link local: confirmado;
- implementação de firmware no PS4: não contida nesses `.so`;
- execução e semântica no firmware 13.50: não confirmadas por esta auditoria.

Um ELF de aplicação que use GNM precisará ligar, no mínimo, as bibliotecas
correspondentes às funções usadas: `-lkernel`, `-lSceGnmDriver` e
`-lSceVideoOut`, além de libc/C++ conforme o código. Os `.so` locais são
stubs de import; não são bibliotecas para copiar ao PKG nem substitutos dos
módulos do sistema do console.

### Memória, render target, command buffer e sincronização

`sceKernelAllocateDirectMemory`/`sceKernelMapDirectMemory` fornecem a memória
física mapeada usada pelo sample VideoOut. GNM também precisa de memória que
o GPU possa acessar para comandos, recursos e render targets, com permissões
e alinhamento compatíveis com o tipo de alocação. A toolchain local não
documenta os descritores, tamanho/pitch tiling, surface computation ou
alinhamento de um color render target GNM.

O header OpenOrbis local tem rotinas de submissão que recebem endereços e
tamanhos de command buffers; não fornece o `GnmCommandBuffer`/`sceGnmCmdInit`
de alto nível usado pelo `opengnm`. A interface requer a geração dos pacotes
de hardware e a configuração do estado antes de submeter. As opções de
sincronização disponíveis no conjunto local incluem `sceGnmSubmitDone`,
eventos/EOP do command stream, `sceVideoOutGetFlipStatus` e a event queue do
VideoOut. Não foi demonstrado que `sceGnmSubmitDone` isoladamente seja uma
fence de conclusão de escrita em qualquer destino; o desenho deve usar um
sinal explícito de completion/EOP e também aguardar o flip necessário.

## 6. Pipeline de shaders e possibilidade de clear

O OpenOrbis v0.5.4 local não inclui executáveis de compilação GNM, GLSL ou
SPIR-V (`glslangValidator`, `glslc`, `spirv-opt`, `spirv-as` não foram
encontrados). `GnmDriver.h` declara funções para associar VS/PS, mas a
instalação não contém os tipos e helpers de shader binary encontrados em
SDKs de nível mais alto.

`libScePrecompiledShaders.so` e o sample `piglet` não resolvem esse bloqueio:
o sample carrega shaders pré-compilados para Piglet/GLES e comenta que
`glShaderBinary` aceita PSSL (formato 0). Isso não é uma ferramenta de
compilação nem prova compatibilidade do formato desses shaders com a pipeline
GNM usada aqui.

Não foi encontrada uma API de clear GNM sem shader na instalação examinada.
O sample VideoOut “limpa” por escrita da CPU. A referência externa opengnm
também preenche os buffers de scanout na CPU. Para produzir uma cor por
renderização GPU, o caminho documentado externamente é configurar RT, pipeline
e shaders e desenhar um primitivo fullscreen; o shader precisa escrever a cor
no pixel output. Se for comprovado um comando nativo de fast-clear para o
formato e firmware escolhido, ele poderá substituir o draw, mas essa
possibilidade está **bloqueada por falta de evidência local**.

### Referência externa de compilação

O companion [opengnm-psbc](https://github.com/PS4-OpenGNM/opengnm-psbc/tree/28697f007862427ebec54388ec972ce6e3545912)
declara compilar SPIR-V via Mesa NIR/ACO em GCN ISA e container binário de
shader GNM. A documentação reporta suporte a PS4 base GFX7 e PS4 Pro GFX8 e
teste de VS/PS em PS4 real com firmware 9.00. O commit consultado é
`28697f007862427ebec54388ec972ce6e3545912` (2026-10-23).

Isso oferece um caminho candidato para o shader mínimo, não uma dependência
instalada ou validada aqui. O projeto é separado do OpenOrbis v0.5.4, depende
de Mesa 26.2.0/NIR/ACO e dos tipos de shader do opengnm; também é necessária
uma etapa de frontend GLSL/HLSL para produzir SPIR-V. Não foram instalados,
integrados ou testados esses componentes.

## 7. Avaliação isolada do `opengnm`

Referência consultada: [PS4-OpenGNM/opengnm, commit
`4b295ca54c82c83acf308d1c646a2dfa9ae57350`](https://github.com/PS4-OpenGNM/opengnm/tree/4b295ca54c82c83acf308d1c646a2dfa9ae57350).
O GitHub identifica licença MIT, implementação C e suporte pretendido à
OpenOrbis. O repositório foi criado em 2026-07-21; o commit principal
consultado é de 2026-07-24. O README chama o projeto “feature-complete” e
declara smoke test em hardware; essas declarações são dos mantenedores, não
foram reproduzidas nesta auditoria.

### Arquitetura e dependências

O projeto organiza uma camada comum para descriptors, formatos, tiling,
command buffers, PM4/GCN e helpers, com dois backends:

- `orbis`: delega operações de hardware aos exports reais de
  `libSceGnmDriver` e usa VideoOut/kernel;
- `generic`: constrói PM4 para testes no host; a submissão é no-op/capturada,
  portanto os testes unitários não demonstram uma GPU PS4.

O README declara 207 funções `sceGnm*`; a documentação de backend descreve
exports encaminhados ao firmware e também grupos de stubs para recursos
indisponíveis no retail. A configuração Orbis liga
`-lkernel -lSceGnmDriver -lSceVideoOut`. A implementação inclui helpers de
GPU-address/surface math e comandos, mas ainda depende dos serviços e do
driver do firmware; não substitui o driver Sony.

Há uma divergência que exige cuidado antes de usar a documentação como receita:
`config.orbis.mak` define o target `x86_64-ps4-elf`, enquanto a configuração
OpenOrbis usada pelo projeto atual compila com
`x86_64-pc-freebsd12-elf`. O README alega compatibilidade OpenOrbis, mas essa
combinação exata não foi compilada nesta auditoria.

### Smoke test e limite da evidência de renderização

O [fonte `tests/hardware_smoke.c` no commit consultado](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/tests/hardware_smoke.c)
faz duas coisas separáveis:

1. abre VideoOut, aloca buffers e preenche pixels/áreas verdes, vermelhas e
   brancas escrevendo pela CPU; depois apresenta os buffers;
2. aloca memória Garlic, inicializa command buffer, emite estado default,
   um draw de **zero índices**, um EOP write, chama
   `sceGnmSubmitCommandBuffers`/`sceGnmSubmitDone` e verifica o marcador.

O README do projeto descreve o smoke como pipeline completo e o guia de
hardware enumera criação/binding de render target e clear. Porém, no fonte
`hardware_smoke.c` consultado não há criação ou binding de render target,
shader, draw com vértices nem escrita GNM do frame buffer. Logo, o teste é
uma referência útil para VideoOut + submit/EOP segundo o relato dos autores,
mas **não prova que o GNM desenha ou limpa o render target**.

### Classificação

**2. Referência útil, mas exige adaptação significativa.**

Justificativa:

- tem licença MIT, backend PS4 e APIs/helpers que correspondem a partes do
  problema;
- possui caminho explícito de link para as bibliotecas da OpenOrbis;
- os próprios docs descrevem submission, recursos e um pipeline de shaders;
- depende dos imports e comportamento do firmware, não oferece backend GPU
  autônomo;
- há stubs e código/headers próprios não presentes na SDK local;
- a documentação de smoke test excede o que o fonte de hardware realmente
  executa;
- target triple do Makefile e OpenOrbis local diferem;
- hardware reports e compatibilidade de firmware são auto-relatados, sem
  confirmação no PS4 13.50 deste projeto.

Não foi adicionado como submodule, copiado ou integrado.

## 8. Dependências e imports previstos

| Função | Dependência de link prevista | Observação |
|---|---|---|
| Alocar/mapear/liberar memória direta | `-lkernel` | APIs estão em `orbis/libkernel.h`; usar região/permissões adequadas à GPU |
| Event queue e espera | `-lkernel` | `sceKernelCreateEqueue`, `sceKernelWaitEqueue` |
| Abrir/registrar/apresentar VideoOut | `-lSceVideoOut` | Handles e atributos são específicos do sistema |
| Estado, draw e submit GNM | `-lSceGnmDriver` | Link disponível via stub; no console o import deve resolver para o driver de sistema |
| Runtime C/C++ | libc/libc++ | O PKG HelloWorld já usa os PRXs de runtime requeridos pelo seu staging; manter a política existente de empacotamento |
| Compilar shader GNM | Não fornecido pelo SDK local | `opengnm-psbc` é uma opção externa, com dependências próprias e validação independente |

Os `.so` de import da toolchain não devem ser incluídos no PKG como se fossem
implementações. Não foi identificada necessidade de copiar um
`libSceVideoOut.prx` ou `libSceGnmDriver.prx` da toolchain: eles são imports
de sistema, e nenhum PRX correspondente foi confirmado no diretório local.

## 9. Fluxo mínimo tecnicamente proposto

1. Abrir VideoOut e consultar resolução, em vez de assumir dimensões.
2. Alocar ao menos dois buffers de display em memória direta com tamanho,
   pitch, formato e alinhamento verificados; registrar com
   `sceVideoOutRegisterBuffers`.
3. Alocar memória Garlic GPU-accessible para recursos e command buffer; não
   reutilizar automaticamente os números dos samples sem validar limites e
   permissões no console alvo.
4. Construir a descrição de color render target no formato/pitch que
   corresponda ao buffer apresentado; verificar size/alignment e endereços
   GPU. A SDK local não fornece esses helpers.
5. Inicializar estado de draw/command buffer e vincular o target.
6. Para um frame produzido pela GPU, usar shader binário PS4 compatível
   (VS fullscreen + PS que retorna uma cor constante) ou demonstrar um
   fast-clear GNM válido. Um clear CPU-only testa VideoOut, não o renderer.
7. Submeter o command buffer por `sceGnmSubmitCommandBuffers` ou
   `sceGnmSubmitAndFlipCommandBuffers`.
8. Aguardar uma evidência explícita de completion do GPU, como marcador EOP
   coerente com a documentação/ABI confirmada, além da sincronização de flip
   apropriada.
9. Apresentar o buffer via VideoOut e aguardar flip/vblank conforme a API
   validada.
10. Manter um loop principal ativo depois do frame; não retornar de `main`,
    conforme a conclusão do ciclo HelloWorld.

Uma estratégia de bring-up mais segura é dividir a medição dentro do mesmo
app: primeiro preencher/apresentar uma cor pela CPU para validar VideoOut;
depois submeter um command buffer GNM pequeno e verificar EOP sem afirmar
renderização; por fim, adicionar o render target e o draw de cor. Só a última
etapa atende ao critério de frame colorido produzido pela GPU.

## 10. Arquitetura mínima sugerida

| Componente | Responsabilidade | Reutilização futura no RT64 |
|---|---|---|
| `PS4VideoOut` | Abrir handle, consultar modo, criar/registrar backbuffers, flip e esperar evento | Base de `RenderSwapChain` e present |
| `PS4GpuContext` | Agrupar memória direta, estado da GPU e recursos do driver; não pressupor contexto estilo GL | Base do dispositivo/heap e capacidades |
| `PS4CommandBuffer` | Reservar memória de comandos, construir estado/draw, submeter e rastrear EOP/fences | Base da command queue, command list e sincronização |
| `PS4RenderTarget` | Descrever endereço, formato, dimensões, pitch, tiling e alinhamento | Base dos recursos de cor/depth do backend |
| `PS4GpuSmokeTest` | Coordenar init, um draw colorido, submit, completion, flip e loop residente | Teste independente da integração do jogo |

Os nomes são conceituais. A etapa seguinte deve decidir se usa diretamente a
SDK ou valida um subconjunto do opengnm; não há autorização nesta auditoria
para criar esses arquivos. A interface de renderização RT64 poderá reutilizar
as abstrações de recursos, command queues, render targets e swapchain, mas os
comandos, layouts, shaders e sincronização GNM serão específicos do backend
PS4.

## 11. Riscos e bloqueios

1. **Link stubs não são runtime.** Os exports em `.so` provam apenas que o
   linker encontra símbolos.
2. **Header GNM parcial.** Muitas funções locais não têm assinaturas completas;
   não se deve chamar um símbolo só pelo nome.
3. **Sem render target local.** Faltam descritores/surface helpers e prova de
   alinhamento/tiling compatíveis com VideoOut.
4. **Shader bloqueia um frame realmente desenhado.** Não há compiler GNM
   local; SPIR-V não é consumido diretamente por `sceGnmSet*Shader`.
5. **Smoke test externo não testa RT.** A apresentação verde é CPU-side; a
   submissão GNM de zero draw comprova um objetivo menor.
6. **Valores VideoOut divergem entre exemplos.** Usuário, formato e parâmetros
   de open devem ser confirmados no alvo.
7. **Firmware/console não foram testados.** Opengnm/opengnm-psbc reportam
   hardware, inclusive FW 9.00 para shaders, mas não confirmam nosso ambiente
   FW 13.50.
8. **Nenhum teste foi executado nesta auditoria.** Não se afirma que os
   imports funcionem no console ou que a tela apresente a cor.

## 12. Referências consultadas

### Instalação OpenOrbis v0.5.4

- `include/orbis/VideoOut.h`
- `include/orbis/_types/video.h`
- `include/orbis/GnmDriver.h`
- `include/orbis/_types/gnm.h`
- `include/orbis/libkernel.h`
- `lib/libSceVideoOut.so`, `lib/libSceGnmDriver.so`,
  `lib/libkernel.so`, `lib/libScePrecompiledShaders.so`
- `docs/MD/PS4 Libraries/VideoOut.md`
- `samples/graphics/README.md`, `samples/graphics/Makefile`,
  `samples/graphics/graphics/main.cpp`,
  `samples/_common/graphics.cpp`
- `samples/piglet/piglet/PigletApplication.cpp` (Piglet/PSSL; não GNM)

Os headers e a documentação OpenOrbis são a referência local disponível; não
são documentação oficial da Sony. Não havia sample GNM nativo na árvore
`samples/` examinada.

### Projetos externos (não oficiais da Sony)

- [opengnm, commit `4b295ca54c82c83acf308d1c646a2dfa9ae57350`](https://github.com/PS4-OpenGNM/opengnm/tree/4b295ca54c82c83acf308d1c646a2dfa9ae57350):
  README, arquitetura, backends, guias de shader/render target e
  `tests/hardware_smoke.c`.
- [opengnm hardware smoke source](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/tests/hardware_smoke.c):
  a implementação consultada de VideoOut CPU-side e submit/EOP.
- [opengnm-psbc, commit `28697f007862427ebec54388ec972ce6e3545912`](https://github.com/PS4-OpenGNM/opengnm-psbc/tree/28697f007862427ebec54388ec972ce6e3545912):
  shader compiler SPIR-V → GNM binary; suas declarações de suporte e testes
  de hardware são auto-relatados.

## 13. Recomendação

Após revisão e autorização separada, implementar primeiro um GPU Smoke Test
isolado, sem Pokémon Stadium ou RT64:

1. usar VideoOut CPU-fill somente como baseline de scanout;
2. validar submissão GNM e conclusão EOP sem alegar rendering;
3. só então testar um color render target com shader VS/PS PS4 validado;
4. capturar erros por etapa e confirmar o resultado visual no hardware alvo.

O bloqueio principal para o objetivo final é obter um caminho reproduzível de
render target + shader binário + draw GNM usando ABI compatível com OpenOrbis
v0.5.4. `opengnm` é a referência externa mais prática encontrada, mas seus
helpers e seu smoke test precisam de validação independente antes de qualquer
integração. Nenhum renderer foi implementado e nenhuma integração RT64 foi
iniciada nesta tarefa.
