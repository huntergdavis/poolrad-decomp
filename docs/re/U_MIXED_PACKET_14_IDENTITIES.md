# Packet 14 — five DOS16 routines

Zero credit. Five pinned readable-C bodies with original-byte fixtures and registration. One VP-authorized and proved never-run entry is included; no other such entry, independent PR verdict, credit, or accounting change.

Initial assembly base: `da72887925b41b18517858f7bf8bf2cea5afad84`. The checker pins `GAME.OVR` and `START.EXE` before checking the body hashes. Original game media and private listings are not included.

## Bodies

| Routine | Media span | File offset | Bytes / instructions | SHA-256 | Readable C / source packet |
| --- | --- | --- | --- | --- | --- |
| `OVL_007D_0000` | GAME.OVR (unit 007Dh): [0000h,02F2h) | 023DCCh | 754 / 248 | `89f3ee9874752acb304c19bc51e0359391d2b19259524c3d51001b51bf4119b1` | [overlay_u7d_handler_0000_dos16.c](../../src/game/spells/count_down_party_effect_durations_in_chunks.c) / `packet-7b` |
| `OVL_0036_002D` | GAME.OVR (unit 0036h): [002Dh,0615h) | 00E600h | 1512 / 585 | `40b03b3e58d58f9679f7123763f28f02e792bec8bf000ce1cb8cf855e264e533` | [overlay_u36_handler_002d_dos16.c](../../src/game/platform/initialize_startup_windows_and_assets.c) / `rrfreeze/t7d` |
| `OVL_006C_209F` | GAME.OVR (unit 006Ch): [209Fh,28EEh) | 01BA1Eh | 2127 / 801 | `6dd18749a88c3d38eff7129e32f294f04b0aa40f691a6899cea68d1df04866d3` | [overlay_u6c_handler_209f_dos16.c](../../src/game/party/run_active_character_stat_editor.c) / `rrfreeze/t8` |
| `RES_00BA_1A29` | START.EXE (00BAh): [1A29h,1FEBh) | 0027C9h | 1474 / 547 | `e693972d9170a8a9915b97dd335141aa43aa7a7ef9ab3d9171196890c9be91e2` | [resident_00ba_1a29_dos16.c](../../src/game/display/trace_and_animate_sprite_flight_path.c) / `packet-8` |
| `OVL_006C_29AE` | GAME.OVR (unit 006Ch): [29AEh,304Fh) | 01C32Dh | 1697 / 624 | `d3ca03cc2ae15c6c5c043e4bdf08c7122b48ac0f6c4186b15ff66e62bf441d59` | [overlay_u6c_handler_29ae_dos16.c](../../src/game/party/train_eligible_active_character_classes.c) / `rrfreeze/t7d` |

## Who wrote and read the C

| Routine | C author | Readings counted (UTC; spans inclusive) |
| --- | --- | --- |
| `OVL_007D_0000` | Gemini Helium | `claude-opus-5-5` / `a-i11` 2026-12-24T22:30:10Z +0000h–+02EFh (248 instructions); 1/1 plants, pinned C; `claude-opus-5-6` / `b-i11` 2026-12-24T22:36:51Z +0000h–+02EFh (248 instructions); 2/2 plants, pinned C |
| `OVL_0036_002D` | Gemini Helium | `claude-opus-5-5` / `a-7d4` 2026-12-25T19:59:12Z +002Dh–+0614h (585 instructions); 2/2 plants, older C, before the repair; `claude-opus-5-6` / `b-7d4` 2026-12-25T19:34:55Z +002Dh–+0614h (585 instructions); 2/2 plants, older C, before the repair; `Reviewer Sol` / `rdc-002D` 2026-12-26T03:51:59Z +002Dh–+0614h (585 instructions), whole repaired C; `repair reader` / `rdd-002D` 2026-12-26T03:50:35Z +002Dh–+0614h (585 instructions), whole repaired C |
| `OVL_006C_209F` | Gemini Helium | `claude-opus-5-5` / `a-k006C209F-1` 2026-12-25T14:52:28Z +209Fh–+24A9h (403 instructions); 2/2 plants, older C, before the repair; `claude-opus-5-5` / `a-k006C209F-2` 2026-12-25T15:56:26Z +24ACh–+28EDh (398 instructions); 2/2 plants, older C, before the repair; `claude-opus-5-6` / `b2-k006C209F-1` 2026-12-25T16:51:04Z +209Fh–+24A9h (403 instructions); 2/2 plants, older C, before the repair; `claude-opus-5-6` / `b2-k006C209F-2` 2026-12-25T17:01:16Z +24ACh–+28EDh (398 instructions); 2/2 plants, older C, before the repair; `repair reader` / `rda-209F` 2026-12-26T03:41:46Z +2859h–+28ADh (27 instructions), repair range only; `repair reader` / `rdb-209F` 2026-12-26T03:34:18Z +2859h–+28ADh (27 instructions), repair range only |
| `RES_00BA_1A29` | Gemini Helium | `claude-opus-5-5` / `a3-n00BA1A29-1` 2026-12-25T18:12:13Z +1A29h–+1CEDh (273 instructions); 2/2 plants, pinned C; `claude-opus-5-5` / `a-n00BA1A29-2` 2026-12-25T17:57:11Z +1CEEh–+1FE8h (274 instructions); 2/2 plants, pinned C; `claude-opus-5-6` / `b-n00BA1A29-1` 2026-12-25T17:08:22Z +1A29h–+1CEDh (273 instructions); 2/2 plants, pinned C; `claude-opus-5-6` / `b-n00BA1A29-2` 2026-12-25T17:44:09Z +1CEEh–+1FE8h (274 instructions); 2/2 plants, pinned C |
| `OVL_006C_29AE` | Gemini Helium | `claude-opus-5-5` / `a-7d6` 2026-12-25T23:17:53Z +29AEh–+304Eh (624 instructions); 2/2 plants, older C, before the repair; `claude-opus-5-6` / `b-7d6` 2026-12-25T23:02:18Z +29AEh–+304Eh (624 instructions); 2/2 plants, older C, before the repair; `repair reader` / `rda-29AE` 2026-12-26T03:40:23Z +2ED2h–+2F50h (44 instructions), repair range only; `repair reader` / `rdb-29AE` 2026-12-26T03:33:58Z +2ED2h–+2F50h (44 instructions), repair range only |

These are static C readings, not independent PR verdicts. The split reports together cover each body’s listed instruction starts.

## Identity or name

The applicable VP approvals are `RULING-IDENTITY-72.md` for `identity-72/PROPOSAL.md` and `RULING-7B-IDENTITIES.md` for `PACKET-7B-IDENTITIES-2-5.md`. Factor (a) is dependence on documented game state; factor (c) is a change enacted by the body or through a call. These rows record evidence, not credit decisions.

