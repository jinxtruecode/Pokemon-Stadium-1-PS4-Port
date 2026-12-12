# PS4 AudioOut

The runtime audio seam supplies signed 16-bit stereo samples and a sample rate.
N64 samples arrive interleaved R,L; the adapter reorders each frame to the
OpenOrbis S16 stereo L,R format. No float conversion or resampling is added.
The initial rate remains the existing 48 kHz setting. Later calls to
`set_frequency` reopen the output port at the requested rate.

The OpenOrbis SDK header defines the `MAIN` port and S16 stereo format. Its
official WAV sample opens a 256-frame port, submits 256 stereo frames, and
uses `sceAudioOutOutput(handle, nullptr)` to wait for the preceding block:
[OpenOrbis audio-wav sample](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/master/samples/audio-wav/audio-wav/main.cpp).
The adapter follows that block contract, assembles incoming callback chunks
into 256-frame blocks, and submits them from a worker thread. Its queue is
bounded to 16 complete blocks; the producer waits for space instead of
silently dropping samples. Changing rates clears queued old-rate samples and
drains/reopens the port.

The existing audio callback has no device-status/latency query. Consequently,
`get_frames_remaining()` estimates remaining frames from the software queue,
the submitted block size, and `steady_clock`; it is not an AudioOut hardware
buffer measurement. Errors from initialization, opening, output, draining, and
closing are logged. `ultramodern::platform::ps4::shutdown()` drains and closes
the port.

The PS4 target compiles and links AudioOut and UserService imports. The host
test verifies only N64 R,L to PS4 L,R channel ordering. AudioOut initialization,
PCM playback, output latency, rate changes, and shutdown have not been
validated on a console.
