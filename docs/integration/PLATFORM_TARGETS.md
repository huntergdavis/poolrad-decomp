# Platform v1: four-target paper check

Checked 2026-12-26. This is a design check, not a build or a hardware test. Source keys
below give release dates for pinned references; living documentation and headers are dated
by access, not by publication. The four columns describe adapters, not dependencies of the core.

| v1 function | SDL3 desktop / web [S] | Direct BlocksDS / libnds [N] | DOS: DJGPP + Allegro [D] / Open Watcom plan [W] | libretro [R] |
| --- | --- | --- | --- | --- |
| `video.present` | Upload a streaming texture, expand INDEX8 through current palette, `SDL_RenderTexture` / `SDL_RenderPresent`; optional native XRGB8888. | `bgInit`/`bgGetGfxPtr`, 512×256 `BgType_Bmp8`, `BG_PALETTE` to RGB555, copy at VBlank and apply backend transforms. DS screen is 256×192; VRAM mapping/enum use is unverified on target and palette precision differs. | `set_color_depth(8)` / `set_gfx_mode(GFX_VGA,320,200,0,0)`, `set_palette` (6-bit channels), `blit` a memory bitmap. Mode X/VESA availability varies; don't promise enhanced sizes/truecolour. **Watcom plan [W]:** BIOS mode 13h, map A000h through DPMI, copy INDEX8, write 6-bit VGA DAC. VESA later if hardware warrants it. | The demo negotiates XRGB8888 and converts INDEX8 or copies XRGB8888. Retain a frame for each `retro_run`; send NULL for a duplicate only when allowed. See [R] for XRGB2101010 and the other upstream formats. |
| `input.poll_event` | `SDL_PollEvent`, `SDL_GetGamepads`/`SDL_GetJoysticks`, device events, remapped buttons; suppress joystick duplicates for mapped pads. Reverse logical presentation for mouse/touch. | `scanKeys`/`keysHeld`/`keysDown`/`keysUp`, `touchRead`; sample once per host tick then drain edges. One built-in pad connects at startup. No equivalent DS hotplug or mouse. | `install_keyboard`/`key[]` and buffered keys, mouse polling, `install_joystick`/`poll_joystick`/`joy[]`. Snapshot and diff. Legacy joystick hardware lacks dependable hotplug; report only detectable connections/loss, not invented probes. **Watcom:** BIOS keyboard status/read, INT 33h mouse if installed, BIOS/gameport joystick if supported; normalize transitions. BIOS keyboard queues presses, not full key-up/hotplug; do not pretend snapshot polling reports physical device loss. | `input_poll` + `input_state` per `retro_run`; diff snapshots, use keyboard callback if available. RETROPAD, mouse and pointer are separate. Frontend port configuration is not proof of physical attach/removal. |
| `input.text_input` | `SDL_StartTextInput(window)` / `SDL_StopTextInput`; split committed UTF-8 into scalars. IME, soft keyboard and browser behavior depend on host. | No system IME required; core glyph picker works with buttons or touch. | `readkey`/`ureadkey` can supply typed text; no required system IME or soft keyboard. Core glyph picker is the fallback. **Watcom:** BIOS/console translated characters to scalars while capturing; picker if no keyboard/IME. | Optional `RETRO_ENVIRONMENT_SET_KEYBOARD_CALLBACK` supplies code points; no required frontend text UI. Core glyph picker. |
| `audio.tones` | Command queue with shared clock epoch; synthesize in adapter mix, not in core. | Hardware PSG/noise via libnds sound (or synth into maxmod mix); reserve channels explicitly. | Synthesize to Allegro digital PCM if a driver works; direct speaker fallback is not guaranteed by Allegro. **Watcom:** optional PC speaker square wave; no claim of PSG/noise fidelity. Mix in a digital driver only if added. | Synthesize into adapter’s per-frame mix. No frontend tone callback. |
| `audio.pcm_write` | Put mono S16 in bounded adapter queue; mix, then `SDL_PutAudioStreamData`; `SDL_AudioStream` converts to device spec. Audio may be gesture-gated on web. | maxmod `mmStreamOpen`/`mmStreamUpdate` or libnds audio; ring drains from host callback. No sample lane if unavailable. | `play_audio_stream`, `get_audio_stream_buffer`, `free_audio_stream_buffer`, whole output quanta; bias S16 to Allegro’s unsigned 16-bit sample encoding. Driver may be absent. **Watcom:** omit initially. A later digital driver can consume bounded PCM; no generic DOS audio API to assume. | Accumulate mono in bounded queue, mix/resample to stereo, pass native signed interleaved S16 to `retro_audio_sample_batch_t` once per frame; handle partial consumption. |
| `audio.music` | Optional separate decoder into the host mix; SDL WAV loading alone is not a general codec or sequencer. | maxmod tracker/effects need converted soundbank assets; advertise only files the adapter can actually open and decode. | `play_midi`/`play_sample` where compatible, or original decoder/host mix; MIDI is not a format currently advertised by v1. Unsupported cues fall back. **Watcom:** omit initially; decoder plus a supported digital device would be separate work. | Decode in core library’s adapter and mix into the batch; frontend does not play file cues. |
| `storage.file_open` | `SDL_IOFromFile` or C stdio under injected roots; web uses mounted VFS, browser files must first be imported. | `fopen` on NitroFS (read-only) and FAT/SD (where available). | `fopen` under DOS roots, 8.3 asset aliases needed for long names. **Watcom:** libc `fopen` under injected roots; enforce the logical save/read areas. | Negotiate VFS then `open`; frontend content/data and save directories or injected user data. Standard I/O only where the frontend permits it. |
| `storage.file_read` | `SDL_ReadIO` or `fread`. | `fread`. | `fread`. **Watcom:** `fread`, check short counts and errors. | VFS `read`. |
| `storage.file_write` | `SDL_WriteIO` or `fwrite`; mounted save area only. | `fwrite` on writable FAT only. | `fwrite`. **Watcom:** `fwrite` if mounted writable. | VFS `write` when supported. |
| `storage.file_seek` | `SDL_SeekIO` or `fseek`, absolute. | `fseek`, check range. | `fseek`, check signed-long range. **Watcom:** `fseek` with range check. | VFS `seek` with `RETRO_VFS_SEEK_POSITION_START`; adapt wider result. |
| `storage.file_size` | `SDL_GetIOSize` or seek/tell and restore. | seek/tell and restore. | seek/tell and restore. **Watcom:** `ftell` with seek/restore and range check. | VFS `size`. Reject values not representable as a nonnegative v1 size, not silent narrowing. |
| `storage.file_close` | SDL/stdio checked synchronous close: `PR_CLOSE_COMPLETE`; IDBFS accepts a deferred `FS.syncfs(false, cb)` as `PR_CLOSE_QUEUED`, with late errors surfaced on the host. | Checked FAT flush/close: synchronous and may block; no wider durability guarantee. | Checked stdio/DOS commit as required by the chosen mount: synchronous and may block; no power-loss promise. | Checked VFS flush/close; synchronous completion is limited to the frontend’s documented persistence boundary. |
| `time.ticks_ms` | `SDL_GetTicks`, truncate modulo 2³². | Extend a reserved ARM9 hardware counter or use an SDK elapsed-time facility; account for timer use by audio/SDK. | Allegro `install_timer` / `install_int_ex` with locked ISR/code data; convert timer ticks. Do not assume a second service can independently own the PIT. **Watcom:** BIOS tick with rollover extension for coarse time; an ISR-backed PIT timebase is a later option if needed. Verify granularity and rollover in the chosen DOS extender. | Advance injected monotonic emulated time from AV frame rate or use a supported frontend timing facility; number of calls is not wall time. |
| `time.local_time` | `SDL_GetCurrentTime`/`SDL_TimeToDateTime` or libc, optional. | RTC or libc `localtime`, optional. | DJGPP libc `time`/`localtime`, optional. **Watcom:** libc `time`/`localtime` or DOS time; optional. | Optional host clock or fixed injected origin for deterministic replay. |
| `time.wait` | Desktop timed event wait plus retain any dequeued event when the input service is shared; bounded clock sleep if mixed. Browser host steps or explicitly suspends with JSPI/Asyncify; no blocking. | `swiWaitForVBlank` or an IRQ sleep, check time and sampled input on wake. | `rest`/IRQ-aware waiting with bounded wake to poll input; no core busy loop. **Watcom:** DOS idle or BIOS timed wait where supported, then recheck input/clock; otherwise keep a cooperative host or validated interrupt-idle path. No busy delay assumption. | Omit for `pr_core_step`; a non-resumable core would need explicit coroutine/yield integration. Never block or present mid-frame to the frontend. |
| `log` | `SDL_Log` or host logger. | `consoleDemoInit` for separate debug display or emulator logging. | `stderr`/file (not drawing into game bitmap). **Watcom:** `stderr` or file, not game framebuffer. | `RETRO_ENVIRONMENT_GET_LOG_INTERFACE`, if available. |
| `pr_core_memory_size`, `pr_core_memory_align`, `pr_core_init` | Caller allocates once; SDL objects outside core. | Fit original DS main RAM; VRAM is separate. | DPMI flat memory; test practical allocations on the chosen host. **Watcom:** 386 flat model with DPMI extended memory, not 640 KiB real-mode addressing. Measure actual high-water. | Allocate per loaded content; no dependency on frontend global state in core. |
| `pr_core_run`, `pr_core_step` | `run` may use desktop waits; `step` from the browser main-loop callback. | Native loop or one step per VBlank. | Native blocking host; optional frame stepping. **Watcom:** use the timed native loop once wait is verified; step remains usable for deterministic bring-up. | `retro_run` calls the step driver and returns to frontend once each frame. |