| Routine | Ruling | Verified caller and documented state |
| --- | --- | --- |
| `OVL_007D_0000` | With identity (packet 7b): counts effects down | `OVL_007D_03D5 +0471h` near-calls `+0000h`. `+00ADh/+00B0h` take the party head from `DS:5D96h/5D98h`, defined by [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md). `+00E5h/+00E9h` read the character's [effect list](EFFECT_LIST_NODE.md) at `C+7Fh/81h`. `+01A9h` compares the zero-extended amount in AX with the node word at `ES:[DI+1]`; `+01ADh JAE +01DAh` skips the subtraction path when the amount reaches or exceeds the word. On the other path, `+01B7h` subtracts AX from that word. `+01CAh/+01CEh` load the node's next pointer at `+5h/+7h`. The list document defines the structure; the countdown role comes from this body's subtraction. |
| `OVL_0036_002D` | With (c): startup initialization | The program body `0000:00F6` far-calls loader stub `003E:0025` at image `+00FDh`. [GAMEPLAY_PATH.md](GAMEPLAY_PATH.md) maps it to unit `36h` entry 1, the `+082Dh` alias of `+002Dh`. `+003Dh` stores AX into `DS:49D2h`, the window-0 pointer offset ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)); `+03BAh/+03BDh` clear the active-character far pointer `DS:5D92h/5D94h` with AX=0 from `+03B8h`, and `+03D0h` writes byte 1 to the initial ECL file cell `DS:5376h` (same two documents). |
| `OVL_006C_209F` | With (c): modify character | `OVL_006C_0161 +037Ch` near-calls `+209Fh`. `+21B8h` compares the unsigned selected row with 6; `+21BCh JB +21C1h` enters the six-slot path. `+21C7h/+21CAh` load and sign-extend the saved row, `+21CBh/+21CEh` load the current record pointer from the frame and offset DI by it, and `+21D0h` decrements `ES:[DI+10h]`. [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv) describes the ability display bytes at `C+10h` and following; no broader equivalence under pointer aliasing is claimed. |
| `RES_00BA_1A29` | With (a): flight drawing | `OVL_0038_1CAD +1D2Ch/+1DFEh` and `OVL_005E_3389 +3507h` far-call `00BA:1A29`. `+1B12h/+1B24h` load the map far pointer `DS:6716h/6718h`; `+1B16h/+1B28h` read its origin bytes `+2h/+3h`. At `+1B21h/+1B33h` the origin values in DX are subtracted from the respective coordinates in AX. [U3C6_REBUILD_03A0.md](U3C6_REBUILD_03A0.md) defines the pointer and its origin fields. |
| `OVL_006C_29AE` | With (a, c): training | `OVL_006C_0161 +038Eh` near-calls `+29AEh`. `+29B5h` loads the active-character pointer from `DS:5D92h`; `+29B9h` compares its byte `C+10Ch` with 0 and `+29BFh JE +29E2h` takes the training arm on zero. The identity rests on the documented level-display slots starting at `C+96h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)): `+2EF3h` reads and compares the indexed byte with 0, `+2EF9h JLE +2F4Ch` skips nonpositive values, and on the eligible path `+2F18h` increments the byte in the record. |

## Checks

| Routine | Fixture | Stored cases | Instruction starts reached by returning cases | Refused call sites | Cross-compiler runs | Never-run starts proved | Conditional directions not observed |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `OVL_007D_0000` | [OVL_007D_0000.json](../../tests/recovered/dos16_cases/OVL_007D_0000.json) | 79 | 248 | 2 | GCC -O0 and Clang -O2 PASS | 0 | None |
| `OVL_0036_002D` | [OVL_0036_002D.json](../../tests/recovered/dos16_cases/OVL_0036_002D.json) | 60 | 585 | 55 | GCC -O0 and Clang -O2 PASS | 0 | 0223 taken |
| `OVL_006C_209F` | [OVL_006C_209F.json](../../tests/recovered/dos16_cases/OVL_006C_209F.json) | 146 | 801 | 27 | GCC -O0 and Clang -O2 PASS | 0 | 2194 taken, 21A8 taken, 22AA taken, 22D1 taken, 2448 taken, 247C taken, 253B taken, 25BD taken, 25CD taken, 25D8 taken, 2600 taken, 2828 taken |
| `RES_00BA_1A29` | [RES_00BA_1A29.json](../../tests/recovered/dos16_cases/RES_00BA_1A29.json) | 104 | 547 | 25 | GCC -O0 and Clang -O2 PASS | 0 | None |
| `OVL_006C_29AE` | [OVL_006C_29AE.json](../../tests/recovered/dos16_cases/OVL_006C_29AE.json) | 150 | 623 | 34 | GCC -O0 and Clang -O2 PASS | 1 | 2C8C taken |

539 stored cases, 2804 reached instruction starts in returning cases, and 143 decoded call sites with refusal cases. The checker compares registers, whole FLAGS and RAM at the stated boundaries, along with the outside-call sequence. This is not a per-access trace or a gameplay run.

### Repairs and coverage boundaries

`OVL_006C_209F` cases 144–146 append three independently supplied returning witnesses from `ind-OVL_006C_209F.f1.json` (ordinals 2, 8, and 9). Main’s checker verified each comparison before admission. They add 5, 51, and 16 previously unreached instruction starts, respectively, with no change to the earlier mutation or refusal ordinals. Twelve taken directions occur only in stopped fixtures, not returning fixtures. Each witness below reaches the indicated edge and later refuses outside call 100; these edges are reached, not proved unreachable. The paired C fixtures also passed boundary-state parity.

| Taken edge in `OVL_006C_209F` | Stopped case |
| --- | ---: |
| `+2194h JBE +219Ah` | 3 |
| `+21A8h JNE +21AEh` | 41 |
| `+22AAh JB +22D3h` | 54 |
| `+22D1h JAE +22F2h` | 52 |
| `+2448h JAE +2469h` | 47 |
| `+247Ch JAE +2491h` | 48 |
| `+253Bh JBE +2550h` | 36 |
| `+25BDh JBE +2635h` | 18 |
| `+25CDh JBE +2609h` | 53 |
| `+25D8h JLE +2609h` | 25 |
| `+2600h JBE +2609h` | 13 |
| `+2828h JAE +283Dh` | 49 |

The full readings of `OVL_006C_29AE` and `OVL_006C_209F` preceded their repair. Comparing the canonical versions line by line shows that 29AE changed only in its class-level pass at `+2ED2h..+2F50h` (44 instructions), and 209F only in its restore block at `+2859h..+28ADh` (27 instructions); the latter repair reloads `SS:[BP−0Ah]` after the `+2875h` byte store and before `+2879h` compares the index with 5. The two later readers of each row read only its stated repair range. For `OVL_0036_002D`, both later readers read the whole repaired body. The comparison accounts for the documented plants and the abbreviated author comments in blind copies; these are not additional product-source defects. `rda-002D` and `rdb-002D` read a prior repair and are not counted as final-source readings. The two `RES_00BA_1A29` reading pairs count `a3-n00BA1A29-1`, not the earlier `a-n00BA1A29-1`.

- `OVL_0036_002D`: the unsigned byte is zero-extended into AX, extended through DX:AX, divided by 4 at `+01A8h`, and moved from DX to AX by the exchange at `+01AAh`. Its remainder can only be 0 through 3. The equality tests at `+01ABh`, `+01D2h`, and `+01F9h` have ruled out 0, 1, and 2 before `+0220h` compares AX with 3. Thus `+0223h JNE +0245h` is not taken; no never-run instruction entry is requested for this branch.
- `OVL_006C_29AE`: the returning cases do not take `+2C8Ch JL +2CA7h`. `+2C86h` compares the signed high word `SS:[BP−3]` with zero; `+2C8Ah JG +2C94h` takes a positive high word before that `JL`. The unobserved `JL` would require a negative high word at this point; the zero path instead tests the low word. This is a fixture limit, not an unreachability claim about the `JL`.
- Separately, the VP authorized exactly one named never-run instruction: `OVL_006C_29AE +2CDAh` (`EB 2C`, `JMP +2D08h`). `+2CD7h` jumps to `+304Bh`, not into it, and the earlier `+2CBEh JNE` goes to `+2CDCh`. Main's unchanged proof script succeeded for the pinned image from the routine entry, unit-named candidates, and outside references. The exception excludes exactly that start from the returning-coverage requirement, not a range. The proof remains subject to the script's documented pinned-image/control-flow limits.

### Memory access observations

The width observer compares whole-case access sets. The order observer compares sets within intervals between outside boundaries; its `differ` field counts cases with at least one differing interval. The independent interval tally is in `order-count.jsonl`, with full per-row summaries in `per/w-*` and `per/o-*`. `trace.jsonl` holds examples, not the complete count. The observers do not compare read counts or substitute for boundary-state parity.

| Routine | Returning cases | Whole-case sets differing | Cases with a differing interval | Intervals differing |
| --- | ---: | ---: | ---: | ---: |
| `OVL_007D_0000` | 77 | 0 | 0 | 0 |
| `OVL_0036_002D` | 4 | 0 | 0 | 0 |
| `OVL_006C_209F` | 56 | 0 | 0 | 0 |
| `RES_00BA_1A29` | 78 | 0 | 0 | 0 |
| `OVL_006C_29AE` | 106 | 56 | 57 | 87 |

No write-set differences were reported. On 29AE, both extra and omitted C reads were measured. One trace example of a missing read is the original comparison of `SS:[BP−13h]` against 7 at `+2C7Dh`; another is the byte comparison of `SS:[BP−19h]` with 0 at `+2F89h`. An example of an extra C read is of bytes in `SS:[BP−9]`, a word the original writes at `+2C2Ch`. These are trace examples, not an explanation for every read or every iteration.


The evaluation-order scan reports inspection sites in the packet bodies; those static matches are not failed comparisons. The complete production, GCC and Clang case receipts remain separate.

## Mutation settlement

The sweeps and equivalence reports used `src/recovered/dos16.h` blob `8ac3a90ebe48706339a7333c6c032a82a57acc61`, not main’s `ba89f21c89bdf01b6d32fb5a577ed58118d01340`. Main adds BL, relocated-segment, indirect-far and true-near call helpers, nonreturning CALL/JMP, port/interrupt events (including next-IP checks for returning events), and near/interrupt returns. The five C files and original listings use none of these forms: no IN, OUT, INT, near return, or nonreturning call. Exact mutation replays and full-state checks ran with the current checker and header.

Each sweep is counted once per mutation number, excluding the baseline. `same-code` is matching normalized optimized output and data directives in the supplied equivalence model; `flags-safe` is a flag-lifetime check; `claim-read` records a matched reader reason. `case` means the unchanged C passes and that exact mutation fails a stored case under main’s checker. `endless` denotes a prior instrumented result reporting repeated state before an outside call, not equivalence. `layout` applies only to the named placements and remains open outside them. An undefined change is open, not an equivalence or case result.

The `same-code` grounds use the `equiv.py` model with GCC 15.2.0, `-std=gnu11 -w -O2 -fno-ivopts -fno-tree-vectorize -fno-tree-slp-vectorize -S -DDOS16_SHIFT_AF=0 -fdump-tree-optimized=<dump>`. It force-inlines helpers, makes RAM operations opaque on a separate token (RAM does not alias the CPU struct), and compares normalized optimized SSA and emitted non-label data directives. The outside-call and return states expose the arithmetic flags. These are not comparisons of plain production assembly.

## Sweep totals

| Routine | Mutations | Detected by original sweep | Did not compile | Survived | Original CPU limit IDs | Changes left |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_007D_0000` | 309 | 168 | 13 | 69 | n1, n2, n5, n11, n19, n37, n45, n50, n51, n52, n53, n54, n55, n58, n71, n88, n93, n100, n104, n110, n111, n112, n121, n123, n124, n132, n146, n148, n159, n182, n184, n185, n186, n190, n193, n194, n195, n196, n200, n201, n203, n213, n225, n239, n240, n256, n273, n274, n275, n283, n284, n292, n293, n294, n297, n298, n301, n303, n305 | 128 |
| `OVL_0036_002D` | 644 | 600 | 12 | 23 | n85, n87, n128, n130, n164, n166, n459, n470, n487 | 32 |
| `OVL_006C_209F` | 552 | 443 | 12 | 92 | n168, n384, n385, n477, n513 | 97 |
| `RES_00BA_1A29` | 525 | 444 | 14 | 67 | — | 67 |
| `OVL_006C_29AE` | 664 | 510 | 15 | 132 | n105, n407, n408, n544, n591, n644, n648 | 139 |

