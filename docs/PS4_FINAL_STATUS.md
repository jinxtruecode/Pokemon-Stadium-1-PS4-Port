# Item 4 — Overlay L3+R3 (status: pendente)

## O que é

Um OSD (on-screen display) / menu rápido que aparece quando o jogador pressiona **L3 + R3 simultaneamente** no DualShock 4. Objetivo: mostrar informações úteis durante a partida sem sair do jogo — por exemplo, status do save, estado do Transfer Pak por porta, versão do build, etc.

## Por que não foi implementado ainda

Não há infraestrutura de desenho 2D/texto no contexto de renderização RT64 (`pokestadium_render.h`). O `RT64Context` expõe `send_dl()` / `update_screen()` mas não expõe uma API de desenho de primitivas 2D, fontes ou texto. Implementar um overlay exigiria:

1. Uma API de desenho 2D no `RendererContext` (retângulos, texto, linhas);
2. Uma fonte bitmap embaralhada ou gerada proceduralmente;
3. Detecção do pressionamento simultâneo de L3+R3 no input do PS4 (`ultramodern/src/platform/ps4/input.cpp` — `read_pad_input()` já expõe botões e eixos; L3/R3 são pressionamentos de stick);
4. Injeção do overlay no `send_dl()` após o DL do jogo.

## Onde ficaria o código

- `ps4_game/main_ps4.cpp` — já registra overlays (`register_overlays()`) e o loop residente;
- `include/pokestadium_render.h` — `RT64Context` seria o lugar para adicionar `draw_overlay()`;
- `lib/N64ModernRuntime/ultramodern/src/platform/ps4/input.cpp` — já lê `OrbisPadData`; bastaria adicionar um latch `l3_and_r3_pressed`.

## Recomendação

Deixar para uma fase posterior, quando houver uma API de desenho 2D no RT64 contexto. Não é um bloqueio para o teste de save no console.

---

# Item 6 — Transfer Pak / GB Tower (status: implementado)

## O que já existe

`src/main/transfer_pak.cpp` lê `launcher.cfg` (ao lado do exe) e as variáveis de ambiente `PSR_TRANSFER_PAK_P1_ROM/SAVE` … `P4_ROM/SAVE`, e repassa para `librecomp::gbcart::set_cart(port, rom, save)`, que carrega o arquivo, escolhe o MBC e loga `[gbcart] port N configured`.

`ps4_game/main_ps4.cpp:975` chama `pkmnstadium::transfer_pak::initialize()` antes de `recomp::register_game()`.

## Como usar no PS4

Crie um `launcher.cfg` ao lado do eboot (ou defina as env vars antes de lançar):

```
# launcher.cfg — exemplo
p1_rom=roms/pokemon_red.gb
p1_save=saves/pokemon_red.sav
p2_rom=roms/pokemon_yellow.gb
```

Ou via ambiente (no shell que lança o jogo):

```
export PSR_TRANSFER_PAK_P1_ROM=/data/roms/pokemon_red.gb
export PSR_TRANSFER_PAK_P1_SAVE=/data/saves/pokemon_red.sav
```

No boot, procure no log (`/data/gate_log.txt` ou `/data/psr_save.log`):

```
[gbcart] port N configured
```

para confirmar que o cart foi carregado.

## Validação pendente

Não há cart GB físico para testar no console. A validação funcional (leitura/salva de save do GB via Transfer Pak) requer um arquivo `.gb` e `.sav` reais no `/data`.

---

# Item 5 — Save FlashRAM persistence (status: RESOLVIDO, verificado no console)

## Sintoma

O jogo programava dados no save, mas eles não persistiam entre reaberturas. O `.temp` continha a imagem completa mas nunca era promovido para `.bin`.

## Correções (commit `e1aea9b` N64ModernRuntime + `9a394ab` superprojeto)

