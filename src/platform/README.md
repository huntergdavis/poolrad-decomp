# Platform backends

Implementations of [`include/poolrad/platform.h`](../../include/poolrad/platform.h), the interface
proposed in [docs/integration/PLATFORM_API.md](../../docs/integration/PLATFORM_API.md).
Nothing here uses game code or game data, and nothing here is strict credit.

| File | What it is |
| --- | --- |
| `headless.h`, `headless.c` | **Headless backend**: no window, no SDL. Scripted input, virtual time, every frame copied and hashed (FNV-1a 64), last frame as an indexed BMP, saves in a folder the caller gives (tests use a temporary one), tones and music commands counted. C99 plus stdio; allocates nothing. |
| `demo_core.c` | **Demo core**: implements the `pr_core_*` half. Draws the 16 EGA colours and 240 more (a 256-entry palette), moves a blinking cursor with the arrow keys, saves it with `s`, toggles a tone with Ctrl+S, asks for the `title` music cue with Enter, ends with `q`. Includes only `platform.h`. It defines `pr_core_*`, so it is never linked with the real core. |
| `headless_demo_main.c` | `poolrad_headless_demo SCRIPT SAVE_DIR [OUT.bmp] [SCALE]`: runs the demo on the headless backend and prints every frame hash. |

Script lines (one event each, times in virtual milliseconds, in order):

```
0    key RIGHT
150  key DOWN
200  key s
300  key s ctrl
900  key q
```

Also `<ms> touch <x> <y>` and `<ms> quit`; `#` starts a comment. Key names: `UP DOWN LEFT RIGHT
HOME END PGUP PGDN INS DEL ENTER ESC BKSP TAB SPACE KP5 F1..F10`, or one printable character.

Time only moves inside `wait()`: it jumps to the deadline or the next scripted event, so a run
takes milliseconds of real time and repeats exactly. When the script is used up and the core
waits for input, the backend sends `PR_EVENT_QUIT` after `idle_quit_ms` (10 s virtual); after
1,000,000 waits it sends one anyway and reports a runaway.

Build and test (only these targets):

```sh
cmake -S . -B build
cmake --build build --target poolrad_platform_headless_tests poolrad_headless_demo
ctest --test-dir build -R '^poolrad_platform_headless_tests$' --output-on-failure
```

## SDL2 adapter (`src/platform/sdl/`)

`sdl_main.c` runs the demo core in an SDL2 window: integer-scaled letterboxed view, keys
(printable text via text input, Ctrl/Alt as modifier bits), optional mouse, palette and
truecolour frames, square-wave/noise tones, saves in `--save DIR`. Optional and OFF by
default: `cmake -DPOOLRAD_PLATFORM_SDL=ON` (needs `pkg-config sdl2`; SDL3 is not ported).
`--script FILE` uses the headless virtual clock and input, draws through SDL, reads the
window back and checks every pixel; `tests/platform/sdl_parity.cmake` (run under
`xvfb-run`, dummy audio) requires the frame hashes to equal the headless runner's.
