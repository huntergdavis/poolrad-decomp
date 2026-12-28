# What Pool of Radiance v1.3 needs from its machine

Written 2026-12-24 for the platform-interface proposal ([PLATFORM_API.md](PLATFORM_API.md),
[`include/poolrad/platform.h`](../../include/poolrad/platform.h)). It collects what the DOS program
asks of the PC around it, from the recovered C, `docs/re` and `docs/formats`. No game was run for
this note, and no original byte, text or art is quoted.

Every item has a source and one of three marks:

- **C**: seen in recovered C in this tree (file named);
- **N**: only in the notes (document named; the code may exist but is not translated);
- **A**: assumed (the reason is given).

"Not in the notes" means a search of `docs/re` and `docs/formats` found nothing. It does not
prove that the binary never does it: the timer interrupt handler and much of the code are not
decoded yet.

## Summary

The game is a Turbo Pascal program. Its runtime units are SYSTEM (segment `0AF8`), CRT (`0A40`),
DOS (`0A32`) and the overlay manager (`0AA2`)
([RESIDENT_RUNTIME_CLASS.md](../re/RESIDENT_RUNTIME_CLASS.md)). It reaches the machine in six ways:

1. BIOS `INT 10h`: set the video mode and page, and set two palette registers;
2. BIOS `INT 16h`: read keys;
3. DOS `INT 21h`: files, interrupt vectors, the clock, the DOS version and program exit;
4. direct EGA port writes and planar video memory at `A000`;
5. its own timer interrupt (`INT 08h`) and the PIT, PC speaker and Tandy sound ports;
6. two BIOS data bytes: the tick counter `0040:006C` and the mode byte `0040:0049`.

Nothing in the notes uses a mouse, a joystick, AdLib or Sound Blaster, `INT 09h` (keyboard
hardware), EMS or XMS. All three video modes are 320x200.

## 1. Interrupts

All BIOS video calls go through the DOS unit's `Intr(intno, regs)` at `0A32:000B`, which loads a
register record at `DS:4A02` and enters the vector with `RETF`
(**C** [`dos_intr_000b_cpu.c`](../../src/recovered/dos_intr_000b_cpu.c), [DOS_INTR_000B_CPU.md](../re/DOS_INTR_000B_CPU.md)).

