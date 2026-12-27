# Libretro platform demo

This is a native libretro core for the synthetic platform demo, not the recovered game.
RetroArch is one possible frontend; neither RetroArch binaries nor frontend source are
included. The adapter does not require a change to the platform v1 header.

```sh
cmake -S . -B build -DPOOLRAD_PLATFORM_LIBRETRO=ON
cmake --build build --target poolrad_libretro poolrad_libretro_frontend_tests
ctest --test-dir build -R '^poolrad_libretro_frontend_parity$' --output-on-failure
```

The option is off by default. The shared/module output is `poolrad_libretro` (with the
platform's shared-library suffix). The test uses `dlopen` on native Unix; ordinary builds
and the test do not install or require RetroArch.

## Content and controls

A `.poolrad` file contains one path to an existing directory on a single line, relative
to the marker or absolute. It identifies the user's game-files directory; the demo
validates that the directory exists but does not inspect or load game data. With no
content, an unreadable marker or a bad directory, loading fails with a frontend message.
Files use the native host filesystem; the frontend supplies the save directory. If no
usable save directory is supplied, the demo runs without saves. Only the two synthetic
cursor bytes in `DEMO.SAV` are saved. No content or save data is shipped.

The demo's existing core-side binding table maps neutral RetroPad direction/buttons.
Use the D-pad to move the cursor, the west face button to save, the north face button
for a tone, the right shoulder for a short PCM test pulse, and Start to exit. Select
or Tab opens the name preview. Left/right (or up/down) cycles through A–Z and space,
south/Enter chooses a glyph, east/Backspace erases, and Start/Tab finishes the preview.
The optional frontend keyboard callback can supply key and committed text events; the
picker does not depend on it. The preview is one row of synthetic glyphs, not the game's
name storage or validation policy. Port configuration yields logical connect/disconnect,
not physical hotplug claims; frontend inputs are processed on its serialized call path.

## Frame and audio behavior

`retro_run` polls input once, invokes `pr_core_step` once while running, and returns.
The demo runs at deterministic 60 Hz, with a retained 320×200 software frame and
negotiated XRGB8888. If accepted by the frontend, unchanged frames use the duplicate
callback; otherwise they reuse the retained pixels explicitly. Tones and mono S16 PCM
are mixed into native interleaved stereo S16 at 48 kHz. The PCM input queues up to
1,600 frames with short-write backpressure; the frontend may consume a batch partially.
At most one video frame's worth of its newest unconsumed audio is retained, rather than
stalling the frontend. No cue decoder, hardware render, memory export, cheat engine or
save-state serialization is implemented. A future non-steppable core needs a coroutine
(such as libco around `pr_core_run`) that yields at `time.wait`; none is included.

The tiny frontend compares the six changed XRGB8888 frame hashes to independently
converted headless pixels for `tests/platform/parity.script` (the original six logical
INDEX8 hashes remain pinned). It also checks the two-byte save, disconnect/reconnect,
signed PCM/stereo, tones, partial audio consumption, optional audio, rejected content,
reload and selecting a glyph without a keyboard callback. It is not a test of RetroArch,
physical devices, an installed console core, or the recovered game.

## Upstream notice

`libretro.h` is the unmodified MIT-licensed API header from
[libretro-common `0dba3604873f41c37cd166dfb700a335743cc343`](https://github.com/libretro/libretro-common/blob/0dba3604873f41c37cd166dfb700a335743cc343/include/libretro.h)
(2026-12-16; SHA-256 `c514c89581056191046860cba32d5a2ec61d694c7d054f08041cf0720a3c55f9`).
Its copyright and permission notice are retained in the header. RetroArch is a separate
GPL-3.0 frontend. See [the target comparison](../../../docs/integration/PLATFORM_TARGETS.md).