### Interface changes from mismatches

- Part capabilities (video formats and max logical size, optional PCM and cue formats, no
  storage or read-only storage) are explicit. A complete frame is always transferable even
  when a frontend repeats it without repainting from core state. No mandatory software RGB
  expansion on VGA/DS and no promise that every backend accepts every art scale.
- Libretro needs no changes to platform v1: `retro_run` samples input, calls `pr_core_step`
  once, submits retained video and stereo audio, and returns. Its local storage service
  uses the frontend save directory. `time.wait` stays absent; a non-resumable real core
  would need a coroutine such as libco around `pr_core_run`, not included here.
- `pr_wake` carries input and deadline flags separately. A stepped core can wait for input
  only without polling a fabricated deadline. A frame frontend still pumps input and may
  repeat the latest video/audio submission on its own cadence; a missing `wait` is valid.
- `text_input` is optional and cannot require a host IME. Per-pad connection events are
  logical connections, not a portable guarantee of physical hotplug detection. No file or
  sound callback can assume a device from another service; a mixed host wires routing and
  uses the same clock epoch. A short file I/O or PCM write is not end-of-stream by itself.

### Sources and DOS distribution boundary

- **[S]** SDL [3.4.22 release](https://github.com/libsdl-org/SDL/releases/tag/release-3.4.22)
  (2026-12-01, zlib). Official SDL wiki: [rendering](https://wiki.libsdl.org/SDL3/CategoryRender),
  [events](https://wiki.libsdl.org/SDL3/CategoryEvents), [text input](https://wiki.libsdl.org/SDL3/SDL_StartTextInput),
  [gamepad](https://wiki.libsdl.org/SDL3/CategoryGamepad), [audio](https://wiki.libsdl.org/SDL3/CategoryAudio),
  [I/O](https://wiki.libsdl.org/SDL3/CategoryIOStream), [time](https://wiki.libsdl.org/SDL3/CategoryTime),
  [Emscripten notes](https://wiki.libsdl.org/SDL3/README-emscripten); Emscripten
  [main loop](https://emscripten.org/docs/porting/emscripten-runtime-environment.html#browser-main-loop),
  [file system](https://emscripten.org/docs/api_reference/Filesystem-API.html) and
  [SDL3 port recipe](https://github.com/emscripten-core/emscripten/blob/main/tools/ports/sdl3.py)
  (all accessed 2026-12-26; recipe then pinned SDL 3.4.2).
- **[N]** [BlocksDS SDK 1.16.0](https://github.com/blocksds/sdk/releases/tag/v1.16.0)
  (2025-12-25), devkitPro [libnds 2.0.2](https://github.com/devkitPro/libnds/releases/tag/v2.0.2)
  (2026-02-19). BlocksDS [libnds API](https://blocksds.skylyrac.net/libnds/files.html),
  [file systems](https://blocksds.skylyrac.net/docs/guides/filesystem/),
  [licenses](https://blocksds.skylyrac.net/docs/guides/licenses/) (accessed 2026-12-26;
  libnds zlib, maxmod ISC, crts MPL-2.0). Build/link requirements may differ by distribution;
  this check does not imply an interchangeably compiled binary.
- **[D]** Official Allegro [legacy downloads](https://liballeg.org/old.html),
  [Allegro 4 source repository](https://github.com/liballeg/allegro4), and
  [Giftware terms](https://liballeg.org/license.html) (accessed 2026-12-26). It is the legacy
  line, not today’s active Allegro 5 API; latest package on the legacy page is
  [4.4.3.1](https://github.com/liballeg/allegro5/releases/tag/4.4.3.1) (2019-03-04).
  See its [manual source](https://github.com/liballeg/allegro5/blob/4.4.3.1/docs/src/allegro._tx)
  for VGA, timers, joysticks and streams, and its [legacy DJGPP notes](https://github.com/liballeg/allegro5/blob/4.4.3.1/docs/src/build/obsolete/djgpp._tx). Giftware
  permits use, modification and redistribution; the runtime components below have separate conditions.
- **[R]** Libretro [core guide](https://docs.libretro.com/development/cores/developing-cores/) and
  [upstream `libretro.h`](https://github.com/libretro/libretro-common/blob/0dba3604873f41c37cd166dfb700a335743cc343/include/libretro.h) at `0dba3604873f41c37cd166dfb700a335743cc343`
  (2026-12-16, accessed 2026-12-26; vendored verbatim with the MIT notice). The [video enum](https://github.com/libretro/libretro-common/blob/0dba3604873f41c37cd166dfb700a335743cc343/include/libretro.h#L8981)
  lists XRGB2101010 as native-endian packed 10-bit **SDR**, distinct from PQ HDR10 and FP16 scRGB.
  The enum documents conversion and negotiation for supporting frontends, not compatibility with
  older builds. This adapter requests only XRGB8888 and checks `SET_PIXEL_FORMAT`'s return value.
  [RetroArch](https://github.com/libretro/RetroArch/releases/tag/v1.22.2) v1.22.2 (2025-11-20) is
  [GPL-3.0](https://github.com/libretro/RetroArch/blob/v1.22.2/COPYING): a separate frontend; none
  of its frontend code or executables are included or required to build/test the adapter.

**DJGPP terms are not Allegro’s terms.** DJGPP 2.05’s
[`COPYING.DJ`](https://www.delorie.com/djgpp/dl/ofc/current/v2/copying.dj)
([archive index](https://www.delorie.com/djgpp/dl/ofc/current/v2/), 2015-08-30 notice,
2015-10-18 2.05 archives) puts DJ-authored `libc.a` and `crt0.o`/`gcrt0.o` sources
under the GNU Library GPL. The supplied runtime objects have an exception allowing
binary application distribution with information on obtaining DJGPP. Some library
routines retain separate BSD terms. The [DJGPP FAQ §19](https://www.delorie.com/djgpp/v2faq/faq19.html)
(accessed 2026-12-26) confirms application linking with stock objects is not copyleft
on the application. This does **not** make those runtime components non-LGPL code.
The DJGPP [project runtime description](https://www.delorie.com/djgpp/doc/eli-m17n99.html)
(accessed 2026-12-26) distinguishes the DOS loader stub, linked startup, and a DPMI host:
DJGPP v2 needs 32-bit protected mode/DPMI and can address extended memory outside the
640 KiB conventional area. Available memory still depends on the installed DPMI host,
hardware and swap. Sandmann’s [CWSDPMI r7 notice](https://sandmann.dotster.com/cwsdpmi/cwsdpmi.txt)
([archive date 2010-01-28](https://www.delorie.com/djgpp/dl/ofc/current/v2misc/)) offers GPL
or narrow unmodified-binary redistribution terms with notice/source-location conditions;
this covers the embeddable `CWSDSTUB.EXE` variant too. Do not bundle or embed it under the
owner’s default rule.

**[W] Preferred DOS route: Open Watcom v2 + DOS/32A + direct hardware adapter.** The
[Watcom C guide](https://open-watcom.github.io/open-watcom-v2-wikidocs/cguide.html),
[libc example](https://github.com/open-watcom/open-watcom-v2/blob/master/bld/clib/streamio/c/fopen.c)
and [DOS startup](https://github.com/open-watcom/open-watcom-v2/blob/master/bld/clib/startup/a/cstrt386.asm)
(accessed 2026-12-26) identify runtime and startup as Sybase Open Watcom Public License 1.0,
not GPL/LGPL. For a linked executable, [OWPL §§2.2 and 4](https://github.com/open-watcom/open-watcom-v2/blob/master/license.txt)
allow a larger work while retaining obligations for covered portions (including executable
and documentation source-availability notices). Watcom v2 posts active
[rolling builds](https://github.com/open-watcom/open-watcom-v2/releases/tag/Current-build)
(observed build 2026-12-26). DOS/32A's [original release archive](https://sourceforge.net/projects/dos32a/files/)
lists 7.35 (2005-05-19; project page last updated 2013-03-15); the
[7.10 Liberty Edition license text](https://github.com/yetmorecode/dos32a-710-sdk/blob/master/LICENSE.TXT)
(upstream notice © 1996–2002, archived copy) allows source/binary redistribution with
notice, disclaimer and acknowledgment; derived products cannot use the extender's name.
Open Watcom [packages the DOS/32A extender and its notice](https://github.com/open-watcom/open-watcom-v2/blob/master/bld/dos32a/files.dat)
(accessed 2026-12-26); verify the exact packaged extender and notice before shipping.
Allegro 4.4.3.1's [obsolete Watcom notes](https://github.com/liballeg/allegro5/blob/4.4.3.1/docs/src/build/obsolete/watcom._tx)
say Watcom C 10.6/11.x or Open Watcom 1.0+ and require DJGPP/GNU tools with
`fix.bat watcom`. That batch file and `makefile.wat` are not in the 4.4.3.1 tag root;
a current supported Watcom v2/DOS/32A build is not documented by what was checked.
A direct mode 13h adapter avoids that build dependency; optional VESA, enhanced sound
and richer input remain follow-up work. No DOS toolchain was installed or used.

**Decided by the owner, 2026-12-26:** the direct Open Watcom/DOS/32A route comes first.
Only if it proves unsuitable and the exception is necessary may we consider unmodified
DJGPP runtime objects with directions for obtaining DJGPP, and a separate, unmodified
CWSDPMI binary under its notice terms. No DOS binary distribution is part of this stack.