2,694 mutations: 2,165 detected by the original sweeps, 66 did not compile, 383 survived and 80 reached a CPU limit. 463 grounded changes in the stated scope: 88 case, 198 claim-read, 1 coordinator-read, 65 endless, 31 flags-safe, 6 layout, 74 same-code. 0 undefined changes outside that total. Open off the stated placements: `OVL_006C_209F` n543, `RES_00BA_1A29` n233, `RES_00BA_1A29` n302, `RES_00BA_1A29` n334, `RES_00BA_1A29` n380, `RES_00BA_1A29` n499.

Both row sections of `proof-20261226p.log` ended `RESULT PASS`. The five H14 changes were replayed exactly on main’s checker: 209F n335 and n390 on case 129, n413 on case 134; 29AE n578 on case 134 and n587 on case 135. The six 007D search replays use actual mismatches under main’s checker, not the earlier CPU limit itself.

## Exact grounds

C line numbers refer to the pinned bodies. The repaired/late claim packs are `cl-rra` (18/18 plants), `cl-rrb` (16/16), `cl-1a29` (13/13), and `cl-l14` (3/3). The 007D claims identify their legacy scored reading receipts. Claims are grounded separately from the full C readings.

### OVL_007D_0000

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 1/L10, 2/L11, 5/L18, 11/L24, 19/L77, 37/L114, 50/L161, 51/L163, 52/L167, 53/L169, 54/L171, 55/L179, 58/L207, 71/L241, 88/L284, 93/L322, 100/L332, 104/L351, 110/L364, 111/L367, 112/L372 | const+1 | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 27/L94, 28/L95, 46/L142, 105/L354 | const+1 | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 33/L105 | const+1 | claim-read | inc8 (109) keeps CF, but cmp8 at 113 sets all six FLAGS; no call between (`b2-c23/score.json`) |
| 36/L113 | const+1 | claim-read | cmp8 at 127 (break) or cmp16 at 121 sets all FLAGS (`b2-c23/score.json`) |
| 43/L128 | const+1 | claim-read | line 343 tests only == 0; the value is not in a register (`b2-c23/score.json`) |
| 45/L135 | const+1 | case | Stored case 53: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 49/L149 | const+1 | case | Stored case 68: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:118; mine case 1`) |
| 59/L216 | const+1 | case | Stored case 69: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:119; mine case 2`) |
| 60/L218 | const+1 | case | Stored case 69: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:120; mine case 2`) |
| 61/L219 | const+1 | claim-read | flag 0: inc8 at 370 keeps CF, then or16 at 367 sets all; else or16 at 162; no call between (`b2-c23/score.json`) |
| 72/L244 | const+1 | claim-read | break: or16 at 322; else cmp16 at 251 (`b2-c23/score.json`) |
| 75/L260 | const+1 | case | Stored case 69: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:121; mine case 2`) |
| 76/L261 | const+1 | claim-read | 0: or16 at 183 or later; else cmp16 at 270, before the call (`b2-c23/score.json`) |
| 94/L324 | const+1 | case | Stored case 70: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:122; mine case 4`) |
| 95/L325 | const+1 | claim-read | or16 at 322 follows on both branches (`b2-c23/score.json`) |
| 96/L326 | const+1 | case | Stored case 71: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:123; mine case 5`) |
| 99/L330 | const+1 | case | Stored case 70: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:124; mine case 4`) |
| 106/L355 | const+1 | case | Stored case 72: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:125; mine case 8`) |
| 113/L377 | const+1 | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 114/L378 | const+1 | case | Stored case 72: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:126; mine case 8`) |
| 121/L114, 124/L163, 146/L351, 148/L367 | invert | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 123/L143 | invert | case | Stored case 5: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 128/L193 | invert | case | Stored case 70: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:127; mine case 4`) |
| 132/L241 | invert | case | Stored case 46: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 143/L326 | invert | case | Stored case 70: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:128; mine case 4`) |
| 159/L76, 182/L134, 184/L136, 186/L138, 193/L151, 195/L154, 196/L161, 200/L171, 201/L172, 203/L180, 213/L208, 225/L231, 239/L263, 240/L264, 256/L284, 273/L313, 274/L314, 275/L315, 283/L332, 284/L333, 292/L363, 293/L364, 294/L365, 297/L372, 298/L373, 301/L379, 303/L382, 305/L391 | remove | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 174/L105, 176/L113, 178/L118, 219/L224, 247/L273, 251/L278, 302/L381 | remove | same-code | Matching optimized code and data directives. (`equiv/all3.jsonl`) |
| 180/L121 | remove | claim-read | cmp8 at 127 (break) or at 105 and 113 (next round) sets all (`b2-c23/score.json`) |
| 185/L137 | remove | case | Stored case 69: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 187/L142, 287/L354, 300/L377 | remove | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 189/L147 | remove | case | Stored case 73: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:129; mine case 12`) |
| 190/L148, 194/L153 | remove | case | Stored case 5: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 191/L149 | remove | case | Stored case 68: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:130; mine case 1`) |
| 199/L168 | remove | case | Stored case 74: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:131; mine case 14`) |
| 204/L186 | remove | case | Stored case 70: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:132; mine case 4`) |
| 205/L187 | remove | claim-read | DX is still the seg just stored at 180/208 (BP-11h, last word written); 183 changes only AX (`b2-c23/score.json`) |
| 206/L189 | remove | claim-read | cmp16 at 192 or 199 sets all (`b2-c23/score.json`) |
| 207/L192 | remove | claim-read | break: or16 at 241; else cmp16 at 199 (`b2-c23/score.json`) |
| 209/L198 | remove | claim-read | no write between 188 and 198: same word (`b2-c23/score.json`) |
| 210/L199 | remove | claim-read | cmp16 at 202 or or16 at 183 sets all (`b2-c23/score.json`) |
| 211/L202 | remove | claim-read | or16 at 241 (break) or 183 (next round) sets all (`b2-c23/score.json`) |
| 212/L207 | remove | claim-read | same load as 197, no write between: AX DX ES DI equal (`b2-c23/score.json`) |
| 214/L215 | remove | case | Stored case 69: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:133; mine case 2`) |
| 215/L216 | remove | case | Stored case 75: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:134; mine case 17`) |
| 216/L217 | remove | case | Stored case 72: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261225g.log:135; mine case 8`) |
| 217/L219 | remove | claim-read | as n 61: or16 at 367 or 162 sets all (`b2-c23/score.json`) |
| 218/L223 | remove | claim-read | AL is the same byte since 215, no write between (`b2-c23/score.json`) |
| 220/L225 | remove | claim-read | DI = AX since 217, AX not changed (`b2-c23/score.json`) |
| 224/L230 | remove | case | Stored case 76: unchanged C passed and the exact mutation failed. (`b2-c23/made.jsonl:19; mine case 19`) |
| 226/L232 | remove | case | Stored case 77: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226a.log:30; mine case 20`) |
| 232/L244 | remove | claim-read | or16 at 322 or cmp16 at 251 sets all (`b2-c23/score.json`) |
| 235/L251 | remove | claim-read | cmp16 at 254 or 261 sets all (`b2-c23/score.json`) |
| 236/L254 | remove | claim-read | cmp16 at 261 sets all (`b2-c23/score.json`) |
| 238/L261 | remove | claim-read | or16 at 183 or cmp16 at 270 sets all (`b2-c23/score.json`) |
| 243/L268 | remove | claim-read | ES:DI loaded from the same local at 259, no write between (`b2-c23/score.json`) |
| 244/L269 | remove | claim-read | same word read at 260, no write between (`b2-c23/score.json`) |
| 246/L272 | remove | claim-read | AL is the same byte since 266, no write between (`b2-c23/score.json`) |
| 248/L274 | remove | claim-read | ES:DI loaded at 268, no write between (`b2-c23/score.json`) |
| 260/L288 | remove | claim-read | ES:DI from 284; the store to BP-17h..-14h and the pushes below BP-1Ch do not touch BP-1Bh..-18h (`b2-c23/score.json`) |
| 268/L302 | remove | claim-read | cmp16 at 305 or or16 at 183 sets all, no call between (`b2-c23/score.json`) |
| 270/L305 | remove | claim-read | or16 at 183 sets all, no call between (`b2-c23/score.json`) |
| 271/L310 | remove | claim-read | same is true only when AX/DX equal the head field; ES:DI = outer from 298; no write between (`b2-c23/score.json`) |
| 277/L323 | remove | case | Stored case 71: unchanged C passed and the exact mutation failed. (`b2-c23/made.jsonl:21; mine case 21`) |
| 278/L325 | remove | claim-read | or16 at 322 sets all (`b2-c23/score.json`) |
| 282/L330 | remove | case | Stored case 78: unchanged C passed and the exact mutation failed. (`cl-fin-b/made.jsonl:13; mine case 26`) |
| 299/L376 | remove | case | Stored case 79: unchanged C passed and the exact mutation failed. (`cl-fin-b/made.jsonl:14; mine case 27`) |

### OVL_0036_002D

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 75/L133 | const+1 | claim-read | 133: IDIV remainder is 0–3 for byte y; the fifth element is never accessed. (`cl-rrb`) |
| 80/L134 | const+1 | same-code | Matching optimized code and data directives. (`equiv/rr1.jsonl`) |
| 85/L141, 87/L145, 128/L168, 130/L172, 164/L197, 166/L201 | const+1 | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 309/L326 | const+1 | case | Stored case 33: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:1; mine case 1`) |
| 410/L41, 412/L43, 461/L160, 559/L284, 568/L293, 583/L318 | remove | same-code | Matching optimized code and data directives. (`equiv/rr1.jsonl`) |
| 446/L123 | remove | claim-read | 123: 4EC0+2*y and its high byte cannot touch 465C for any byte y. (`cl-rrb`) |
| 447/L124 | remove | claim-read | 124: the unchanged y gives the identical doubled index at 125 and 138 on all rounds. (`cl-rrb`) |
| 449/L127 | remove | claim-read | 127: 5050+2*y and its high byte cannot touch 465C. (`cl-rrb`) |
| 454/L135 | remove | claim-read | 135: DI already equals 2*y at 124; 125 cannot alias the counter. (`cl-rrb`) |
| 457/L141 | remove | claim-read | 141: 51E0+2*y and its high byte cannot touch 465C; skipping the write cannot change it either. (`cl-rrb`) |
| 459/L145, 470/L172, 487/L201 | remove | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 463/L163 | remove | claim-read | 163: 6AFB+5*i cannot touch 465C. (`cl-rrb`) |
| 464/L164 | remove | claim-read | 164: the unchanged i gives the same index; no counter alias. (`cl-rrb`) |
| 465/L165 | remove | claim-read | 165: SI already equals i from L160; the byte written at L161 (6AFB+5*i) cannot touch 465C for any byte i, so L163 reads the same i. Reason corrected after the PR review. (`cl-rrb`) |
| 468/L168 | remove | claim-read | 168: neither word at 6AFC/6AFE+5*i can touch 465C. (`cl-rrb`) |
| 480/L188 | remove | case | Stored case 34: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:2; mine case 2`) |
| 482/L194 | remove | claim-read | 194: the word at 6AAE+4*i cannot touch 465C. (`cl-rrb`) |
| 483/L195 | remove | claim-read | 195: same i and same index at 190, with no counter alias. (`cl-rrb`) |
| 485/L197 | remove | claim-read | 197: the word at 6AB0+4*i cannot touch the counter. (`cl-rrb`) |
| 528/L246 | remove | coordinator-read | L246: AX is 0 since the XOR at L184 (+0353h, directly after the outside call) and no line up to L245 writes AX; the last FLAGS come from cmp8(3,3) at L198 on leaving the loop, the same six bits as XOR of AX with itself; no outside call in between. The input of cl-rrb (AX=1234h from call 24) is overwritten at L184; Helium tried it in four layouts, no difference (`coordinator`) |

### OVL_006C_209F

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 23/L119, 41/L191, 166/L453, 168/L457, 173/L465, 178/L473, 183/L481, 187/L498 | const+1 | same-code | Matching optimized code and data directives. (`equiv/rr2.jsonl`) |
| 24/L120 | const+1 | case | Stored case 122: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:4; mine case 1`) |
| 40/L190 | const+1 | case | Stored case 123: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:5; mine case 2`) |
| 42/L192 | const+1 | case | Stored case 124: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:6; mine case 3`) |
| 44/L195 | const+1 | claim-read | 195: decision uses b98 directly; comparison flags are overwritten by table arithmetic on either route. (`cl-rrb`) |
| 45/L196 | const+1 | case | Stored case 124: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:7; mine case 4`) |
| 46/L197 | const+1 | case | Stored case 124: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:8; mine case 5`) |
| 62/L274 | const+1 | case | Stored case 125: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:9; mine case 6`) |
| 63/L275 | const+1 | case | Stored case 125: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:10; mine case 7`) |
| 70/L288 | const+1 | claim-read | 288: stat itself selects the branch; zero goes to the s16 comparison, others to the stat-1 comparison. (`cl-rrb`) |
| 72/L293, 76/L298, 86/L310, 90/L315, 114/L354, 117/L359, 126/L371, 129/L376 | const+1 | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 82/L304 | const+1 | claim-read | 304: with b2=1 the skipped store would write back exactly the byte just read; LES changes neither FLAGS nor pointer state relative to 301. (`cl-rrb`) |
| 100/L326 | const+1 | claim-read | 326: valid stat 5 runs the helper; other valid stats bypass 326. The only invalid left stat is FF via alias from row 0; CMP FF,5 and CMP FF,6 set identical six FLAGS. (`cl-rrb`) |
| 112/L349 | const+1 | claim-read | 349: stat itself selects the branch; zero goes through table arithmetic, others to the stat-1 comparison. (`cl-rrb`) |
| 122/L365 | const+1 | claim-read | 365: only b2=1 changes path; store writes back the same byte, and LES reloads the unchanged pointer. (`cl-rrb`) |
| 138/L387 | const+1 | case | Stored case 126: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:11; mine case 8`) |
| 171/L462 | const+1 | case | Stored case 127: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:12; mine case 9`) |
| 210/L542 | const+1 | case | Stored case 128: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:13; mine case 10`) |
| 335/L101 | remove | case | Stored case 129: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226p.log:2; mine case 21`) |
| 339/L105 | remove | claim-read | 105: no writes between 101 and 105; AX/DX changes cannot affect LES. (`cl-rrb`) |
| 346/L117 | remove | case | Stored case 130: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:15; mine case 11`) |
| 347/L119, 424/L288, 499/L453, 501/L457, 504/L465, 507/L473, 510/L481 | remove | same-code | Matching optimized code and data directives. (`equiv/rr2.jsonl`) |
| 348/L121 | remove | claim-read | 121: same far pointer as 117, with no writes before the reload. (`cl-rrb`) |
| 351/L129 | remove | claim-read | 129: DL overwritten by floor load or clamp path; intervening address and branch do not use DL. (`cl-rrb`) |
| 352/L132 | remove | claim-read | 132: floor load or clamp reload overwrites AL before a call. (`cl-rrb`) |
| 353/L133 | remove | claim-read | 133: C branch uses values directly; floor or clamp arithmetic overwrites all resulting flags. (`cl-rrb`) |
| 355/L138 | remove | case | Stored case 131: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:16; mine case 12`) |
| 356/L139 | remove | claim-read | 139: only reads and register changes since previous cur load; recomputed address is identical. (`cl-rrb`) |
| 360/L145 | remove | claim-read | 145: the class/subclass and table cannot change between the reads. DX high byte and CL already came from first load; subsequent DL assignment and address computation replace the remaining effects. (`cl-rrb`) |
| 362/L147 | remove | case | Stored case 132: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:17; mine case 13`) |
| 364/L155 | remove | claim-read | 155: DL is overwritten with floor or repeated min before any observer. (`cl-rrb`) |
| 365/L158 | remove | claim-read | 158: AL overwritten by floor or repeated class calculation. (`cl-rrb`) |
| 366/L159 | remove | claim-read | 159: C uses values for the decision; all paths replace FLAGS with later address/table arithmetic. (`cl-rrb`) |
| 369/L165 | remove | claim-read | 165: no intervening RAM writes, including when race table and record overlap. (`cl-rrb`) |
| 373/L171 | remove | claim-read | 171: repeated class byte is unchanged, CL already set; DL and address calculation replace the remaining effects. (`cl-rrb`) |
| 380/L189 | remove | claim-read | 189: unchanged pointer/index and cached offset; any new AX/DI/FLAGS effects replaced on both cap-test routes before a call. (`cl-rrb`) |
| 381/L190 | remove | claim-read | 190: unchanged memory and identical offset; existing cur is the same. (`cl-rrb`) |
| 382/L191, 426/L293, 428/L298, 434/L310, 436/L315, 450/L354, 452/L359, 458/L371, 460/L376 | remove | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 383/L193 | remove | claim-read | 193: stat is 0 on the right-stat-0 path, so 189 already sets DI to base; no intervening write. (`cl-rrb`) |
| 384/L195 | remove | claim-read | line 195 FLAGS only; both branches reach load_class_sub_tbl, whose shl16 (CL=4) sets all six FLAGS before any outside call or return; b98 test uses the C value (`cl-l14`) |
| 385/L198 | remove | claim-read | AL=cap is not read (cmp uses the C variable); next AX write is set_al+cbw in load_class_sub_tbl (called at line 209 on both paths) before any outside call (`cl-l14`) |
| 387/L201 | remove | claim-read | 201: C uses values directly; carry through optional INC is overwritten by the later address/table arithmetic. (`cl-rrb`) |
| 388/L203 | remove | claim-read | 203: same pointer as 199, no intervening RAM write. (`cl-rrb`) |
| 390/L209 | remove | case | Stored case 129: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226p.log:3; mine case 21`) |
| 397/L224 | remove | claim-read | 224: no intervening write can change max; CL already set, and DL assignment/address computation replace other effects. (`cl-rrb`) |
| 398/L225 | remove | claim-read | 225: the first comparison already set DL to the same max at 218; intervening class reload, comparisons and address calculation do not modify DL. (`cl-rrb`) |
| 405/L244 | remove | case | Stored case 133: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:19; mine case 14`) |
| 407/L246 | remove | claim-read | 246: 244 already loaded the post-write pointer; only an AL load intervenes. (`cl-rrb`) |
| 413/L264 | remove | case | Stored case 134: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226p.log:4; mine case 22`) |
| 415/L266 | remove | claim-read | 266: 264 already loaded the post-write pointer; only an AL load intervenes. (`cl-rrb`) |
| 417/L274 | remove | claim-read | 274: row >=6 gives CF=0, same as preceding key comparison; DEC overwrites the other FLAGS. Lower rows execute address ADD. (`cl-rrb`) |
| 420/L281 | remove | claim-read | 281: rec_stat_addr reloads AL after LOC_STAT store before any observer. (`cl-rrb`) |
| 423/L287 | remove | case | Stored case 135: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:21; mine case 15`) |
| 432/L305 | remove | claim-read | 305: 301 already loaded that pointer; no write or call intervenes. (`cl-rrb`) |
| 433/L306 | remove | case | Stored case 136: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:22; mine case 16`) |
| 440/L326 | remove | case | Stored case 135: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:23; mine case 17`) |
| 441/L335 | remove | claim-read | 335: row >=6 gives CF=0, same as the successful key comparison; INC overwrites other FLAGS. Lower rows execute address ADD. (`cl-rrb`) |
| 444/L342 | remove | claim-read | 342: rec_stat_addr reloads AL from LOC_STAT before any observer. (`cl-rrb`) |
| 447/L348 | remove | case | Stored case 126: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:24; mine case 18`) |
| 448/L349 | remove | claim-read | 349: zero goes through table arithmetic, others to next comparison; C decision uses stat, not FLAGS. (`cl-rrb`) |
| 456/L366 | remove | claim-read | 366: same pointer from 362, no write or call intervenes. (`cl-rrb`) |
| 457/L367 | remove | case | Stored case 137: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:25; mine case 19`) |
| 464/L387 | remove | claim-read | 387: valid stat 5 runs the helper, replacing FLAGS; other valid stats bypass 387. The only invalid right stat is 6 (alias of +10 store on row 5), and CMP 6,4 and CMP 6,5 set identical six FLAGS. (`cl-rrb`) |
| 470/L402 | remove | claim-read | 402: 398 already set AL to i; the intervening CBW, DI assignment and DL load leave AL intact on every round. (`cl-rrb`) |
| 471/L403 | remove | claim-read | 403: 399 already sign-extended the same AL; neither intervening DI nor DL operation changes AX. (`cl-rrb`) |
| 477/L412 | remove | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 482/L419 | remove | case | Stored case 138: unchanged C passed and the exact mutation failed. (`cl-rrb/made.jsonl:26; mine case 20`) |
| 513/L498 | remove | claim-read | line 498 FLAGS only; key==45h -> restore_originals, whose add16 (line 405) sets all FLAGS before the first outside call; else `cmp8(key,0)` overwrites them (`cl-l14`) |
| 543/L573 | remove | layout | overlap/layout-near.py: the only write between the loads of DS:5D92h (L571, L573) is the frame byte of L572; differs only if the frame overlaps DS:5D92h, excluded by the pinned layout (DS 0C7Ch, SS 14F2h); open outside (`layout ruling / overlap/layout-209f.csv`) |

### RES_00BA_1A29

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 54/L154 | const+1 | claim-read | C154/+1AC0: the mask is used only for AL=0, so the newly included bit is already zero; both operands, results, and flags are identical. (`cl-1a29`) |
| 68/L207 | const+1 | case | Stored case 85: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:1; mine case 1`) |
| 70/L210 | const+1 | case | Stored case 86: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:2; mine case 2`) |
| 91/L296 | const+1 | case | Stored case 87: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:3; mine case 3`) |
| 104/L353 | const+1 | claim-read | C353/+1D66: the signed C predicate is unchanged. A negative PX runs STOP write and C360 CMP; otherwise C354 CMP runs next. No differing flags reach either path's next observation. (`cl-1a29`) |
| 106/L354, 110/L356 | const+1 | same-code | Matching optimized code and data directives. (`equiv/8e.jsonl`) |
| 108/L355 | const+1 | claim-read | C355/+1D74: the predicate is unchanged; negative PY reaches C360 CMP after the STOP write, nonnegative PY reaches C356 CMP. Both overwrite all arithmetic flags. (`cl-1a29`) |
| 109/L355 | const+1 | case | Stored case 87: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:4; mine case 4`) |
| 111/L356 | const+1 | case | Stored case 88: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:5; mine case 5`) |
| 113/L360 | const+1 | claim-read | C360/+1D87: this changes flags only, not the STOP predicate. STOP=0 reaches C362 CMP before any update/call; STOP!=0 skips updates and reaches C401 CMP. (`cl-1a29`) |
| 125/L402 | const+1 | claim-read | C402/+1E14: break predicate remains identical. A break reaches C407 CMP; an inner back-edge reaches C295 CMP. Neither uses the old flags before replacing all six. (`cl-1a29`) |
| 147/L461 | const+1 | case | Stored case 89: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:6; mine case 6`) |
| 233/L103 | remove | layout | coordinator (the tool refuses a push): between the loads of DS:6716h at L94 and L103 the only write is the push at L101, into the stack segment SS; it can change DS:6716h only if the stack overlaps it, excluded by the pinned layout (DS 0C7Ch, linear 12ED6h, below SS 14F2h = 14F20h). Open outside. (`layout ruling / hand check n233`) |
| 269/L153 | remove | claim-read | C153/+1ABA: OR preserves AL; its flags can affect only the intermediate INC flags, not either branch's value or control flow. C159 XOR then C166 CMP kill all six before loop-back/exit. (`cl-1a29`) |
| 282/L178 | remove | claim-read | C178/+1AF5: only the high byte of the X subtrahend may differ. The stored DX byte is identical; subsequent Y setup and C94–109 replace both AX/DX and all affected flags before the first view call. (`cl-1a29`) |
| 285/L179 | remove | claim-read | C179/+1AFB: only the high byte of the X minuend may differ; low-byte DX store is identical. Y setup and the C94–109 view preparation kill the temporary register/flag differences. (`cl-1a29`) |
| 288/L182 | remove | claim-read | C182/+1B05: Y subtrahend differs by a multiple of 256, so stored DY is identical. C94–109 kill AX/DX and flags before the first observer. (`cl-1a29`) |
| 291/L183 | remove | claim-read | C183/+1B0B: Y minuend's changed high byte does not change the stored DY byte; C94–109 kill the remaining register and flag differences before the first observer. (`cl-1a29`) |
| 293/L187 | remove | claim-read | C187/+1B3B: AL and the source branch are unchanged. True reaches the second view's full subtraction; false reaches abs16's full subtraction. Both overwrite the flags before an observer. (`cl-1a29`) |
| 294/L192 | remove | claim-read | C192/+1B68: AL and both_ok are unchanged. Camera-base ADDs or the first abs16 subtraction replace all six flags; neither branch observes the OR flags. (`cl-1a29`) |
| 299/L199 | remove | claim-read | C199/+1BF3: CAM_X stores the same low byte even if AH differs, so an alias also receives the same write. C203 CBW and C204 ADD kill the AH and flag differences before the camera call. (`cl-1a29`) |
| 302/L202, 334/L225, 380/L281, 499/L451 | remove | layout | overlap/layout-near8.py: Differs under artificial overlap of the frame with DS:6716h, excluded by the pinned layout: DS 0C7Ch, linear 12ED6h, below SS 14F2h = 14F20h. Open outside. (`layout ruling / overlap/layout-1a29.csv`) |
| 308/L209 | remove | case | Stored case 86: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:9; mine case 7`) |
| 309/L209 | remove | case | Stored case 90: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:10; mine case 8`) |
| 310/L209 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:11; mine case 9`) |
| 311/L210 | remove | case | Stored case 86: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:12; mine case 10`) |
| 312/L210 | remove | case | Stored case 86: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:13; mine case 11`) |
| 313/L210 | remove | case | Stored case 86: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:14; mine case 12`) |
| 315/L211 | remove | claim-read | C211/+1B9F: CAM_X low byte is identical; C214 CBW/CWD then C215 and C217 kill the high-byte and flag effects with no intervening call. Aliased CAM_X receives the same write. (`cl-1a29`) |
| 316/L212 | remove | case | Stored case 86: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:15; mine case 13`) |
| 319/L214 | remove | case | Stored case 92: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:16; mine case 14`) |
| 320/L214 | remove | case | Stored case 93: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:17; mine case 15`) |
| 321/L215 | remove | claim-read | C215/+1BAC: this branch already set CX=2 at C210. No intervening operation writes CX or calls out, even if the CAM_X write aliases another memory location. (`cl-1a29`) |
| 322/L215 | remove | case | Stored case 94: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:18; mine case 16`) |
| 323/L215 | remove | case | Stored case 94: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:19; mine case 17`) |
| 325/L216 | remove | case | Stored case 95: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:20; mine case 18`) |
| 326/L217 | remove | case | Stored case 94: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:21; mine case 19`) |
| 331/L222 | remove | claim-read | C222/+1BCC: only the high byte of the X sum may change, not CAM_X or any aliased byte. C226 CBW and C227 ADD replace the register and flag effects before +1C20. (`cl-1a29`) |
| 350/L250 | remove | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 351/L252 | remove | claim-read | C252/+1E76: along the upper arm AL still holds the argument from C249. CMP/control flow cannot change AL or RAM, so the reload is redundant before CBW and ADD. (`cl-1a29`) |
| 352/L252 | remove | claim-read | C252/+1E79: AL was already sign-extended at C249 and then reloaded from the unchanged byte. No middle write, call, or AH change; repeated CBW changes neither AX nor flags. (`cl-1a29`) |
| 355/L256 | remove | claim-read | C256/+1E83: AL still holds the C249 argument across CMP on the lower arm. No intervening store or call (including through an alias), so removing the reread leaves the base test identical. (`cl-1a29`) |
| 356/L257 | remove | claim-read | C257/+1E86: no store, call, or DS/ES/DI change between this LES and C246; even aliased memory remains unchanged. The live pointer and following CMP are identical. (`cl-1a29`) |
| 358/L261 | remove | claim-read | C261/+1E90: AL still holds the argument from C256. LES and CMP do not touch AX or RAM; when the lower arm writes CAM, the AL reread has the same value. (`cl-1a29`) |
| 359/L261 | remove | claim-read | C261/+1E93: AH remains the sign-extension computed at C249; both AL reloads read the unchanged argument and neither LES nor CMP changes AH. Repeating CBW cannot affect the subtraction. (`cl-1a29`) |
| 363/L272 | remove | claim-read | C272/+1C33: possibly different CX high changes only high bits of X sum, not PX; C280 normalizes AX and replaces CX, and the Y arithmetic overwrites all arithmetic flags before any call or branch using them. (`cl-1a29`) |
| 367/L274 | remove | claim-read | C274/+1C3E: changes only high bits of X arithmetic; PX store is identical, even under alias. C280–285 replace AX, DX, SI and all flags before the inner loop. (`cl-1a29`) |
| 370/L275 | remove | claim-read | C275/+1C44: changed X sign extension cannot change the stored PX byte. Y arithmetic at C280–285 kills high-word, SI and flag effects before the inner loop. (`cl-1a29`) |
| 404/L302 | remove | claim-read | C302/+1C9C: OR preserves AX. For zero remainder, C295 CMP of delay=0 against 0 left exactly the same six flags (this C IDIV keeps them); otherwise C309 OR replaces them before any observer. (`cl-1a29`) |
| 409/L307 | remove | same-code | Matching optimized code and data directives. (`equiv/8e.jsonl`) |
| 419/L327 | remove | claim-read | C327/+1D18: frame reset uses the same C predicate, not CPU flags. C332 INC may carry old CF forward, but C334 XOR kills all six before any flag use/observer. (`cl-1a29`) |
| 425/L336 | remove | claim-read | C336/+1D32: C334 zeroed AH and the direction load only changes AL. XOR repeats the same result/flags; addresses, reads, and writes cannot change even with overlap. (`cl-1a29`) |
| 429/L339 | remove | claim-read | C339/+1D42: C336 zeroed AH and the table read/step store and new AL load leave it alone. Repeated XOR gives identical AH, index, and flags. (`cl-1a29`) |
| 432/L341 | remove | claim-read | C341/+1D4A: C339 zeroed AH and the direction load only changes AL. Removing this XOR leaves the same register, flags, and table address. (`cl-1a29`) |
| 441/L374 | remove | case | Stored case 96: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:24; mine case 20`) |
| 442/L374 | remove | case | Stored case 96: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:25; mine case 21`) |
| 445/L378 | remove | case | Stored case 97: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:26; mine case 22`) |
| 451/L387 | remove | case | Stored case 98: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:27; mine case 23`) |
| 452/L387 | remove | case | Stored case 98: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:28; mine case 24`) |
| 460/L399 | remove | case | Stored case 99: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:29; mine case 25`) |
| 465/L412 | remove | case | Stored case 100: unchanged C passed and the exact mutation failed. (`cl-1a29/made.jsonl:30; mine case 26`) |
| 491/L446 | remove | claim-read | C446/+1F42: DX high changes only the high bits of X arithmetic. The PX byte and any alias are unchanged; subsequent Y calculation replaces AX/DX/SI/flags before the final sprite call. (`cl-1a29`) |
| 494/L447 | remove | claim-read | C447/+1F48: different destination-X extension affects only high X arithmetic bits. PX and aliases get the same byte; Y calculation overwrites AX, DX, SI, and flags before observation. (`cl-1a29`) |

