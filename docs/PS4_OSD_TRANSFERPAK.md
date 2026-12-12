# Overlay L3+R3 — Quick Menu no PS4

Pokemon Stadium no PS4 agora tem um **overlay rápido acionado por L3 + R3** (ambos os sticks pressionados simultaneamente). No build PS4 não há ImGui (o launcher roda separadamente no PC), então o overlay funciona via **log durável + klog**: ao apertar L3+R3, as informações são gravadas em `/data/psr_osd.log` (legível via FTP) e emitidas ao vivo pelo klog (se o servidor GoldHEN estiver ativo).

## Como ativar

No jogo, pressione **L3 + R3 simultaneamente** (pressione os dois sticks ao mesmo tempo). Cada pressionamento alterna o overlay entre ON e OFF. Há um debounce de 400 ms para evitar toggles acidentais.

## O que o overlay mostra

Quando ativado (L3+R3), o overlay grava:

```
=== OSD L3+R3 ===
save: present bytes=131072 nonzero=59900 path=/data/PokemonStadiumRecomp/saves/pokestadium.us.1.0.bin
pak0: present [enabled] rom=/data/roms/pokemon_red.gb save=/data/saves/pokemon_red.sav
pak1: absent
pak2: absent
pak3: absent
```

- **save**: se o save FlashRAM está presente, quantos bytes tem, quantos bytes são dados reais (diferentes de 0xFF, ou seja, não é flash apagado), e o caminho do arquivo.
- **pak0..pak3**: status do Transfer Pak em cada porta do N64 (present/absent, enabled/off, caminhos da ROM e save do GB).

O arquivo `/data/psr_osd.log` acumula uma entrada a cada ativação (append). Leia via FTP no console:

```
ftp <PS4_IP> 2121
get /data/psr_osd.log
```

## Código

| arquivo | o que faz |
|---|---|
| `ps4_game/ps4_osd.h` | Declara `OSD` (singleton), `SaveInfo`, `PakInfo`, `ps4_osd_gather_info()` |
| `ps4_game/ps4_osd.cpp` | Implementa detecção de L3+R3, gravação do log durável, coleta de save/pak |
| `ps4_game/ps4_osd_input.cpp` | Ponte entre input do PS4 e o OSD |
| `lib/N64ModernRuntime/ultramodern/src/platform/ps4/input.cpp` | Lê `ORBIS_PAD_BUTTON_L3`/`ORBIS_PAD_BUTTON_R3` do `OrbisPadData` e chama `ps4_osd_process_input` a cada frame |
| `lib/N64ModernRuntime/ultramodern/src/platform/ps4/input_mapping.hpp` | Adiciona campos `l3`/`r3` ao `PadInputState` |
| `lib/N64ModernRuntime/librecomp/include/librecomp/gbcart.hpp` | Adiciona `cart_rom_path()` / `cart_save_path()` |
| `lib/N64ModernRuntime/librecomp/src/gbcart.cpp` | Implementa `cart_rom_path()` / `cart_save_path()` |
| `ps4_game/main_ps4.cpp` | Chama `ps4_osd_gather_info()` + `OSD::render_frame()` a cada frame em `update_gfx()` |
| `ps4_game/CMakeLists.txt` | Adiciona `ps4_osd.cpp` e `ps4_osd_input.cpp` ao build |

## Evolução futura (desenho na tela)

O overlay atual grava em arquivo/klog. Para evoluir para um desenho visual na tela (imitação do menu rápido do Conker PS4 com 9 slots de save state, FPS, resolução, etc.), seria necessário:

1. Adicionar uma API de desenho 2D ao `RendererContext` (`librecomp/include/ultramodern/renderer_context.hpp`) — retângulos, texto, fonte bitmap.
2. Implementar essa API em `ps4_game/pokestadium_render.h/.cpp` (RT64 contexto).
3. Desenhar o menu no `send_dl()` ou `update_screen()` quando `OSD::is_visible()` for true.
4. Adicionar navegação no menu com D-pad e seleção com Cross/Circle.

---

# Transfer Pak / GB Tower — Guia completo

## O que é

O Transfer Pak é o acessório do N64 que permite conectar um cartucho de Game Boy (Pokémon Red/Blue/Yellow) ao console. No Pokemon Stadium, ele é usado para:

1. **Transferir Pokémon** do GB para o Stadium (GB Tower).
2. **Usar itens e dados do save do GB** no jogo principal.
3. **Ver informações do cart** (nome do treinador, ID, etc.).

## Como configurar no PS4

O Transfer Pak é configurado via **launcher.cfg** (ao lado do eboot) ou **variáveis de ambiente** antes de lançar o jogo.

### Via launcher.cfg

Crie ou edite `/data/PokemonStadiumRecomp/launcher.cfg` (ou ao lado do eboot no console):

