# Revisão estática final — VideoOut CPU Smoke Test PS4

## Escopo e método

A revisão original foi somente de leitura. Em atualização posterior, B1 foi
corrigido em [videoout_smoke.cpp](../ps4_test/src/videoout_smoke.cpp) e este
relatório foi atualizado para registrar a correção. Não houve build, geração
ou extração de PKG, instalação ou execução do aplicativo.

Foram examinados:

- [videoout_smoke.cpp](../ps4_test/src/videoout_smoke.cpp);
- [CMakeLists.txt](../ps4_test/CMakeLists.txt);
- [package.sh](../ps4_test/package.sh);
- [relatório de implementação](./PS4_VIDEOOUT_SMOKE_REPORT.md);
- sample local `samples/graphics/README.md`,
  [`graphics/main.cpp`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/graphics/graphics/main.cpp),
  [`graphics.cpp`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp)
  e [`graphics.h`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.h);
- headers locais [`VideoOut.h`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/VideoOut.h),
  [`_types/video.h`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/_types/video.h)
  e [`libkernel.h`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/libkernel.h),
  além da documentação local de VideoOut.

Como inspeção somente de leitura dos artefatos existentes, `readoelf --dynamic`
confirmou `SCE_FILENAME=ps4_test_videoout_smoke.elf`, sem caminho absoluto. Não
foi executado nenhum comando de build ou empacotamento nesta revisão.

## Comparação com o sample local

