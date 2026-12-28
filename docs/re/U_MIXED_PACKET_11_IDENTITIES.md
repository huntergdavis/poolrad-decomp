# Packet 11 — four DOS16 routines

Zero credit. Four pinned readable-C bodies with original-byte case fixtures and registration. No independent PR verdict, new unreachable instruction entry, or change to credit or accounting rows.

Initial assembly base: `14677c5ea8f1b78ec03b99686cfb45c153fddea5`. The checker pins `GAME.OVR` and `START.EXE` before checking the body hashes. Original game media and private listings are not included.

## Bodies

| Routine | Media span | File offset | Bytes / instructions | SHA-256 | Readable C / source packet |
| --- | --- | --- | --- | --- | --- |
| `OVL_03BD_05FD` | GAME.OVR (unit 03BDh): [05FDh,0DB4h) | 02EEF4h | 1975 / 827 | `f618ac7c5ada7bda627b378fc0d6072ac9a882ab0e3f81ae29cea289cb5055a0` | [overlay_u3bd_handler_05fd_dos16.c](../../src/game/display/draw_directional_wall_view_or_map_fallback.c) / `packet-8` |
| `RES_0464_1E5C` | START.EXE (0464h): [1E5Ch,248Eh) | 00669Ch | 1586 / 604 | `17b349f6aa779e7599a9b049563bd0dfa2da7de04d3fdb081475595405b4327a` | [resident_0464_1e5c_dos16.c](../../src/game/display/remap_bitmap_colors_by_display_mode.c) / `packet-8` |
| `OVL_007F_19B2` | GAME.OVR (unit 007Fh): [19B2h,2256h) | 02663Bh | 2212 / 809 | `dcdf82437c481c5723fe286a0f54556233ed1d8d6820a1c90731e332965beb20` | [overlay_u7f_handler_19b2_dos16.c](../../src/game/economy/appraise_gems_and_jewelry.c) / `packet-8` |
| `OVL_005E_2DFA` | GAME.OVR (unit 005Eh): [2DFAh,32E6h) | 0155F5h | 1260 / 484 | `290566beeea796111ca8784bf5c8be3fc6b69168945ecf7766163624657774d4` | [overlay_u5e_handler_2dfa_dos16.c](../../src/game/display/run_manual_aim_cursor_loop.c) / `packet-7c` |

## Who wrote and read the C

| Routine | C author | Readings counted (UTC; spans inclusive) |
| --- | --- | --- |
| `OVL_03BD_05FD` | Gemini Helium | `claude-opus-5-5` / `a-n03BD05FD-1` 2026-12-25T17:59:54Z +05FDh–+09CCh (418 instructions); 2/2 plants; `claude-opus-5-5` / `a-n03BD05FD-2` 2026-12-25T18:22:32Z +09CFh–+0DB1h (409 instructions); 2/2 plants |
| `RES_0464_1E5C` | Gemini Helium | `claude-opus-5-5` / `a-k04641E5C-1` 2026-12-25T15:02:22Z +1E5Ch–+2161h (303 instructions); 2/2 plants; `claude-opus-5-5` / `a-k04641E5C-2` 2026-12-25T15:08:00Z +2163h–+248Bh (301 instructions); 2/2 plants; `claude-opus-5-6` / `b2-k04641E5C-1` 2026-12-25T16:05:49Z +1E5Ch–+2161h (303 instructions); 2/2 plants; `claude-opus-5-6` / `b2-k04641E5C-2` 2026-12-25T16:09:19Z +2163h–+248Bh (301 instructions); 2/2 plants |
| `OVL_007F_19B2` | Gemini Helium | `claude-opus-5-5` / `a2-k007F19B2-1` 2026-12-25T15:51:04Z +19B2h–+1D9Ch (405 instructions); 2/2 plants; `claude-opus-5-5` / `a2-k007F19B2-2` 2026-12-25T16:07:03Z +1DA1h–+2253h (404 instructions); 2/2 plants; `claude-opus-5-6` / `b-k007F19B2-1` 2026-12-25T14:51:56Z +19B2h–+1D9Ch (405 instructions); 2/2 plants; `claude-opus-5-6` / `b-k007F19B2-2` 2026-12-25T14:57:00Z +1DA1h–+2253h (404 instructions); 2/2 plants |
| `OVL_005E_2DFA` | Gemini Helium | `claude-opus-5-5` / `a-7c5` 2026-12-25T18:23:07Z +2DFAh–+32E3h (484 instructions); 2/2 plants; `claude-opus-5-6` / `b-7c5` 2026-12-25T18:19:46Z +2DFAh–+32E3h (484 instructions); 2/2 plants |

These are static C readings, not independent PR verdicts. The split reports together cover each body’s listed instruction starts.

`OVL_03BD_05FD`: the Opus 5.6 halves read older C, not the final body. The first delta held line 244 because it read `SS:[BP−0Dh]`; the repaired body reads `SS:[BP−0Fh]`, matching the adds at `+0A62h/+0B48h`. The second delta matched the pinned C SHA-256 and passed; it covered the affected places, not a new full reading. Its predecessor and coverage history: `claude-opus-5-6` / `b-k03BD05FD-1` 2026-12-25T15:02:30Z +05FDh–+09CCh (418 instructions); 2/2 plants, older C only; `claude-opus-5-6` / `b-k03BD05FD-2` 2026-12-25T15:05:59Z +09CFh–+0DB1h (409 instructions); 2/2 plants, older C only; `claude-opus-5-6` / `b-d05FD` 2026-12-25T17:05:30Z; 1/1 plants, repair delta HOLD; `claude-opus-5-6` / `b-e05FD` 2026-12-26T12:04:16Z, repair delta PASS.

`OVL_007F_19B2`: the fifth folder is `claude-opus-5-5` / `a3-k007F19B2-2` 2026-12-25T16:39:00Z +1DA1h–+2253h (404 instructions); 2/2 plants, supplementary repeat of part 2; not counted independently. It does not add another independent reading.

