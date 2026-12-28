# Packet 12 — four DOS16 routines

Zero credit. Four pinned readable-C bodies with original-byte case fixtures and registration. No independent PR verdict, new unreachable instruction entry, or change to credit or accounting rows.

Initial assembly base: `df0c5f0655a9414060ea6bb2ab0b26c57b6cabea`. The checker pins `GAME.OVR` and `START.EXE` before checking the body hashes. Original game media and private listings are not included.

## Bodies

| Routine | Media span | File offset | Bytes / instructions | SHA-256 | Readable C / source packet |
| --- | --- | --- | --- | --- | --- |
| `OVL_006C_382D` | GAME.OVR (unit 006Ch): [382Dh,3F31h) | 01D1ACh | 1796 / 713 | `87f89a1d0b62e058a67e5a264747a4495b51801f8d3e16eecaf95e81c4f8973d` | [overlay_u6c_handler_382d_dos16.c](../../src/game/party/run_active_character_icon_editor.c) / `packet-8` |
| `RES_0464_1484` | START.EXE (0464h): [1484h,1509h) | 005CC4h | 133 / 54 | `4f836924c0aff281cbe052049608847347095686294ada955e435357e552fc88` | [resident_0464_1484_dos16.c](../../src/game/display/reverse_bits_in_unsigned_byte.c) / `packet-7d` |
| `RES_00BA_1073` | START.EXE (00BAh): [1073h,10ADh) | 001E13h | 58 / 27 | `189b8c5536f60fd2c20e4c087348c50648140cce18d772087470e3ec1f11bd4c` | [resident_00ba_1073_dos16.c](../../src/game/display/format_unsigned_word_as_decimal_string.c) / `packet-7d` |
| `RES_00BA_16EC` | START.EXE (00BAh): [16ECh,17E3h) | 00248Ch | 247 / 116 | `c8507a56b6044087a23b724d368ac78558bae1ce5fb42f6eace1d29985feb929` | [resident_00ba_16ec_dos16.c](../../src/game/display/show_character_message_window.c) / `packet-7d` |

## Who wrote and read the C

| Routine | C author | Readings counted (UTC; spans inclusive) |
| --- | --- | --- |
| `OVL_006C_382D` | Gemini Helium | `claude-opus-5-5` / `a2-k006C382D-1` 2026-12-25T16:25:53Z +382Dh–+3B87h (356 instructions); 2/2 plants; `claude-opus-5-5` / `a2-k006C382D-2` 2026-12-25T16:50:35Z +3B89h–+3F30h (357 instructions); 2/2 plants; `claude-opus-5-6` / `b-k006C382D-1` 2026-12-25T15:14:18Z +382Dh–+3B87h (356 instructions); 2/2 plants; `claude-opus-5-6` / `b-k006C382D-2` 2026-12-25T15:21:06Z +3B89h–+3F30h (357 instructions); 2/2 plants |
| `RES_0464_1484` | Gemini Helium | `claude-opus-5-5` / `a-7d1` 2026-12-25T19:44:30Z +1484h–+1506h (54 instructions); 2/2 plants; `claude-opus-5-6` / `b-7d1` 2026-12-25T19:18:41Z +1484h–+1506h (54 instructions); 2/2 plants |
| `RES_00BA_1073` | Gemini Helium | `claude-opus-5-5` / `a-7d1` 2026-12-25T19:44:30Z +1073h–+10AAh (27 instructions); 2/2 plants; `claude-opus-5-6` / `b-7d1` 2026-12-25T19:18:41Z +1073h–+10AAh (27 instructions); 2/2 plants |
| `RES_00BA_16EC` | Gemini Helium | `claude-opus-5-5` / `a-7d1` 2026-12-25T19:44:30Z +16ECh–+17E0h (116 instructions); 2/2 plants; `claude-opus-5-6` / `b-7d1` 2026-12-25T19:18:41Z +16ECh–+17E0h (116 instructions); 2/2 plants |

