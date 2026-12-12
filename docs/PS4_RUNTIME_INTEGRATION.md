# PS4 runtime integration

## Protected state at phase start

The initial inspection was performed before edits:

- The main repository was on `main`, aligned with `origin/main`. Its only
  tracked change was the `disasm` submodule. The local
  `disasm/tools/n64splat/src/splat/segtypes/n64/i1.py` change was a CRLF-to-LF
  conversion with no semantic difference apparent; it was preserved.
- Existing phase documentation and `ps4_test/` files were untracked and were
  preserved.
- The separate `lib/N64ModernRuntime` checkout was at
  `d4bf8828514c567df42ff049e1e90505bdcdb734`. It already had changed nested
  dependency worktrees: `N64Recomp`, `thirdparty/miniz`, `thirdparty/o1heap`,
  and `thirdparty/xxHash`. `miniz` and `xxHash` had moved gitlinks and staged
  deletions; `N64Recomp` had modified nested gitlinks for ares, ELFIO, fmt,
  rabbitizer, sljit, and tomlplusplus. These were not reset, cleaned, updated,
  or edited. Pins remain unchanged.

## Integration delivered

- `PSR_PLATFORM` now selects `WINDOWS`, `LINUX`, or `PS4` in the
  `ultramodern` CMake project. Windows/Linux retain their prior callbacks and
  native timer type. PS4 adds only the Pad, AudioOut, UserService, and SaveData
  adapters and corresponding SDK libraries.
- The PS4 input and audio providers are installed at the existing
  `ultramodern::set_callbacks()` seam. No RT64 or renderer implementation was
  added. The renderer API only receives an opaque PS4 window token so the
  runtime headers compile without SDL/Win32 window types.
- Timing uses `steady_clock` on PS4; POSIX `CLOCK_MONOTONIC` is present in the
  linked timer object. Runtime C++ threading and synchronization are retained.
- Resource paths resolve below `/app0`; SaveData mounts provide a writable
  persistent root. `recomp::initialize_ps4_storage()` mounts that storage and
  feeds the existing `recomp::register_config_path()` seam. The future PS4
  application must call it instead of relying on the current working
  directory, and call both storage and platform shutdown functions.
- The SaveData integration translation unit compiled as a PS4 object. The
  entire `librecomp` library and game runner were not built or linked.

## Verification

Commands used:

```sh
cmake -S ps4_test -B /tmp/stadium-ps4-phase4 \
  -DCMAKE_TOOLCHAIN_FILE=ps4_test/ps4-toolchain.cmake \
  -DOO_PS4_TOOLCHAIN="$HOME/.local/opt/openorbis-ps4-toolchain-v0.5.4"
cmake --build /tmp/stadium-ps4-phase4 --target ps4_self --parallel 4

cmake -S ps4_test/host -B /tmp/stadium-ps4-host-phase4
cmake --build /tmp/stadium-ps4-host-phase4 --parallel 4
ctest --test-dir /tmp/stadium-ps4-host-phase4 --output-on-failure

cmake -S lib/N64ModernRuntime/ultramodern \
  -B /tmp/stadium-linux-ultramodern-phase4 -DPSR_PLATFORM=LINUX
cmake --build /tmp/stadium-linux-ultramodern-phase4 \
  --target ultramodern --parallel 4
```

Results:

- OpenOrbis C++20 build compiled all `ultramodern` sources and the PS4 service
  adapters, compiled the SaveData-to-config-path integration object, linked
  `ps4_runtime_services.elf`, and ran `create-fself` to produce the OELF and
  `eboot_ps4_runtime_services.bin`.
- `readelf` identified a 64-bit x86-64 PIE; the OELF reports FreeBSD OSABI.
  Dynamic dependencies are `libkernel.so`, `libSceAudioOut.so`, `libScePad.so`,
  `libSceSaveData.so`, and `libSceUserService.so`. No Linux desktop libraries
  are linked.
- The PS4 timer object imports `clock_gettime`. The OpenOrbis probe also
  compiles and links `clock_getres`, `nanosleep`, pthread operations, and SCE
  Pad/AudioOut imports.
- Host `ctest`: 1/1 passed. Covered resource-path containment; POSIX file
  open/read/write/close and missing-path errors; monotonic sleep and time-unit
  conversion; thread synchronization/join; PS4 button/trigger/stick mapping;
  and stereo channel order.
- Linux `ultramodern` static-library build passed.
- Generated PS4 binaries were not executed on Linux or on PS4 hardware.
- The final OpenOrbis rebuild after the SaveData invalid-mount-path cleanup
  passed. `file`/`readelf` confirmed the ELF, OELF, and SELF output formats;
  SHA-256 checksums were recorded for all three outputs:
  - `ps4_runtime_services.elf`: `b9e003ab440a58b0d2f963f173077e52ca48b73561888c8dafa32c86a3496374`
  - `ps4_runtime_services.oelf`: `a930047539d02f5cb93534dd95911f8d50a25fe68f4779fcd21131c7fd965aae`
  - `eboot_ps4_runtime_services.bin`: `403d9ea62276867b479f8281028acd07127ca2dc92d3ddc205041e6a03d21946`

## Validation status

| Service | Compiled | Linked into PS4 probe | Executed on PS4 |
| --- | --- | --- | --- |
| POSIX/resource paths | Yes | Yes | No |
| SaveData mount/config-path integration | Yes (integration object and SDK adapter) | SDK adapter yes; full `librecomp` no | No |
| Monotonic timing/sleep | Yes | Yes | No |
| Threading/synchronization | Yes | Yes | No |
| DualShock 4 input | Yes | Yes | No |
| AudioOut PCM output | Yes | Yes | No |

## Remaining blockers and next validation

- No PS4 console was available. SaveData creation/persistence, controller
  connection and reconnection, rumble, AudioOut playback/latency, and service
  shutdown remain unverified on hardware.
- `get_frames_remaining()` is a software estimate because the existing seam
  does not expose a hardware queue-level callback. Tune/validate game pacing by
  listening and measuring on the target.
- The original top-level runner still builds desktop SDL/OpenGL/RT64 code. This
  phase deliberately does not implement a PS4 launcher, graphics backend, or
  final game target. The PS4 runtime static library and its service probe build
  do not prove that the complete game compiles for PS4.
- Native thread priority remains unsupported. A PS4 scheduling policy must be
  investigated and measured before changing it.

Next, run the generated service probe on a PS4 and record the real SaveData,
Pad, AudioOut, and timing results. Do not start the RT64/graphics phase until
that hardware validation and approval are complete.
