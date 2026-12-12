# PS4 Graphics Audit

## Scope and protected state

This audit covers the checked-out RT64 revision `821a8676963a1b486ca693ebaf8dd606f6c31c64`, the OpenOrbis v0.5.4 installation, and an isolated graphics smoke-test application. RT64 and its dependency pins were not changed.

The initial repository state included a modified `disasm` directory, untracked documentation and PS4 test files from earlier phases, and existing modifications in `lib/N64ModernRuntime` and its worktrees. These were preserved. `lib/rt64` remained clean.

## RT64 RHI

The RHI in [`lib/rt64/src/rhi/rt64_render_interface.h`](../lib/rt64/src/rhi/rt64_render_interface.h) separates renderer logic from API objects. Its contracts cover:

| Area | RHI contract | PS4 assessment |
|---|---|---|
| Device and queues | Device creation, command queues/lists, submission | New backend required; no PS4 selection exists today |
| Resources | Buffers, textures, samplers, render targets, descriptors | Concepts are reusable; allocation, tiling, formats and descriptors need a GNM mapping |
| Pipelines | Graphics and compute pipelines, shader stages and layouts | Requires a PS4 shader toolchain and backend-specific pipeline creation |
| Commands | Draw, dispatch, copies, clears, barriers and resource transitions | Must be translated and validated against PS4 command-buffer semantics |
| Synchronization | Fences and GPU/CPU completion | Requires a real firmware-backed implementation and hardware tests |
| Presentation | Framebuffer and swapchain/window interfaces | Desktop window abstractions do not represent VideoOut/Piglet directly |
| Optional features | Capabilities include advanced features such as ray tracing | Keep unsupported capabilities disabled; do not make optional features a porting prerequisite |

The existing API backends are Vulkan, D3D12 and Metal. Backend selection in the application does not include PS4. The platform window path and renderer CMake also assume desktop dependencies, including SDL2 and Vulkan. RT64's shader formats are DXIL, SPIR-V and Metal; none is evidence of a GNM-compatible shader binary.

OpenGNM was assessed separately at a pinned upstream revision. Its Orbis library cross-builds and a small GNM symbol link smoke resolves against the installed imports. The generic backend is CPU-side PM4 construction with no-op submission. Neither result implements RT64's higher-level RHI or proves GPU rendering; see [`PS4_GNM_COMPATIBILITY.md`](./PS4_GNM_COMPATIBILITY.md).

## Reusable logic

- HLE RDP/RSP and Nintendo 64 processing are the strongest reuse candidates, subject to their existing dependencies on the RHI.
- Format-independent renderer algorithms, resource descriptions and command intent can inform a PS4 backend.
- Device/resource allocation, command encoding, barriers, shader loading, synchronization and presentation are API-specific and require implementation and hardware validation.
- Ray tracing is capability-gated in RT64 and can remain unavailable if the PS4 backend reports it unsupported.

This is an architectural assessment, not proof that every RT64 operation can be expressed by the installed PS4 APIs. The required compute, resource and synchronization coverage remains a significant compatibility risk.

## Smoke-test distinction

The isolated app in [`ps4_test/graphics_smoke/`](../ps4_test/graphics_smoke/) uses OpenOrbis Piglet/EGL with GLES2 to clear and present a framebuffer. It is a standalone GPU/display probe, not a GNM test and not an RT64 RHI implementation. Building, linking, converting to SELF and packaging it do not prove execution on PS4 hardware.

See [`PS4_GNM_COMPATIBILITY.md`](./PS4_GNM_COMPATIBILITY.md), [`PS4_GPU_SMOKE_TEST.md`](./PS4_GPU_SMOKE_TEST.md) and [`PS4_GRAPHICS_TESTS.md`](./PS4_GRAPHICS_TESTS.md) for evidence and test status.

## Decision

Preserve RT64's RHI and HLE architecture as the preferred direction, but do not begin an RT64 backend or renderer replacement yet. First execute the smoke-test package on real hardware and establish a supported GPU command/shader path. Then prototype the smallest RHI subset actually required by RT64. Reconsider a renderer alternative only if that prototype demonstrates a concrete incompatibility or prohibitive implementation cost.
