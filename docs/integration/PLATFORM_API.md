# Platform interface proposal (draft, API version 0)

Written 2026-12-24. The owner wants the recovered game on PC, web and Nintendo Switch homebrew,
and later wants to port it to the Nintendo DS himself. This note proposes the one interface the
game core calls and each platform implements, compares the backends, checks the DS, and asks
three questions. The draft header is [`include/poolrad/platform.h`](../../include/poolrad/platform.h);
what the original asks of its machine is in [PLATFORM_NEEDS.md](PLATFORM_NEEDS.md); enhanced
art and sound (the owner's 2026-12-24 input that the game "won't stay EGA") are in
[ASSET_SETS.md](ASSET_SETS.md).

No backend and no core exist yet. Nothing here changes `src/recovered`, the accounting or any
count, and nothing here is strict credit.

## 1. Shape

```
 game core (recovered C on the 1 MiB DOS image)
   |  INT 10h/16h/21h, OUT 3C4h/3CEh/40h/43h/61h/C0h, A000 stores, IRQ0
 DOS shim, part of the core: pr_ega planes -> indexed frame, BIOS key words,
   DOS handles -> named files, PIT/speaker/PSG writes -> tones, clock polls -> wait
 asset layer, part of the core: art set images composed at the game's draw calls,
   music cues resolved to a sound set's file (ASSET_SETS.md)
   |  pr_plat (include/poolrad/platform.h): the only thing that crosses
 backend: headless test | SDL3 | SDL2 | libretro | BlocksDS/libnds | ...
```

The DOS shim belongs to the core because it is the same on every platform: planes, latches,
BIOS key words and DOS file handles are things the game needs, not things a platform has. A
backend only ever sees one finished picture (indexed, or truecolour if it offers that), key
events, tones, music files to play, named files, milliseconds and one `wait`.

Principles, all kept by the header:

- the core includes no platform header and no SDL; the header itself needs only `<stddef.h>`
  and `<stdint.h>`;
- no hidden allocation: the core runs inside one block whose size it reports
  (`pr_core_memory_size(config)`, about 1.4 MiB for the original look: the 1 MiB image,
  256 KiB of EGA planes and the frame; more for a larger frame or an art set);
- no threads: every `pr_plat` call happens on the thread inside `pr_core_run`;
- no floating point;
- the picture is one logical frame, 320x200 times a scale of 1 to 4 chosen for the run;
  scaling to the screen and placement are the backend's;
- art and sound sets are presentation only: game state, random numbers and saves never
  depend on them.

The services are a struct of function pointers with one `user` pointer, not link-time symbols.
That costs one indirect call per service call (few per frame) and lets a test run several
backends in one process without link tricks.

## 2. The services, and the need each one answers

| Need (see PLATFORM_NEEDS.md) | `pr_plat` | Why this form |
| --- | --- | --- |
| Mode 0Dh/09h/04h, planar writes, pages, palette registers 0 and 8; later Amiga portraits and other enhanced art | `present(frame)` with `pr_frame`: size fixed per run (320x200 x scale), `INDEX8` with up to 256 palette entries (EGA in 0..15, each enhanced image in its own range) and the changed palette range, or `XRGB8888` where the backend declared it; changed areas | The core composes; planes never leave it. Three models were compared (one indexed frame, layers with own palettes, truecolour) in [ASSET_SETS.md §2](ASSET_SETS.md#2-video-what-the-interface-must-allow): one 256-entry indexed frame is the DS hardware's own 8-bit bitmap format and keeps backends trivial; truecolour is optional. |
| BIOS `INT 16h`, Ctrl+S/D/C, extended keys | `poll_event`: `PR_EVENT_KEY` with printable ASCII or a named key plus Shift/Ctrl/Alt; optional `PR_EVENT_POINTER`; `PR_EVENT_QUIT` | The core builds the BIOS scan/character word; the backend reports what the user meant. Pointer is optional (DS touch screen, a mouse); the game itself has no pointer, so a backend may turn touches into keys (an on-screen keyboard). |
| DOS `2Ch` time, `Randomize`, delays, BIOS tick | `ticks_ms` (monotonic) and `local_time` (hour, minute, second, hundredths) | Hundredths are what the game reads. A test backend fixes both to make runs repeat. |
| Busy loops on `INT 16h` AH=01h, on the clock and in Crt `Delay` | `wait(deadline_ms, PR_WAIT_INPUT \| PR_WAIT_UNTIL)` | The one place the core gives up the processor. The shim calls it when the game polls without progress. Section 3 explains why it is a blocking call. |
| Speaker (`61h`, PIT), Tandy PSG (`C0h`), 236.7 Hz timer handler | `tones(changes)`: voice (speaker, PSG 1..3, noise), frequency in Hz x 256, volume 0..15, time stamp; optional `pcm_write` | Tone changes are tiny and map to hardware square-wave channels (the DS has them). Because the timer handler is not decoded, 1-bit sample output cannot be excluded, so a sample path exists but is optional. |
| Music and enhanced effects from other versions (Amiga, C64, NES, PC-98) | `music(command)`: play or stop a file from `PR_AREA_ASSETS` in a format the backend declared in `music_formats` (WAV/ADPCM, Ogg, module, SID, NSF, VGM); `< 0` makes the core try the set's next alternative | The core only names a cue and resolves it through the sound set; each platform plays what it can (maxmod on a DS). [ASSET_SETS.md §4](ASSET_SETS.md#4-sound-the-original-as-events-music-as-named-cues). |
| `3Dh/3Fh/42h/3Eh` reads of `.DAX`, `GAME.OVR`, `START.EXE`, `POOL.CFG`; saves | `file_open(area, name, mode)`, `file_read`, `file_write`, `file_seek`, `file_size`, `file_close`; areas `PR_AREA_GAME` (read only), `PR_AREA_SAVE` and `PR_AREA_ASSETS` (read only, the owner's extracted sets) | The owner's files are never shipped; each backend gets them its own way (a folder, NitroFS or the SD card, a browser upload). Saves stay apart so a web host can keep them in IndexedDB and a console on its save storage. `file_close` makes a save durable or queues that, without blocking. The shim tracks the position for `4201h`, strips `C:\POOLRAD\` paths and turns `MkDir` into success. |
| Errors, unmodelled paths | `log(level, message)`, optional | |

What is left out on purpose: a file listing (no `4Eh/4Fh` use is known), delete and rename
(none known), a truncate call (only one `AH=40h, CX=0` site is known; added if the game needs
it), mouse cursors, window titles, and any frame rate: the game presents when its picture
changes and it is about to wait.

### Core entry points

`pr_core_memory_size(config)`, `pr_core_memory_align`, `pr_core_init(memory, size, plat,
config)`, where `pr_core_config` holds the art and sound set lists, the pixel format and the
scale, `pr_core_run(core)` (blocks until the game ends) and `pr_core_step(core, &wake_ms)` (section 3;
the first core answers `PR_CORE_UNSUPPORTED`).

## 3. The main loop: step function or blocking plus Asyncify

The web forbids blocking: the page's thread must return to the browser after every frame
([Emscripten, browser main loop](https://emscripten.org/docs/porting/emscripten-runtime-environment.html#browser-main-loop)).
Two ways out:

**(a) A step function.** `pr_core_step` runs until the game waits and returns; the host calls
it again on the next frame (`emscripten_set_main_loop`, libretro's `retro_run`, sokol's frame
callback). Clean and zero-cost, but the core must be able to stop in the middle of the game
and continue later.

**(b) Blocking plus a suspend mechanism.** `pr_core_run` never returns; `plat->wait` suspends
the whole call stack. On the web that is Asyncify (a compiler transform that can unwind and
rewind the stack, "something like 50%" size and speed overhead, larger when indirect calls are
on the path) or JSPI (the engine suspends the stack; no code growth)
([Emscripten, asynchronous code](https://emscripten.org/docs/porting/asyncify.html)). JSPI is
shipped in Chrome 137, Firefox 153 and Safari 27 according to MDN's compatibility data
(`webassembly/jspi.json`, last changed 2026-10-22, read 2026-12-24 through the GitHub API).
Elsewhere (desktop, Switch, DS) `wait` simply sleeps.

**What the recovered code allows today: only (b).**

- Every wait is a polling loop deep inside a call chain, for example handler `00BA:16EC` →
  `0709:0768` → `0709:0BF5` → `0899:0059` → Crt `ReadKey` → `INT 16h` (PLATFORM_NEEDS.md §4).
- The C keeps those chains on the host stack. `pr_vm_call_near/far` push the guest return
  address and then call the callee's C function directly (`dispatch_registered_callee` →
  `e->fn(vm)` in [`src/vm/pr_vm.c`](../../src/vm/pr_vm.c)); the readable routines on
  [`dos16.h`](../../src/recovered/dos16.h) call out through `m->call` and expect the callee to
  have finished when it returns. Unwinding to the browser would lose those host frames.
- The project has already written down that a waiting key read is not a resumable yield: Crt
  `ReadKey` declines at `031D` after it changed state, and re-entering at `030F` would repeat
  those effects ([CRT_INPUT_FIFO.md](../re/CRT_INPUT_FIFO.md)).
- Raw-CPU models can stop at named call sites and resume at the return point, but each only
  one level deep; a whole game made of them would still need a dispatcher that keeps no host
  frames.

(a) becomes possible later if all game routines run under one dispatcher loop that keeps its
state only in the CPU registers and the 1 MiB image (the 8086 stack is already in that image),
instead of host recursion. That is a large change to `pr_vm`, so `pr_core_step` is declared now
and answers `PR_CORE_UNSUPPORTED`, and backends written against both entry points need no
change when it arrives.

**Web plan:** build with JSPI where it is available, with an Asyncify build as fallback. For
Asyncify, list `wait` as the only suspending import and check the instrumented set with
`ASYNCIFY_ADVISE`, because the core's function-pointer calls (`m->call`, the `pr_vm` registry)
would otherwise make the analysis instrument nearly everything. Neither build was tried here.

**Other hosts:** libretro calls `retro_run` once per frame
([libretro core guide](https://docs.libretro.com/development/cores/developing-cores/)); a
blocking core runs there on a cooperative coroutine (libco, which libretro cores commonly use)
that switches back inside `wait`. The DS has no browser: `wait` can sleep in a vertical-blank or
interrupt wait.

## 4. Backends

Checked 2026-12-24 through the GitHub REST API and the official pages linked; costs are my
estimates for one experienced developer, not measurements.

| Backend | Licence | Desktop | Web (Emscripten) | Switch homebrew (devkitPro) | Nintendo DS | Fit to this interface | Cost to add later |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Headless test | ours | yes | yes | n/a | n/a | exact: fixed clock, scripted keys, frame hashes, files in memory | 1 day, ~250 lines; do first |
| [SDL3](https://github.com/libsdl-org/SDL) 3.4.22 (2026-12-01) | zlib | yes | yes: [README-emscripten](https://github.com/libsdl-org/SDL/blob/main/docs/README-emscripten.md); Emscripten's port pins 3.4.2 (`tools/ports/sdl3.py`) | official port is NDA-only ([README-switch](https://github.com/libsdl-org/SDL/blob/main/docs/README-switch.md), 2025-10-14); devkitPro's fork has branches `switch-sdl-3.2` (last commit 2025-05-14) and `switch-sdl-3.4` (2026-02-01), but `devkitPro/pacman-packages/switch` has only SDL2 packages | not supported ([README-platforms](https://github.com/libsdl-org/SDL/blob/main/docs/README-platforms.md)) | good: streaming texture from the indexed frame, audio stream with a small square-wave synth | desktop 2-3 days, ~500 lines; web +2-4 days (JSPI/Asyncify flags, file upload, IndexedDB saves) |
| SDL2 2.32.x | zlib | yes | yes: Emscripten port pins 2.32.10 | yes: `switch-sdl2` 2.28.5-4 (PKGBUILD last changed 2024-03-24; branch `switch-sdl-2.28` last commit 2026-02-01) | no | same as SDL3 | 2-3 days; the Switch build adds button-to-key mapping and the system keyboard for names |
| libretro core | [`libretro.h`](https://github.com/libretro/libretro-common/blob/master/include/libretro.h) permissive; RetroArch v1.22.2 (2025-11-20) is GPL-3.0 but a separate program | via RetroArch | RetroArch has `Makefile.emscripten` | RetroArch has `Makefile.libnx` | RetroArch has no DS build (it has `Makefile.ctr`, 3DS) | needs a per-frame `retro_run`: a coroutine around the blocking core; pixel formats are 0RGB1555, XRGB8888, RGB565, XRGB2101010 only, so convert | 3-5 days; reaches desktop, Switch and web through RetroArch, never the DS |
| [sokol](https://github.com/floooh/sokol) (no releases; pushed 2026-12-24) | zlib | yes (GL, Metal, D3D11, WebGPU, Vulkan experimental) | yes | no | no | `sokol_app` is callback-driven, so it wants (a); a blocking core needs Asyncify inside its frame callback | 2-3 days desktop/web; no console reach |
| [raylib](https://github.com/raysan5/raylib) 6.2 (2026-10-15) | zlib | yes (GLFW, RGFW, SDL, Win32) | yes (`rcore_web*.c`) | no official port found | no | fine, but needs OpenGL; adds a renderer we do not need | 2 days desktop/web; no console reach |
| Direct [BlocksDS](https://github.com/blocksds/sdk) v1.16.0 (2025-12-25; pushed 2026-12-23) or devkitPro [libnds](https://github.com/devkitPro/libnds) v2.0.2 (2026-02-19) | libnds zlib, maxmod ISC, crts MPL-2.0 ([BlocksDS licences](https://blocksds.skylyrac.net/docs/guides/licenses/)) | n/a | n/a | n/a | yes | best: 8-bit bitmap background plus hardware palette takes `INDEX8` as is; hardware PSG channels take `tones` | 3-5 days, ~600 lines (the owner's port) |
| [NDS-Custom-SDL](https://github.com/RetroGamer02/NDS-Custom-SDL) (SDL 1.2.15 base; last push 2026-08-23) | LGPL-2.1 | n/a | n/a | n/a | yes, via SDL 1.2 | works, with costs: section 5 | 2-3 days if it builds, plus LGPL duties |

**Recommendation.** Headless first (it also guards the core in CI), then SDL3 for desktop and
web. For Switch, SDL2 from devkitPro today (packaged); move to SDL3 when devkitPro packages it.
The DS stays a direct BlocksDS/libnds backend (section 5). libretro is optional later: it is the
cheapest way to reach many frontends, but it adds nothing for the DS.

## 5. NDS-Custom-SDL (the owner's pointer)

Read from a shallow clone at commit `5ea9272` (2026-08-23) in private scratch; nothing copied
into this repository.

1. **Builds with current BlocksDS?** **Not built.** Neither BlocksDS, the Wonderful toolchain
   nor any `arm-none-eabi-gcc` is installed here, and I installed nothing. `Makefile.blocksds`
   expects `/opt/blocksds/core`, `/opt/wonderful`, links `-lmm9 -lnds9`, and builds
   `-marm -mcpu=arm946e-s+nofp -O3 -ffast-math`.
2. **320x200 on 256x192** (`src/video/nds/SDL_ndsvideo.c`): main engine in mode 5, background
   2 as a **16-bit 512x512 bitmap** in VRAM banks A-D. Width is **scaled** by the affine
   register `REG_BG2PA = 320` (1.25 source pixels per screen pixel: nearest-neighbour, every
   fifth column dropped). Height is **cropped**: `REG_BG2PD` is left at 1:1 (the scaled value
   268 is commented out) and `REG_BG2Y = 1000` (8.8 fixed point, about 3.9 lines) moves the
   window down, so roughly 4 lines are cut at the top and 4 at the bottom (commit "Crop instead
   of scale height", 2023-07-01). **No 8-bit palette path:** `SetVideoMode` forces 16 bpp
   (RGB555); an 8-bit game surface is converted to 16 bit in software by SDL 1.2 on each
   update, and the `SetColors` writes into `BG_PALETTE` do not affect a 16-bit bitmap. With
   `SDL_DOUBLEBUF` it allocates a 256 KiB back buffer and DMA-copies pitch x height
   (1,024 x 200 = 204,800 bytes) each flip; without it, the game writes VRAM directly.
3. **Audio, keys, touch, two screens.** Audio is a maxmod stream (`mmStreamOpen`, timer 2,
   8- or 16-bit, mono or stereo) that calls the SDL audio callback from the stream request;
   whether that runs in interrupt context was not checked. **No keyboard events**: buttons
   arrive only as an SDL joystick (8 buttons and a hat). Touch becomes mouse motion and the left
   button, only when the game screen is on the touch screen; y is scaled by 200/192 although the
   picture is cropped, so touches are off by up to about 4 lines (read from the code, not tried).
   **No real dual-screen use:** the sub screen holds a text console; `SDL_TOPSCR` and
   `SDL_BOTTOMSCR` pick which screen shows the game. Threads are BlocksDS cooperative threads.
   Ticks come from hardware timers 0 and 1 cascaded (about 32.7 kHz).
4. **Overhead against a direct backend** (from the code; sizes not measured because nothing was
   built): VRAM 512 KiB (all four main banks) against 128 KiB for an 8-bit 512x256 bitmap;
   up to 256 KiB more main RAM for the back buffer; per full update a software 8-to-16-bit
   conversion of 64,000 pixels (my estimate: several milliseconds on the 67 MHz ARM9) against
   none, because the hardware palette does it; plus the SDL 1.2 library code (unmeasured).
   Palette changes cost a full redraw through SDL, against 16 palette writes.
5. **LGPL-2.1 with static linking on the DS** (there are no shared libraries there; section 6
   of the [licence](https://www.gnu.org/licenses/old-licenses/lgpl-2.1.txt)): each copy must say
   that the library is used and is under the LGPL, and include the licence text (and the
   library's copyright notice if the program shows notices); the distribution terms of the
   whole program must permit modification for the user's own use and reverse engineering to
   debug such changes; and the user must get the library's complete source with our changes
   **and** our program as object code or source, so that they can relink it with a changed
   library (or a written offer valid three years, or access from the same place). Changes to
   the library stay LGPL. BlocksDS's own parts (libnds zlib, maxmod ISC with a notice, crts
   MPL-2.0 with a notice) are separate duties either way.

**Recommendation: borrow the approach, stay direct.** Use what the port shows works on the
hardware: affine background scaling for the width, the choice between cropping 8 lines and
scaling the height (`PD` = 267), cascaded hardware timers for milliseconds, maxmod streaming if
samples are ever needed. Do not take the library: our frame is already 8-bit indexed, which the
DS shows for free through an 8-bit bitmap and its hardware palette, whereas this SDL forces a
16-bit software path; it has no keyboard, so the backend maps buttons and builds a touch
keyboard itself anyway; it brings LGPL relinking duties to a project without a licence; it has
one maintainer, no releases, and could not be built here. The direct backend is about the same
size as the SDL glue would be.

**SDL 1.2 against SDL2/SDL3.** SDL 1.2 (`SDL_SetVideoMode`, `SDL_Flip`, surfaces, callback
audio) and SDL2/SDL3 (windows, renderers and textures; SDL3 audio streams and new event names)
are incompatible APIs. A game written against SDL directly would need two video, audio and
event paths to use this port on the DS and SDL2/3 elsewhere (`sdl12-compat` runs SDL 1.2 code on
SDL2 on desktop, but not on the DS). With `pr_plat`, the core sees none of this: each backend is
a few hundred lines against whatever library its platform has, and the DS backend could even use
this SDL 1.2 later without any change to the core or to the other backends.

### 5b. klange/SDL `README.NDS` (the owner's second pointer)

Checked 2026-12-24 through the GitHub API and by reading the DS sources; nothing built.

- **What it is.** [klange/SDL](https://github.com/klange/SDL) describes itself as a "MIRROR of
  SDL (1.2) with additional とあるOS bits" (LGPL-2.1, last push 2023-04-28). Its `README.NDS` is
  word for word the one in NDS-Custom-SDL: devkitPro tools from 2007 (`devkitPro-20070503`), and
  "mouse/keyboard support" and "dual screen support" still to do. The same DS port is in upstream
  [libsdl-org/SDL-1.2](https://github.com/libsdl-org/SDL-1.2) under `src/video/nds`, whose last
  change there is dated 2011-12-31. In current upstream SDL the video backends of branches `SDL2`
  and `main` include `n3ds`, `ngage`, `psp` and `vita`, and no DS backend, as the VP found.
  NDS-Custom-SDL descends from this port.
- **What its DS code does.** Unlike NDS-Custom-SDL it keeps an **8-bit path**: for 8 bpp it uses an
  8-bit 1024x512 bitmap background (`BG_BMP8_1024x512`) and scales **both** axes with the affine
  registers to 256x192 (`BG2_XDX` from width/256, `BG2_YDY` from height/192); 16 bpp uses a
  16-bit 512x512 bitmap. Buttons become SDL keyboard events from a fixed key map (in the code a
  newly held button is reported as `SDL_RELEASED` and a let-go one as `SDL_PRESSED`, which reads
  inverted; not tried); touch is commented out; the sub screen is a text console. Audio programs
  the inter-processor FIFO registers directly and needs the included ARM7 template.
- **Usable with today's tools?** **No, only as a reference.** It uses the old register names
  (`BG2_CR`, `BG2_XDX`, `BG2_YDY`): devkitPro libnds v2.0.2 no longer has them (GitHub code
  search, 0 hits), and BlocksDS keeps them only in `registers_alt.h`, which is marked deprecated and emits
  `#warning "header provided for assistance in porting to new register names, do not use for
  release code"` (BlocksDS libnds `0a32e33`, read in scratch). Its raw FIFO audio and custom ARM7
  code bypass the FIFO system that current libnds and BlocksDS's default ARM7 use. It was not
  built (no toolchain here); porting it means rewriting the video, audio and input parts, which
  is most of a DS backend anyway.
- **Does it change the recommendation?** No; it supports it. The original SDL DS port already
  chose an 8-bit bitmap with the hardware palette and affine scaling, which is exactly what a
  direct libnds/BlocksDS backend does with `PR_PIXELS_INDEX8`. Taking it would bring the same
  LGPL duties and a 2007-era code base for no gain.

## 6. Nintendo DS check

Hardware facts from GBATEK ([DS technical data](https://problemkaputt.de/gbatek-ds-technical-data.htm),
[DSi SCFG registers](https://problemkaputt.de/gbatek-dsi-control-registers-scfg.htm)):
two 256x192 screens, ARM946E-S at 67.03 MHz (134.06 MHz in DSi mode) with 4 KiB data and
8 KiB code cache, 4 MiB main RAM (16 MiB in DSi mode), 656 KiB VRAM, 16 sound channels
including square-wave PSG and noise. GBATEK notes that main-RAM access is slow unless code and
data stay in cache or TCM.

**Screen.** 320x200 does not fit 256x192. Options, all backend-only because the core hands over
the whole logical frame: scale the width by 0.8 and crop 8 lines (as NDS-Custom-SDL); scale both
(`PA` = 320, `PD` = 267); or show a 256x192 window at 1:1 on one screen and the scaled whole
picture on the other. The game's 8x8 font loses one or two columns per glyph when scaled to 0.8,
so for reading text the 1:1 window is better (my judgement, not tried).

**Memory.** Data: about 1.4 MiB (1 MiB image, 256 KiB EGA planes, 64,000-byte frame) fits both
models. **Code does not fit a 4 MiB DS today.** I built 71 of the 1,406 C files under
`src/recovered` (every 20th in sorted order) with the host's `gcc 15.2 -Os` for x86-64; their
text is 238,534 bytes. Scaled to all files that is about 4.7 MB (raw-CPU models average 4.6 KB,
the others 1.7 KB). This is a proxy: no ARM compiler is installed, so the ARM/Thumb size is
**unmeasured**; and the corpus holds several models of many routines (bounded, raw-CPU, readable)
plus test adapters, of which a shipped core needs one each. For comparison, the original code is
65,231 + 206,105 bytes. A DS-size core needs one model per routine, flags computed only where they
are read (the flag-folding work in [FLAG_FOLDED_COVERAGE.md](../re/FLAG_FOLDED_COVERAGE.md)), and
no per-call contract checks in release builds. DSi mode (16 MiB) has room for it as it is.

**CPU.** Unmeasured. The game is turn-based and waits for keys most of the time, which helps; the
flag-exact C, the 1 MiB working set against a 4 KiB data cache, and the planar-to-indexed
conversion work against it. A frame conversion of 64,000 pixels per full redraw is the one cost
the interface itself adds; changed areas keep it small.

**What the interface must keep today so that the DS stays possible:**

1. One caller-supplied memory block, size known up front; no allocation, no threads, no float,
   no stdio inside the core.
2. 8-bit indexed frames with up to 256 palette entries (EGA plus enhanced art in their own
   ranges), so the DS shows them as an 8-bit bitmap with its 15-bit hardware palette and needs
   no colour conversion; truecolour only as an option a backend may decline.
3. A logical frame whose size is fixed per run (320x200 at scale 1, which the DS uses) with
   changed areas; the core never assumes a screen size.
4. One `wait` as the only yield, so the DS can sleep (battery) and a coroutine can switch there.
5. Sound as tone changes, which fit the DS PSG channels without mixing on the CPU, and
   music as files the backend plays in formats it declares, so a DS can take IMA-ADPCM
   recordings and modules (hardware decoding, maxmod) and skip chip emulation.
6. Abstract keys: the backend maps buttons and a touch keyboard (the game uses many letter keys
   and types names).
7. Planes stay inside the core, so the EGA model can later shrink from 4 x 64 KiB to the two
   8,000-byte pages per plane the game addresses, saving about 190 KiB.
8. Files by name in three areas (game, saves, asset sets), which map to NitroFS or the SD card
   (BlocksDS supports DLDI, the DSi SD slot and NitroFS).

## 7. Open questions for the owner

1. **Speed: faithful or timed?** Crt `Delay` spends a fixed number of loop iterations per text
   glyph, and the driver delays poll the clock. A faithful port burns CPU (and DS battery) the
   same way; a port that waits on `plat->wait` instead is a declared deviation.
   *Recommendation:* timed waits by default, with a build option that keeps the counted loops for
   parity tests.
2. **Which DS?** The DSi mode (16 MiB, 134 MHz) fits the core as it is; the original DS and DS
   Lite (4 MiB, 67 MHz) need a size-reduced core first.
   *Recommendation:* aim at DSi mode first; keep the interface DS-Lite-safe (it is), and decide
   about a reduced core once a first DS build exists.
3. **Licences for distributed builds.** The repository has no licence. Permissive libraries
   (SDL2/SDL3, libnds, maxmod, sokol, raylib, libxmp, ymfm) only need notices; an LGPL library
   (NDS-Custom-SDL, klange's SDL 1.2, game-music-emu) also requires terms that allow modification
   and reverse engineering and a relinkable package; a GPL one (libsidplayfp, for C64 music) would
   put the whole program under the GPL.
   *Recommendation:* use no LGPL or GPL code in the shipped builds (direct BlocksDS on the DS;
   C64 music as recordings or with a permissive SID player if one is good enough), and choose a
   licence for the port code before the first public binary.

## 8. What was checked, assumed and not run

Checked:

- every NEEDS item against the recovered C or notes named in PLATFORM_NEEDS.md;
- the host-recursion call path in `src/vm/pr_vm.c` and the outside-call contract in `dos16.h`;
- the header: compiles cleanly as C99 and C11 (`gcc 15.2 -Wall -Wextra -Wpedantic -Wconversion
  -Wsign-conversion -Wshadow -Werror`), as C++11 (`g++`), and for wasm32 (`emcc 3.1.69`), with a
  stub backend in private scratch;
- the backend versions and dates listed (GitHub REST API and the linked pages, 2026-12-24);
- NDS-Custom-SDL's video, events, joystick, timer, thread and audio sources and its makefile;
  klange/SDL's `README.NDS` and DS video, events and audio sources; the upstream SDL-1.2,
  SDL2 and main video directories; legacy names in current BlocksDS and devkitPro libnds;
- the DS palette facts (`BgType_Bmp8`, `BgType_Bmp16`, extended palettes) in BlocksDS libnds;
- which versions had music (VGMPF wiki API, Zophar's Domain) and playback-library licences
  (GitHub API), see ASSET_SETS.md;
- the revised header (256-entry palette, truecolour option, frame scale, music, asset area,
  core configuration) compiles under the same flags.

Assumed or estimated: backend costs; the CPU cost of SDL 1.2's 8-to-16-bit conversion; the
13-interrupt BIOS chaining; that saves need a DOS create call; that the C port still reads
`START.EXE` and `GAME.OVR` for data; ARM code size.

Not run: no game, no backend, no DS, Switch or web build, no NDS-Custom-SDL or klange/SDL
build, no JSPI or Asyncify build, no ARM compiler, no music playback or chip emulation, no
Amiga or other media decoded. The code-size figure is a host x86-64 proxy from a 5% sample.
