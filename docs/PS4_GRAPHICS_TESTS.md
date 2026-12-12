# PS4 Graphics Test Status

## Evidence levels

| Level | Meaning |
|---|---|
| Compiled | Target sources compile into PS4 objects/ELF |
| Linked | PS4 target symbols and libraries resolve |
| Converted | ELF was converted to OELF/SELF |
| Packaged | PKG was generated, structurally validated and its SELF extracted/compared |
| Hardware | Application was installed and executed on a PS4 with observable results |

Passing one level does not imply the next.

## Current results

| Test | Compiled | Linked | SELF/PKG | PS4 hardware | Result |
|---|---:|---:|---:|---:|---|
| Piglet/EGL fixed-color clear and present | Yes | Yes | Yes | Not run | Candidate smoke test only |
| Direct GNM fixed-color clear | Not implemented | Not established by this test | No | Not run | Open |
| Graphics pipeline and triangle | Not implemented | Not established | No | Not run | Open |
| Texture sampling/rendering | Not implemented | Not established | No | Not run | Open |
| Compute dispatch/readback | Not implemented | Not established | No | Not run | Open |
| Depth-buffer rendering | Not implemented | Not established | No | Not run | Open |
| RT64 RHI prototype | Not implemented | Not established | No | Not run | Blocked on prior evidence |

The earlier platform probe's ability to compile/link imported GNM and VideoOut symbols is only link evidence. It does not create a command buffer, submit GPU work, or prove firmware behavior.

## Piglet smoke package

Source and build instructions: [`PS4_GPU_SMOKE_TEST.md`](./PS4_GPU_SMOKE_TEST.md).

The application requests a 1280x720 EGL window and RGBA8/no-depth GLES2 config. It logs the actual EGL surface size, selected color/depth bits and GL vendor/renderer/version at runtime, clears to a fixed blue color, calls `glFinish`, and swaps buffers. Resolution, frame rate, submission time, memory use and stability have not been measured on hardware.

## Milestone gate

The first graphics milestone is not complete until the package has been run on a real PS4 and the display plus runtime GL identity have been recorded. Do not start the RHI prototype or RT64 integration before that evidence and explicit approval. The Piglet test does not satisfy the separate direct-GNM test requirement.