| Interrupt, function | What for | Source | Mark |
| --- | --- | --- | --- |
| `INT 10h` AH=0Fh | read the start-up video mode (saved at `DS:4A1C`) | [`resident_video_init_4426.c`](../../src/recovered/resident_video_init_4426.c), [RESIDENT_VIDEO_INIT_4426.md](../re/RESIDENT_VIDEO_INIT_4426.md) | C |
| `INT 10h` AH=00h | set mode `0Dh` (EGA), `09h` (Tandy) or `04h` (CGA); at exit, restore the saved mode | [`resident_0464_video_mode_cpu.c`](../../src/recovered/resident_0464_video_mode_cpu.c), [`resident_0899_quit_0000_cpu.c`](../../src/recovered/resident_0899_quit_0000_cpu.c) | C |
| `INT 10h` AH=05h | select the shown page (always 0 on the measured route) | `resident_video_init_4426.c` | C |
| `INT 10h` AH=10h AL=00h | set one EGA palette register; only registers 0 and 8 are set, from ten call sites | [`resident_palette_2a0d.c`](../../src/recovered/resident_palette_2a0d.c), [`overlay_u3c6_handler_00e3_dos16.c`](../../src/game/display/apply_mode_one_crossed_palette_pairs.c) | C |
| `INT 10h`, CRT unit start-up | the Crt unit's own BIOS calls (`0A40:0143`, `04F8`, `04FF`, `060B`) | [RES_00BA_16EC_PORT_HARNESS.md](../re/RES_00BA_16EC_PORT_HARNESS.md) | N |
| `INT 16h` AH=00h, AH=01h | read a key word; test for a key without taking it | [`crt_readkey_030f_cpu.c`](../../src/recovered/crt_readkey_030f_cpu.c), [`crt_keypressed_02fd_cpu.c`](../../src/recovered/crt_keypressed_02fd_cpu.c), [CRT_INPUT_FIFO.md](../re/CRT_INPUT_FIFO.md) | C |
| `INT 21h` AH=35h/25h | get and set vectors: `08h` by the sound driver | [`resident_08ae_vector_137c_cpu.c`](../../src/recovered/resident_08ae_vector_137c_cpu.c), [`resident_08ae_vector_13b1_cpu.c`](../../src/recovered/resident_08ae_vector_13b1_cpu.c) | C |
| `INT 21h` AH=25h | `00h`, `23h`, `24h`, `3Fh` by SYSTEM; `1Bh` by CRT; `3Fh` by the overlay manager | [RESIDENT_RUNTIME_CLASS.md](../re/RESIDENT_RUNTIME_CLASS.md) | N |
| `INT 21h` AH=2Ch | time of day in hundredths: delays and the random seed | [`dos_gettime_00a2_cpu.c`](../../src/recovered/dos_gettime_00a2_cpu.c), [`resident_08ae_time_0000_cpu.c`](../../src/recovered/resident_08ae_time_0000_cpu.c), [RANDOM_GENERATOR.md](../re/RANDOM_GENERATOR.md) | C |
| `INT 21h` AH=30h | DOS version, in SYSTEM `16BC` (ParamStr mode 0) | [DECLARED_BOUNDARY_0AF8_16BC.md](../re/DECLARED_BOUNDARY_0AF8_16BC.md) | N |
| `INT 21h` AH=3Dh | open (Pascal `Reset`) | [`system_reset_1410_cpu.c`](../../src/recovered/system_reset_1410_cpu.c) | C |
| `INT 21h` AH=3Fh | read (`BlockRead`, overlay loader, DAX loader) | [`system_blockread_14fb_cpu.c`](../../src/recovered/system_blockread_14fb_cpu.c), [`resident_loader_dos_read_029f.c`](../../src/recovered/resident_loader_dos_read_029f.c) | C |
| `INT 21h` AH=42h | seek from start (AL=0) and read the position (AL=1, CX:DX=0) | [`system_seek_1563_cpu.c`](../../src/recovered/system_seek_1563_cpu.c), [`resident_loader_seek_028f.c`](../../src/recovered/resident_loader_seek_028f.c) | C |
| `INT 21h` AH=3Eh | close; handles 0..4 are never closed | [`system_close_1491_cpu.c`](../../src/recovered/system_close_1491_cpu.c) | C |
| `INT 21h` AH=40h | write; one site with CX=0 (truncate at the position) | [SYSTEM_FILECHECK_14B6_CPU.md](../re/SYSTEM_FILECHECK_14B6_CPU.md) (`147B`); [DOS_CHARACTER.md](../formats/DOS_CHARACTER.md) (285-byte record writes) | N |
| `INT 21h` AH=3Ch | create a save file (Pascal `Rewrite`) | not named in the notes; saves are written, so some create must exist | A |
| `INT 21h` AH=39h | make a directory (the save path) | [`slot_a_directory_fullstate.c`](../../src/recovered/slot_a_directory_fullstate.c), [SLOT_A_NATIVE_DIRECTORY_INT21_EFFECT.md](../re/SLOT_A_NATIVE_DIRECTORY_INT21_EFFECT.md) | C |
| `INT 21h` AH=44h | IOCTL, in a unit `0x38` path | [BATCH15A_VM_CPU.md](../re/BATCH15A_VM_CPU.md) | N |
| `INT 21h` AH=06h, AH=4Ch | runtime-error text, character by character; program exit | [`resident_0899_quit_0000_cpu.c`](../../src/recovered/resident_0899_quit_0000_cpu.c) (ends in Halt), [DECLARED_BOUNDARY_0AF8_00DF.md](../re/DECLARED_BOUNDARY_0AF8_00DF.md) | C / N |
| `INT 08h` (IRQ0) | replaced by the sound driver's handler `08AE:13EA` while sound runs; old vector restored after | `resident_08ae_vector_137c_cpu.c`, `..._13b1_cpu.c`; handler body not decoded | C (install) / N (handler) |
| `INT 1Bh`, `INT 23h` | Ctrl-Break: CRT records the press, ReadKey reports it | [RES_0899_READKEY_0059_CPU.md](../re/RES_0899_READKEY_0059_CPU.md) | N |
| `INT 24h` | DOS critical-error handler (SYSTEM) | RESIDENT_RUNTIME_CLASS.md | N |
| `INT 00h` | divide error: runtime error 200, then exit | DECLARED_BOUNDARY_0AF8_00DF.md | N |
| `INT 3Fh` | overlay manager trap: 404 stubs, later patched to far jumps | [`pr_borland_rtl.c`](../../src/vm/pr_borland_rtl.c) (stub trampolines), [OVERLAY_FUNCTION_LEDGER.md](../re/OVERLAY_FUNCTION_LEDGER.md) | C / N |
| `INT 1Ch` | BIOS user tick: seen in traces, not hooked by the game | [SLOT_A_CHAIN_SINGLE_038.md](../re/SLOT_A_CHAIN_SINGLE_038.md) | N |