## Identity or name

The VP ruling on `identity-72/PROPOSAL.md` (`RULING-IDENTITY-72.md`, 2026-12-25) is the source of the identity/name split. (a) is dependence on documented game state; (c) is a change enacted by the body or through a call. `OVL_03BD_05FD` is by name under the VP’s ruling that `DS:6AACh` has no documented meaning. These rows are evidence, not credit decisions.

| Routine | Ruling | Factor 1: caller | Factor 2: documented state or reason for name only |
| --- | --- | --- | --- |
| `OVL_03BD_05FD` | By name | Far calls from `OVL_0068_0989` at `+0A0Dh`, `+0AF2h`, `+0B39h` and `+0B7Eh`; `OVL_03B4_016D` calls it at `+0229h`. | The byte `DS:6AACh` is tested at `+0603h`; `+0608h` takes the zero arm to `+061Dh`, whereas the nonzero arm calls unit `03BD:+0000h` at `+0617h`. The zero arm reads signed step bytes from the [direction tables](OVL_0068_068D_CPU.md) `DS:2736h/273Fh` at `+066Bh/+067Ah`. `DS:6AACh` has no documented meaning; the VP ruled by name. |
| `RES_0464_1E5C` | With (a) | Far calls include `OVL_006C_35BE` at `+3795h/+37BDh`, `OVL_006F_0482` at `+062Ah/+0657h`, `OVL_0075_06B3` at `+0719h`, `OVL_03B9_00A2` at `+043Ah` and `OVL_03CE_01C8` at `+03D9h`. | Bitmap routine using the [startup display selector `DS:4A1Eh`](RESIDENT_VIDEO_INIT_4426.md#decoded-sequence), which is 0 on the mode-4 startup arm, 1 on the EGA arm, and 2 on the separate mode-9 arm. `+1FAEh` loads the byte into AL and `+1FB1h` compares it with zero. `+1FB3h JE +1FB8h` is taken on zero; on nonzero it falls through to `+1FB5h JMP +212Bh`. The nonzero dispatch compares the same AL with 1 at `+212Bh`: `+212Dh JE +2132h` takes the value-1 arm; otherwise `+212Fh` jumps to `+22D0h`. That comparison tests for 2: `+22D2h JE +22D7h` takes the value-2 arm, and `+22D4h` jumps to `+2431h` for any other nonzero value. |
| `OVL_007F_19B2` | With (a, c) | Far calls from `OVL_001E_0D09` at `+0E05h` and `OVL_0023_053E` at `+0674h`. | The body supplies the gem/jewelry reading: it dispatches on `G` (`47h`) at `+1C4Dh` and `J` (`4Ah`) at `+1EDAh` and runs distinct roll ranges. It reads the [active-character pointer at `DS:5D92h/5D94h`](OVL_0023_0239_CPU.md), then compares the [money words](OVL_007F_0A88_CPU.md#identity-two-factors) `ES:[DI+92h]` and `ES:[DI+94h]` with zero at `+19C4h/+19D0h`. That document defines the money-word layout, not the meanings of individual money kinds. A nonzero result at either comparison branches to `+19F7h`; a nonzero first word skips the second comparison. On the corresponding appraisal paths, `+1C67h` decrements the word at `ES:[DI+92h]`, and `+1EF4h` decrements the word at `ES:[DI+94h]`. On the item-creation path, `+1E00h/+1E04h` clear the new item's link words with AX=0, and `+1E3Dh` stores the amount from `SS:[BP−0A8h]` via AX to `ES:[DI+3Ah]`. When the existing [item chain](OVL_0023_0239_CPU.md) is nonempty, `+1EB6h/+1EBAh` append the new pointer, AX/DX, to the tail's `ES:[DI+2Ah]`/`ES:[DI+2Ch]`. |
| `OVL_005E_2DFA` | With (a, c) | Near call from `OVL_005E_3558` at `+36D3h`. | Manual aim. `+2E3Dh/+2E46h` load the [combat-map far pointer at `DS:6716h/6718h`](U31_CANDIDATE_CHECK_0255_CPU.md), and `+2E41h/+2E4Ah` store immediate 1 to its bytes `ES:[DI+4h]` and `ES:[DI+5h]`; no finer meaning for those bytes is asserted. On the nonzero slot-index path, `+2FAEh/+2FB2h` read the offset into AX and the segment into DX at [combatant table `DS:65B9h+4*i`](U3C6_SLOT_GETTERS_CPU.md#contract). `+2FA1h` skips that lookup when the unsigned slot index is zero. |

## Checks

| Routine | Fixture | Stored cases | Instruction starts reached by returning cases | Refused call sites | Cross-compiler runs | Conditional directions not observed |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_03BD_05FD` | [OVL_03BD_05FD.json](../../tests/recovered/dos16_cases/OVL_03BD_05FD.json) | 102 | 827 | 39 | GCC -O0 and Clang -O2 PASS | None |
| `RES_0464_1E5C` | [RES_0464_1E5C.json](../../tests/recovered/dos16_cases/RES_0464_1E5C.json) | 99 | 604 | 17 | GCC -O0 and Clang -O2 PASS | 2084 taken, 237F taken, 23D3 taken |
| `OVL_007F_19B2` | [OVL_007F_19B2.json](../../tests/recovered/dos16_cases/OVL_007F_19B2.json) | 183 | 809 | 83 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_005E_2DFA` | [OVL_005E_2DFA.json](../../tests/recovered/dos16_cases/OVL_005E_2DFA.json) | 153 | 484 | 35 | GCC -O0 and Clang -O2 PASS | None |

537 stored cases, 2724 reached instruction starts in returning cases, and 174 decoded call sites with refusal cases. The checker compares registers, whole FLAGS and RAM at the stated boundaries, along with the outside-call sequence. This is not a per-access trace or a gameplay run.

The three unobserved `RES_0464_1E5C` directions are infeasible in the fixed-code sequential model. At `+207Ah`, `+2375h`, and `+23C9h` an earlier comparison tests the same byte at `SS:[BP+0Ah]` against zero. Reaching the second comparison requires falling through the first `JE` at `+207Eh`, `+2379h`, or `+23CDh`, so the byte is nonzero. The listing has no call, write, address-register change, or alternate entry into the second comparison or its jump. The repeated comparisons at `+2080h`, `+237Bh`, and `+23CFh` therefore leave their `JE`s at `+2084h`, `+237Fh`, and `+23D3h` untaken.

`OVL_007F_19B2` needed three additional returning coverage cases, separate from the mutation witnesses: case 181 covers the `47h–5Ah` jewelry band, case 182 covers the `33h–46h` band with a synthetic AL at return `+1F04h`, and case 183 covers the zero-jewelry exit at `+1EEDh`. The first and third are existing independent cases; the second is derived from stored case 137. They add 21 instruction starts that no earlier returning case reached.

### Memory access observations

`width.py` and `order.py` ran one row per process over returning cases. The table reports cases with different whole-case access sets, cases with at least one differing interval between outside boundaries, and the number of those intervals; these are not register, FLAGS, or RAM-content differences. Only reads were missing in the C observations; no write-set difference was reported. The counts of cases come from `packet-11/per/w-<routine>` and `packet-11/per/o-<routine>` in the handoff: `differ` counts cases in both files. The number of intervals comes from a separate count over the same observer results (`packet-11/order-count.jsonl`). The `trace.jsonl` supplied in the review folders contains examples only and must not be counted as a complete receipt.

| Routine | Returning cases observed | Cases with a whole-case difference | Cases with a differing interval | Differing intervals |
| --- | ---: | ---: | ---: | ---: |
| `OVL_03BD_05FD` | 61 | 0 | 32 | 76 |
| `RES_0464_1E5C` | 62 | 0 | 0 | 0 |
| `OVL_007F_19B2` | 61 | 26 | 26 | 26 |
| `OVL_005E_2DFA` | 109 | 3 | 3 | 4 |

- `OVL_03BD_05FD`: the missing reads are of `SS:[BP−15h]` or `SS:[BP−14h]` (example linear bytes `36FE9h/36FEAh`). The listing has AL stores followed by tests of the just-stored byte, for example `+0913h/+0916h` and `+0A8Ah/+0A8Dh`. Some of the same slots are read later as well; the observer does not report equality of read counts.
- `OVL_007F_19B2`: `+1C77h` and `+1F04h` store AL at `SS:[BP−0A6h]` (example linear `E7F58h`), and `+1C7Bh` and `+1F08h` reload it for the roll band. The C keeps the just-stored AL value for the test.
- `OVL_005E_2DFA`: all four intervals miss a read of linear byte `E7FC4h`, the `SS:[BP−3Ah]` slot in the pinned frame. In traced case 87, `+2FC7h` stores AL and `+2FCCh` compares against that byte in the same interval. The listing also reads it at `+3020h`. The access diagnostic and boundary checker are separate measurements.

The evaluation-order scan reported five `OWN` inspection sites in `OVL_03BD_05FD` (`dir_plus_mod8` and `load_delta`). Those matches are not differential failures. The GCC and Clang checks agree on every stored case, not every possible argument order on arbitrary memory.

## Mutation settlement

The sweeps and equivalence reports used `src/recovered/dos16.h` blob `8ac3a90ebe48706339a7333c6c032a82a57acc61`, not main’s `ba89f21c89bdf01b6d32fb5a577ed58118d01340`. Main adds BL, relocated-segment, indirect-far and true-near call helpers, nonreturning CALL/JMP, port/interrupt events (including next-IP checks for returning events), and near/interrupt returns. The four C files and original listings use none of these forms: no IN, OUT, INT, near return, or nonreturning call. Exact mutation replays and full-state checks ran with the current checker and header.

Each sweep is counted once per mutation number, excluding the baseline. `same-code` is matching normalized optimized output and data directives under the equivalence model below; `flags-safe` is a flag-lifetime check; `claim-read` records a matched reader reason. `case` means the unchanged C passes and that exact mutation fails a stored case under main’s checker. `endless` denotes a prior instrumented result reporting repeated state before an outside call, not equivalence. `layout` applies only to the named placements and remains open outside them. An undefined change is open, not an equivalence or case result.

The 92 `same-code` grounds use the `equiv.py` model (`equiv8.py` and `equiv7c.py` sweep variants) with GCC 15.2.0 (Ubuntu `15.2.0-16ubuntu1`): `-std=gnu11 -w -O2 -fno-ivopts -fno-tree-vectorize -fno-tree-slp-vectorize -S -DDOS16_SHIFT_AF=0 -fdump-tree-optimized=<dump>`, with the generated model headers first on the include path. The tool force-inlines helpers and compares normalized optimized SSA plus emitted non-label data directives (including constant tables). RAM accesses are opaque reads/writes on a separate token: RAM cannot alias the CPU struct in this model. The six arithmetic flags are represented by an opaque value; the whole CPU state, including that value, is exposed at an outside call and at return. This is not a claim that plain `gcc -O2` on the unmodified source produces identical assembly.

## Sweep totals

| Routine | Mutations | Detected by original sweep | Did not compile | Survived | Original CPU limit IDs | Changes left |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_03BD_05FD` | 444 | 388 | 25 | 30 | n268 | 31 |
| `RES_0464_1E5C` | 874 | 686 | 7 | 171 | n109, n112, n115, n151, n154, n179, n182, n574, n620, n663 | 181 |
| `OVL_007F_19B2` | 667 | 558 | 11 | 76 | n136, n146, n147, n148, n149, n153, n154, n155, n156, n157, n194, n384, n406, n572, n573, n574, n575, n576, n584, n587, n589, n618 | 98 |
| `OVL_005E_2DFA` | 584 | 511 | 6 | 66 | n434 | 67 |

2,569 mutations: 2,143 detected by the original sweeps, 49 did not compile, 343 survived and 34 reached a CPU limit. 377 grounded changes in the stated scope: 129 case, 76 claim-read, 6 coordinator-read, 29 endless, 44 flags-safe, 1 layout, 92 same-code. 0 undefined changes outside that total. The `layout` ground does not settle `OVL_007F_19B2` n566 outside the pinned layouts.

For `OVL_005E_2DFA`, the five Helium cases/changes n496, n499, n518, n519 and n526 were admitted only after `proof-2dfa-h12.log` ended `RESULT PASS`. All five were replayed on the main checker as exact mutations. Five `OVL_007F_19B2` changes (n136, n157, n194, n406, n618) reached an original CPU limit and are detections in the case replay, not original sweep detections.

Prior proof attempts that recorded a time limit (not a positive proof): `RES_0464_1E5C` n55, n484; `OVL_007F_19B2` n588, n590.

## Exact grounds

C line numbers refer to the pinned bodies. The blind claim packs are `cl-p8` (17/17 plants), `cl-fin2` (23/23), and `cl-19b2` (3/3). Claims are grounded separately from the full C readings.

### OVL_03BD_05FD

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 34/L135 | const+1 | claim-read | C 135: 138 or 149 replaces all FLAGS on the two explicit C branches (`cl-p8`) |
| 37/L138 | const+1 | claim-read | On the path to C L138, `v17 > 0` reaches `call_0211` at L140 first; `v17 == 0` skips L140 and reaches the unconditional call at L145. On either route, ADD at L86 replaces all arithmetic FLAGS before the outside call at L95. (`cl-p8`) |
| 51/L149 | const+1 | claim-read | C 149: load_delta resets FLAGS on the call path; otherwise 168–172 replace them before the next test (`cl-p8`) |
| 52/L150 | const+1 | case | Stored case 101: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:2; mine case 2`) |
| 66/L173, 92/L215, 123/L278, 151/L326, 155/L328, 166/L330, 179/L332, 188/L334 | const+1 | same-code | Matching optimized code and data directives. (`equiv/8b.jsonl`) |
| 80/L199 | const+1 | claim-read | C 199: 202 replaces FLAGS on the nonzero path; 211–215 replace them on the zero path (`cl-p8`) |
| 83/L202 | const+1 | claim-read | C 202: both call_0211 arms replace FLAGS with ADD at L86 before any observation (`cl-p8`) |
| 115/L269 | const+1 | coordinator-read | AL not 0: ADD L86 in call_0211 replaces all six flags before the call; AL 0: INC L275 keeps CF, but SUB or ADD L278 replaces all six before the next call (`coordinator`) |
| 193/L337 | const+1 | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 229/L346 | const+1 | claim-read | C 346: pair setup resets FLAGS via load_delta; skip path does the same at 358 (`cl-p8`) |
| 268/L359 | const+1 | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 359/L129 | remove | claim-read | C 129: 129 leaves AL unchanged on both branches; 135 overwrites FLAGS before any outside call. (`cl-p8`) |
| 360/L135 | remove | claim-read | C 135: 138 or 149 replaces all FLAGS (`cl-p8`) |
| 361/L138 | remove | claim-read | As for n37: `v17 > 0` first calls at L140, and `v17 == 0` first calls at L145. Both execute ADD at L86 before the outside boundary at L95. (`cl-p8`) |
| 364/L149 | remove | claim-read | C 149: load_delta or loop arithmetic 168–172 replaces FLAGS (`cl-p8`) |
| 372/L161 | remove | claim-read | C 161: 161 is an identity on AL; 0211 arithmetic kills FLAGS on the drawing path, loop arithmetic kills them on the other (`cl-p8`) |
| 384/L199 | remove | claim-read | C 199: 202 or 211–215 replaces FLAGS (`cl-p8`) |
| 386/L202 | remove | claim-read | C 202: both 0211 arms run ADD at L86 (`cl-p8`) |
| 404/L269 | remove | coordinator-read | as n 115: L86 or L278 replaces all six flags before the next call (`coordinator`) |
| 430/L319 | remove | case | Stored case 102: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:3; mine case 4`) |
| 433/L325 | remove | claim-read | C 325: sweep/edge initialization or load_delta replaces AL before any push or outside call; the tests use layer (`cl-p8`) |
| 434/L326 | remove | claim-read | C 326: layer-2 sweep setup resets FLAGS; all other layers execute the comparison at L337 (`cl-p8`) |
| 435/L337 | remove | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 436/L346 | remove | claim-read | C 346: pair setup or 358 replaces FLAGS before an outside call (`cl-p8`) |

### RES_0464_1E5C

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 14/L53, 93/L238, 97/L246, 100/L254, 190/L425, 194/L433, 197/L441, 231/L509, 274/L599, 278/L607, 281/L615, 322/L721 | const+1 | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 31/L93, 36/L103, 42/L110, 85/L228, 113/L286, 118/L299, 123/L309, 130/L317, 152/L358, 180/L415, 214/L482, 219/L492, 225/L499, 320/L716, 324/L726, 327/L736 | const+1 | same-code | Matching optimized code and data directives. (`equiv/8b.jsonl`) |
| 49/L123 | const+1 | case | Stored case 73: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:40; mine case 1`) |
| 55/L143 | const+1 | case | Stored case 74: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:41; mine case 14`) |
| 59/L153 | const+1 | case | Stored case 75: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:42; mine case 5`) |
| 60/L160 | const+1 | claim-read | C 160: 164 replaces FLAGS for f!=0; 177 replaces them for f==0 (`cl-p8`) |
| 75/L203 | const+1 | case | Stored case 76: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:43; mine case 15`) |
| 109/L283, 112/L285, 115/L289, 151/L357, 154/L361, 179/L414, 182/L418 | const+1 | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 140/L337 | const+1 | case | Stored case 77: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:44; mine case 11`) |
| 147/L349 | const+1 | case | Stored case 78: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:45; mine case 16`) |
| 153/L359 | const+1 | case | Stored case 79: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:46; mine case 12`) |
| 156/L364 | const+1 | case | Stored case 80: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:47; mine case 10`) |
| 157/L366 | const+1 | case | Stored case 80: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:48; mine case 10`) |
| 158/L371 | const+1 | case | Stored case 80: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:49; mine case 10`) |
| 159/L374 | const+1 | case | Stored case 80: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:50; mine case 10`) |
| 160/L377 | const+1 | case | Stored case 80: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:51; mine case 10`) |
| 205/L460 | const+1 | case | Stored case 81: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:52; mine case 13`) |
| 206/L462 | const+1 | case | Stored case 81: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:53; mine case 13`) |
| 230/L508 | const+1 | case | Stored case 81: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:54; mine case 13`) |
| 233/L513 | const+1 | claim-read | C 513: 517 replaces FLAGS for f!=0; 531 replaces them for f==0 (`cl-p8`) |
| 249/L548 | const+1 | case | Stored case 81: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:55; mine case 13`) |
| 252/L554 | const+1 | case | Stored case 81: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:56; mine case 13`) |
| 253/L559 | const+1 | claim-read | C 559: 563 replaces FLAGS for f!=0; 576 replaces them for f==0 (`cl-p8`) |
| 265/L584 | const+1 | case | Stored case 81: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:57; mine case 13`) |
| 372/L377 | invert | case | Stored case 80: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:58; mine case 10`) |
| 425/L53, 451/L93, 457/L103, 462/L110, 498/L156, 545/L228, 550/L238, 553/L246, 556/L254, 573/L286, 581/L299, 587/L309, 593/L317, 619/L358, 662/L415, 667/L425, 670/L433, 673/L441, 702/L482, 708/L492, 713/L499, 720/L509, 747/L555, 772/L599, 775/L607, 778/L615, 832/L709, 838/L721, 839/L726, 840/L736 | remove | flags-safe | Flag-rule check: no use before complete replacement of the changed arithmetic flags. (`flagrule/flagsafe.py`) |
| 428/L57 | remove | claim-read | C 57: 48 already loaded the identical pointer stored at 49–50; clamping BP+0C cannot change those slots (`cl-p8`) |
| 432/L64 | remove | claim-read | C 64: 48 or 57 already supplied ES:DI; fixed BP-25 write does not change pointer words (`cl-p8`) |
| 438/L70 | remove | claim-read | C 70: 69 reloads a nonnegative frame after the clamp; 66 already cleared DX (`cl-p8`) |
| 442/L82 | remove | coordinator-read | L711 to L713 load ES:DI and store it to BP-3Eh and BP-3Ch; up to L82 nothing writes RAM, ES or DI, LES sets no FLAGS (`coordinator`) |
| 446/L87 | remove | claim-read | C 87: AH can affect only high bits of the sum, but only AL is stored at 90; 93 replaces FLAGS (`cl-p8`) |
| 447/L88 | remove | case | Stored case 73: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:59; mine case 1`) |
| 468/L120 | remove | case | Stored case 82: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:60; mine case 3`) |
| 469/L121, 487/L144, 506/L177, 509/L181, 527/L204, 560/L268, 568/L277, 631/L376, 684/L461, 692/L470, 825/L700 | remove | same-code | Matching optimized code and data directives. (`equiv/8b.jsonl`) |
| 471/L123 | remove | case | Stored case 73: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:61; mine case 1`) |
| 484/L140 | remove | case | Stored case 83: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:62; mine case 4`) |
| 488/L145 | remove | case | Stored case 75: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:63; mine case 5`) |
| 490/L147 | remove | case | Stored case 75: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:64; mine case 5`) |
| 495/L153 | remove | case | Stored case 75: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:65; mine case 5`) |
| 496/L154 | remove | case | Stored case 84: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:66; mine case 17`) |
| 499/L160 | remove | claim-read | C 160: 164 or 177 overwrites FLAGS before a call (`cl-p8`) |
| 501/L164 | remove | coordinator-read | L160 compares the same f with 0 on the only path to L164; nothing between changes FLAGS (`coordinator`) |
| 504/L170 | remove | claim-read | C 170: OR is an identity on AX; 177 or 228 replaces FLAGS (`cl-p8`) |
| 524/L200 | remove | case | Stored case 85: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:67; mine case 6`) |
| 528/L205 | remove | case | Stored case 86: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:68; mine case 7`) |
| 530/L207 | remove | case | Stored case 86: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:69; mine case 7`) |
| 537/L215 | remove | claim-read | C 215: AND/OR can differ in the high byte only; 218 keeps just AL and 222 replaces FLAGS (`cl-p8`) |
| 538/L216 | remove | case | Stored case 86: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:70; mine case 7`) |
| 564/L273 | remove | claim-read | C 273: 268 already clears AH; 276 replaces FLAGS (`cl-p8`) |
| 570/L281 | remove | claim-read | C 281: AH is zero from 273 and OR at 277 only writes AL; 286 overwrites FLAGS (`cl-p8`) |
| 574/L289, 620/L361, 663/L418 | remove | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 576/L293 | remove | claim-read | C 293: high bits cannot affect stored low byte at 296; 299 replaces FLAGS (`cl-p8`) |
| 577/L294 | remove | case | Stored case 87: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:71; mine case 9`) |
| 603/L335 | remove | case | Stored case 80: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:72; mine case 10`) |
| 604/L337 | remove | case | Stored case 77: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:73; mine case 11`) |
| 610/L347 | remove | claim-read | C 347: 342 already loaded the same AL and 345 only changes DL (`cl-p8`) |
| 611/L348 | remove | claim-read | C 348: 343 already clears AH; 349 overwrites FLAGS (`cl-p8`) |
| 612/L349 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:6; mine-b case 1`) |
| 621/L364 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:7; mine-b case 1`) |
| 622/L366 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:8; mine-b case 1`) |
| 623/L367 | remove | case | Stored case 89: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:9; mine-b case 7`) |
| 624/L368 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:10; mine-b case 1`) |
| 625/L369 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:11; mine-b case 1`) |
| 626/L371 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:12; mine-b case 1`) |
| 627/L372 | remove | claim-read | C 372: 367 already clears AH; 375 overwrites FLAGS (`cl-p8`) |
| 628/L373 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:13; mine-b case 1`) |
| 629/L374 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:14; mine-b case 1`) |
| 630/L375 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:15; mine-b case 1`) |
| 633/L379 | remove | claim-read | C 379: AH is zero from 372; 380 overwrites FLAGS (`cl-p8`) |
| 638/L384 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:16; mine-b case 1`) |
| 641/L388 | remove | case | Stored case 90: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:17; mine-b case 2`) |
| 645/L392 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:18; mine-b case 1`) |
| 649/L398 | remove | claim-read | C 398: AH is zero from 372; 399 overwrites FLAGS (`cl-p8`) |
| 654/L403 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:19; mine-b case 1`) |
| 657/L407 | remove | case | Stored case 90: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:20; mine-b case 2`) |
| 661/L411 | remove | case | Stored case 88: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:21; mine-b case 1`) |
| 675/L451 | remove | claim-read | C 451: 711 loads the pointer saved at 712–713; no intervening write to those words (`cl-p8`) |
| 680/L457 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:22; mine-b case 3`) |
| 681/L458 | remove | case | Stored case 92: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:23; mine-b case 8`) |
| 682/L459 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:24; mine-b case 3`) |
| 683/L460 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:25; mine-b case 3`) |
| 685/L462 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:26; mine-b case 3`) |
| 686/L463 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:27; mine-b case 3`) |
| 688/L466 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:28; mine-b case 3`) |
| 689/L467 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:29; mine-b case 3`) |
| 690/L468 | remove | claim-read | C 468: 459 already set DI to the same map index; the BP-34 write at 464 cannot change BP-36. (`cl-p8`) |
| 693/L471 | remove | claim-read | C 471: 462 already sets CX=4; there is no call between the two assignments (`cl-p8`) |
| 697/L476 | remove | claim-read | C 476: high bits are discarded at 479; 482 overwrites FLAGS (`cl-p8`) |
| 698/L477 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:30; mine-b case 3`) |
| 719/L508 | remove | case | Stored case 91: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:31; mine-b case 3`) |
| 721/L513 | remove | claim-read | C 513: 517 or 531 overwrites FLAGS before observation (`cl-p8`) |
| 723/L517 | remove | coordinator-read | L513 compares the same f with 0 on the only path to L517; nothing between changes FLAGS (`coordinator`) |
| 726/L523 | remove | claim-read | C 523: AX unchanged by OR; FLAGS killed by 531 or 546 (`cl-p8`) |
| 746/L554 | remove | case | Stored case 93: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:32; mine-b case 4`) |
| 748/L559 | remove | claim-read | C 559: 563 or 576 overwrites FLAGS before observation (`cl-p8`) |
| 750/L563 | remove | coordinator-read | L559 compares the same f with 0 on the only path to L563; nothing between changes FLAGS (`coordinator`) |
| 753/L569 | remove | claim-read | C 569: AX unchanged by OR; FLAGS killed by 576 or 599 (`cl-p8`) |
| 754/L575 | remove | case | Stored case 93: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:33; mine-b case 4`) |
| 755/L576 | remove | case | Stored case 94: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:34; mine-b case 9`) |
| 758/L580 | remove | case | Stored case 93: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:35; mine-b case 4`) |
| 760/L582 | remove | case | Stored case 93: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:36; mine-b case 4`) |
| 786/L645 | remove | claim-read | C 645: 643 already loaded the pointer; the push at 644 is below the frame and cannot overwrite the argument (`cl-p8`) |
| 820/L687 | remove | claim-read | C 687: 684 already loaded ES:DI; only registers changed before 687 (`cl-p8`) |
| 828/L704 | remove | claim-read | C 704: 699 already loaded the same AL; 702 only changes DL (`cl-p8`) |
| 829/L705 | remove | claim-read | C 705: 700 already clears AH; 709 replaces FLAGS (`cl-p8`) |
| 830/L706 | remove | claim-read | C 706: 701 already put the same index in DI; no intervening pointer change (`cl-p8`) |
| 837/L716 | remove | claim-read | C 716: 83 or 721 overwrites FLAGS before any call (`cl-p8`) |
| 855/L758 | remove | case | Stored case 95: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226f.log:37; mine-b case 6`) |

### OVL_007F_19B2

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 109/L199 | const+1 | case | Stored case 140: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:2; mine case 1`) |
| 121/L219, 171/L313, 173/L313, 176/L315, 178/L315, 181/L317, 183/L317, 186/L319, 188/L319, 191/L321, 193/L321, 196/L323, 220/L356, 230/L375, 239/L377, 248/L379, 257/L381, 266/L383, 275/L385, 284/L387, 316/L418, 328/L435, 337/L450, 339/L454, 348/L471 | const+1 | same-code | Matching optimized code and data directives. (`equiv/8d.jsonl`) |
| 136/L244 | const+1 | case | Stored case 130: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 145/L256 | const+1 | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:3; mine case 2`) |
| 146/L257, 147/L259, 148/L262, 149/L263, 153/L272, 154/L273, 155/L276, 156/L277 | const+1 | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 152/L271 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:4; mine case 3`) |
| 157/L279 | const+1 | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 172/L313 | const+1 | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:5; mine case 4`) |
| 174/L313 | const+1 | case | Stored case 144: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:6; mine case 5`) |
| 177/L315 | const+1 | case | Stored case 144: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:7; mine case 5`) |
| 179/L315 | const+1 | case | Stored case 145: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:8; mine case 6`) |
| 182/L317 | const+1 | case | Stored case 145: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:9; mine case 6`) |
| 184/L317 | const+1 | case | Stored case 146: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:10; mine case 7`) |
| 187/L319 | const+1 | case | Stored case 146: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:11; mine case 7`) |
| 189/L319 | const+1 | case | Stored case 147: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:12; mine case 8`) |
| 192/L321 | const+1 | case | Stored case 147: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:13; mine case 8`) |
| 194/L321 | const+1 | case | Stored case 136: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 221/L364 | const+1 | case | Stored case 148: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:14; mine case 9`) |
| 223/L365 | const+1 | case | Stored case 148: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:15; mine case 9`) |
| 231/L375 | const+1 | case | Stored case 149: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:16; mine case 11`) |
| 233/L375 | const+1 | case | Stored case 150: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:17; mine case 12`) |
| 240/L377 | const+1 | case | Stored case 150: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:18; mine case 12`) |
| 242/L377 | const+1 | case | Stored case 151: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:19; mine case 13`) |
| 249/L379 | const+1 | case | Stored case 151: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:20; mine case 13`) |
| 251/L379 | const+1 | case | Stored case 152: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:21; mine case 14`) |
| 258/L381 | const+1 | case | Stored case 152: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:22; mine case 14`) |
| 278/L385 | const+1 | case | Stored case 153: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:23; mine case 15`) |
| 285/L387 | const+1 | case | Stored case 153: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:24; mine case 15`) |
| 287/L387 | const+1 | case | Stored case 154: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:25; mine case 16`) |
| 315/L418 | const+1 | claim-read | L418 changes only CMP FLAGS, not the separately read predicate. If gem is zero, L421 replaces all six FLAGS before the error call or loop; otherwise L435 replaces them before any call. (`cl-19b2`) |
| 327/L435 | const+1 | claim-read | L435 changes only CMP FLAGS, not the predicate. Gem zero goes to L438, which replaces all six FLAGS; gem nonzero goes to the prompt's format_value, whose XOR replaces them before the first call. (`cl-19b2`) |
| 331/L438 | const+1 | claim-read | L438 changes only CMP FLAGS, not the predicate. Jewelry zero stores DONE=1 then the final DONE CMP replaces FLAGS before return; nonzero reaches the prompt's format_value XOR before any call. (`cl-19b2`) |
| 332/L438 | const+1 | claim-read | L438 changes only CMP FLAGS: the C predicate still tests ==0. Zero exits via the final DONE CMP; nonzero reaches the format_value XOR before any call. This is not a mutation of the original CMP/Jcc pair. (`cl-19b2`) |
| 384/L263 | invert | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 406/L376 | invert | case | Stored case 139: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 540/L219, 655/L450, 656/L454, 660/L471 | remove | same-code | Matching optimized code and data directives. (`equiv/8d.jsonl`) |
| 555/L237 | remove | case | Stored case 155: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:26; mine case 17`) |
| 557/L239 | remove | case | Stored case 156: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:27; mine case 18`) |
| 559/L241 | remove | case | Stored case 157: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:28; mine case 19`) |
| 561/L243 | remove | case | Stored case 158: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:29; mine case 20`) |
| 563/L245 | remove | case | Stored case 159: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:30; mine case 21`) |
| 566/L248 | remove | layout | L246 writes 46h to the item byte ES:[DI+2Eh]; L248 then reloads NEW_PTR from SS:[BP−0B2h]. The non-alias argument is limited to the pinned checker placements and case pointers. Off-layout, SS=E000h, BP=00DDh and NEW_PTR=E000:0000h put the saved pointer at E000:002Bh. The earlier clears at +2Ah/+2Ch leave its zero bytes unchanged, but the +2Eh byte store changes its segment high byte from E0h to 46h; L249 then writes to 4600:003Ah with the reload, versus E000:003Ah without it. Open outside the pinned placements. (`cl-19b2 (layout ruling)`) |
| 568/L250 | remove | case | Stored case 160: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:31; mine case 22`) |
| 570/L252 | remove | case | Stored case 161: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:32; mine case 23`) |
| 572/L255, 573/L256, 574/L257, 575/L258, 576/L259, 584/L271, 587/L276, 589/L278 | remove | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 577/L261 | remove | claim-read | L261 (+1E6A/+21BD): AX already holds the offset just written to TAIL_PTR. The two frame word stores are disjoint; OR sees identical operands with or without reload, so both empty and nonempty paths agree. (`cl-19b2`) |
| 586/L275 | remove | claim-read | L275 (+1E94/+21E7): the nonzero link path has only read memory and set AX/FLAGS since the preceding LES. DI/ES are identical even with aliasing. After updating the frame, the next iteration executes its own LES; the zero path skips L275. (`cl-19b2`) |
| 588/L277 | remove | case | Stored case 162: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:33; mine case 24`) |
| 590/L279 | remove | case | Stored case 162: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226i.log:34; mine case 24`) |
| 593/L283 | remove | claim-read | L283 (+1EB2/+2205): on loop exit the preceding LES still names the terminal node; only reads and register/FLAGS changes precede the deleted LES, including the NEW_PTR loads. Both link stores therefore target identical bytes even if either overlaps the frame. Empty-list path bypasses it. (`cl-19b2`) |
| 603/L306 | remove | claim-read | L306 (+1C63): initial LES is still live on the nonzero path: CMP and branch do not write RAM or change DI/ES. The same count is decremented with the same FLAGS, even if it aliases the frame or global pointer. Zero skips the reload. (`cl-19b2`) |
| 618/L340 | remove | case | Stored case 134: unchanged C passed and the exact mutation failed. (`reasons7b/auto.jsonl`) |
| 623/L356 | remove | claim-read | L356 (+1F2C and equivalents): only DX and FLAGS change. The low AX is stored unchanged, then format_value loads it and XORs DX and AX before the next call. All seven ranges share this path; out-of-range rolls bypass the ADC. (`cl-19b2`) |
| 626/L368 | remove | claim-read | L368 (+1EF0): initial LES still names the same block on the nonzero path; only a read/CMP and branch intervene. The decrement itself may alias the pointer but occurs after the deleted reload. Zero skips it. (`cl-19b2`) |
| 645/L420 | remove | claim-read | L420 (+19CC): the second LES follows only the gem CMP/branch from the first LES. No writes or DI/ES changes intervene, so both jewelry outcomes and all subsequent state agree. (`cl-19b2`) |
| 651/L437 | remove | claim-read | L437 (+1A03): reached only when gem is zero. No write or DI/ES change since the loop-head LES; jewelry CMP and branch see the same state for exit or draw, including after a callback on any preceding iteration. (`cl-19b2`) |
| 654/L449 | remove | claim-read | L449 (+1C4A): the successful menu call's AL was just stored to LOC_KEY. There is no intervening write/call, even if the slot aliases other data. All dispatch branches see the same AL; failed call bypasses reload. (`cl-19b2`) |

