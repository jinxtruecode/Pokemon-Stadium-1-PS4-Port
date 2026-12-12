# PS4 GNM Compatibility Assessment

## OpenGNM revision and evidence

OpenGNM was reviewed at commit [`4b295ca54c82c83acf308d1c646a2dfa9ae57350`](https://github.com/PS4-OpenGNM/opengnm/tree/4b295ca54c82c83acf308d1c646a2dfa9ae57350). Its repository declares the MIT license. It is a C implementation of GNM-facing helpers and ABI-compatible `sceGnm*` declarations, not an RT64 RHI backend.

The project documents two distinct backends:

- **Orbis** links against OpenOrbis imports `libkernel`, `libSceGnmDriver` and `libSceVideoOut`. It forwards many operations to the PS4 firmware and supplies local PM4 helpers/workarounds.
- **Generic** emits selected PM4 packets into host memory for tests. Submission functions are no-ops; it cannot execute commands on a GPU.

The generic backend must never be treated as evidence of PS4 rendering.

## Compatibility matrix

| RT64/RHI area | OpenGNM implementation/evidence | PS4 assessment |
|---|---|---|
| Device and queues | Low-level GNM driver functions and compute-queue helpers; no RT64-style device object | Requires a new RHI device/queue adapter and application-owned lifecycle |
| Command buffers | Command-buffer helpers and PM4 packet builders; Orbis submit calls resolve/forward to firmware | Useful low-level support, but not a drop-in command-list implementation |
| Buffers and memory | Helpers expose direct-memory operations; the hardware sample allocates/maps kernel direct memory | Requires PS4 memory-type, alignment, address and lifetime policy in a backend |
| Textures and formats | Local texture/format descriptors and format helpers | Reusable metadata; hardware tiling/layout and access behavior still need target tests |
| Render targets | Color/depth target descriptors and surface-size calculations; `gpuaddr` code implements layout math | Useful support, but does not itself allocate or prove usable GPU resources |
| Samplers | Descriptor helpers and GNM sampler representation | Needs explicit mapping from RT64 sampler semantics and validation |
| Graphics pipelines | Shader stage register structures and command-state helpers | No pipeline object comparable to the RHI; backend must translate state and verify combinations |
| Compute pipelines | Orbis declarations/forwarding for `sceGnmSetCsShader` and `sceGnmDispatch*`; generic packet generation only | Potentially expressible on hardware, but no compute execution was demonstrated in this project audit |
| Shaders | Shader binary parsing, metadata/register helpers and a GCN fetch-shader assembler | No general PSSL/GCN shader compiler in this repository; RT64 shader conversion remains unresolved |
| Barriers and synchronization | GNM event, wait-memory, submit-done and VideoOut flip helpers | Lower-level primitives exist; ordering/fence semantics must be mapped and hardware-tested |
| Presentation | Orbis path links VideoOut; upstream hardware-smoke source uses VideoOut buffers and flip events | The upstream sample displays CPU-filled buffers; it does not demonstrate a GPU-rendered scene |
| Advanced features | Low-level GNM surface is broader than the two smoke tests, with many unsupported retail APIs | Do not infer ray-tracing or other advanced RHI capability from API names or headers |

This matrix describes the API surface and code structure, not guaranteed compatibility with every RT64 operation.

## Stubs and implementation levels

OpenGNM's own backend documentation identifies:

- 74 firmware externs used for real driver operations and 14 forwarding wrappers in the Orbis path.
- 172 retail stubs for APIs unavailable on retail firmware, plus 11 validation stubs.
- Generic PM4 packet builders and helper/format/surface logic, but no real submit or GPU execution.

Therefore, a function can be declared in an OpenGNM header, compile, and resolve during linking without having a usable retail implementation. In the Orbis path, non-stub driver calls ultimately depend on the firmware module and its ABI/firmware behavior. The generic path's successful tests validate CPU-side calculations and packet construction only.

OpenGNM's documented hardware smoke is also narrower than a GPU-rendering test. Its [`hardware_smoke.c`](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/tests/hardware_smoke.c) fills VideoOut buffers on the CPU, submits a default-state/zero-count draw with an EOP write, then checks the label. The project's documentation reports a hardware pass, but that result was not independently reproduced here and does not demonstrate triangle rendering, shader execution, texture sampling, compute, or depth rendering.

## Build and link verification in this audit

OpenGNM was cloned only to `/tmp/opengnm-audit` at the pinned revision; no project dependency or submodule was changed.

1. CMake cross-configuration with the installed OpenOrbis v0.5.4 toolchain and `-DOPENGNM_PLATFORM=orbis -DOPENGNM_BUILD_TESTS=OFF`: passed.
2. Cross-build of the complete Orbis static library: passed.
3. `tests/link_smoke.c` compiled and linked with the installed `libkernel`, `libSceGnmDriver` and `libSceVideoOut` imports: passed. The result was an ELF64 x86-64 executable with those three `NEEDED` libraries. This is link evidence only; it was not converted to SELF or run on a console.
4. Generic host CMake build: the library built, but linking its tests failed without `libm` (`log2` unresolved). Supplying `-DCMAKE_C_STANDARD_LIBRARIES=-lm` allowed the tests to build and CTest passed. This is a CMake generic-host link configuration issue; it does not affect the successful Orbis build and is not GPU evidence.

Two build caveats were observed:

- The OpenGNM CMake option must be set explicitly to `orbis` with this repository's toolchain, whose `CMAKE_SYSTEM_NAME` is `Generic`; auto-detection would otherwise select `generic`.
- `config.orbis.mak` uses `--target=x86_64-ps4-elf`, whereas the validated project toolchain selects `x86_64-pc-freebsd12-elf`. This audit verified the CMake build with the latter; the Makefile's alternate triple was not used.

The CMake target suppresses compiler warnings for Clang/GCC (`-w`), so the passing build is not warning-clean evidence.

## RT64 shader and RHI implications

OpenGNM is a potential low-level utility source for GNM declarations, PM4 encoding, surface layout and GCN fetch-shader assembly. It does not provide the missing RT64 adapter by itself:

- RT64 needs graphics and compute pipelines, resource binding, GPU synchronization and presentation under its own RHI contract.
- OpenGNM exposes GNM structures and command-building APIs rather than RT64's higher-level pipeline/device interface.
- Its repository contains shader binary and metadata support but no general source-to-PSSL compiler. Companion tooling mentioned in its README is not part of this repository or the validated OpenOrbis installation.
- The generic backend is unsuitable as a rendering backend.

Do not add OpenGNM as a project dependency based only on the API count or generic tests. Reconsider it for an isolated PS4 prototype only after the hardware path and shader toolchain are proven, and review its pinned source/license and integration surface separately.

## Sources

- [OpenGNM README and license](https://github.com/PS4-OpenGNM/opengnm/tree/4b295ca54c82c83acf308d1c646a2dfa9ae57350)
- [Backend comparison](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/docs/backends.md)
- [Hardware smoke test documentation](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/docs/examples/hardware-smoke.md)
- [Orbis backend source](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/src/driver_orbis.c)
- [Generic backend source](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/src/driver_generic.c)
- [CMake configuration](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/CMakeLists.txt)
- [Orbis Make configuration](https://github.com/PS4-OpenGNM/opengnm/blob/4b295ca54c82c83acf308d1c646a2dfa9ae57350/config.orbis.mak)