## 2. I/O ports

| Port | What for | Source | Mark |
| --- | --- | --- | --- |
| `3C4h`/`3C5h` | EGA sequencer: Map Mask (index 2) | [`ega_hw.c`](../../src/recovered/ega_hw.c), [`resident_0709_ega_reset_0000_cpu.c`](../../src/recovered/resident_0709_ega_reset_0000_cpu.c), [`resident_0464_blit_1951_cpu.c`](../../src/recovered/resident_0464_blit_1951_cpu.c) | C |
| `3CEh`/`3CFh` | EGA graphics controller 0..5 (set/reset, enable set/reset, colour compare, rotate and function, read map, mode) and 8 (bit mask) | [`resident_0709_rect_fill_00b7_cpu.c`](../../src/recovered/resident_0709_rect_fill_00b7_cpu.c), `resident_0709_ega_reset_0000_cpu.c` | C |
| `43h`, `40h` | PIT channel 0: mode 3, divisor `13B1h` = 5041, about **236.7 Hz**; at the end divisor `FFFFh` (the BIOS 18.2 Hz) | `resident_08ae_vector_137c_cpu.c`, `..._13b1_cpu.c` | C |
| `61h` | speaker: read, clear bits 0 and 1 (gate and speaker) when sound stops | `resident_08ae_vector_13b1_cpu.c` | C |
| `C0h` | Tandy/PCjr PSG: `9Fh`, `BFh`, `DFh`, `FFh` silence its three tones and noise | `resident_08ae_vector_13b1_cpu.c` | C |
| `42h` with `43h`, `61h` | Crt `Sound`/`NoSound` (`0A40:02C9`, `02F6`); whether the game calls them is unknown | [RESIDENT_LOADER_MAP.md](../re/RESIDENT_LOADER_MAP.md) | N |
| ports of the timer handler `08AE:13EA` | unknown: the handler and its helpers `1477`, `14EC`, `157A`, `160B` are not decoded | [ABSOLUTE_CENSUS_GAP_AUDIT.md](../re/ABSOLUTE_CENSUS_GAP_AUDIT.md) | open |

Not in the notes: `3C0h` (attribute controller), `3C8h`/`3C9h` (VGA DAC), `3D4h`/`3DAh`
(CRT controller, retrace waits), `201h` (joystick), `388h` (AdLib), `22xh` (Sound Blaster).

## 3. Video

