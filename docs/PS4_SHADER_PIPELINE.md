# PS4 Shader Pipeline Assessment

## Existing RT64 pipeline

RT64's current RHI shader formats are DXIL, SPIR-V and Metal. Its build produces host-compiled shader artifacts for the existing backends; the non-Windows/non-Apple path uses DXC to generate SPIR-V. Runtime shader compilation support is not a PS4 shader compiler. RT64 has no PSSL/GNM format or PS4 shader-loader backend in the audited revision.

Neither GLSL nor SPIR-V should be assumed to be consumable by GNM. A GLES/Piglet source shader path, if separately established, would not establish a GNM shader path or make RT64's Vulkan-oriented SPIR-V binaries usable on GNM.

## OpenOrbis evidence

The installed OpenOrbis v0.5.4 SDK includes Piglet/EGL headers, a Piglet sample and precompiled shader examples. The sample's use of precompiled PS4 shader binaries is not a general-purpose HLSL-to-PSSL or SPIR-V-to-GNM compiler. No supported general shader compiler or conversion pipeline for arbitrary RT64 shaders was identified in the installed toolchain.

OpenGNM at commit `4b295ca54c82c83acf308d1c646a2dfa9ae57350` provides shader binary parsing, per-stage register helpers and a GCN fetch-shader assembler. It also exposes PSSL-related types, but its source tree does not contain a general PSSL/GCN compiler. The companion compiler mentioned in its README is a separate project and was not present in the installed toolchain or tested here.

The direct GNM declarations and available samples do not demonstrate a complete, executable pipeline for vertex, pixel and compute shaders on the target firmware. Header declarations, import symbols and host-side linker resolution are not runtime evidence. OpenGNM's own documented hardware smoke checks submission/EOP while the visible VideoOut buffer is CPU-filled; it does not demonstrate execution of a custom vertex/pixel or compute shader.

## Required investigation before implementation

1. Establish the exact PS4-supported shader artifact format and compiler, including licensing and reproducibility.
2. Verify vertex and pixel stages with a hardware triangle test before adapting RT64 graphics pipelines.
3. Verify compute shader compilation and dispatch separately; RT64 relies on compute for substantial renderer functionality.
4. Document resource bindings, descriptors, samplers, registers, fetch shaders, formats and synchronization.
5. Add a PS4 shader format/backend only after the hardware tests prove the artifacts execute.

No shader converter, PSSL generator or speculative runtime translation was added. The Piglet smoke test contains no custom shaders and does not advance this pipeline.