```
# launcher.cfg — Transfer Pak por porta
p1_device=2          # 0=None, 1=Keyboard, 2=Gamepad
p1_enabled=on
p1_rom=/data/roms/pokemon_red.gb
p1_save=/data/saves/pokemon_red.sav
p1_tpak=on

p2_rom=/data/roms/pokemon_blue.gb
p2_save=/data/saves/pokemon_blue.sav
p2_tpak=on

# Portas 3 e 4 sem Transfer Pak
p3_device=2
p3_enabled=on
p4_device=2
p4_enabled=on
```

### Via variáveis de ambiente (antes de lançar)

```
export PSR_TRANSFER_PAK_P1_ROM=/data/roms/pokemon_red.gb
export PSR_TRANSFER_PAK_P1_SAVE=/data/saves/pokemon_red.sav
export PSR_TRANSFER_PAK_P2_ROM=/data/roms/pokemon_blue.gb
export PSR_TRANSFER_PAK_P2_SAVE=/data/saves/pokemon_blue.sav
```

As variáveis de ambiente têm prioridade sobre o launcher.cfg.

### Formato das variáveis

| variável | porta | significado |
|---|---|---|
| `PSR_TRANSFER_PAK_P1_ROM` | P1 | Caminho da ROM do GB (.gb) |
| `PSR_TRANSFER_PAK_P1_SAVE` | P1 | Caminho do save do GB (.sav) |
| `PSR_TRANSFER_PAK_P2_ROM` | P2 | ROM do GB |
| `PSR_TRANSFER_PAK_P2_SAVE` | P2 | Save do GB |
| `PSR_TRANSFER_PAK_P3_ROM` | P3 | ROM do GB |
| `PSR_TRANSFER_PAK_P3_SAVE` | P3 | Save do GB |
| `PSR_TRANSFER_PAK_P4_ROM` | P4 | ROM do GB |
| `PSR_TRANSFER_PAK_P4_SAVE` | P4 | Save do GB |

## Como verificar se funcionou

No boot do jogo, procure no log (`/data/gate_log.txt` via FTP ou klog ao vivo):

```
[gbcart] port 1 configured
[gbcart] port 2 configured
```

Isso significa que o cart foi carregado com sucesso. O log também mostra o tipo de MBC detectado (RomOnly, MBC1, MBC3, MBC5).

Para verificar detalhes, use o overlay L3+R3 — ele mostra se cada pak está presente e habilitado, com os caminhos da ROM e save.

## GB Tower

O GB Tower é a funcionalidade do Stadium que lê o cartucho GB completo via Transfer Pak. No emulador, isso funciona através da interface HLE do `si_joybus.cpp` e `gbpak.cpp`:

- `read_block(port, block_address, out)` — lê um bloco de 32 bytes do cart GB
- `write_block(port, block_address, data)` — escreve um bloco de 32 bytes
- `flush_all()` — persiste o save do GB no disco

O jogo acessa o cart através dos registradores de controle do Transfer Pak (enable/bank/status) e da janela de acesso à cart (0x4000 bytes por banco).

### Testando o GB Tower

1. Coloque uma ROM do GB (ex: Pokémon Red) em `/data/roms/`
2. Configure `p1_rom` e `p1_save` no launcher.cfg ou via env
3. Inicie o jogo
4. Entre na GB Tower no menu do Stadium
5. O jogo deve detectar o cart e ler os dados

### Diagnosticando o GB Tower

Para ver exatamente quais bancos/endereços da ROM o jogo está lendo (útil para debug de problemas de carregamento), defina a variável de ambiente:

```
export PSR_GBSELFTEST=1
```

Isso ativa um ring buffer de I/O do Transfer Pak que pode ser dumpado com `gbcart::ring_dump()`.

## Arquivos necessários no console

```
/data/roms/pokemon_red.gb      # ROM do Game Boy
/data/saves/pokemon_red.sav    # Save do Game Boy (opcional, se não existir é criado)
```

## Código

| arquivo | o que faz |
|---|---|
| `src/main/transfer_pak.cpp` | Lê launcher.cfg + env vars, chama `gbcart::set_cart()` por porta |
| `src/main/transfer_pak.h` | Declara `has_transfer_pak(port)`, `initialize()` |
| `lib/N64ModernRuntime/librecomp/src/gbcart.cpp` | Modelo compartilhado do cart GB (MBC1/3/5, RAM, save) |
| `lib/N64ModernRuntime/librecomp/include/librecomp/gbcart.hpp` | API pública do gbcart |
| `lib/N64ModernRuntime/librecomp/src/si_joybus.cpp` | Protocolo HLE do joybus (acessório do N64) |
| `lib/N64ModernRuntime/librecomp/src/gbpak.cpp` | API libultra `__osContRamRead/Write` |
| `ps4_game/main_ps4.cpp:975` | Chama `transfer_pak::initialize()` no boot |
| `src/main/recompui_launcher.cpp:99-155` | `tpak_inspect()` — decodifica cabeçalho GB e save do Gen-1 (nome do treinador, ID) |

## Rollback

O PKG anterior está em `output/known_good/PokeStadium_FPSFix_213037ec.pkg`. O formato de save do FlashRAM não mudou.
