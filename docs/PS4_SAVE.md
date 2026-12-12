# PS4 save storage (FlashRAM)

Pokémon Stadium uses a 1 Mbit FlashRAM cartridge save. The port declares
`game.save_type = recomp::SaveType::Flashram` (`ps4_game/main_ps4.cpp`), which
makes `librecomp` allocate a 0x20000-byte (128 KiB) save buffer and enable the
flash emulation in `librecomp/src/pi.cpp`.

## Where the save lives

The save file is `<config_path>/saves/<game id>.bin`, i.e.
`/data/PokemonStadiumRecomp/saves/pokestadium.us.1.0.bin` on this build.

`recomp::initialize_ps4_storage()` mounts the save data through
`sceSaveDataMount2`. On this console that call fails with `0x809F0008`
(`SCE_SAVE_DATA_ERROR_NOT_FOUND`), so `main_ps4.cpp` falls back to
`recomp::register_config_path("/data/PokemonStadiumRecomp")` and logs:

```
[PSR] save fallback path: /data/PokemonStadiumRecomp
```

`/data` is writable by the app, so the fallback is the path every save goes to.
The directory creation in `read_save_file()` uses the `error_code` overload and
never aborts the boot: if the directory cannot be created a single
`[boot] save dir create failed` line is written to fd 2 and the game continues
with a blank buffer.

## Flash emulation layout

The guest talks to the cartridge through `osPiReadIo`/`osPiWriteIo` (the
protocol copied in `disasm/src/D470.c`). The emulation in `pi.cpp` matches it
one-to-one:

| property | value |
| --- | --- |
| page size | 128 bytes |
| pages per sector | 128 (sector = 16 KiB) |
| chip | 128 KiB = 8 sectors |
| maker/device id | `0x00C2001D` (`MX_B_AND_D`), status `0x80` |
| program status | `0x04` |
| erase status | `0x08` |
| command register | offset `0x10000` |

`flash_program_page` writes one 128-byte page at `page * 128`;
`flash_erase_sector` clears `(page / 128) * 128 * 128` bytes to `0xFF`;
`flash_erase_chip` clears the whole 128 KiB. A program whose offset falls
outside the 128 KiB is **dropped and traced** (`OUT-OF-RANGE-DROPPED`) instead
of failing silently, because the guest's write-verify would otherwise see a
status byte that does not match what it programmed.

The game stores four 16 KiB banks plus a mirrored copy at `+0x10000`, which is
why the populated sectors appear as `[0,0,data,0,0,0,data,0]`.

## Persistence bug (fixed)

### Symptom

A session was saved, the console was rebooted, and the game started from the
previous state. The files on disk told the story:

| file | mtime | sector 2 (bank) | sector 6 (mirror) |
| --- | --- | --- | --- |
| `.bin` | 06:32:17 | 15,876 bytes | 256 bytes (incomplete) |
| `.bin.bak` | 06:32:17 | same as `.bin` | same |
| `.bin.temp` | 06:58:52 | 15,876 bytes | 15,876 bytes (complete) |

The newest, complete image was sitting in `<save>.temp` and was never promoted.
The canonical `.bin` still held an older, half-mirrored state, so the next boot
loaded the wrong data.

### Root cause

`update_save_file()` wrote the buffer to `<save>.temp` and then used
`recomp::finalize_output_file_with_backup()`, a `copy_file`-based commit. On the
console that copy never completed (or failed and was ignored), leaving the temp
file orphaned while `.bin` stayed at the previous image. Nothing was logged, so
both the failed commit and the ignored temp file were invisible.

The saving thread also exited without draining queued writes, so a save issued
in the coalescing window right before quit could be lost.

### Fix

1. **Atomic commit with `rename(2)`** (`pi.cpp: update_save_file`):
   1. write the whole buffer to `<save>.temp` and verify `file_size` matches;
   2. `rename(<save> -> <save>.bak)` (previous save becomes the backup);
   3. `rename(<save>.temp -> <save>)` (atomic promotion).

   `rename` over the same directory is atomic and needs no extra space, unlike
   `copy_file`. Every failure logs `FAILED ...` with `ec=` and the message.

2. **Orphaned temp recovery at boot** (`pi.cpp: read_save_file`): if
   `<save>.temp` exists and its size equals the save buffer, it is the freshest
   image; it is loaded **and committed immediately**, so the canonical file is
   brought up to date on the next boot.

3. **Final flush on shutdown** (`pi.cpp: saving_thread_func`): on exit the
   thread drains `write_sempahore` with `tryWait()` and flushes once if any
   write was still queued.

4. **Durable trace** (`pi.cpp: psr_save_trace`): save events are appended to
   `/data/psr_save.log` with `open(O_APPEND)`/`write`/`close` per line. The
   normal stdout/stderr pipe (`/data/psr_stdio.log`) is lost when the console
   kills the app, and it was 0 bytes after a session that saved twice, so it
   cannot be used to diagnose a save. The flash program/erase log is bounded by
   `flash_log_budget` to avoid one file operation per page on the guest thread;
   out-of-range programs and every commit failure are always logged.

### Verification on the console

`/data/psr_save.log` after the fix (abridged):

```
[save] probe temp='.../pokestadium.us.1.0.bin.temp' size=131072 ec=0 use=1
[save] recovered orphaned temp '.../pokestadium.us.1.0.bin.temp' (131072 bytes)
[save] load '.../pokestadium.us.1.0.bin' temp=1 opened=0 nonzero=59898 head=00500000
[save] flush '.../pokestadium.us.1.0.bin' bytes=131072 nonzero=59898
[save] erase sector page_arg=256 offset=0x08000
[save] erase sector page_arg=768 offset=0x18000
[save] flush '.../pokestadium.us.1.0.bin' bytes=131072 nonzero=59912
...
[save] probe temp=... ec=2(No such file or directory) use=0   (second boot)
[save] load '.../pokestadium.us.1.0.bin' temp=0 opened=1 nonzero=59900
```

The second boot has no temp file (it was promoted) and reloads 59,900 bytes of
real data, which is the persisted progress.

## Rolling back

The last pre-fix package is kept at
`output/known_good/PokeStadium_FPSFix_213037ec.pkg`. The save format did not
change, so a save written by the fixed build is readable by the old build (and
vice versa).