These are static C readings, not independent PR verdicts. The split reports together cover each body’s listed instruction starts.

## Identity or name

The VP ruling on `identity-72/PROPOSAL.md` (`RULING-IDENTITY-72.md`, 2026-12-25) is the source of the identity/name split. Factor (a) is dependence on documented game state; factor (c) is a change enacted by the body or through a call. These rows record evidence, not credit decisions.

| Routine | Ruling | Verified caller edge and body evidence |
| --- | --- | --- |
| `OVL_006C_382D` | With identity (a, c): icon editor | `OVL_006A_1C59 +1CEEh` calls stub `0078:002F`; `OVL_006C_056C +1E95h` calls `382Dh` in the same segment. `+3867h LES DI,[5D92h]` loads the active-character far pointer, defined in [U6F_0482_PICTURE_BUILD.md](U6F_0482_PICTURE_BUILD.md). It reads the party-slot byte `ES:[DI+BFh]` at `+388Fh`, saves AL at `SS:[BP−7]`, sets the slot to `0Ch` at `+389Ah`, calls picture builder stub `007C:002F` at `+38A3h`, and restores the saved AL to the slot at `+38AEh`. [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv) defines `C+BFh`; the `OVL_006F_0482` row of [U_MIXED_HELIUM_5_IDENTITIES.md](U_MIXED_HELIUM_5_IDENTITIES.md) records its use in the picture builder. The editor also saves `C+BDh`, `C+BEh`, and `C+C0h` into frame bytes at `+38B6h/+38BBh`, `+38C1h/+38C6h`, and `+38CCh/+38D1h`. It reloads the slot at `+38D7h` and passes it to the `+35BEh` picture call at `+38E5h`. In state 4, AL=`4Ch` falls through `+3B44h JNE` to the byte store of 2 at `+3B49h`; AL=`53h` falls through `+3B5Bh JNE` to the byte store of 1 at `+3B60h`. Both write `ES:[DI+C0h]` of the active character and call the picture builder. The `OVL_006F_0482` row cited above describes the use of `C+C0h` to select the picture-name suffix. |
| `RES_0464_1484` | Name only: reverse bits of byte | The two near caller sites `RES_0464_15C7 +17ABh/+183Dh` call `1484h`; neither is an independent state factor. The body reads `SS:[BP+6]`, reverses the bits via masks and shifts, and loads the local result into AL at `+1500h`. It touches no DS cell. [NEAR_ONLY_GAME_SEGMENT_IDENTITY.md](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md) records factor 2 as failed. |
| `RES_00BA_1073` | Name only: format a word as text | `OVL_001C_0A09 +0A38h` and `OVL_001E_00BF +00FEh` both far-call `00BA:1073`. It reads the word at `SS:[BP+6]` into AX at `+107Ah`, calls SYSTEM `1366h` at `+108Eh` using the frame buffer at `SS:BP−100h`, then loads the caller’s destination into ES:DI from `SS:[BP+8]` at `+1099h` and passes it and the frame string to SYSTEM `0B25h` at `+10A2h`. No DS cell and no character record. |
| `RES_00BA_16EC` | With identity (a): character message window | `OVL_0038_0058 +0082h` and `OVL_001E_00BF +0217h` both far-call `00BA:16EC`. `+1707h` compares the saved-game mode byte `DS:49F3` with 5; `+170Ch JNE +1757h` selects the other layout when it is not 5. [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md) defines the mode byte at save offset `3207h`; [RES_00BA_16EC_CLOSURE_IDENTITY.md](RES_00BA_16EC_CLOSURE_IDENTITY.md) records the independent identity ground. `+1757h` tests `DS:6DDA` and `+175Ch JE +1765h` takes the zero path, storing `11h` at `SS:[BP−101h]` and drawing the box at `+177Bh`; the nonzero path writes `12h` at `+175Eh` and jumps over the box. [RES_00BA_16EC_CPU.md](RES_00BA_16EC_CPU.md) records this local behavior; no meaning of `DS:6DDA` is assumed for identity. `+17CEh` tests the byte at `SS:[BP+6]`; `+17D2h JE +17DDh` skips waiting and clearing when it is zero. |

