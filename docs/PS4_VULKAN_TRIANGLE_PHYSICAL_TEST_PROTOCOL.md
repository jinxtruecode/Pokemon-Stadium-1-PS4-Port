# PS4 Vulkan Triangle — Protocolo de Teste Físico (Fase 5.3E)

**Data:** 2026-11-28
**Autor:** Agent CTO
**Autorização:** Usuário autorizou a execução física em 2026-11-28
**Status:** Aguardando execução no console

---

## 1. Objetivo e Hipótese

**Objetivo:** Responder com evidência física — *o triângulo Vulkan aparece na tela do PS4?*

**Hipótese:** Com GoldHEN ativo (kernel patchado), o RADV estático inicializa na GPU
Liverpool, a WSI `wsi_orbis.c` mapeia o present headless em flips do VideoOut, e a
aplicação completa 1024 frames com o triângulo visível no HDMI.

**Premissa sob teste (não auditável no repositório):** o mapeamento
`VK_EXT_headless_surface` → `sceVideoOutRegisterBuffers`/`sceVideoOutSubmitFlip`
no `ps4-vkloader`/`wsi_orbis.c` do bundle `orbis-sdk-v1` funciona no FW 13.50.

## 2. Estado Inicial Registrado

| Item | Valor |
|---|---|
| PKG | `output/IV0000-BREW00083_00-BREW000830000000.pkg` |
| SHA-256 do PKG | `75c105d6d7abe77536c3abe5e384929399fdb07dbef56d3d08042923265d7464` |
| Tamanho | 27.394.048 bytes |
| Commit do repo | `d2029c6` (main) |
| Console | PS4, FW 13.50, GoldHEN v2.4b18.14 via browser (suporte oficial a 13.50) |
| Klog | Servidor klog do GoldHEN, porta TCP 3232 (mesma via da campanha 21/11) |
| Validação prévia | `pkg_validate` 28/28 checks (relatório 2026-11-27); auditoria de código sem bloqueadores |

## 3. Pré-Requisitos (checklist antes de iniciar)

1. [ ] Console **offline** (risco de ban com beta; GoldHEN bloqueia updates, mas manter DNS manual e PSN desconectado).
2. [ ] GoldHEN v2.4b18.14 carregado via browser (cache da página; rest mode preserva).
3. [ ] USB exFAT com o PKG na raiz; conferir tamanho exato `27394048` bytes.
4. [ ] Captura de klog ativa na porta 3232 (mesmo método de 21/11).
5. [ ] TV conectada ao HDMI, entrada visível.

## 4. Procedimento

1. Conectar o USB ao console; `Configurações → GoldHEN → Package Installer`;
   instalar "PS4 Vulkan Triangle Smoke Test" (Title ID `BREW00083`).
2. Iniciar a aplicação pela dashboard.
3. Observar a TV: transição do Orbis OS → fundo azul-escuro → triângulo RGB centralizado.
4. Aguardar o término dos 1024 frames (≈17 s a 60 FPS; mais se o throughput for menor).
   A imagem deve **congelar no último frame** — comportamento esperado, não travamento.
5. Capturar o klog completo (início, progresso e bloco final de métricas).
6. Fotografar a tela: (a) logo no início, (b) após o congelamento final.
7. Encerrar pelo botão PS → "Fechar aplicativo".

**Teste secundário opcional (mesma sessão):** instalar e executar
`output/GNMAvailabilitySmoke_GNMA00001_Diagnostic.pkg` para obter o valor de
`sceGnmAreSubmitsAllowed()` com o formato de log corrigido — fecha a incógnita GNM
da comparação GTA4 (`PS4_GTA4_TO_STADIUM_COMPARISON.md` §7).

## 5. Classificação de Resultados

| Observação | Interpretação | Ação |
|---|---|---|
| Triângulo visível + klog `1024/1024` frames, GPU identificada | **SUCESSO** — RADV + WSI + VideoOut comprovados | Registrar; liberar Fase 5.3D (integração) |
| Falha de instalação (código CE-xxxxx) | Problema de empacotamento/metadados | Capturar código; análise no host |
| Crash no lançamento (`CE-34878-0`) | Falha de boot do RADV/SELF | Capturar tail do klog; classificar syscall/módulo |
| Processo pendurado + mensagem de erro no klog (`VkResult` + `must()`) | **Caminho de falha esperado** — o ponto exato da falha Vulkan está na mensagem | Registrar `VkResult` e etapa |
| Klog mostra 1024/1024 mas **TV preta** | Falso-negativo visual: present headless não chegou ao VideoOut | Risco #2 confirmado; investigar `wsi_orbis.c` |
| Cores do triângulo com vermelho/azul trocados | Suspeita de pixel format (`0x80000000` vs SRGB) — **não invalida o teste** | Registrar como observação R1 |
| Klog sem saída nenhuma | Captura/klog server não ativo | Revisar método de captura antes de repetir |

## 6. Critérios de Sucesso

- `presented_frames == 1024` e zero erros no bloco final do klog **E**
- triângulo RGB visível na TV com fundo `#0D0D1F`.

Qualquer resultado parcial é igualmente valioso: a mensagem de erro do klog
localiza a primeira camada quebrada (instance → device → surface → swapchain →
pipeline → present).

## 7. Critérios de Interrupção

- Qualquer sinal de instabilidade do console OS (reboot espontâneo, KP).
- Impossibilidade de capturar klog (proceder apenas com evidência visual, marcando a lacuna).

## 8. Evidências a Anexar ao Relatório Final

1. Log completo do klog (arquivo texto).
2. Duas fotos da TV (início e estado final).
3. Código/erro de instalação, se houver.
4. Valor de `sceGnmAreSubmitsAllowed` (se o teste secundário rodar).
5. Hash SHA-256 do PKG instalado (conferência com `75c105d6…`).

## 9. Registro Pós-Teste

Preencher e salvar como `docs/PS4_VULKAN_TRIANGLE_PHYSICAL_TEST_REPORT.md`:

```
Data da execução:
Resultado (sucesso / falha / parcial):
Frames apresentados (do klog):
FPS médio (do klog):
GPU reportada pelo RADV (do klog):
Primeira mensagem de erro (se houver, com VkResult):
Triângulo visível na TV (sim/não; cores corretas?):
Observações:
```

## 10. Regras de Preservação Aplicáveis

Nenhum arquivo do repositório será modificado por este teste. O PKG em `output/`
não deve ser substituído. Console: sem atualização/downgrade de firmware, sem
PSN. Em caso de falha de instalação, NÃO tentar variantes de PKG não autorizadas.
