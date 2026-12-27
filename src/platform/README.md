# Platform backends

Implementations of [`include/poolrad/platform.h`](../../include/poolrad/platform.h), the interface
proposed in [docs/integration/PLATFORM_API.md](../../docs/integration/PLATFORM_API.md).
Nothing here uses game code or game data, and nothing here is strict credit.

| File | What it is |
| --- | --- |
| `headless.h`, `headless.c` | **Headless backend**: no window, no SDL. Scripted input, virtual time, every frame copied and hashed (FNV-1a 64), last frame as an indexed or truecolour BMP, saves in a folder the caller gives (tests use a temporary one), tones and music commands counted. C99 plus stdio; allocates nothing. |
| `demo_core.c` | **Demo core**: implements the `pr_core_*` half. Draws the 16 EGA colours and 240 more (a 256-entry palette), moves a blinking cursor with the arrow keys, saves it with `s`, toggles a tone with Ctrl+S, asks for the `title` music cue with Enter, ends with `q`. A core-side table maps keyboard, mouse, touch and pad to actions. It defines `pr_core_*`, so it is never linked with the real core. |
| `headless_demo_main.c` | `poolrad_headless_demo SCRIPT SAVE_DIR [OUT.bmp] [SCALE]`: runs the demo on the headless backend and prints every frame hash. |

Script lines (one event each, times in virtual milliseconds, in order):

```
0    key RIGHT
150  key DOWN
200  key s
300  key s ctrl
900  key q
```

Also `<ms> touch|mouse <x> <y>`, `<ms> connect <id> pad|stick`, `<ms> disconnect <id>`,
`<ms> direction <id> <0..8>`, `<ms> button <id> <code> <0|1>` and `<ms> quit`. Key names
and pad codes are listed in `headless.h`; `#` starts a comment.

Timestamps are ascending elapsed milliseconds from zero, not wrapped tick values.
The blocking demo uses headless `wait()` to jump to the earlier eligible time; the
stepped demo returns its conditions and the test host advances time. An already reached
deadline or queued input does not advance time. The public tick wraps at 2³² ms without
changing script order or the idle tail. After the last event, a host waiting for input
gets `PR_EVENT_QUIT` after `idle_quit_ms` (10 s virtual); the existing runaway guard
sends quit after 1,000,000 waits. Storage close is checked stdio `fclose`, not a claim of
power-loss durability.

Build and test (only these targets):

```sh
cmake -S . -B build
cmake --build build --target poolrad_platform_headless_tests poolrad_platform_headless_review_tests poolrad_platform_api_contract_tests poolrad_headless_demo
ctest --test-dir build -R '^poolrad_platform_(headless_tests|review_.*|api_.*)$' --output-on-failure
```