### Direct 16EC body versus bounded composition

The new DOS16 handler gives the shared checker a direct readable C body for `00BA:[16ECh,17E3h)`, including the frame, branch senses, call boundaries and `RETF 0Ch`; it does not replace the older CPU-composition API in the tree. The direct check gives both sides the same synthetic call replies and compares state at the calls and return. It does not execute the string-copy, printer, box, or delay implementations as a composed display path. The older [bounded CPU composition](RES_00BA_16EC_CPU.md) executes callees inside its declared model, with separate limits and guards. Its 255-byte synthetic message reaches the printer’s `LIMIT` at `0709:070Eh`; the original’s unbounded byte-index loop does not terminate on that message. The finite-prefix comparison in the older evidence and the direct body’s stubbed checks do not establish equal unbounded termination.

## Checks

| Routine | Fixture | Stored cases | Instruction starts reached by returning cases | Refused call sites | Cross-compiler runs | Conditional directions not observed |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_006C_382D` | [OVL_006C_382D.json](../../tests/recovered/dos16_cases/OVL_006C_382D.json) | 215 | 713 | 50 | GCC -O0 and Clang -O2 PASS | None |
| `RES_0464_1484` | [RES_0464_1484.json](../../tests/recovered/dos16_cases/RES_0464_1484.json) | 19 | 54 | 0 | GCC -O0 and Clang -O2 PASS | None |
| `RES_00BA_1073` | [RES_00BA_1073.json](../../tests/recovered/dos16_cases/RES_00BA_1073.json) | 7 | 27 | 2 | GCC -O0 and Clang -O2 PASS | None |
| `RES_00BA_16EC` | [RES_00BA_16EC.json](../../tests/recovered/dos16_cases/RES_00BA_16EC.json) | 25 | 116 | 10 | GCC -O0 and Clang -O2 PASS | None |

266 stored cases, 910 reached instruction starts in returning cases, and 62 decoded call sites with refusal cases. The checker compares registers, whole FLAGS and RAM at the stated boundaries, along with the outside-call sequence. This is not a per-access trace or a gameplay run.

`OVL_006C_382D` cases 172–209 are returning coverage witnesses derived from the layout of case 155. They use synthetic keys and, where needed, cancel and exit replies from the prompt stub; they are not observations of live input handling. Two additional cases deliberately supply otherwise out-of-range frame states via that stub. Case 210 supplies 6 at `SS:[BP−8]`, so the state-5 `JE` at `+3BB1h` falls through to `+3BB3h`. Case 211 supplies current state 5 and previous state 4 at `SS:[BP−1Ah]`, so the `JE` at `+3D03h` after the compare with 3 falls through to `+3D05h`. Both then jump to `+3E27h` and ultimately return. These are explicit synthetic guard tests rather than valid gameplay transitions. The earlier proof ordinals are unchanged. Refusal cases are separate from returning coverage.

### Memory access observations

The width observer counts differences in whole-case access sets. The order observer compares access sets in each interval between outside boundaries, but its `differ` field counts distinct cases with at least one differing interval. `order-count.jsonl` reruns the same observer and counts both cases and intervals. Neither observer compares read counts. The observed differences were omitted C reads, not write-set or boundary-state differences. The full aggregates are in `packet-12/per/w-<routine>`, `packet-12/per/o-<routine>`, and `packet-12/order-count.jsonl`; `trace.jsonl` gives examples.

| Routine | Returning cases | Whole-case sets differing | Cases with a differing interval | Intervals differing |
| --- | ---: | ---: | ---: | ---: |
| `OVL_006C_382D` | 42 | 0 | 0 | 0 |
| `RES_0464_1484` | 19 | 19 | 19 | 19 |
| `RES_00BA_1073` | 3 | 0 | 0 | 0 |
| `RES_00BA_16EC` | 8 | 0 | 2 | 2 |

- `RES_0464_1484`: the C accumulates into its local `rev` while preserving the frame writes. The original reads and updates `SS:[BP−2]` at `+14A3h/+14B2h/+14BEh/+14CAh/+14D9h/+14E8h/+14F7h`, loads AL from it at `+14FAh`, stores AL into `SS:[BP−1]` at `+14FDh`, and reads that byte back into AL at `+1500h`. The frame bytes in the traced case are linear `E7FFCh/E7FFDh`.
- `RES_00BA_16EC`: on the zero-`DS:6DDA` route, `+1765h` stores `11h` at `SS:[BP−101h]`. The C pushes its just-stored local value before calling the box; the original instead reads the frame byte into AL at `+176Dh` before the push. Both read the frame byte after the box call (original `+1783h`) and on the later paths, so the missing read appears in the interval sets but not in the whole-case sets.

The evaluation-order scan flagged the nested `dec8` and `inc8` expressions at C L408 and L421 of `OVL_006C_382D`. These helpers update FLAGS, not ES or DI used by the outer store. The observations are inspection sites, not differential failures; GCC and Clang agreed for all stored cases.

## Mutation settlement

The sweeps and equivalence reports used `src/recovered/dos16.h` blob `8ac3a90ebe48706339a7333c6c032a82a57acc61`, not main’s `ba89f21c89bdf01b6d32fb5a577ed58118d01340`. Main adds BL, relocated-segment, indirect-far and true-near call helpers, nonreturning CALL/JMP, port/interrupt events (including next-IP checks for returning events), and near/interrupt returns. The four C files and original listings use none of these forms: no IN, OUT, INT, near return, or nonreturning call. Exact mutation replays and full-state checks ran with the current checker and header.

Each sweep is counted once per mutation number, excluding the baseline. `same-code` is matching normalized optimized output and data directives in the supplied equivalence model; `flags-safe` is a flag-lifetime check; `claim-read` records a matched reader reason. `case` means the unchanged C passes and that exact mutation fails a stored case under main’s checker. `endless` denotes a prior instrumented result reporting repeated state before an outside call, not equivalence. `layout` applies only to the named placements and remains open outside them. An undefined change is open, not an equivalence or case result.

The `same-code` grounds use the `equiv.py` model with GCC 15.2.0, `-std=gnu11 -w -O2 -fno-ivopts -fno-tree-vectorize -fno-tree-slp-vectorize -S -DDOS16_SHIFT_AF=0 -fdump-tree-optimized=<dump>`. It force-inlines helpers, makes RAM operations opaque on a separate token (RAM does not alias the CPU struct), and compares normalized optimized SSA and emitted non-label data directives. The outside-call and return states expose the arithmetic flags. These are not comparisons of plain production assembly.

## Sweep totals

| Routine | Mutations | Detected by original sweep | Did not compile | Survived | Original CPU limit IDs | Changes left |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_006C_382D` | 702 | 492 | 17 | 180 | n107, n123, n147, n176, n197, n216, n237, n361, n494, n510, n574, n575, n603 | 193 |
| `RES_0464_1484` | 31 | 28 | 0 | 3 | — | 3 |
| `RES_00BA_1073` | 36 | 36 | 0 | 0 | — | 0 |
| `RES_00BA_16EC` | 143 | 138 | 5 | 0 | — | 0 |