1. **Atomic commit com `rename(2)`** em `update_save_file()`: grava `<save>.temp`, confere `file_size`, `rename(<save> → <save>.bak)`, `rename(<save>.temp → <save>)`.
2. **Recuperação de `.temp` órfão no boot** em `read_save_file()`: se o temp existir com tamanho válido, carrega e commita imediatamente.
3. **Flush final no shutdown**: a saving thread drena `write_sempahore` e faz um `update_save_file()` antes de sair.
4. **Trace durável** em `/data/psr_save.log` (append, `open/write/close` por linha) — sobrevive ao app ser morto, ao contrário de `/data/psr_stdio.log`.

## Evidência no console

`/data/psr_save.log` após o fix:

```
[save] probe temp='.../pokestadium.us.1.0.bin.temp' size=131072 ec=0 use=1
[save] recovered orphaned temp '.../pokestadium.us.1.0.bin.temp' (131072 bytes)
[save] load '.../pokestadium.us.1.0.bin' temp=1 opened=0 nonzero=59898 head=00500000
[save] flush '.../pokestadium.us.1.0.bin' bytes=131072 nonzero=59898
...
[save] probe temp=... ec=2(No such file or directory) use=0   (2º boot)
[save] load '.../pokestadium.us.1.0.bin' temp=0 opened=1 nonzero=59900
```

O segundo boot não tem `.temp` (foi promovido) e recarrega 59.900 bytes de dados reais.

## Rollback

`output/known_good/PokeStadium_FPSFix_213037ec.pkg` (pré-fix).

---

# Item 2 — Clone limpo (status: quase completo)

## Submódulos que resolvem

| submódulo | commit | alcançável |
|---|---|---|
| `disasm` | `756f7e3` | sim |
| `lib/N64ModernRuntime` | `e1aea9b` | sim |
| nested `N64Recomp` | `459b146` | sim (fork `jinxtruecode/N64Recomp`, branch `ps4/mod-symbols-string-view`) |
| `lib/rt64` | `7465d12` | sim |
| `n64recomp` | `8a17930` | sim |
| `recomp-ui` | `41db92d` | sim |

## Único problema (não bloqueante)

`lib/N64ModernRuntime/N64Recomp/ares-bridge/third_party/ares` pinna `8114df1`, que **não existe no upstream** `ares-emulator/ares`. É um commit local do desenvolvedor. Como `WITH_ARES_BRIDGE=OFF` no build do jogo, isso **não afeta a compilação nem o funcionamento**. Para um `git submodule update --init --recursive` limpo, esse submodule específico falhará com `"not our ref"`.

Solução para clone limpo: usar `--ignore-submodules=ares-bridge/third_party/ares` ou simplesmente aceitar que esse submodule fica não-resolvido (não é usado no build).

---

# Último PKG instalado no console

- SHA256: `5e3964b5c245f0dd1da6f9c50e2a966674d89871d9aafc71edccc585f353097e`
- Operação: `008`
- Caminho no console: `/data/pkg/PokeStadium_FPSFix.pkg`
- Título: `PKMN00001` — Pokemon Stadium

## Para testar (quando voltar ao PS4)

1. Abra o jogo pelo **tile** (não via MCP).
2. Jogue, salve normalmente, feche o jogo.
3. Reabra — o progresso deve estar lá.
4. (Opcional) Baixe `/data/psr_save.log` via FTP para confirmar o trace de save.

## Git (já pushado)

- N64ModernRuntime fork: `e1aea9b` na branch `ps4/platform-adapters` (`jinxtruecode/N64ModernRuntime`)
- Superprojeto: `9a394ab` na branch `work/ps4-input-save-menu` (`jinxtruecode/PokemonStadiumRecomp`)
- `main` permanece limpo (apenas o port principal, sem ajustes)

## Não consigo desligar o seu computador

Não tenho controle sobre o hardware do seu PC. Quando estiver pronto, é só fechar o app do OpenCode / desligar normalmente. Todo o código está commitado e o PKG está instalado no console.
