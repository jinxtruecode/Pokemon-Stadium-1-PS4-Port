# PS4 GPU Smoke Test

## Purpose and limitations

The test is isolated from the game and RT64. It initializes the OpenOrbis Piglet module, creates an EGL/GLES2 context, repeatedly clears the back buffer to a fixed blue color, calls `glFinish`, and presents with `eglSwapBuffers`.

This tests the Piglet/EGL graphics path only. It does **not** initialize GNM directly, submit a GNM command buffer, create a GNM render target, or prove that RT64 shaders can run. The test has not yet been executed on a PS4; hardware validation is outstanding.

## Files and output

- [`ps4_test/graphics_smoke/src/main.c`](../ps4_test/graphics_smoke/src/main.c): standalone application; logs EGL dimensions, selected color/depth bit sizes, GL vendor, renderer and version on the console.
- [`ps4_test/graphics_smoke/CMakeLists.txt`](../ps4_test/graphics_smoke/CMakeLists.txt): cross-build, SELF and package targets.
- [`ps4_test/graphics_smoke/package.sh`](../ps4_test/graphics_smoke/package.sh): stages and validates the test package.

The EGL config requests RGBA8, no depth/stencil buffer, no MSAA, and GLES2. The PGL window requests 1280x720; the actual EGL surface dimensions and selected channel/depth sizes are printed at runtime. The app clears to RGB `(20, 82, 184)` approximately. No frame rate, GPU timing, or stability measurement is claimed.

## Build and package

With the previously validated OpenOrbis toolchain:

```sh
export OO_PS4_TOOLCHAIN="$HOME/.local/opt/openorbis-ps4-toolchain-v0.5.4"
cmake -S ps4_test/graphics_smoke -B /tmp/stadium-ps4-graphics-smoke \
  -DCMAKE_TOOLCHAIN_FILE=ps4_test/ps4-toolchain.cmake \
  -DOO_PS4_TOOLCHAIN="$OO_PS4_TOOLCHAIN"
OO_PKGTOOL_DLL="$OO_PS4_TOOLCHAIN/bin/windows/PkgTool.Core.dll" \
  cmake --build /tmp/stadium-ps4-graphics-smoke \
  --target ps4_gpu_smoke_pkg --parallel 4
```

The build produces an ELF, OELF, SELF (`eboot.bin`) and debug PKG. The package target runs the package validator and extracts the package for an `eboot.bin` comparison. The .NET `PkgTool.Core.dll` route is used with the script's .NET roll-forward setting because the packaged Linux `PkgTool.Core` runtime did not run with the host's available OpenSSL.

Current package:

- Path: `/tmp/stadium-ps4-graphics-smoke-final/pkg-output/IV0000-BREW00095_00-GPUSMOKE00000000.pkg`
- Title: `PS4 GPU Smoke Test`
- Title ID: `BREW00095`
- PKG SHA-256: `10b4ab35a09ed826a4b6ecd26ac55dadd43ce480c00ceb48178a65bfb837d1aa`
- SELF SHA-256: `658beac046a08451a4e411e5855bca3c78b7f2bd4e95e745cca2d767dfe888bd`

The PKG validator reported success for structural limits, digests and signatures. The extracted `eboot.bin` matched the staged SELF byte-for-byte. These checks validate files and package structure only, not installation or execution on the console.

## Hardware procedure

Install the PKG using the console's authorized debug-package installation workflow, launch **PS4 GPU Smoke Test**, and verify that the display remains a solid blue while the application runs. Capture the debug output for EGL surface, color/depth bits, GL vendor, GL renderer and GL version (`sceKernelDebugOutText` and stdout). Close the app using the console's normal application controls.

Record installation errors, a blank/incorrect display, process exit, EGL/GL errors, or missing renderer information as failures. A successful hardware result requires both the expected visible clear/presentation and runtime evidence identifying the active GL implementation. Do not infer this result from a build or PKG inspection.

## Current milestone

| Stage | Status |
|---|---|
| C compilation and ELF link | Passed |
| `-Wall -Wextra -Werror` cross-build | Passed |
| OELF/SELF generation | Passed |
| PKG generation, structural validation and extraction comparison | Passed |
| Installation and execution on a PS4 | **Not run** |
| Direct GNM GPU smoke test | **Not implemented** |
