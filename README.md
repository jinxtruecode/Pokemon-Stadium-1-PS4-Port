# Pokémon Stadium 1 PS4 Port

A port of **Pokémon Stadium** (Nintendo 64, US v1.0) to **PlayStation 4** (Orbis OS), built by **statically recompiling** the original game into native C code — this is *not* an emulator (there is no CPU interpreter/JIT at runtime; the game's MIPS code was translated ahead of time and compiled like a regular PS4 homebrew).

> **The game ROM is not included.** You need your own legal copy of *Pokémon Stadium (US v1.0)* to build/run this project, and your own `.gb`/`.gbc` dumps for the GB Tower.

> ⚠️ **Heads up:** this project was vibe-coded — expect rough edges, experimental hacks, and plenty of trial and error along the way.

---

## What is this project?

*Pokémon Stadium* (2000, Nintendo 64) lets you battle with registered/rental Pokémon, play the Poké/Prime Cups, the Kids Club mini-games, and — via the Transfer Pak — plug in a real Game Boy cartridge to play its game on the TV (GB Tower) and battle with the Pokémon from your save.

This repository takes the community's static recompilation of that game and makes it run natively on a PlayStation 4:

- the recompiled game code plus a PS4 platform layer (Orbis entry point, Vulkan rendering via RADV, audio, 1–4 player pads, saves);
- a software-emulated **Transfer Pak**: load a `.gb`/`.gbc` dump (+ `.sav`) per port and play it in the GB Tower — Red and Yellow both boot past the Nintendo logo into the actual game;
- an on-console **OSD menu (L3+R3)** for input remapping per player, graphics options, Transfer Pak/cart selection and GB audio — settings persist between sessions;
- persistent FlashRAM saves (atomic commit + recovery, verified on hardware);
- durable on-console diagnostics (`/data/psr_osd.log`, `/data/psr_save.log`) used to chase down console-only bugs (e.g. the GB Tower boot gate fix described below).

### How it works (the pipeline, in 60 seconds)

1. **[pret/pokestadium](https://github.com/pret/pokestadium)** provides a matching disassembly of the US v1.0 ROM (assembly, symbols, data layout).
2. **[N64Recomp](https://github.com/N64Recomp/N64Recomp)** translates that MIPS assembly into C (`generated/` in this repo — already committed, no regeneration needed for a normal build).
3. **[N64ModernRuntime](https://github.com/mstan/N64ModernRuntime)** replaces the N64 operating system at runtime: *ultramodern* (threads, message queues, timers, audio/input HLE) and *librecomp* (overlay/fragment loading, HLE libraries, and the Transfer Pak cartridge model — MBC1/3/5 banking, SRAM, open-bus behavior).
4. **[RT64](https://github.com/rt64/rt64)** renders the game (Vulkan; shaders compiled with DXC/SPIR-V at build time).
5. **This repo's PS4 layer** (`ps4_game/`, `extras.c`, `game.toml` hooks) adapts all of the above to Orbis: RADV Vulkan + VideoOut, pads, OSD, settings, save persistence, and the GB Tower boot fixes (checksum-verified ROM copy against the game's bank table, mapper init gate, SRAM load/save sync).

## Status

| Component | Status |
|---|---|
| Boot on PS4 | ✅ Working |
| Graphics (Vulkan/Orbis) | ✅ Working |
| Audio | ⚠️ Partial (crackle possible) |
| Game saves (FlashRAM) | ✅ Persistence verified on console |
| GB Tower — play **Red** | ✅ Tested on console (logo → game) |
| GB Tower — play **Yellow** | ✅ Tested on console (logo → game) |
| Transfer Pak (cartridge load/verify) | ✅ Working |
| GB Lab (transfer) | ⚠️ Not yet validated end-to-end |
| Battles / Cups (Round 1 & 2) | ⚠️ Worked in earlier sessions; full validation pending |
| Kids Club (mini-games) | ⚠️ Not tested |
| Mystery Gift | ⚠️ Not tested |
| Performance | 🔄 Target: stable 30 FPS (see `docs/PS4_FPS_INVESTIGATION_LOG.md`) |

---

## Credits and inspirations

This project stands on the shoulders of the recompilation/decompilation community. Every layer below is someone else's work — this repo's contribution is the PS4 adaptation on top:

| Project | What it provides | Upstream |
|---|---|---|
| **Pokémon Stadium — pret disassembly** | Matching MIPS disassembly (asm, symbols, data) of Pokémon Stadium US v1.0 that everything else is built from | [pret/pokestadium](https://github.com/pret/pokestadium) |
| **Pokémon Stadium Recomp** | The original project that recompiles the game with N64Recomp and runs it with N64ModernRuntime/RT64 on desktop; this PS4 port is based on it | [mstan/PokemonStadiumRecomp](https://github.com/mstan/PokemonStadiumRecomp) |
| **N64Recomp** | Static recompiler: Nintendo 64 MIPS → C | [N64Recomp/N64Recomp](https://github.com/N64Recomp/N64Recomp) — PS4 fixes in this account's fork |
| **N64ModernRuntime** | Runtime replacing the N64 OS: *ultramodern* (OS/HLE) + *librecomp* (overlays, HLE libs, Transfer Pak cart model) | [mstan/N64ModernRuntime](https://github.com/mstan/N64ModernRuntime) — PS4 fixes in this account's fork |
| **RT64** | Vulkan rendering engine for recompiled N64 games (shaders via DXC/SPIR-V) | [rt64/rt64](https://github.com/rt64/rt64) — Orbis/Vulkan window + fixes in this account's fork |
| **recomp-ui** | Launcher UI libraries (desktop side) | `mstan/recomp-ui` (submodule) |
| **OpenOrbis PS4 Toolchain / orbis-sdk-v1** | Open PS4 homebrew SDK, packaging tools (`PkgTool.Core`, `create-fself`, `create-gp4`), RADV (Mesa Vulkan) build, and the `orbis-compat` layer | [OpenOrbis/OpenOrbis-PS4-Toolchain](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain) · [orbis-ports/orbis-porting-kit](https://github.com/orbis-ports/orbis-porting-kit) |
| **ares** | Accuracy-reference emulator used upstream for divergence testing | [ares-emu.net](https://ares-emu.net/) |

### A note on the forks

Three dependencies are consumed as **forks under this account** (`jinxtruecode/N64ModernRuntime`, `jinxtruecode/rt64`, `jinxtruecode/N64Recomp`) because they carry the PS4/Orbis patches this build needs (platform layer, Vulkan window, host-tool selection). The other two submodules point straight at their public upstreams (`pret/pokestadium`, `mstan/recomp-ui`). If you clone this repo, `git submodule update --init --recursive` fetches exactly what the build expects.

---

## What you need before starting

- **Linux/WSL2 with Ubuntu** or **native Windows** — the PKG build flow runs on both; on Windows use PowerShell with the toolchain's `bin/windows` binaries (see [Windows native](#windows-native) below). Having WSL2 installed on the same machine is fine — the native Windows build simply does not use it. The paths in the steps below use `$HOME` on Linux and `$env:USERPROFILE` on Windows, for the same directory layout.
- **Git, CMake ≥ 3.20 and Ninja.**
- **Orbis SDK bundle (`orbis-sdk-v1`)** with the layout the build expects:

  ```
  <bundle>/
  ├── sdk/                  ← OO_PS4_TOOLCHAIN
  │   ├── include/  lib/  link.x  bin/linux/  samples/hello_world/
  ├── orbis-compat/         ← ORBIS_COMPAT_DIR
  │   ├── cmake/  include/  build/
  └── mesa/build-orbis/     ← prebuilt RADV/zlib archives (libvulkan_radeon.a)
  ```

  The steps below reference the bundle as `$HOME/orbis-sdk-v1` — adjust if yours lives elsewhere.
- **OpenOrbis PS4 Toolchain v0.5.4** (for `PkgTool.Core` and `create-gp4`), expected by default at `$HOME/.local/opt/openorbis-ps4-toolchain-v0.5.4`.
- **OpenSSL 1.1 libraries** for `PkgTool.Core`, expected by default at `$HOME/.cache/orbis-ports/openssl11` (the packaging script adds this to `LD_LIBRARY_PATH`). *(Windows native: not needed — see below.)*
- **`baserom.z64`** — your copy of *Pokémon Stadium (US v1.0)*, 33,554,432 bytes, MD5 `ed1378bc12115f71209a77844965ba50`. (Rev A/v1.1 does **not** work.)

> Tip: if any of those paths live elsewhere on your machine, don't edit the scripts — they accept the `OO_PS4_TOOLCHAIN`, `ORBIS_COMPAT_DIR`, `ORBIS_TOOLCHAIN`, `ORBIS_OPENSSL11` and `PSR_EBOOT` variables (step 5).

---

## How long does each step take?

Typical times on a modern 8-core machine with SSD and broadband (your mileage will vary with hardware/network):

| Step | Typical time |
|---|---|
| Clone (main repo) | ~1 min |
| Submodules (`--init --recursive`) | ~3-15 min (network-dependent) |
| ROM + MD5 check | seconds |
| CMake configure | ~30 s |
| **Compile (`ninja`, step 4)** | **~30-50 min at `-j4` — by far the longest step** |
| Package (step 5) | ~1 min |

**Total on a clean machine (build tools already installed): roughly 40-70 minutes, most of it compiling.** Using `-j$(nproc)` instead of `-j4` (if you have the RAM) can shorten the compile; the final link and `create-fself` steps are single-threaded either way.

## Step by step (clean install)

### 1. Clone the repository with submodules (~5-15 min, mostly the recursive submodule downloads)

```bash
git clone https://github.com/jinxtruecode/Pokemon-Stadium-1-PS4-Port.git
cd Pokemon-Stadium-1-PS4-Port
git submodule update --init --recursive
```

This fetches: `disasm` ([pret/pokestadium](https://github.com/pret/pokestadium)), `recomp-ui` (upstream), and this account's forks with the PS4 patches — `lib/N64ModernRuntime`, `lib/rt64` and `n64recomp`.

### 2. Place the ROM and check the MD5 (~10 s)

```bash
cp /path/to/your/baserom.z64 ./baserom.z64
md5sum baserom.z64
# expected: ed1378bc12115f71209a77844965ba50
```

If the MD5 differs, you have a different revision (probably v1.1) — the build is **not** compatible with it.

> Note: the `generated/` folder (the recompiled game code) **is versioned in this repository**. To just produce the PKG you do **not** need to run the recompiler or `setup.sh` — those are only needed if you want to regenerate `generated/` from the disassembly.

### 3. Configure the game build (CMake) (~30 s)

```bash
export OO_PS4_TOOLCHAIN="$HOME/orbis-sdk-v1/sdk"
export ORBIS_COMPAT_DIR="$HOME/orbis-sdk-v1/orbis-compat"

cmake -S ps4_game -B ../ps4-game-build -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/ps4_test/ps4-rt64-toolchain.cmake" \
  -DOO_PS4_TOOLCHAIN="$OO_PS4_TOOLCHAIN" \
  -DORBIS_COMPAT_DIR="$ORBIS_COMPAT_DIR"
```

- The build folder (`../ps4-game-build`) stays **outside** the repository, as in the development flow.
- The toolchain (`ps4_test/ps4-rt64-toolchain.cmake`) pins: target `x86_64-pc-freebsd12-elf`, Jaguar CPU (`-march=btver2 -mno-avx`), the `__ORBIS__/__PS4__/PS4/ORBIS` macros, SDK include order, and the bundle's linker script.

### 4. Compile the game (produces `eboot.bin`) — ~30-50 min at `-j4`, the longest step by far

```bash
ninja -C ../ps4-game-build ps4_game -j4
```

At the end of the build you get:

- `../ps4-game-build/ps4_game` — the game's ELF executable;
- `../ps4-game-build/eboot.bin` — signed SELF, generated by `create-fself` from the ELF (CMake post-link step).

### 5. Package the PKG (~1 min)

```bash
export PSR_EBOOT="$PWD/../ps4-game-build/eboot.bin"
export ORBIS_TOOLCHAIN="$HOME/.local/opt/openorbis-ps4-toolchain-v0.5.4"
export ORBIS_OPENSSL11="$HOME/.cache/orbis-ports/openssl11"

bash _build_pkg_profiling.sh
```

What the script does:

1. Stages the package contents in `/tmp/pkgbuild-prof/PS4_PKG`: `eboot.bin`, your `baserom.z64` (embedded in the PKG), `libc.prx`/`libSceFios2.prx` from the toolchain, and `icon0.png`;
2. Generates `param.sfo` (Content ID `IV0000-PKMN00001_00-POKESTADIUM00000`, title "Pokemon Stadium");
3. Creates the `.gp4` and runs `PkgTool.Core pkg_build` + `pkg_validate` (signature/RIF) — with `LD_LIBRARY_PATH` pointed at OpenSSL 1.1, working around the *"No usable version of libssl was found"* error;
4. Copies the result to **`output/PokeStadium_FPSFix.pkg`** and prints its **SHA-256**.

### 6. Check the artifact (~10 s)

```bash
ls -lh output/PokeStadium_FPSFix.pkg
sha256sum output/PokeStadium_FPSFix.pkg   # compare with the hash printed in step 5
```

Done: the PKG is generated locally in `output/`. (This guide ends here — sending/installing on a console is intentionally out of scope.)

---

### Windows native

On Windows, build natively in PowerShell (this works whether or not WSL2 is installed; these steps do not use WSL). First-time setup (portable tool downloads) plus the full compile typically takes ~40-70 minutes — the compile dominates, just like on Linux. Extra prerequisites: LLVM (`clang`/`lld`), CMake, Ninja, and the .NET runtime (`PkgTool.Core` targets .NET Core 3.0; the script below uses `DOTNET_ROLL_FORWARD=LatestMajor`). Without Visual Studio, RT64's `file_to_c` host tool needs a real `g++` (MinGW-w64) on the `PATH` or via `-DRT64_HOST_CXX=<path-to-g++.exe>` at configure time — LLVM's clang in MSVC mode doesn't find the STL on this setup. Paths with spaces (e.g. in usernames) are handled by the toolchain files' quoting. Enable long paths (*LongPathsEnabled*) — the repository has files at long paths.

```powershell
# PowerShell, at the repo root (adjust the SDK bundle paths if needed)
$env:OO_PS4_TOOLCHAIN = "$env:USERPROFILE\orbis-sdk-v1\sdk"
$env:ORBIS_COMPAT_DIR  = "$env:USERPROFILE\orbis-sdk-v1\orbis-compat"
cmake -S ps4_game -B ..\ps4-game-build -G Ninja -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_TOOLCHAIN_FILE="$PWD\ps4_test\ps4-rt64-toolchain.cmake" `
  -DOO_PS4_TOOLCHAIN=$env:OO_PS4_TOOLCHAIN -DORBIS_COMPAT_DIR=$env:ORBIS_COMPAT_DIR
ninja -C ..\ps4-game-build ps4_game -j4
powershell -ExecutionPolicy Bypass -File .\_build_pkg_windows.ps1
```

The `create-fself` used by CMake is selected per host (`bin/windows/create-fself.exe` on Windows). Since the `orbis-sdk-v1` bundle only ships `linux/`/`macos/` host tools, `_build_pkg_windows.ps1` automatically copies the toolchain's Windows executables into `<sdk>\bin\windows` when they are missing. The script mirrors `_build_pkg_profiling.sh` (param.sfo → create-gp4 → pkg_build → pkg_validate → SHA-256) and produces the same `output\PokeStadium_FPSFix.pkg`.

## Common problems

| Symptom | Likely cause / fix |
|---|---|
| `generated/ is missing` at configure time | Submodules not initialized or incomplete clone → `git submodule update --init --recursive` (step 1). |
| Error locating the SDK/toolchain | Default paths don't exist on your machine → export `OO_PS4_TOOLCHAIN`/`ORBIS_COMPAT_DIR` (step 3) and `ORBIS_TOOLCHAIN` (step 5). |
| `eboot.bin not found` at packaging time | `PSR_EBOOT` points at the wrong place, or step 4 didn't run → set the variable to `<build-dir>/eboot.bin`. |
| `No usable version of libssl was found` | Wrong `ORBIS_OPENSSL11` → point it at your local OpenSSL 1.1 `lib/` folder (the script sets `LD_LIBRARY_PATH`). |
| `baserom.z64 missing` | ROM not placed at the repo root (step 2) — the script aborts on purpose. |
| Unexpected MD5 | Wrong ROM revision (v1.1/Rev A is not supported). |
| Link failure mentioning symbols/AVX | Wrong toolchain: **always** use `ps4_test/ps4-rt64-toolchain.cmake` (includes `-march=btver2 -mno-avx`). |

## Repository layout

```
ps4_game/                     # PS4 app (CMakeLists drives RT64 + N64ModernRuntime)
ps4_test/ps4-rt64-toolchain.cmake   # CMake toolchain (Orbis/Jaguar)
generated/                    # Recompiled game (versioned — no need to regenerate)
lib/N64ModernRuntime/         # ultramodern + librecomp (submodule, this account's fork)
lib/rt64/                     # Vulkan renderer (submodule, this account's fork)
n64recomp/                    # Static recompiler engine (submodule, this account's fork)
disasm/                       # pret/pokestadium disassembly (submodule, upstream)
extras.c                      # GB-core diagnostics hooks (durable logs in /data/psr_osd.log)
game.toml                     # Recompiler config + hook declarations
_build_pkg_profiling.sh       # Linux/WSL packaging: eboot + ROM → output/PokeStadium_FPSFix.pkg
_build_pkg_windows.ps1        # Windows-native packaging (same output)
docs/                         # Investigation logs and audits (FPS, graphics, input...)
```

## Contact

Dev Discord: `jinxtruecode_91893`

## License

GPL-3.0 (see [`COPYING`](COPYING)); components keep their own licenses — N64ModernRuntime (GPL-3.0), N64Recomp and rt64 (MIT).