### OVL_005E_2DFA

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 43/L123, 46/L126, 49/L129, 88/L213, 90/L216, 95/L228, 97/L232, 155/L393, 177/L465, 179/L467 | const+1 | same-code | Matching optimized code and data directives. (`equiv/7c-2.jsonl`) |
| 44/L124 | const+1 | claim-read | L124 y==0 writes 0 over 0 (`cl-fin2`) |
| 47/L127 | const+1 | claim-read | L127 x==0 writes 0 over 0 (`cl-fin2`) |
| 50/L130 | const+1 | case | Stored case 135: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:12; mine case 1`) |
| 128/L329 | const+1 | claim-read | L329 flags dead: L331 / L337 (`cl-fin2`) |
| 129/L330 | const+1 | case | Stored case 136: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:13; mine case 2`) |
| 151/L381 | const+1 | case | Stored case 137: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:14; mine case 3`) |
| 167/L423 | const+1 | case | Stored case 138: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:15; mine case 4`) |
| 178/L466 | const+1 | claim-read | L466 only decides L467 cmp; flags reset at L393 / L473 (`cl-fin2`) |
| 182/L471 | const+1 | claim-read | L471 array size only; loop bound is literal 8 (`cl-fin2`) |
| 275/L330 | invert | case | Stored case 136: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226j.log:7; mine case 2`) |
| 298/L466 | invert | claim-read | L466 inverted: flags reset at L393 / L473 (`cl-fin2`) |
| 344/L116 | remove | claim-read | L116 AH already 0 (L109); flags reset by L119 add8 (`cl-fin2`) |
| 345/L117 | remove | claim-read | L117 DI already = same AX (L110), DIR unchanged (`cl-fin2`) |
| 348/L123, 349/L126, 351/L129, 375/L169, 396/L213, 397/L216, 406/L228, 408/L232, 416/L243, 423/L252, 433/L267, 445/L296, 447/L300, 450/L304, 458/L319, 485/L393, 500/L412, 528/L465 | remove | same-code | Matching optimized code and data directives. (`equiv/7c-2.jsonl`) |
| 350/L128 | remove | claim-read | L128: y differs only if it was <0; then y>31h false both, flags reset at L132 (`cl-fin2`) |
| 399/L219 | remove | claim-read | L219 AH already 0 (L208 xor16 AX) (`cl-fin2`) |
| 409/L234 | remove | case | Stored case 139: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226j.log:8; mine case 12`) |
| 411/L237 | remove | case | Stored case 140: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226j.log:9; mine case 13`) |
| 418/L246 | remove | case | Stored case 141: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226j.log:10; mine case 14`) |
| 421/L249 | remove | claim-read | L249 DI already idx*7 (L240) (`cl-fin2`) |
| 425/L255 | remove | case | Stored case 142: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226j.log:11; mine case 15`) |
| 428/L258 | remove | claim-read | L258 DI already idx*7 (L249) (`cl-fin2`) |
| 430/L260 | remove | case | Stored case 139: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226j.log:12; mine case 12`) |
| 432/L262 | remove | case | Stored case 139: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226j.log:13; mine case 12`) |
| 434/L270 | remove | endless | Original sweep reached its CPU limit; the follow-up limit probe reported `endless`. (`reasons7b/auto.jsonl`) |
| 462/L329 | remove | claim-read | L329 removed: L331 / L337 (`cl-fin2`) |
| 463/L331 | remove | claim-read | L331 removed: L329 cmp16 with dx==T+2 leaves same equal-flags at the 0B25 call; else L337 (`cl-fin2`) |
| 490/L399 | remove | case | Stored case 143: unchanged C passed and the exact mutation failed. (`reasons7b/proof-20261226j.log:14; mine case 17`) |
| 492/L402 | remove | case | Stored case 144: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:24; mine case 5`) |
| 493/L403 | remove | case | Stored case 145: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:25; mine case 6`) |
| 496/L407 | remove | case | Stored case 146: unchanged C passed and the exact mutation failed. (`reasons7b/proof-2dfa-h12.log; mine case 18`) |
| 499/L411 | remove | case | Stored case 147: unchanged C passed and the exact mutation failed. (`reasons7b/proof-2dfa-h12.log; mine case 19`) |
| 503/L418 | remove | case | Stored case 148: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:28; mine case 7`) |
| 506/L422 | remove | case | Stored case 149: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:29; mine case 8`) |
| 518/L440, 519/L441 | remove | case | Stored case 150: unchanged C passed and the exact mutation failed. (`reasons7b/proof-2dfa-h12.log; mine case 20`) |
| 526/L455 | remove | case | Stored case 151: unchanged C passed and the exact mutation failed. (`reasons7b/proof-2dfa-h12.log; mine case 21`) |
| 527/L464 | remove | claim-read | L464 AL already = KEY (L578) (`cl-fin2`) |
| 535/L489 | remove | case | Stored case 152: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:33; mine case 9`) |
| 554/L528 | remove | case | Stored case 153: unchanged C passed and the exact mutation failed. (`cl-fin2/made.jsonl:34; mine case 10`) |

## Not verified

No live gameplay, hardware display timing, arbitrary layouts for the flagged reload, or independent PR review. The original sweeps and equivalence reports were reused, not rerun wholesale. Calls use the fixtures’ synthetic callbacks, not an assertion that every outside callee is integrated.