| Etapa | Sample OpenOrbis v0.5.4 | Implementação revisada | Avaliação |
|---|---|---|---|
| Abertura | `sceVideoOutOpen(ORBIS_VIDEO_USER_MAIN, ORBIS_VIDEO_OUT_BUS_MAIN, 0, 0)` em [`graphics.cpp:24`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L24) | Mesmos argumentos, último como `nullptr`, em [`videoout_smoke.cpp:97`](../ps4_test/src/videoout_smoke.cpp#L97) | Compatível com a assinatura local |
| Event queue | Cria e associa a fila em [`graphics.cpp:75`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L75) | Cria e verifica ambos os retornos em [`videoout_smoke.cpp:123`](../ps4_test/src/videoout_smoke.cpp#L123) | Mesmo mecanismo, melhor verificação de erro |
| Memória | Tipo `3`, proteção `0x33`, alinhamento `0x200000` em [`graphics.cpp:111`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L111) | Mesmos valores; tamanho calculado e mapeado é o mesmo em [`videoout_smoke.cpp:157`](../ps4_test/src/videoout_smoke.cpp#L157) | Compatível com o padrão do sample |
| Atributos | `0x80000000, 1, 0, width, height, width` em [`graphics.cpp:96`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L96) | Valores equivalentes em [`videoout_smoke.cpp:203`](../ps4_test/src/videoout_smoke.cpp#L203) | Valores correspondem; ver análise de formato e vida útil abaixo |
| Pixels | Empacota `0x80000000 + (r<<16) + (g<<8) + b` em [`graphics.cpp:233`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L233) | Preenche ambos os buffers com `0x800000ff` em [`videoout_smoke.cpp:190`](../ps4_test/src/videoout_smoke.cpp#L190) | Mesmo valor numérico que o sample para azul puro |
| Flip e espera | Submete, consulta status, aguarda evento e alterna em [`graphics.cpp:166`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L166) | Verifica retornos, aguarda o `flipArg` e alterna em [`videoout_smoke.cpp:234`](../ps4_test/src/videoout_smoke.cpp#L234) | Fluxo semelhante; a consulta inicial do status é adicional |
| Permanência | Loop residente em [`main.cpp:117`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/graphics/graphics/main.cpp#L117) | Loop residente em [`videoout_smoke.cpp:269`](../ps4_test/src/videoout_smoke.cpp#L269) | Não retorna normalmente de `main()` |

O sample ignora alguns códigos de retorno que a implementação verifica. O
sample guarda `OrbisVideoOutBufferAttribute` como membro de `Scene2D` em
[`graphics.h:40`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.h#L40).
A correção B1 adotou o mesmo padrão: `buffer_attribute` é membro de
`VideoOutState` e seu endereço é passado ao registro em
[`videoout_smoke.cpp:35`](../ps4_test/src/videoout_smoke.cpp#L35) e
[`videoout_smoke.cpp:217`](../ps4_test/src/videoout_smoke.cpp#L217).

## Formato de pixel

### Confirmado pelo código local

- O sample chama `sceVideoOutSetBufferAttribute` com formato
  `0x80000000`, tiling `1`, aspecto `0`, largura, altura e pitch igual à
  largura ([`graphics.cpp:96`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L96)).
- A implementação usa os mesmos valores, com os enums locais para tiling e
  aspecto ([`videoout_smoke.cpp:203`](../ps4_test/src/videoout_smoke.cpp#L203)).
- O header, porém, define `ORBIS_VIDEO_OUT_PIXEL_FORMAT_A8B8G8R8_SRGB` como
  `0x80002200` ([`_types/video.h:33`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/_types/video.h#L33)).
  Essa divergência é real; nem o sample nem o header local explicam por que
  os valores diferem.
- O sample empacota os canais numericamente como
  `0x80000000 + (r << 16) + (g << 8) + b`. Para azul puro isso resulta em
  `0x800000ff`; a implementação grava exatamente esse valor em cada pixel dos
  dois buffers ([`videoout_smoke.cpp:190`](../ps4_test/src/videoout_smoke.cpp#L190)).
- Em uma máquina little-endian, esse inteiro ocupa bytes `ff 00 00 80`.
  Isso descreve a representação em memória, mas não prova a interpretação de
  canais pelo hardware.

### Inferência e limite da evidência

O screenshot distribuído com o sample e o caminho de empacotamento acima
sustentam que o sample pretende produzir azul. Não provam a ordem física dos
canais, a interpretação do byte alto como alpha, nem o comportamento desta
combinação no firmware/console alvo. O nome da constante do header não resolve
a divergência entre `0x80002200` e `0x80000000`.

Assim, a implementação reproduz fielmente o sample, mas **não está
estaticamente comprovado** que o valor produza azul opaco no console. A
confirmação depende do teste físico, que não foi realizado.

## Sincronização e alternância

- `sceVideoOutAddFlipEvent` recebe a fila criada e o handle VideoOut; o terceiro
  argumento é `nullptr`   ([`videoout_smoke.cpp:130`](../ps4_test/src/videoout_smoke.cpp#L130)).
  O sample também associa a fila ao handle, usando `0` como dado
  ([`graphics.cpp:75`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L75)).
- `sceVideoOutSetFlipRate` usa `ORBIS_VIDEO_OUT_FLIP_60HZ`, cujo valor é `0`;
  o sample passa literalmente `0` ([`graphics.cpp:71`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L71),
  [`videoout_smoke.cpp:225`](../ps4_test/src/videoout_smoke.cpp#L225)).
- Antes do primeiro submit, a implementação consulta `sceVideoOutGetFlipStatus`
  e escolhe um argumento distinto do `flipArg` retornado
  ([`videoout_smoke.cpp:284`](../ps4_test/src/videoout_smoke.cpp#L284)).
  O sample consulta o status somente depois de submeter um flip
  ([`graphics.cpp:171`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L171)).
  O header declara a consulta, mas as referências locais não demonstram o
  significado do `flipArg` antes do primeiro flip desta aplicação.
- O argumento é incrementado sem overflow assinado: no máximo, volta
  explicitamente ao mínimo de `int64_t`
  ([`videoout_smoke.cpp:293`](../ps4_test/src/videoout_smoke.cpp#L293)).
- Os índices submetidos alternam `0, 1, 0, 1`; a troca só acontece após
  `wait_for_flip` retornar verdadeiro
  ([`videoout_smoke.cpp:299`](../ps4_test/src/videoout_smoke.cpp#L299)).
  Os buffers não são modificados depois do preenchimento inicial, portanto
  não há escrita CPU concorrente ao scanout no loop apresentado.
- `wait_for_flip` consulta status antes de esperar, exige `event_count > 0` e
  verifica os códigos de retorno ([`videoout_smoke.cpp:234`](../ps4_test/src/videoout_smoke.cpp#L234)).
  O sample também passa `0` como timeout a `sceKernelWaitEqueue`
  ([`graphics.cpp:191`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L191)).
  As referências locais não documentam o contrato de timeout; o código não
  fornece deadline ou mecanismo alternativo. Se a espera não receber o evento
  esperado, pode permanecer bloqueada. Isso é risco, não comportamento de
  console comprovado.
- Os retornos das APIs de sincronização usados no caminho são verificados.
  `sceVideoOutSetBufferAttribute` retorna `void` conforme
  [`VideoOut.h:20`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/VideoOut.h#L20)
  e, portanto, não tem código de retorno a verificar.

## Memória, atributos e pitch

### Verificações matemáticas

- A implementação exige `sizeof(size_t) >= sizeof(uint64_t)` em
  [`videoout_smoke.cpp:24`](../ps4_test/src/videoout_smoke.cpp#L24).
  Como a largura é validada como diferente de zero, `row_size = width * 4`
  não divide por zero; a multiplicação é representável em `size_t` com esse
  limite de largura de 32 bits.
- O código verifica `height * row_size`, `frame_size * 2` e o arredondamento
  para 2 MiB antes de executar as operações
  ([`videoout_smoke.cpp:137`](../ps4_test/src/videoout_smoke.cpp#L137)).
- O tamanho arredondado é usado consistentemente na alocação, mapeamento,
  desmapeamento e liberação
  ([`videoout_smoke.cpp:153`](../ps4_test/src/videoout_smoke.cpp#L153),
  [`videoout_smoke.cpp:74`](../ps4_test/src/videoout_smoke.cpp#L74)).
- O primeiro buffer inicia na base mapeada; o segundo inicia em
  `base + frame_size` ([`videoout_smoke.cpp:185`](../ps4_test/src/videoout_smoke.cpp#L185)).
  O laço escreve `width` palavras de 4 bytes por linha e `height` linhas,
  terminando no último byte de cada frame
  ([`videoout_smoke.cpp:190`](../ps4_test/src/videoout_smoke.cpp#L190)).
  O tamanho mapeado cobre os dois frames e o eventual padding de alinhamento.

### Atributos e limites

- Tipo de memória `3`, proteção `0x33` e alinhamento `0x200000` coincidem com
  o sample e com as assinaturas locais de `libkernel.h`. O offset devolvido
  pela alocação é passado ao mapeamento; o endereço retornado é usado como
  base.
- `pixelPitch` é definido como `uint32_t` no header
  ([`_types/video.h:42`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/_types/video.h#L42)).
  O sample e a implementação passam `width`, enquanto a escrita CPU usa
  `width * 4` bytes por linha. Isso corresponde ao padrão do sample; o header
  isoladamente não documenta a unidade de `pixelPitch`.
- O segundo buffer começa após `frame_size`, sem alinhamento adicional por
  buffer. O sample também avança pelo tamanho do frame
  ([`graphics.cpp:89`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/samples/_common/graphics.cpp#L89)).
  As referências locais não demonstram requisitos de alinhamento individuais
  do VideoOut, nem que a alocação direta seja suficiente para qualquer
  requisito adicional de registro. Isso permanece não confirmado.

## Inicialização, falhas e limpeza

Os flags de aquisição são definidos depois do sucesso das operações
correspondentes. A ordem normal de limpeza em
[`cleanup()`](../ps4_test/src/videoout_smoke.cpp#L41) é:

1. desregistrar buffers;
2. remover a event queue;
3. fechar o handle VideoOut;
4. desmapear memória;
5. liberar memória direta.

Cada retorno de limpeza é registrado. Contudo, mesmo se
`sceVideoOutUnregisterBuffers` falhar, o código zera
`buffers_registered` e continua a fechar o handle e liberar memória
([`videoout_smoke.cpp:48`](../ps4_test/src/videoout_smoke.cpp#L48)).
Similarmente, após falha de `sceKernelMunmap`, zera o estado de mapeamento e
prossegue para liberar a memória direta
([`videoout_smoke.cpp:74`](../ps4_test/src/videoout_smoke.cpp#L74)).
As referências locais não especificam se essas sequências são seguras após
falha; o código também não tenta novamente nem preserva os flags para
diagnóstico posterior.

No caminho de sucesso, a limpeza não é chamada porque o processo permanece
no loop de apresentação. Em falha, os recursos adquiridos são limpos e o
processo fica residente em um loop sem espera
([`stop_after_failure()`](../ps4_test/src/videoout_smoke.cpp#L251)).
Isso corresponde à restrição de não retornar de `main()`, mas pode consumir
CPU continuamente após uma falha.

## Build e empacotamento

- `ps4_test_videoout_smoke` está marcado `EXCLUDE_FROM_ALL`, mantendo-o fora do
  build padrão ([`CMakeLists.txt:49`](../ps4_test/CMakeLists.txt#L49)).
  Tem propriedades `.elf` ([`CMakeLists.txt:66`](../ps4_test/CMakeLists.txt#L66))
  e liga `c`, `kernel`, `c++`, `SceVideoOut` e `crt1.o`
  ([`CMakeLists.txt:88`](../ps4_test/CMakeLists.txt#L88)).
- O target opt-in `ps4_test_videoout_smoke_self` chama `create-fself` com o
  nome do ELF como entrada, sem caminho de host
  ([`CMakeLists.txt:169`](../ps4_test/CMakeLists.txt#L169)).
  A inspeção somente de leitura do OELF existente confirmou
  `SCE_FILENAME=ps4_test_videoout_smoke.elf`.
- Não há dependência de GNM ou RT64 no link específico desse target.
  Os targets HelloWorld existentes permanecem declarados; o target padrão de
  SELF lista apenas os alvos anteriores em
  [`CMakeLists.txt:101`](../ps4_test/CMakeLists.txt#L101).
- `package.sh` mantém o Content ID `IV0000-BREW00083_00-HELLOWORLD000000`,
  os módulos `libc.prx` e `libSceFios2.prx`, e `TITLE_ID=BREW00083`
  ([`package.sh:15`](../ps4_test/package.sh#L15),
  [`package.sh:54`](../ps4_test/package.sh#L54)).
  O script aceita o `eboot.bin` explicitamente, cria os metadados e ícone e
  contém validação, listagem e extração para conferência
  ([`package.sh:3`](../ps4_test/package.sh#L3),
  [`package.sh:36`](../ps4_test/package.sh#L36),
  [`package.sh:80`](../ps4_test/package.sh#L80)).
- O relatório anterior registra o PKG em
  `/tmp/ps4-videoout-smoke-20261121/build/pkg-output/` e suas validações
  estruturais. Esses resultados não comprovam execução no PS4; nesta revisão
  não houve nova validação ou geração do pacote.

## Achados

| ID | Classificação | Achado e evidência |
|---|---|---|
| B1 | Resolvido nesta correção | O atributo agora é membro persistente de `VideoOutState`, passado por referência a `initialize()` e `cleanup()`. `state` é criado em `main()` e não pode ser copiado nem movido; em falha, `cleanup()` desregistra os buffers enquanto o membro ainda existe. Ver [`videoout_smoke.cpp:21`](../ps4_test/src/videoout_smoke.cpp#L21), [`videoout_smoke.cpp:23`](../ps4_test/src/videoout_smoke.cpp#L23), [`videoout_smoke.cpp:35`](../ps4_test/src/videoout_smoke.cpp#L35), [`videoout_smoke.cpp:48`](../ps4_test/src/videoout_smoke.cpp#L48), [`videoout_smoke.cpp:92`](../ps4_test/src/videoout_smoke.cpp#L92), [`videoout_smoke.cpp:217`](../ps4_test/src/videoout_smoke.cpp#L217) e [`videoout_smoke.cpp:273`](../ps4_test/src/videoout_smoke.cpp#L273). |
| R1 | Risco | Divergência entre o formato do sample (`0x80000000`) e a constante do header (`0x80002200`); ordem de canais e alpha não comprovados para este console. Ver [`videoout_smoke.cpp:15`](../ps4_test/src/videoout_smoke.cpp#L15), [`videoout_smoke.cpp:190`](../ps4_test/src/videoout_smoke.cpp#L190) e [`_types/video.h:33`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/_types/video.h#L33). |
| R2 | Risco | A primeira leitura de `flipArg` ocorre antes de qualquer submit desta aplicação; o sample não demonstra esse caso. A espera não tem deadline explícito. Ver [`videoout_smoke.cpp:284`](../ps4_test/src/videoout_smoke.cpp#L284) e [`videoout_smoke.cpp:234`](../ps4_test/src/videoout_smoke.cpp#L234). |
| R3 | Risco | Falhas em unregister/munmap não impedem que o código descarte o estado e prossiga fechando/liberando recursos; a segurança da sequência após falha não é documentada localmente. Ver [`videoout_smoke.cpp:48`](../ps4_test/src/videoout_smoke.cpp#L48). |
| R4 | Risco | A necessidade de alinhamento individual dos buffers de scanout e a unidade formal de `pixelPitch` não são especificadas nos headers locais; a implementação segue o sample, mas isso não comprova o contrato no firmware. Ver [`videoout_smoke.cpp:185`](../ps4_test/src/videoout_smoke.cpp#L185) e [`_types/video.h:42`](~/.local/opt/openorbis-ps4-toolchain-v0.5.4/include/orbis/_types/video.h#L42). |
| O1 | Observação | O caminho de sucesso permanece residente e não retorna de `main()`. Em falha, a permanência é um busy loop intencional, após diagnóstico e tentativa de limpeza. Ver [`videoout_smoke.cpp:261`](../ps4_test/src/videoout_smoke.cpp#L261) e [`videoout_smoke.cpp:298`](../ps4_test/src/videoout_smoke.cpp#L298). |
| O2 | Observação | O target é opt-in, específico de VideoOut e sem dependência de GNM/RT64; o script de pacote não foi modificado nesta fase, segundo o escopo e o relatório anterior. Ver [`CMakeLists.txt:49`](../ps4_test/CMakeLists.txt#L49), [`CMakeLists.txt:88`](../ps4_test/CMakeLists.txt#L88) e [`package.sh`](../ps4_test/package.sh). |

## Atualização do veredito após a correção B1

# APROVADO COM RESSALVAS

B1 está resolvido no código: o objeto de atributo permanece vivo com
`VideoOutState`, inclusive durante a chamada de desregistro no caminho de
limpeza. R1–R4 continuam como riscos não resolvidos e fora do escopo desta
correção. Este veredito é estático; não representa autorização nem evidência
de instalação ou execução no PS4. Não houve build, geração de SELF/PKG ou
teste no console.
