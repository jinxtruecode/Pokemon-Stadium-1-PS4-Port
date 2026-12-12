# RT64 PS4 Backend Assessment

## Direction

Keep the existing RT64 RHI and HLE code as the preferred architecture. The RHI defines device, command, resource, pipeline, synchronization and presentation seams; it is a useful boundary for a PS4 backend. This does not mean the current Vulkan/D3D12/Metal implementations can be reused as PS4 backends.

The RT64 application currently selects among its existing desktop backends, and its CMake configuration brings in desktop dependencies such as SDL2 and Vulkan. The RT64 source tree has no PS4 backend selection, PS4 window/presentation implementation, or GNM shader format. No RT64 or CMake source was changed in this phase.

## Reuse and adaptation

- Preserve HLE RDP/RSP and platform-neutral processing where they depend only on existing RHI contracts.
- Reuse RHI-facing resource descriptions and renderer algorithms where semantics match.
- Implement device/queue setup, GPU allocation, resource layouts, command encoding, barriers, pipelines, shader loading, synchronization and presentation specifically for a proven PS4 API.
- Report unsupported capabilities (including ray tracing) accurately; do not silently emulate essential rendering operations.
- Treat direct GNM and Piglet/EGL as separate candidates. The current Piglet smoke package does not prove a direct GNM path or RHI compatibility.
- OpenGNM is a potential low-level source for GNM declarations, PM4 helpers and surface-layout calculations, but it does not implement RT64's RHI. Its generic backend is software-only, and its Orbis backend delegates to firmware for actual GPU operations.

OpenGNM was built as an isolated static library and its link smoke resolved the OpenOrbis import libraries. That is compile/link evidence, not proof of hardware behavior. Its upstream hardware-smoke report is narrower than a GPU-rendering test: the sample CPU-fills VideoOut buffers and uses GNM submission/EOP as a completion probe. See [`PS4_GNM_COMPATIBILITY.md`](./PS4_GNM_COMPATIBILITY.md).

## Gated next steps

1. Run the independent Piglet smoke PKG on PS4 hardware and record the rendered result and GL identity.
2. Independently validate a direct GNM submission path before selecting GNM for RT64.
3. Prototype only the minimum RHI operations needed by RT64: device, buffer, texture, render target, graphics and compute pipelines, command submission, synchronization and presentation.
4. Inventory actual RT64 use of those operations and test them on hardware.
5. Integrate the backend only after the prototype passes; preserve existing PC backends.

If no usable shader path or essential compute/resource feature can be demonstrated, reassess the backend/API choice. Do not replace the RHI with an alternate renderer based only on incomplete SDK declarations.

## Status

The standalone Piglet test is built, linked, converted, packaged and structurally validated. It has not been run on a console. OpenGNM's Orbis library and link smoke also build against the current SDK, but no GNM application was run locally. The direct GNM path, RHI prototype and RT64 integration are not implemented. The phase therefore stops before the second milestone and requires hardware evidence and approval before progressing.