**Modes.** At start-up the resident code reads an adapter letter from `POOL.CFG` into
`DS:484C` and picks the mode (**C** `resident_video_init_4426.c`):

| Letter | Mode | Picture | Memory |
| --- | --- | --- | --- |
| `E` (45h) | `0Dh` EGA | 320x200, 16 colours, 4 planes | `A000`, 40 bytes per row per plane, 8,000 bytes per plane per page |
| `T` (54h) | `09h` Tandy | 320x200, 16 colours, packed nibbles | `B800`, four interleaved banks (the 8x8 font path writes `B800/BA00/BC00/BE00`, [RES_0709_GLYPH_01DF_CPU.md](../re/RES_0709_GLYPH_01DF_CPU.md)) |
| other | `04h` CGA | 320x200, 4 colours | `B800` |

The recorded DOS reference uses EGA: at the three hash-pinned native stops mode `0Dh`, page 0 shown and
drawn at `A000` (**N** [RESIDENT_VIDEO_INIT_4426.md](../re/RESIDENT_VIDEO_INIT_4426.md)).
The page segments are `A000 + (page << 9)`; only page 0 has been observed.

**How pixels are written in mode 0Dh** (all **C**):

- `0709:0000` resets the graphics controller registers 0..5 and sets Map Mask `0Fh`.
- The bitmap blitter `0464:1951` writes each row plane by plane: `OUT 3C4h,2`, then per plane
  `OUT 3C5h,<plane bit>` and a byte store to `A000` (write mode 0), ending with Map Mask `0Fh`.
- The rectangle fill `0709:00B7` sets write mode 2 and uses the bit mask for partial bytes.
- CPU reads of `A000` load the latches; the model (`pr_ega`) supports read modes 0 and 1,
  write modes 0, 1 and 2, the ALU functions and rotation, and is checked against DOSBox-X on
  6,000 random operations ([EGA_HW_MODEL.md](../re/EGA_HW_MODEL.md)). Which of these the game
  uses beyond the three routines above is not yet listed (**N**).
- The game draws its text with its own 8x8 font from `8X8D1.DAX`, not through the BIOS
  (**C** [`font_8x8d_201.c`](../../src/recovered/font_8x8d_201.c), [`resident_font_loader_017c.c`](../../src/recovered/resident_font_loader_017c.c)).

**Palette.** The BIOS mode set installs the standard 16-colour EGA palette. The game only
changes palette registers 0 and 8, to `00h` or `10h` (unit `0x3C6` entries 2 and 3, gated on
EGA), and writes no DAC (**C** `resident_palette_2a0d.c`; **N** no palette call between the
native first-view stops).

**What this decides for the interface.** The core has to keep an EGA model (four planes and
latches, `pr_ega`: 4 x 64 KiB) because the game's own code does planar, latched writes. The
backend should never see planes: the core converts the shown page to an indexed 320x200 frame
with the 16 EGA colours (entries 0..15 of a palette that enhanced art may extend to 256,
see [ASSET_SETS.md](ASSET_SETS.md)). Writes are byte-wide, so changed areas are multiples of 8 pixels
wide; `pr_bus.on_vram_write` already reports every `A000` write and can build the changed
areas. 320x200 on a 4:3 screen has pixels 1.2 times taller than wide (**A**: standard for
these modes).

## 4. Keyboard, timers and waiting

- **Keys.** Only BIOS `INT 16h`. A key is a word: scan code in AH, character in AL; extended
  keys have AL=0, and Crt `ReadKey` returns them in two calls (**C** the two Crt files). The
  game's key wrapper `0899:0059` handles three control keys itself: Ctrl+S (13h) toggles the
  sound state `DS:5372`, Ctrl+D (04h) toggles `DS:49F7`, Ctrl+C (03h) goes to the quit path
  (**C** [`resident_0899_readkey_0059_cpu.c`](../../src/recovered/resident_0899_readkey_0059_cpu.c)).
