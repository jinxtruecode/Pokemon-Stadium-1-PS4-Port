# PS4 DualShock 4 input

The adapter uses the installed OpenOrbis `orbis/Pad.h` declarations and links
`libScePad.so` and `libSceUserService.so`. It initializes UserService, resolves
the initial logged-in user, initializes Pad, and opens up to four standard
controller indexes. It polls `OrbisPadData`, closes failed/disconnected
handles, and retries on later polls for reconnection. Missing controllers
return `false` through the existing `input::callbacks_t` contract; the adapter
does not report an absent pad as connected.

The PS4 `ultramodern::set_callbacks()` path installs this adapter in the
existing input seam. Desktop callbacks remain unchanged. `shutdown()` closes
open pad handles. Rumble calls `scePadSetVibration()` with both motors set to
full or zero; controller-pak status remains `Pak::None`.

## Initial default mapping

The mapping follows the existing controller defaults in
`src/main/input_bindings.cpp`:

| DualShock 4 | N64 |
| --- | --- |
| Cross | A |
| Circle | B |
| Options | Start |
| D-pad | D-pad |
| L1 / R1 | L / R |
| L2 or R2 | Z |
| Left stick | Analog stick |
| Right stick | C buttons |

Both analog triggers activate Z at pressure 128/255 or above, matching the
existing half-press threshold. Stick coordinates are converted from the SDK's
0..255 center-at-128 representation. The left stick uses a radial deadzone of
8000 on a signed 16-bit scale, then rescales the remaining magnitude to
[-1, 1]; Y is inverted to match the N64 convention. The right stick uses the
same 8000 threshold for digital C-button directions. Triangle, Square,
touchpad, and motion sensors are not mapped.

The pure mapping is covered by host tests for face/start/d-pad/shoulder
buttons, trigger threshold edges, C buttons, and analog deadzone/normalization.
The PS4 build compiles and links the Pad imports, but no controller has been
polled on hardware. User selection, disconnect/reconnect, and rumble therefore
remain hardware-validation items.