### OVL_006C_29AE

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 75/L191, 77/L193, 79/L195, 81/L199, 85/L208, 87/L217, 89/L219, 91/L221, 95/L229, 99/L238, 101/L247, 103/L249, 105/L251, 109/L259, 111/L268, 113/L270, 115/L272, 117/L275, 119/L277, 123/L285, 127/L294, 129/L303, 131/L305, 133/L307, 137/L315, 141/L324, 249/L827 | const+1 | same-code | Matching optimized code and data directives. (`equiv/rr1.jsonl`) |
| 83/L204, 93/L225, 97/L234, 107/L255, 121/L281, 125/L290, 135/L311, 139/L320 | const+1 | claim-read | flags only; is_class_capped is always followed by cmp8(capped,0) at line 479 before any call/return (`cl-rra`) |
| 160/L466 | const+1 | claim-read | flags only; next flag writer: add8 (line 469) if lvl>0, else cmp8 cls,7 line 537 (`cl-rra`) |
| 163/L476 | const+1 | case | Stored case 130: unchanged C passed and the exact mutation failed. (`cl-rra/made.jsonl:1; mine case 1`) |
| 164/L479 | const+1 | claim-read | flags only; overwritten by inc8/shl16 in class_xp_ptr (capped==0) or cmp8 line 537 (`cl-rra`) |
| 167/L492 | const+1 | claim-read | flags only; overwritten by shl16 in class_xp_ptr (ok) or cmp8 line 537 (`cl-rra`) |
| 173/L510 | const+1 | case | Stored case 131: unchanged C passed and the exact mutation failed. (`cl-rra/made.jsonl:2; mine case 2`) |
| 179/L554 | const+1 | claim-read | flags only; free!=0 -> cmp8 line 571 overwrites; free==0 -> xor8/and16 in guild_mask_and (`cl-rra`) |
| 202/L619 | const+1 | claim-read | flags only; and8 line 622 (lvl>0) or cmp8 cls,7 at end of pass 2 overwrite (`cl-rra`) |
| 224/L679 | const+1 | claim-read | flags only; free==0 -> xor16 dx; free!=0 -> add16 in read_class_level (pass 3) before any call (`cl-rra`) |
| 229/L702 | const+1 | claim-read | flags only; CF=0 for lvl>=1 with both constants, inc8 keeps CF but and8 line 707 overwrites all; else cmp8 cls,7 (`cl-rra`) |
| 232/L718 | const+1 | claim-read | flags only; xor8 line 722 (pool>0) or cmp8 cls,7 line 740 (`cl-rra`) |
| 239/L770 | const+1 | claim-read | flags only; xor8 line 781 (picked>0) or cmp8 cont,0 line 775 (`cl-rra`) |
| 245/L803 | const+1 | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 250/L828 | const+1 | claim-read | if AX==1 the extra write stores 1 into DELTA, which line 826 already set to AX=1; FLAGS from line 827 unchanged (`cl-rra`) |
| 384/L189 | remove | claim-read | AL=race is overwritten before any call/return: class_xp_ptr set_al (not capped), next read_class_level, or set_al at 576/guild_mask_and after pass 1 (`cl-rra`) |
| 385/L191, 386/L193, 393/L217, 394/L219, 402/L247, 403/L249, 408/L268, 409/L270, 419/L303, 644/L838, 655/L850 | remove | same-code | Matching optimized code and data directives. (`equiv/rr1.jsonl`) |
| 387/L195, 389/L199, 390/L204, 392/L208, 395/L221, 396/L225, 398/L229, 399/L234, 401/L238, 404/L251, 405/L255, 410/L272, 411/L275, 412/L277, 413/L281, 415/L285, 416/L290, 418/L294, 420/L305, 421/L307, 422/L311, 424/L315, 425/L320, 427/L324 | remove | claim-read | flags only; is_class_capped is always followed by cmp8(capped,0) at line 479 before any call/return (`cl-rra`) |
| 388/L197, 391/L206, 397/L227, 400/L236, 406/L257, 414/L283, 417/L292, 423/L313, 426/L322 | remove | claim-read | redundant reload: ES:DI already loaded from [bp-21h] by the earlier load in is_class_capped (line 187), no write in between (`cl-rra`) |
| 407/L259 | remove | claim-read | line 259 cmp only sets FLAGS; both returns go to caller, which writes [bp-1] or not and then `cmp8(capped,0)` (after is_class_capped) overwrites all six FLAGS before any outside call (`cl-l14`) |
| 435/L349 | remove | case | Stored case 132: unchanged C passed and the exact mutation failed. (`cl-rra/made.jsonl:3; mine case 3`) |
| 447/L379, 448/L386, 449/L393, 450/L400, 451/L407, 452/L414, 620/L803, 636/L827 | remove | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 470/L466 | remove | claim-read | flags only; same as n160 (`cl-rra`) |
| 476/L479 | remove | claim-read | flags only; same as n164 (`cl-rra`) |
| 481/L492 | remove | claim-read | flags only; same as n167 (`cl-rra`) |
| 495/L524 | remove | claim-read | AX already = [bp-9] from line 518; no write in between (`cl-rra`) |
| 496/L525 | remove | claim-read | DX already = [bp-7] from line 519; no write in between (`cl-rra`) |
| 498/L527 | remove | case | Stored case 133: unchanged C passed and the exact mutation failed. (`cl-rra/made.jsonl:4; mine case 4`) |
| 501/L537 | remove | claim-read | flags only; cmp16 in cmp_i32_gt_unsigned_lo after the loop (line 543) or add16 in read_class_level (line 465) next round (`cl-rra`) |
| 507/L554 | remove | claim-read | flags only; same as n179 (`cl-rra`) |
| 509/L557 | remove | claim-read | or8 after and16 with AH=0: AL==0 gives identical FLAGS for show_error call; AL!=0 -> guild_mask_and at 561 overwrites (`cl-rra`) |
| 511/L562 | remove | claim-read | same as n509; AL!=0 -> cmp8 line 571 overwrites (`cl-rra`) |
| 512/L571 | remove | claim-read | flags identical: line 554 did cmp8 of the same DS:470C byte and nothing ran in between (free!=0); free==0 -> guild_mask_and overwrites (`cl-rra`) |
| 536/L619 | remove | claim-read | flags only; same as n202 (`cl-rra`) |
| 539/L623 | remove | claim-read | or8(al,al) after and8 gives same AL and FLAGS (`cl-rra`) |
| 544/L646, 591/L744 | remove | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 553/L679 | remove | claim-read | flags only; same as n224 (`cl-rra`) |
| 564/L702 | remove | claim-read | flags only; and8 line 707 overwrites (inc8 keeps CF but and8 clears it); else cmp8 cls,7 (`cl-rra`) |
| 568/L708 | remove | claim-read | same AL/FLAGS as and8 line 707 (`cl-rra`) |
| 570/L711 | remove | claim-read | AH already = sign(cls) from cbw in read_class_mask (line 706) for the same cls (`cl-rra`) |
| 575/L718 | remove | claim-read | flags only; same as n232 (`cl-rra`) |
| 576/L720 | remove | claim-read | redundant reload after line 716, no write in between (`cl-rra`) |
| 578/L722 | remove | case | Stored case 134: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226p.log:7; mine case 7`) |
| 580/L724 | remove | claim-read | redundant reload after line 720, only register ops in between (`cl-rra`) |
| 582/L726 | remove | claim-read | AH already 0 from line 722; flags of the two xor8 are identical and sub8 at 731 overwrites (`cl-rra`) |
| 585/L729 | remove | claim-read | redundant reload after line 724, only register ops in between (`cl-rra`) |
| 587/L732 | remove | case | Stored case 135: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226p.log:8; mine case 8`) |
| 590/L740 | remove | case | Stored case 136: unchanged C passed and the exact mutation failed. (`cl-rra/made.jsonl:7; mine case 5`) |
| 594/L755 | remove | claim-read | AL overwritten by push_byte (line 761 or 789) before any call; AH unchanged (`cl-rra`) |
| 602/L770 | remove | claim-read | flags only; same as n239 (`cl-rra`) |
| 604/L780 | remove | claim-read | AL already == byte just stored at [bp-19h] (line 769), no write in between (`cl-rra`) |
| 614/L797 | remove | claim-read | AH already 0 from line 793; flags overwritten by cmp16 line 803 (`cl-rra`) |
| 640/L834 | remove | claim-read | AH difference only reaches DX/high byte of sub16 at 839; AL same, AH and DX and flags overwritten at 844-851 before return (`cl-rra`) |
| 642/L836 | remove | claim-read | redundant reload after line 832, no write in between (`cl-rra`) |
| 648/L842 | remove | claim-read | ES:DI already loaded from [bp-21h] at line 836; only write in between is SS:[bp-12h] (line 840), which does not overlap the pointer bytes bp-21h..bp-1Eh, so the reload gives the same ES:DI and FLAGS are untouched by LES (`cl-l14`) |
| 653/L848 | remove | case | Stored case 137: unchanged C passed and the exact mutation failed. (`cl-rra/made.jsonl:8; mine case 6`) |
| 657/L852 | remove | claim-read | redundant reload after line 848, no write in between (849-851 registers only) (`cl-rra`) |

## Not verified

No live gameplay, hardware display timing, unbounded callee execution, or independent PR review. The original sweeps and equivalence reports were reused, not rerun wholesale. Calls use the fixtures’ synthetic callbacks, not an assertion that every outside callee is integrated.