- **No keyboard interrupt hook** in the notes.
- **Waiting is always a polling loop, deep in a call chain.** Four kinds are known:
  1. `ReadKey` waits inside the BIOS for a key (`INT 16h` AH=00h);
  2. `KeyPressed` loops (AH=01h), for example the drain after every key in `0899:0059`;
  3. the driver delay `08AE:006C` reads the DOS clock in hundredths until a target is reached,
     with the original's minute truncation (**C** [`resident_08ae_delay_006c_cpu.c`](../../src/recovered/resident_08ae_delay_006c_cpu.c));
  4. Crt `Delay` (`0A40:029C`), a counted busy loop run per text glyph when text delay is on,
     calibrated at CRT start-up from the BIOS tick `0040:006C` (**C** [`resident_a40_delay_029c_cpu.c`](../../src/recovered/resident_a40_delay_029c_cpu.c);
     **N** [RES_0709_PRINTER_0768_CPU.md](../re/RES_0709_PRINTER_0768_CPU.md)). A faithful
     port spends the same iterations; a timed wait would be a declared deviation.

  A real chain: handler `00BA:16EC` → `0709:0768` → `0709:0BF5` → `0899:0059` → Crt
  `030F` → `INT 16h` ([RES_00BA_16EC_PORT_HARNESS.md](../re/RES_00BA_16EC_PORT_HARNESS.md)).
- **The timer interrupt** runs at about 236.7 Hz while the driver is active and chains to the
  old vector (`LJMP CS:[1378]` at `08AE:1468`, **N**). 5041 x 13 = 65,533, close to 65,536, so
  it probably calls the BIOS tick every 13th interrupt to keep the time of day (**A**:
  inference from the divisor, handler not decoded). It is the only code that runs
  asynchronously to the game.

## 5. Files

