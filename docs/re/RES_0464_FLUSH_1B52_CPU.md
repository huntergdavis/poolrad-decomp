# Resident dirty-row display flush at `0464:1B52` (`RES_0464_1B52`)

Census row 748, `RES_IMAGE_06192` / `RES_0464_1B52`, identifies one uncredited resident whole-game display routine. `sheep-recall:chunk:356508` and [`SLOT_A_RES464_SECOND_FLUSH.md`](SLOT_A_RES464_SECOND_FLUSH.md) establish 18 relocation-backed original far call sites (`00BA:1CD9/1F9F/1FE0/2122/216C`, `U006C:35B5`, `U0075:006F/06CF/07DE/08E1`, `U009E:0F99`, `U03B4:00BE`, `U03B9:0034/07B5`, `U03BD:05F6`, and `U03C6:0AED/0BDC/0F4A`) and independent game ownership through the game's display mode selector `DS:4A1E`, off-screen bitmap object `DS:4A20`, and 168-row dirty-flag and horizontal-extent tables (`DS:4A28`, `DS:4AD0`, `DS:4C20`, `DS:4D70`) written by the tile and sprite compositors. Forwarding wrapper `OVL_03BD_05F3` carries an existing `-1` independent-body deduction and earns zero separate credit.

## Pinned Original Code and Runtime Closure

| Span | Location | Extent | Instructions | Return | SHA-256 |
| --- | --- | ---: | ---: | --- | --- |
| `START.EXE` | owner media | 65,231 B | — | — | `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd` |
| Expanded resident image | `rlm.unpack(START.EXE)` | 68,592 B | — | — | `a42a57e68d3f7815831821cc9365bb917befda45a58e958544451fc7a878df8e` |
| `RES_0464_1B52` | `0464:[1B52,1E5C)` / image `[06192,0649C)` | 778 B | 305 | `RETF` (`+1E5B`) | `7b5347e6e6af0127e2d089c495dcf0e67e8882338e2a792e44a318d82b2c228c` |
| `System.Move` (`0AF8:1685`) | `0AF8:[1685,16A8)` / image `[0C605,0C628)` | 35 B | 16 | `RETF 0Ah` | `1941e7e4eafb9300636ac7ff777605d8ea0b96654893d1198ca3d5f0bfd93972` |
| `System.FillChar` (`0AF8:16A8`) | `0AF8:[16A8,16BC)` / image `[0C628,0C63C)` | 20 B | 7 | `RETF 8` | `f1c5fade96970aa1dd1a9ffc2d876c7aea57bef8680d929d9f65d6c5190e17f7` |

`src/recovered/resident_0464_flush_1b52_cpu.c` is lifted onto the bus-aware `pr_vm` layer (`src/vm/pr_vm.c`) and composes the real bus-aware Borland `System` (`0x0AF8`) runtime procedures `Move` (`0AF8:1685` at `+1BBB`, `+1DA0`, `+1E19`) and `FillChar` (`0AF8:16A8` at `+1E31`, `+1E42`, `+1E53`) in `src/vm/pr_borland_rtl.c`. All memory, stack, string-copy, and I/O operations route through `pr_bus` (`memory_bus.c` + `ega_hw.c`), so EGA `A0000..AFFFF` accesses hit the 4-plane EGA hardware model (including Write Mode 1 32-bit latch transfers from `A200` to `A000`) with zero flat-RAM callee pairs. The `pr_vm` and `pr_borland_rtl` runtime modules carry zero separate game-function credit.

## Differential Original-Byte and EGA Device Proof

Registered checker `tools/overlay/res0464_flush_1b52_cpu_audit.py` (`CHECKER_ROWS = ("RES_0464_1B52",)`) compiles and binds all symbols without media under `--compile-only` and runs 25 whole-body Unicorn 2.1.4 (`UC_ARCH_X86, UC_MODE_16`) comparisons through outer `RETF` (`+1E5B`):

1. **Mode 0 (CGA, `DS:4A1E = 0`)**: all-clean 168-row control (`0` `Move` calls, destination buffers untouched) and separated dirty spans (`rows 0, 5..6, 42, 167` across non-aperture destination segments `DS:[4EC0+2*(row+8)]` and offsets `DS:[4AD0+2*row]+2` with distinct source bytes, `5` `Move` entry/return pairs, clean neighbor rows and flanking columns unchanged).
2. **Mode 1 (EGA planar + Write Mode 1 latch copy, `DS:4A1E = 1`)**:
   - All-clean 168-row control (`OUT 3C4<-2`, `3C5<-0F`, `3CE<-5`, `3CF<-1`, `3CF<-0`, `0` VRAM writes, `0` `Move` calls, pre-seeded EGA planes unchanged).
   - Separated dirty spans covering single-column (`row 16`, 4 interleaved bytes, 1-iteration `JBE` fall-through) and multi-column (`rows 56..57`, 12 interleaved bytes, `JBE` loop taken and not-taken across all four plane loops `+1C4D/+1C94/+1CDC/+1D25`, plus `row 103`, 8 bytes) with distinct per-plane source bytes different from pre-seeded `A200` and `A000` plane canaries (`4` `Move` entry/return pairs, distinct non-zero per-plane updates at both `A200` and `A000`, clean neighbor rows and columns unchanged).
   - Permuted live plane masks (`DS:25F6..25F9 = 4, 1, 8, 2`) proving dynamic Sequencer Map Mask routing through `A200` staging and `A200 -> A000` latch transfer.
3. **Mode 2 (Tandy, `DS:4A1E = 2`)**: all-clean 168-row control (`0` `Move` calls) and separated dirty spans (`rows 0, 18..19, 167` to `DS:[51E0+2*(row+8)]:DS:[4AD0+2*row]+4`, `4` `Move` entry/return pairs, clean neighbors unchanged).
4. **Other-mode skip (`DS:4A1E = 3` and `0xFF`)**: dirty rows pre-seeded, verifying `+1DBA JNE +1E25` skips all transfers (`0` `Move` calls, `0` EGA events) while still resetting all 168 rows via the three real `FillChar` calls.
5. **16 randomized multi-mode full-1MiB+EGA trials**.

Every case asserts exact equality across 13 16-bit CPU register fields, **unmasked raw 16-bit `FLAGS` (`0xFFFF`)**, every byte of ordinary 1 MiB RAM, zero backing-RAM writes inside `A0000..AFFFF`, all `4 x 64 KiB` EGA planes, 4 latches, Sequencer and Graphics Controller registers, ordered device effects (`OUT` + VRAM writes), runtime `Move`/`FillChar` entry and return sequences, and the runtime return state. Across all cases the checker reaches **305 / 305 original instruction starts** with zero exclusions. Scope excludes native DOS gameplay activation, overlapping stack/table aliasing, and mid-instruction intermediate FLAGS. No strict accounting credit is recorded in this commit.

## Writer reproduction

Run `python3 tools/overlay/write_vm_function.py RES_0464_1B52`. The measured
fixture set comprises nine directed cases, sixteen seeded trials and zero
matching retained entries. The Unicorn and C paths share the EGA device
implementation. Independent expected bytes in the directed cases check
plane selection, latch copies and clean neighbors.