912 mutations: 694 detected by the original sweeps, 22 did not compile, 183 survived and 13 reached a CPU limit. 196 grounded changes in the stated scope: 145 case, 20 claim-read, 31 same-code. 0 undefined changes outside that total.

`OVL_006C_382D` used separate A and B proof pools (15 A cases in the final A pool, 19 B cases). Each receipt’s ordinal is interpreted in its own pool before mapping to a stored case. The earlier A run had 14 cases. The later `proof-20261226l.log` ended `RESULT PASS` and detects n202 and n216; those exact changes were replayed against main’s checker on stored cases 149 and 151. The `cl-l12` reader claim grounds n575. Neither n216 nor n575 is settled by `auto.jsonl`, which says `survived`. `RES_00BA_1073` and `RES_00BA_16EC` had no survived or CPU-limit changes.

Prior proof attempts that recorded a time limit (not a positive proof): `OVL_006C_382D` n125, n202, n585, n701.

## Exact grounds

C line numbers refer to the pinned bodies. The blind claim packs are `cl-p8` (17/17 plants) and `cl-l12` (3/3, read by `claude-opus-5-6`). Claims are grounded separately from the full C readings.

### OVL_006C_382D

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 11/L37 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:2; mine case 2`) |
| 15/L41 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:3; mine case 4`) |
| 25/L55 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:4; mine case 2`) |
| 106/L254 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:5; mine case 2`) |
| 107/L255 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 108/L256 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:6; mine case 2`) |
| 109/L257 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:7; mine case 2`) |
| 110/L259 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:8; mine case 2`) |
| 111/L260 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:9; mine case 2`) |
| 112/L261 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:10; mine case 2`) |
| 113/L263 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:11; mine case 2`) |
| 114/L265 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:12; mine case 2`) |
| 115/L266 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:13; mine case 2`) |
| 116/L267 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:14; mine case 2`) |
| 117/L270 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:15; mine case 3`) |
| 119/L272 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:16; mine case 3`) |
| 120/L273 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:17; mine case 3`) |
| 121/L275 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:18; mine case 3`) |
| 122/L276 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:19; mine case 3`) |
| 123/L277 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 124/L279 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:20; mine case 3`) |
| 125/L281 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:21; mine case 3`) |
| 126/L282 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:22; mine case 3`) |
| 127/L283 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:23; mine case 3`) |
| 134/L302 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:24; mine case 4`) |
| 140/L316 | const+1 | case | Stored case 144: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:25; mine case 11`) |
| 142/L318 | const+1 | case | Stored case 144: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:26; mine case 11`) |
| 146/L324 | const+1 | case | Stored case 145: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:27; mine case 12`) |
| 147/L325 | const+1 | case | Stored case 145: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 148/L326 | const+1 | case | Stored case 145: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:28; mine case 12`) |
| 159/L349 | const+1 | case | Stored case 144: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:29; mine case 11`) |
| 176/L379 | const+1 | case | Stored case 90: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 188/L401, 192/L414, 212/L493, 214/L496, 217/L510, 219/L513, 222/L524, 226/L534, 235/L553, 292/L665, 296/L673, 298/L677 | const+1 | same-code | Matching optimized code and data directives. (`equiv/8c.jsonl`) |
| 189/L402 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:30; mine case 4`) |
| 190/L405 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:31; mine case 4`) |
| 191/L407 | const+1 | case | Stored case 146: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:32; mine case 5`) |
| 193/L415 | const+1 | case | Stored case 147: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:33; mine case 6`) |
| 194/L423 | const+1 | case | Stored case 147: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:34; mine case 6`) |
| 195/L427 | const+1 | case | Stored case 148: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:35; mine case 7`) |
| 196/L428 | const+1 | case | Stored case 148: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:36; mine case 7`) |
| 197/L431 | const+1 | case | Stored case 148: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 198/L437 | const+1 | case | Stored case 148: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:37; mine case 7`) |
| 199/L441 | const+1 | case | Stored case 149: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:38; mine case 8`) |
| 200/L442 | const+1 | case | Stored case 149: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:39; mine case 8`) |
| 201/L443 | const+1 | case | Stored case 150: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:40; mine case 9`) |
| 202/L444 | const+1 | case | Stored case 149: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226l.log:2; mine case 8`) |
| 203/L444 | const+1 | case | Stored case 150: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:42; mine case 9`) |
| 204/L450 | const+1 | case | Stored case 149: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:43; mine case 8`) |
| 210/L486 | const+1 | claim-read | C 486: 487 overwrites AND flags and 489 drops bit 0; the last shift carry comes from bit 3 (`cl-p8`) |
| 215/L497 | const+1 | case | Stored case 144: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:44; mine case 11`) |
| 216/L502 | const+1 | case | Stored case 151: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226l.log:3; mine case 15`) |
| 220/L514 | const+1 | case | Stored case 145: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:45; mine case 12`) |
| 227/L535 | const+1 | claim-read | C 535: Only E and F change the intermediate compare. E reaches ADD in copy_rec_c1 before observation; for F, 46h-45h=01h and 46h-0=46h have identical six FLAGS (both results have odd parity). (`cl-p8`) |
| 229/L537 | const+1 | case | Stored case 152: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:46; mine case 13`) |
| 231/L538 | const+1 | case | Stored case 152: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:47; mine case 13`) |
| 232/L542 | const+1 | case | Stored case 152: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:48; mine case 13`) |
| 233/L550 | const+1 | claim-read | C 550: 553 or 556 overwrites FLAGS for state 2; 561 does for all other states (`cl-p8`) |
| 236/L554 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:49; mine case 4`) |
| 237/L555 | const+1 | case | Stored case 165: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 238/L555 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:50; mine case 4`) |
| 239/L555 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:51; mine case 4`) |
| 240/L556 | const+1 | case | Stored case 153: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:52; mine case 14`) |
| 241/L557 | const+1 | case | Stored case 154: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:53; mine case 10`) |
| 242/L558 | const+1 | case | Stored case 154: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:54; mine case 10`) |
| 243/L558 | const+1 | case | Stored case 154: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:55; mine case 10`) |
| 244/L558 | const+1 | case | Stored case 154: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:56; mine case 10`) |
| 263/L601 | const+1 | case | Stored case 155: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:57; mine case 1`) |
| 311/L715 | const+1 | case | Stored case 155: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:58; mine case 1`) |
| 312/L727 | const+1 | case | Stored case 155: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:59; mine case 1`) |
| 333/L261 | invert | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:60; mine case 2`) |
| 335/L277 | invert | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:61; mine case 3`) |
| 354/L402 | invert | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:62; mine case 4`) |
| 355/L407 | invert | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:63; mine case 4`) |
| 356/L415 | invert | case | Stored case 147: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:64; mine case 6`) |
| 357/L420 | invert | case | Stored case 147: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:65; mine case 6`) |
| 358/L428 | invert | case | Stored case 148: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:66; mine case 7`) |
| 359/L442 | invert | case | Stored case 149: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:67; mine case 8`) |
| 360/L444 | invert | case | Stored case 149: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:68; mine case 8`) |
| 361/L494 | invert | case | Stored case 151: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 367/L538 | invert | case | Stored case 152: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:69; mine case 13`) |
| 369/L554 | invert | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:70; mine case 4`) |
| 370/L557 | invert | case | Stored case 154: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:71; mine case 10`) |
| 446/L153 | remove | claim-read | C 153: 149 already loaded ES:DI; 151 writes a disjoint fixed local (`cl-p8`) |
| 451/L162 | remove | case | Stored case 156: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:74; mine-b case 1`) |
| 454/L166 | remove | claim-read | C 166: 162 already loaded ES:DI after the potentially aliasing write at 160; BP-4 cannot overwrite the pointer (`cl-p8`) |
| 457/L170 | remove | claim-read | C 170: 166 already loaded ES:DI; BP-5 cannot overwrite the pointer (`cl-p8`) |
| 460/L174 | remove | claim-read | C 174: 170 already loaded ES:DI; BP-6 cannot overwrite the pointer (`cl-p8`) |
| 490/L248 | remove | claim-read | C 248: on P the preceding 665 equality compare has identical FLAGS, otherwise 254 overwrites them (`cl-p8`) |
| 492/L254 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:75; mine-b case 3`) |
| 493/L256 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:76; mine-b case 3`) |
| 494/L257 | remove | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 495/L258 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:77; mine-b case 3`) |
| 496/L259 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:78; mine-b case 3`) |
| 497/L259 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:79; mine-b case 3`) |
| 498/L260 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:80; mine-b case 3`) |
| 499/L260 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:81; mine-b case 3`) |
| 500/L263 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:82; mine-b case 3`) |
| 501/L264 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:83; mine-b case 3`) |
| 502/L265 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:84; mine-b case 3`) |
| 503/L265 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:85; mine-b case 3`) |
| 504/L266 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:86; mine-b case 3`) |
| 505/L266 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:87; mine-b case 3`) |
| 506/L270 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:88; mine-b case 4`) |
| 507/L272 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:89; mine-b case 4`) |
| 508/L273 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:90; mine-b case 4`) |
| 509/L274 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:91; mine-b case 4`) |
| 510/L275 | remove | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 511/L275 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:92; mine-b case 4`) |
| 512/L276 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:93; mine-b case 4`) |
| 513/L276 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:94; mine-b case 4`) |
| 514/L279 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:95; mine-b case 4`) |
| 515/L280 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:96; mine-b case 4`) |
| 516/L281 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:97; mine-b case 4`) |
| 517/L281 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:98; mine-b case 4`) |
| 518/L282 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:99; mine-b case 4`) |
| 519/L282 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:100; mine-b case 4`) |
| 523/L300 | remove | case | Stored case 159: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:101; mine-b case 5`) |
| 524/L301 | remove | case | Stored case 159: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:102; mine-b case 5`) |
| 525/L302 | remove | case | Stored case 159: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:103; mine-b case 5`) |
| 528/L312 | remove | claim-read | C 312: on W the preceding 673 equality compare has identical FLAGS; otherwise 316 overwrites them (`cl-p8`) |
| 530/L316 | remove | case | Stored case 160: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:104; mine-b case 7`) |
| 531/L318, 563/L401, 567/L414, 592/L461, 609/L483, 613/L487, 618/L493, 619/L496, 626/L504, 630/L510, 631/L513, 633/L516, 638/L524, 642/L534, 647/L550, 649/L553, 689/L665, 691/L673, 692/L677 | remove | same-code | Matching optimized code and data directives. (`equiv/8c.jsonl`) |
| 534/L324 | remove | case | Stored case 161: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:105; mine-b case 8`) |
| 535/L326 | remove | case | Stored case 161: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:106; mine-b case 8`) |
| 544/L356 | remove | claim-read | C 356: on L the preceding 677 equality compare has identical FLAGS; otherwise 365 overwrites them (`cl-p8`) |
| 562/L400 | remove | case | Stored case 162: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:107; mine-b case 10`) |
| 564/L403 | remove | case | Stored case 162: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:108; mine-b case 10`) |
| 565/L405 | remove | claim-read | C 405: the preceding equal compare gives the same FLAGS for v=0 and the same CF for v>0 through DEC (`cl-p8`) |
| 566/L406 | remove | claim-read | C 406: 403 already fetched the pointer; no write intervenes before 406 (`cl-p8`) |
| 568/L416 | remove | case | Stored case 163: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:109; mine-b case 11`) |
| 569/L418 | remove | case | Stored case 163: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:110; mine-b case 11`) |
| 570/L419 | remove | claim-read | C 419: 416 already fetched the pointer; no write intervenes before 419 (`cl-p8`) |
| 571/L427 | remove | case | Stored case 164: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:111; mine-b case 12`) |
| 572/L429 | remove | case | Stored case 164: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:112; mine-b case 12`) |
| 573/L430 | remove | case | Stored case 164: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:113; mine-b case 12`) |
| 574/L431 | remove | case | Stored case 148: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 575/L432 | remove | claim-read | lines 429-431 leave in DI and ES exactly the two words just stored at BP-23h/BP-21h (+3C1D, +3C20); the 4 bytes are distinct, so no overlap (DS:5D92 in the frame included) can alter them before the reload; LES sets no FLAGS (`cl-l12`) |
| 576/L433 | remove | case | Stored case 164: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:114; mine-b case 12`) |
| 577/L434 | remove | case | Stored case 164: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:115; mine-b case 12`) |
| 578/L435 | remove | case | Stored case 164: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:116; mine-b case 12`) |
| 579/L436 | remove | case | Stored case 164: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:117; mine-b case 12`) |
| 580/L437 | remove | case | Stored case 164: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:118; mine-b case 12`) |
| 581/L441 | remove | case | Stored case 165: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:119; mine-b case 13`) |
| 582/L445 | remove | case | Stored case 165: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:120; mine-b case 13`) |
| 583/L446 | remove | case | Stored case 165: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:121; mine-b case 13`) |
| 584/L447 | remove | case | Stored case 165: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:122; mine-b case 13`) |
| 585/L448 | remove | case | Stored case 165: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:123; mine-b case 13`) |
| 586/L449 | remove | case | Stored case 165: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:124; mine-b case 13`) |
| 587/L450 | remove | case | Stored case 165: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:125; mine-b case 13`) |
| 589/L458 | remove | claim-read | C 458: AX on entry to 455 is at most 0F after remainder or mask; 461 overwrites FLAGS (`cl-p8`) |
| 598/L467 | remove | claim-read | C 467: packed sum at 464 is at most FF; 469 overwrites FLAGS (`cl-p8`) |
| 603/L476 | remove | case | Stored case 140: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 621/L499 | remove | claim-read | C 499: 489 leaves AH=0 and subsequent operations through 499 change only AL or FLAGS (`cl-p8`) |
| 635/L518 | remove | case | Stored case 166: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:126; mine-b case 14`) |
| 643/L540 | remove | case | Stored case 167: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:127; mine-b case 15`) |
| 644/L541 | remove | case | Stored case 167: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:128; mine-b case 15`) |
| 645/L542 | remove | case | Stored case 167: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:129; mine-b case 15`) |
| 648/L552 | remove | case | Stored case 162: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:130; mine-b case 10`) |
| 650/L556 | remove | case | Stored case 168: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:131; mine-b case 16`) |
| 656/L574 | remove | case | Stored case 169: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:132; mine-b case 17`) |
| 659/L578 | remove | case | Stored case 170: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:133; mine-b case 18`) |
| 700/L725 | remove | case | Stored case 171: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:134; mine-b case 19`) |
| 701/L726 | remove | case | Stored case 171: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:135; mine-b case 19`) |
| 702/L727 | remove | case | Stored case 171: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226g.log:136; mine-b case 19`) |

### RES_0464_1484

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 1/L10 | const+1 | claim-read | SP is not read, and nothing is pushed or called, before line 33 (+1503) sets SP = BP; line 10 sets no FLAGS in the C; the frame writes use BP (`cl-l12`) |
| 18/L10 | remove | claim-read | same as n 1: line 33 (+1503) overwrites SP before any use (`cl-l12`) |
| 20/L21 | remove | claim-read | rounds 4-7 always follow and line 25 sets CX (last value 7, +14F2); the shifts use the local `shift`, not CX; no outside call in between (`cl-l12`) |

## Not verified

No live gameplay, hardware display timing, unbounded callee execution, or independent PR review. The original sweeps and equivalence reports were reused, not rerun wholesale. Calls use the fixtures’ synthetic callbacks, not an assertion that every outside callee is integrated.