| File | Size | Access | Source | Mark |
| --- | ---: | --- | --- | --- |
| `POOL.CFG` | small text | read at start-up: adapter letter, game and save paths (`C:\POOLRAD\`) | [RESIDENT_VIDEO_INIT_4426.md](../re/RESIDENT_VIDEO_INIT_4426.md), oracle notes | N |
| `START.EXE` | 65,231 | the program; a C port still needs its initial data segment and constants | [RESIDENT_LOADER_MAP.md](../re/RESIDENT_LOADER_MAP.md) | A (for the port) |
| `GAME.OVR` | 206,105 | overlay code, read on demand by seek and read into heap paragraphs; constants and strings live in its code segments | [RESIDENT_LOADER_READ_BRANCH_02A1.md](../re/RESIDENT_LOADER_READ_BRANCH_02A1.md), `resident_loader_*.c` | C |
| 113 `*.DAX` | e.g. `GEO2.DAX` 2,572; each at most 1 MiB in our reader | read only: directory of 9-byte entries, then RLE blocks; open, seek, `BlockRead` | [`resident_dax_file_open.c`](../../src/recovered/resident_dax_file_open.c), [`src/formats/dax.c`](../../src/formats/dax.c), [docs/formats/README.md](../formats/README.md) | C |
| `ITEMS` | 2,050 | read only, item definition table | [FABLE_AUDIT.md](../FABLE_AUDIT.md) | N |
| `SAVGAM?.DAT` (slots A..J) | 13,137 fixed | read and write | [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md) | C (formats) |
| `CHRDAT<slot><n>.SAV` | 285 each, up to 8 per slot | read and write | [DOS_CHARACTER.md](../formats/DOS_CHARACTER.md) | C (formats) |
| `CHRDAT<slot><n>.ITM`, `.SPC` | multiples of 63 and 9 bytes; observed up to 189 and 36 | read and write; `.SPC` may be missing | DOS_CHARACTER.md | C (formats) |

The totals of the 113 archives were not measured in this worktree (no media here). One saved
game is at most about 13,137 + 8 x (285 + 189 + 36) = 17,217 bytes with the observed sidecar
sizes (**A**: larger `.ITM` files are possible).

## 6. Sound

The sound driver is resident segment `08AE`: an entry that, unless the sound state
`DS:5372 = 2`, installs the timer handler, fills two tables (`1742`, `17AE`) and restores the
vector (`017B`), plus a dispatch (`00DC`) called from 19 overlay sites
(**C** [`resident_08ae_entry_017b_cpu.c`](../../src/recovered/resident_08ae_entry_017b_cpu.c), [`resident_08ae_dispatch_00dc_cpu.c`](../../src/recovered/resident_08ae_dispatch_00dc_cpu.c)).
Its outputs are the PC speaker (`61h`) and the Tandy PSG (`C0h`); Ctrl+S switches the state.

**Open, and it matters for the interface:** the timer handler is not decoded, so it is not
known whether the speaker plays PIT channel 2 tones or is toggled from the 236.7 Hz handler
(1-bit sample output). Tone events cover the first case; the second needs samples. The
proposal therefore has tone events plus an optional sample path.

## 7. Memory and overlays

- The recovered C runs on one flat **1 MiB** image with real-mode wrap; every model refuses
  any other size (`PR_DOS16_RAM_SIZE`, `PR_BUS_RAM_SIZE`, **C** [`dos16.h`](../../src/recovered/dos16.h),
  [`memory_bus.h`](../../include/poolrad/recovered/memory_bus.h)). Native captures are 640 KiB.
- The EGA model adds 4 x 64 KiB planes (**C** [`ega_hw.h`](../../include/poolrad/recovered/ega_hw.h)).
- The Turbo Pascal heap (`HeapPtr` `DS:4404`, `HeapEnd` `DS:4408`) lives inside the program's
  memory; `GetMem`/`FreeMem` are modelled (**C** `system_getmem*`, [SYSTEM_GETMEM_023F.md](../re/SYSTEM_GETMEM_023F.md)).
- Overlays: the manager installs `INT 3Fh`; overlay code is read from `GAME.OVR` into heap
  paragraphs at segments known only at run time, and stubs are rewritten from `CD 3F` to `EA`
  (**N** [HYBRID_EXECUTOR_SCOPE.md](../HYBRID_EXECUTOR_SCOPE.md)). In a C build the code is
  linked in, so loading disappears, but the data that sits in overlay code segments still has
  to come from `GAME.OVR` (**A**).
- Host allocation in today's C, to remove before a core exists: the `malloc` fallback in
  [`resident_ecl_dax_block.c`](../../src/recovered/resident_ecl_dax_block.c) and the growing
  registry (`realloc`, `_Thread_local`) in [`pr_vm.c`](../../src/vm/pr_vm.c).

## 8. Randomness, clock and arithmetic

- One generator, Turbo Pascal `Random`: 32-bit `RandSeed` at `DS:4428`, step
  `seed * 08088405h + 1` (**C** [`system_seed_fullstate_120f.c`](../../src/recovered/system_seed_fullstate_120f.c),
  [`system_random_fullstate_11c0.c`](../../src/recovered/system_random_fullstate_11c0.c)).
- `Randomize` runs once at start-up and seeds from `INT 21h` AH=2Ch (**N**
  [RANDOM_GENERATOR.md](../re/RANDOM_GENERATOR.md)). So the platform needs only a wall clock in
  hundredths; a test backend fixes it to make runs repeat.
- No floating point: Turbo Pascal `Real` arithmetic is software, and the recovered C contains
  no `float` or `double` (checked with `grep` on `src/recovered` and `src/vm`).

## What this note does not establish

- The decoded share is partial: the timer handler, most Crt start-up code and many overlay
  paths are not translated, so "not in the notes" is not "never used".
- Tandy and CGA drawing paths were not traced; only the EGA route has native evidence.
- No file sizes were measured here except those already published in the notes.
