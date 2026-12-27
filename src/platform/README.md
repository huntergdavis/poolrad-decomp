# Platform demos

These implement [platform v1](../../include/poolrad/platform.h) using synthetic input,
drawings and sound only. No recovered code or game data is linked. See the
[API rationale](../../docs/integration/PLATFORM_API.md) and
[four-target paper check](../../docs/integration/PLATFORM_TARGETS.md).

- **Headless** (no SDL): composes independent video, input, time, audio and storage.
  Scripts use ascending, unwrapped elapsed milliseconds; only the exposed tick wraps.
  A reached deadline or pending input does not advance time. The blocking demo uses
  virtual `wait`, while a stepped host advances time itself. The video service records
  logical-frame hashes and writes indexed or truecolour BMPs. Storage uses checked
  stdio close, not power-loss durability; audio records tone/cue commands.
- **Demo core**: shows an indexed palette ramp and a blinking cursor. Its binding table,
  not any backend, maps arrow keys/primary pad direction and mouse/touch to movement,
  `s` or west face button to save, Ctrl+S to tone, Enter or south face button to cue,
  and `q`, Escape or pad Start to end. The optional text capture and generic glyph picker
  are available for future name entry; the cursor demo has no name screen.
- **SDL3** is the desktop and browser path. **SDL2** is retained for Switch and as a desktop
  fallback. Both share window/texture logic, neutral SDL device translation and a small
  original audio mix; their calls into SDL are version-specific. Both advertise PCM and
  tones only when audio opens. The PCM queue accepts a bounded prefix and returns zero
  when full or busy, without waiting for the SDL device. Tones are applied on the next
  pull; the demo is not a sample-accurate PSG emulator. No SDL cue decoder is included.
  See the API doc for queue and latency semantics. Text capture emits committed text
  separately from key edges.
  The primary stick/hat/D-pad uses an eight-way direction with a fixed dead zone;
  touch is a single primary contact. Out-of-frame pointer positions remain outside.
- **Libretro** is an optional step-driven native core for a frontend such as RetroArch.
  See [the libretro demo](libretro/README.md) for its content marker, controls and tiny
  frontend test. No RetroArch installation is required.

## Build and run

Use an out-of-tree build. Headless needs only the existing C toolchain. A desktop SDL3
build expects a preinstalled SDL3 CMake package (API 3.2+, intended release 3.4.22);
set `CMAKE_PREFIX_PATH` to its prefix if needed. SDL2 needs `pkg-config sdl2` ≥2.0.12.
Neither backend is pulled into the default build.

```sh
cmake -S . -B build -DPOOLRAD_PLATFORM_SDL3=ON
cmake --build build --target poolrad_sdl3_demo poolrad_headless_demo
# For SDL2 instead: -DPOOLRAD_PLATFORM_SDL=ON; build poolrad_sdl_demo.
# For headless only: omit both SDL options; build poolrad_headless_demo.
```

`poolrad_headless_demo SCRIPT SAVE_DIR [OUT.bmp] [SCALE]` uses an existing save directory.
`poolrad_sdl3_demo` and `poolrad_sdl_demo` accept `--scale 1..4`, `--zoom 1..8`,
`--save DIR` (default `poolrad-save`), and `--script FILE [--out BMP]`. The SDL demo
creates a missing save directory if its parent exists. See the
[common script](../../tests/platform/parity.script) and `headless.h` for test syntax,
including mouse/touch, pad connection, direction, buttons and disconnect. After the
last event, the headless host can generate quit on an input wait after the virtual
idle tail. Scripted SDL replaces live time/input with headless and omits audio.
Physical input and display timing are not covered by the script.

For web, use an Emscripten CMake toolchain and `POOLRAD_PLATFORM_SDL3=ON` with either a
wasm SDL3 CMake package or the explicitly opted-in `POOLRAD_SDL3_EMSCRIPTEN_PORT=ON`
(Emscripten may fetch that port). Build `poolrad_sdl3_demo.html` via the
`poolrad_sdl3_demo` target. The browser loop calls `pr_core_step`, not a blocking
wait, and the demo does not enable storage in the browser without a durable save
implementation. Browser audio can require a user gesture. This stack does not verify
a wasm build or browser run.

## Tests

Build `poolrad_platform_headless_tests`, `poolrad_platform_headless_review_tests`,
`poolrad_platform_api_contract_tests`, and, as applicable, `poolrad_sdl_demo` /
`poolrad_sdl2_pad_tests` or `poolrad_sdl3_demo` / `poolrad_sdl3_pad_tests`, plus
`poolrad_headless_demo`. Run the matching CTest targets; the public-doc check is
registered when Python 3 is available. Both Linux SDL parity tests run
the same fixture against headless, compare all logical hashes and an expected save, and
read back the SDL **render target before presentation**. This is not a post-present
display or audio measurement. The virtual joystick test exercises the real SDL event
queue and pad translator; SDL2 older than 2.0.14 skips that test. For native Linux,
build `poolrad_sdl2_pcm_tests` and `poolrad_sdl2_native_tests` or the corresponding
`poolrad_sdl3_*` targets. PCM tests cover lock contention, prefix copies, wrap, and drain
on a dummy SDL device. The non-scripted host tests run the real SDL timed wait, deliver
an SDL queue event through the pending-event path, and exit with both dummy audio and
unavailable audio. These tests do not verify physical input, output audio, or a Switch build.

## DOS and Nintendo DS skeletons — not compiled

These provide only a `pr_video` service. They have no standalone application, build
artifact, or target parity result. No toolchain was installed for them.

- **DOS:** `dos/watcom_video.c`, Open Watcom v2 386 + DOS/32A, direct mode 13h/DPMI/VGA
  (no Allegro runtime). With that toolchain available, compile an object with
  `wcc386 -bt=dos -mf -i=include -i=src/platform -fo=<scratch>/watcom_video.obj src/platform/dos/watcom_video.c`.
  A later host must link an appropriate DOS/32A executable, open/close video around the core,
  and supply the other services. VGA mode and DPMI descriptor behavior are not verified.
- **DS:** `nds/libnds_video.c`, BlocksDS/libnds ARM9, indexed bitmap and hardware palette.
  Compile the translation unit with the SDK's ARM9 C flags and libnds includes, plus
  `-Iinclude -Isrc/platform`, as part of a small BlocksDS ARM9 project. Framebuffer writes
  use halfword stores. The fixed 1:1 crop is a bring-up example; the production display
  transform is undecided. Audio/input/storage/time and VBlank scheduling are not implemented.

Both skeletons accept only 320×200 INDEX8 for initial bring-up; that is not a core or
future-backend restriction. See the original-DS memory budget and DOS distribution terms
in the integration docs.
