# Packet 10 — nine overlay bodies and the resident stream driver

Zero credit. This packet registers ten readable-C bodies, their original-byte checker fixtures, and a synthetic regression for the resident driver. It changes no credit or accounting row and does not substitute for independent PR review.

Base: `f42c54a47bc324be4d06a620417ac1cda117f550`. The checker pins `GAME.OVR` and `START.EXE` before taking the individual body hashes below. Original game files, instruction listings, and captures are not included.

## Bodies

| Routine | Media span | File offset | Bytes / instructions | SHA-256 | Readable C / source packet |
| --- | --- | --- | --- | --- | --- |
| `RES_08AE_160B` | START.EXE (08AEh): [160Bh,1742h) | 00A2EBh | 311 / 125 | `4a11c30d1e3a2d8a8c486e8692c37eae4582ac0e11ce2d545e1b812917d262d3` | [resident_08ae_160b_dos16.c](../../src/game/platform/decode_channel_stream_entries_and_save_cursor.c) / `packet-160b` |
| `OVL_009E_02FA` | GAME.OVR (unit 009Eh): [02FAh,0ABBh) | 02B1E4h | 1985 / 911 | `9ce9d83e68edd4ddf42dbf1215f0e6f0450219a64b948c0604f39d6cc60a4bc5` | [overlay_u9e_handler_02fa_dos16.c](../../src/game/spells/dispatch_0160_key_sequence_by_selector.c) / `packet-8` |
| `OVL_0086_3092` | GAME.OVR (unit 0086h): [3092h,3097h) | 02A0AAh | 5 / 4 | `fc1e97b8fe4158fdf9a46de4d3a1b4a04602fb787f6793778bc6d2b7a758d780` | [overlay_u86_handler_3092_dos16.c](../../src/game/spells/return_from_empty_spell_handler.c) / `packet-7d` |
| `OVL_0025_054E` | GAME.OVR (unit 0025h): [054Eh,06AFh) | 007A21h | 353 / 124 | `176b070b0b8969975f2f30126aa7c2bbe61a19b7262ad9a583705f8d40e7d844` | [overlay_u25_handler_054e_dos16.c](../../src/game/encounters/load_ecl_picture_with_state_gates.c) / `packet-7d` |
| `OVL_0025_1A6F` | GAME.OVR (unit 0025h): [1A6Fh,1CC3h) | 008F42h | 596 / 191 | `0c419930c203908e08a74a47f3e610cb0531a1abf30d4d7337f469de4471b737` | [overlay_u25_handler_1a6f_dos16.c](../../src/game/party/prepare_party_flags_and_optionally_append_monster_clone.c) / `packet-7d` |
| `OVL_006F_01B8` | GAME.OVR (unit 006Fh): [01B8h,029Ah) | 01E19Eh | 226 / 84 | `25e7c2fe579b2c381ae74378f74155e051bb94c99132d2cc2ff2799e87d9fa26` | [overlay_u6f_handler_01b8_dos16.c](../../src/game/save/write_roster_text_file.c) / `packet-7d` |
| `OVL_006F_02AE` | GAME.OVR (unit 006Fh): [02AEh,032Fh) | 01E294h | 129 / 51 | `ef005d8298feecebd4c1a466d86c8006533fc43073c47b0f33ef263ffd9c6539` | [overlay_u6f_handler_02ae_dos16.c](../../src/game/save/check_save_directory_and_prompt_until_accepted_status.c) / `packet-7d` |
| `OVL_03B9_00A2` | GAME.OVR (unit 03B9h): [00A2h,048Fh) | 02E170h | 1005 / 404 | `f70bc8a6e2e1ba70bed94468ced97cddcc6e8a2a34fe1df8fa5149d5fc3fd9da` | [overlay_u3b9_handler_00a2_dos16.c](../../src/game/display/load_picture_bitmap_set.c) / `packet-7d` |
| `OVL_006A_0FBC` | GAME.OVR (unit 006Ah): [0FBCh,13D1h) | 0187EDh | 1045 / 459 | `5d8e5e1a76f4d0a86a5a428e0634c4e24c1494689e5ab06517d46fcda77a4874` | [overlay_u6a_handler_0fbc_dos16.c](../../src/game/display/build_and_show_party_effects_list.c) / `packet-7c` |
| `OVL_006F_1602` | GAME.OVR (unit 006Fh): [1602h,1CC5h) | 01F5E8h | 1731 / 658 | `644c274e5923a28bc22a58c90c2d21ae472ca1f63c6dc192ba80ef8f1ba24048` | [overlay_u6f_handler_1602_dos16.c](../../src/game/save/restore_selected_saved_game.c) / `packet-7c` |

## Who wrote and read the C

| Routine | Author | Static readings (UTC; all listed ranges are inclusive) |
| --- | --- | --- |
| `RES_08AE_160B` | Gemini Helium | `gpt-6.2-sol` / `rde-160B` 2026-12-26T07:51Z: +160Bh–+173Fh (125, planted instruction errors found); `claude-opus-5-6` / `rdf-160B` 2026-12-26T07:57Z: +160Bh–+173Fh (125, planted instruction errors found) |
| `OVL_009E_02FA` | Gemini Helium | `claude-opus-5-5` / `a-k009E02FA-1` 2026-12-25T15:50:32Z: +02FAh–+06DDh (457, plants 2/2); `claude-opus-5-5` / `a-k009E02FA-2` 2026-12-25T15:54:55Z: +06E0h–+0AB8h (454, plants 2/2); `claude-opus-5-6` / `b2-k009E02FA-1` 2026-12-25T16:05:34Z: +02FAh–+06DDh (457, plants 2/2); `claude-opus-5-6` / `b2-k009E02FA-2` 2026-12-25T16:08:34Z: +06E0h–+0AB8h (454, plants 2/2) |
| `OVL_0086_3092` | Gemini Helium | `claude-opus-5-5` / `a-7d1` 2026-12-25T19:44:30Z: +3092h–+3096h (4, plants 2/2); `claude-opus-5-6` / `b-7d1` 2026-12-25T19:18:41Z: +3092h–+3096h (4, plants 2/2) |
| `OVL_0025_054E` | Gemini Helium | `claude-opus-5-5` / `a-7d2` 2026-12-25T21:41:46Z: +054Eh–+06ACh (124, plants 2/2); `claude-opus-5-6` / `b-7d2` 2026-12-25T21:27:56Z: +054Eh–+06ACh (124, plants 2/2) |
| `OVL_0025_1A6F` | Gemini Helium | `claude-opus-5-5` / `a-7d2` 2026-12-25T21:41:46Z: +1A6Fh–+1CC0h (191, plants 2/2); `claude-opus-5-6` / `b-7d2` 2026-12-25T21:27:56Z: +1A6Fh–+1CC0h (191, plants 2/2) |
| `OVL_006F_01B8` | Gemini Helium | `claude-opus-5-5` / `a-7d1` 2026-12-25T19:44:30Z: +01B8h–+0297h (84, plants 2/2); `claude-opus-5-6` / `b-7d1` 2026-12-25T19:18:41Z: +01B8h–+0297h (84, plants 2/2) |
| `OVL_006F_02AE` | Gemini Helium | `claude-opus-5-5` / `a-7d1` 2026-12-25T19:44:30Z: +02AEh–+032Eh (51, plants 2/2); `claude-opus-5-6` / `b-7d1` 2026-12-25T19:18:41Z: +02AEh–+032Eh (51, plants 2/2) |
| `OVL_03B9_00A2` | Gemini Helium | `claude-opus-5-5` / `a-7d3` 2026-12-25T19:47:27Z: +00A2h–+048Ch (404, plants 2/2); `claude-opus-5-6` / `b-7d3` 2026-12-25T19:32:45Z: +00A2h–+048Ch (404, plants 2/2) |
| `OVL_006A_0FBC` | Gemini Helium | `claude-opus-5-5` / `a-7c6` 2026-12-25T23:21:06Z: +0FBCh–+13D0h (459, plants 2/2); `claude-opus-5-6` / `b-7c6` 2026-12-25T22:33:59Z: +0FBCh–+13D0h (459, plants 2/2) |
| `OVL_006F_1602` | Gemini Helium | `claude-opus-5-5` / `a-7c11` 2026-12-25T23:25:10Z: +1602h–+1CC4h (658, plants 2/2); `claude-opus-5-6` / `b-7c11` 2026-12-25T22:36:02Z: +1602h–+1CC4h (658, plants 2/2) |

These are C readings, not PR verdicts. For 160B the pinned `6901299e3` body uses word reads at `+160Bh` and `+1684h`, takes the update only when CL is zero, and repeats the subtract loop on no borrow. Both reports (`rde-160B`, `rdf-160B`) read the whole 125-instruction body, `+160Bh..+173Fh`, and each found the two planted changes in its copy. Both cover the live table-word read at `+162Ah`, the C default branch and the indexed word store at `+1688h` that can address `SI+15h`. Neither report establishes reachability on a shipped stream. The Sol reading also objects that an unsupported word cannot be resumed at its target; the VP explicitly ruled for an error status, not arbitrary target execution or an IP handoff.

## Identity or name

The VP ruling on `identity-72/PROPOSAL.md` (`RULING-IDENTITY-72.md`, 2026-12-25) supplies the split: seven proposed game identities and two overlay rows by name. The owner’s 18-row driver/helper ruling and the VP’s `RULING-160B-20261226T0739Z.md` put the resident row by name as a driver, not a game identity. (a) is a documented state dependency; (c) is a change enacted by the routine or through a call. None is a credit decision in this packet.

| Routine | Ruling | Factor 1: caller or installer | Factor 2: behavior and state, or reason for name only |
| --- | --- | --- | --- |
| `RES_08AE_160B` | By name — driver | `RES_08AE_157A` calls it near at `+15CCh`, on the [packet 9 timer chain](U_MIXED_PACKET_9_IDENTITIES.md#interrupt-reachability-closed-five-row-ruling). | Advances a device stream record; driver, not a game identity. See the dispatch limit below. |
| `OVL_009E_02FA` | By name | Far calls from `OVL_002F_01F6` at `+022Ch`, `OVL_0038_0058` at `+00CEh` and `OVL_005E_0000` at `+005Eh`. | A selector on the byte argument at `SS:[BP+0Ah]`. For example, `+0305h` goes to `+0317h` if the byte is nonzero; the zero arm passes the record argument and key `7Eh` to `009E:0160` at `+0311h`. Neither the selected state nor the record is intrinsic to the body. |
| `OVL_0086_3092` | By name | In `OVL_0086_3413`, the installer loads the `0096:0151` stub pointer at `+3787h/+378Ah` and stores AX at `DS:6C8Ch` (`+378Dh`) and DX at `DS:6C8Eh` (`+3790h`). | Empty handler apart from frame setup, teardown and far return; ruling retains it by name, not as an empty unit initialization. |
| `OVL_0025_054E` | With (a, c) | Far calls from `OVL_001C_03B4` at `+0442h`, `OVL_001C_0817` at `+0846h`, and `OVL_001C_1EF8` at six sites including `+2042h`. | Picture loader; calls `OVL_03B9_00A2` at `+05B4h/+0663h`. Factor (a) rests on the [post-load selector `DS:49FAh`](../formats/DOS_SAVGAM.md): `+05CAh` branches if it differs from 1 and `+0614h` branches if it equals 1. For the undocumented byte `DS:6AACh`, `+058Dh` skips the clear at `+058Fh` and the call at `+0594h` when the byte is zero. The body stores immediate 1 to `DS:84E3h` (`+05C0h`) and `DS:84E0h` (`+0636h`), and immediate 0 to `DS:84E1h` (`+06A4h`); [picture-path evidence](U1C_PICTURE_0856.md#paths-in-the-originals-order) documents constant writes to these cells, not game-level meanings. |
| `OVL_0025_1A6F` | With (c) | Far calls from `OVL_001C_2CCF` at `+2D65h` and `+2D74h`. | Loads and links a [monster record](U25_ENTRY18_1A6F.md#caller-and-effects). Writes 1 to `DS:84D4h` at `+1A75h` and clears `ES:[DI+10Dh]` for nonmatching members at `+1ABDh`. In nonzero mode it sets the clone’s `ES:[DI+10Dh]` to 1 at `+1B52h`, clears its next pointer via AX at `+1B5Dh/+1B62h`, then links the clone into the party by storing AX/DX to the tail record’s `ES:[DI+104h]`/`ES:[DI+106h]` at `+1BC6h/+1BCBh`. |
| `OVL_006F_01B8` | With (a) | Far call from `OVL_006C_306D` at `+327Eh`; near call from `OVL_006F_069E` at `+0779h`. | Writes the character-list file using the path at `DS:537Ah` (address passed starting at `+01CFh`); reads the drive byte at `DS:537Bh` at `+021Ch`. `+025Ch` skips writing an entry only on equality with `2Ah` (the list entry starts with `*`). |
| `OVL_006F_02AE` | With (a) | Near calls include `OVL_006F_0010` at `+0024h`, `OVL_006F_01B8` at `+01C0h` and `OVL_006F_1602` at `+160Ah/+19E7h`. | Checks the [save-disk path](SLOT_A_NATIVE_1983_FILENAME.md), using `DS:537Ah` (`+02BBh..+02CAh`) and the drive byte at `DS:537Bh` (`+0302h`). The `+0323h` equal branch exits for status 0; `+0329h` repeats for status other than 5 on the nonzero path. |
| `OVL_03B9_00A2` | With (a) | Far calls from `OVL_001C_0856` at `+08DFh`, `OVL_0025_054E` at `+05B4h/+0663h` and `OVL_0075_0006` at `+0047h`. | Loads a picture set. Reads the [saved ECL file byte](../formats/DOS_SAVGAM.md) at `DS:5376h` (`+0126h`) into the filename-building sequence; `+031Ah` branches on a nonzero EGA flag (`DS:4A1Eh`), `+0413h` branches when it is zero. |
| `OVL_006A_0FBC` | With (a) | Near call from `OVL_006A_13F1` at `+148Eh`. | Effect display: reads the party-head words `DS:5D96h/5D98h` at `+1006h/+1009h`, then reads the [effect-list pointer](EFFECT_LIST_NODE.md) from `ES:[DI+7Fh]` and `ES:[DI+81h]` at `+1032h/+1036h`. The nonzero combined pointer takes the branch at `+1047h`. |
| `OVL_006F_1602` | With (c) | Far call from `OVL_006C_0161` at `+0406h`. | Loads a saved game. Restores the [Monsters and Portraits bytes `DS:49F6h/49F5h`](U_MIXED_HELIUM_7B2_IDENTITIES.md) from [saved window 0, `+1FEh`](SLOT_A_POST_TRANSFER.md) with AL stores at `+18F5h/+1904h`. Copies the party-head words `DS:5D96h/5D98h` into the [active-character far pointer `DS:5D92h/5D94h`](OVL_0023_0239_CPU.md) with AX/DX stores at `+1B85h/+1B88h`. |

## Resident driver: dispatch and scope

`RES_08AE_160B` is the fifth driver row on the [closed interrupt chain](U_MIXED_PACKET_9_IDENTITIES.md#interrupt-reachability-closed-five-row-ruling): `13EA` reaches `1477` or `14EC`, both reach `157A`, and `157A` calls `160B` at `+15CCh`.

At `+161Eh`, unsigned BL ≥ FAh takes the dispatch path; the other path goes to the entry reader. At `+162Ah`, the original jumps through the word at `DS:[BX+0221h]`. The C reads that word at dispatch and has six cases for the START.EXE table targets: `164E`, `16AC`, `16B3`, `1645`, `162E`, and `167F`. Any other word ends with `PR_DOS16_TRANSFER` (unsupported jump target), without a normal near return or arbitrary guest execution. [The CTest regression](../../tests/recovered/test_res_08ae_160b_target.c) replaces the first table word with `1613h` and requires that exact status, unchanged entry CS:IP and stack pointer, and no RAM write beyond the save of SI at `+1614h`; the unchanged first entry `164Eh` follows the command sequence and returns normally.

Neither initial channel base (`022Dh` in `1477`, `03C7h` in `14EC`) is `020Ch`. That excludes `020Ch` on the first iteration of each channel loop, not on later iterations. In a constructed stream, the first `14EC` iteration passes `03C7h` through `157A`; `160B` target `1645h` adds the relative word `FE15h` to `DS:[0203h]=03C7h`, setting SI to `01DCh`. Target `167Fh` with index `25h` then stores `01DCh` at `DS:0201h`. An index-zero write of 1 to `[01DCh]` finishes the stream command sequence and reloads that saved SI at `+168Fh`. `157A` does not restore SI; `14EC` adds `30h` to the returned SI at `+1510h`, so its next iteration can call `160B` through `157A` with `SI=020Ch` when the counter at `[020Ch]` starts at 1.

The six words occupy `DS:0221h–022Ch`. Three store forms in the table-selected command paths can overlap them: case `167Fh` writes AX to `DS:[BX+SI]` at `+1688h`; case `162Eh` decrements that word at `+163Dh` when it is nonzero; cases `164Eh` and `1645h` clear 15 fixed word offsets from `SI+4h` through `SI+24h` at `+1650h..+167Ah` (using the rebased SI for `1645h`). With the zero-extended byte index, the indexed writes can overlap for `SI=0121h–022Ch`; at `SI=020Ch` indices `14h–20h` touch the table, including `15h` at its first word. The fixed stores can overlap for `SI=01FCh–0228h`, counting either byte of a word. At `SI=020Ch` their writes cover `0222h–022Dh`: the high byte of the first word and all five later words, plus the adjacent byte `022Dh` outside the table.

The C reads the live word at every dispatch: if an overwrite leaves any one of the six supported values, it executes that value’s case, even when that is not the original case for the slot. If the word is anything else, it ends with `PR_DOS16_TRANSFER` without a near return or a jump to the unsupported target. The START.EXE table is the parity baseline; whether a shipped game stream follows the constructed path has not been investigated.

## Checks

| Routine | Fixture | Stored cases | Instruction starts reached by returning cases | Refused call sites | Cross-compiler runs | Conditional directions not observed |
| --- | --- | --- | --- | --- | --- | --- |
| `RES_08AE_160B` | [RES_08AE_160B.json](../../tests/recovered/dos16_cases/RES_08AE_160B.json) | 21 | 125 | 0 | GCC -O0 and Clang -O2 PASS | 1724 not taken |
| `OVL_009E_02FA` | [OVL_009E_02FA.json](../../tests/recovered/dos16_cases/OVL_009E_02FA.json) | 181 | 911 | 140 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_0086_3092` | [OVL_0086_3092.json](../../tests/recovered/dos16_cases/OVL_0086_3092.json) | 1 | 4 | 0 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_0025_054E` | [OVL_0025_054E.json](../../tests/recovered/dos16_cases/OVL_0025_054E.json) | 34 | 124 | 10 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_0025_1A6F` | [OVL_0025_1A6F.json](../../tests/recovered/dos16_cases/OVL_0025_1A6F.json) | 30 | 191 | 10 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_006F_01B8` | [OVL_006F_01B8.json](../../tests/recovered/dos16_cases/OVL_006F_01B8.json) | 22 | 84 | 14 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_006F_02AE` | [OVL_006F_02AE.json](../../tests/recovered/dos16_cases/OVL_006F_02AE.json) | 27 | 51 | 8 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_03B9_00A2` | [OVL_03B9_00A2.json](../../tests/recovered/dos16_cases/OVL_03B9_00A2.json) | 67 | 404 | 27 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_006A_0FBC` | [OVL_006A_0FBC.json](../../tests/recovered/dos16_cases/OVL_006A_0FBC.json) | 84 | 459 | 36 | GCC -O0 and Clang -O2 PASS | None |
| `OVL_006F_1602` | [OVL_006F_1602.json](../../tests/recovered/dos16_cases/OVL_006F_1602.json) | 154 | 658 | 90 | GCC -O0 and Clang -O2 PASS | None |

621 stored cases, 3011 instruction starts reached by returning cases, and 335 distinct call sites checked under refusal. `RES_08AE_160B` has no outside call site. No new unreachable instruction entry is requested. The `+1724h` JNE in 160B has its next instruction as target; the address trace cannot distinguish its two outcomes.

The original-byte checker compares registers, full FLAGS and RAM at the compared boundaries and the outside-call sequence, including refused calls. It does not compare elapsed time or every individual memory access. The overlay classic C smoke and the dedicated 160B regression use synthetic state, not a game session.

### Memory access observations

The separate access observer ran on returning overlay cases, not the resident near-return row. The only reported differences in RAM read/write sets were missing reads, traced to the original instruction sites below; there were no write-set differences. Registers, FLAGS and RAM contents still agreed at the production checker boundaries. These are read-set observations, not equality of per-access trace or count.

- `OVL_006A_0FBC`: 24 whole-case and 48 stretch comparisons differed. `+0FCCh`/`+0FCFh` store AX/DX at `SS:[BP−8]`/`SS:[BP−6]` and `+0FD2h`/`+0FD5h` read them in stretch 1; `+1056h` stores AL to `SS:[BP−11h]` and `+1059h` reads it in stretches 3, 8 and 12. The C uses the just-written values. Examples: linear `36FF6h`–`36FF9h` and `E7FEDh`.
- `OVL_006F_01B8`: no whole-case difference; four stretch comparisons differed. `+01F8h` stores AX to `SS:[BP−106h]`, then `+01FCh` reads it in stretch 6 (example `E7EF8h`/`E7EF9h`). The C uses the status it just wrote and still reloads after outside calls.
- `OVL_006F_02AE`: no whole-case difference; seven stretch comparisons differed. `+02DAh` stores AX at `SS:[BP−2]`, and `+02DDh`/`+02E3h` test the word in stretch 3 (example `E7FFCh`/`E7FFDh`). The C tests the value just written and retains the reload for the later tests.

There is no call or intervening write to the same bytes within these store/read groups. The evaluation-order scanner marked 16 source matches as `OWN` in `OVL_03B9_00A2`; they are inspection sites, not differential failures. The GCC/Clang runs covered all stored cases, not every possible evaluation context.

## Mutation settlement

The nine overlay sweeps and equivalence reports used `src/recovered/dos16.h` blob `8ac3a90ebe48706339a7333c6c032a82a57acc61`, not main’s `ba89f21c89bdf01b6d32fb5a577ed58118d01340`. Main adds BL, relocated-segment, indirect-far and true-near call handling, nonreturning CALL/JMP, port/interrupt events (including the required next IP for returning events), and near/interrupt return helpers. No existing helper body changed. Grep of the nine C bodies and decoded listings found no IN, OUT, INT, near return or nonreturning call; none uses the added helpers. Their exact-case and full-state rechecks use the current main checker and header. The 160B sweep (rows17) and equivalence use the main header; its near return is declared.

Each sweep is counted once per mutation number, excluding the unchanged baseline. `same-code` is matching optimized code and data under the supplied equivalence model. `flags-safe` is a flag-lifetime check. `claim-read` records the matched independent reader’s reason, not an executed witness. `case` means the unchanged body passes and that exact mutation fails a stored case under the main checker. `endless` means the prior instrumented follow-up recorded repeated CPU/RAM state on a probed mutation before another outside call; it is not equivalence. Its summary carries the result and mutation ID, not the two state snapshots. `layout` applies only to the named pinned placements. The undefined out-of-bounds mutant is listed as open and excluded from the settled-ground count.

## Sweep totals

| Routine | Mutations | Detected by original sweep | Did not compile | Survived | Original CPU limit IDs | Changes left |
| --- | --- | --- | --- | --- | --- | --- |
| `RES_08AE_160B` | 190 | 155 | 8 | 23 | n77, n96, n142, n177 | 27 |
| `OVL_009E_02FA` | 386 | 362 | 4 | 19 | n247 | 20 |
| `OVL_0086_3092` | 5 | 4 | 0 | 1 | — | 1 |
| `OVL_0025_054E` | 171 | 148 | 5 | 18 | — | 18 |
| `OVL_0025_1A6F` | 197 | 184 | 1 | 9 | n80, n128, n131 | 12 |
| `OVL_006F_01B8` | 122 | 117 | 0 | 4 | n115 | 5 |
| `OVL_006F_02AE` | 78 | 74 | 0 | 4 | — | 4 |
| `OVL_03B9_00A2` | 417 | 369 | 10 | 35 | n75, n296, n370 | 38 |
| `OVL_006A_0FBC` | 371 | 349 | 5 | 16 | n258 | 17 |
| `OVL_006F_1602` | 581 | 540 | 8 | 33 | — | 33 |

2518 mutations: 2302 detected by the original sweeps, 41 did not compile, 162 survived and 13 reached a CPU limit. Of the 175 changes left, 174 are settled: 37 case, 50 claim-read, 1 coordinator-read, 9 endless, 6 flags-safe, 1 layout, 69 same-code, 1 unused-element. `OVL_006A_0FBC` n114 is open (changed C is undefined if the scan reaches index 14); it is not counted as settled.

`OVL_006F_01B8` n115 and `OVL_03B9_00A2` n75/n296 reached CPU limits originally; exact replays detected them with stored cases 17 and 23, respectively. `OVL_009E_02FA` n247 retains its original CPU-limit result and has a same-code ground. `OVL_006A_0FBC` n258 has the later repeated-state receipt.

## Exact grounds

C line numbers are in the pinned bodies. Multiple numbers share a row only when both the ground and the source agree.

Reader packs `cl-late1` (claude-opus-5-5, 12/12 planted errors) and `cl-late2` (gpt-6.2-sol, 8/8) supplied the checked late claims. The 160B claim source is packet 9’s claim record on the same C lines. The coordinator supplied the 0FBC n114 and 1602 n545 grounds.

### RES_08AE_160B

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 4/L17, 5/L17, 6/L18, 7/L18, 11/L37, 14/L39, 36/L56, 40/L77, 45/L88, 47/L90, 59/L111, 76/L168, 83/L195 | const+1 | same-code | Matching optimized code and data directives. (`packet-160b/equiv.jsonl`) |
| 38/L69 | const+1 | claim-read | L69 changes the product only when CL isn't zero. L90–L91 then suppress every use of that DI as a destination; L121 restores stream DI. With CL=0 both products are zero even if the stream/channel aliases RAM (+16CD/+16F6/+1734). (`packet-9/claims-read.txt`) |
| 69/L149 | const+1 | claim-read | The C cutoff stays FAh (L150); dispatch SUB L155 or note SHR L67 replaces the flags before they can be observed (+161B/+1625/+16C9). (`packet-9/claims-read.txt`) |
| 77/L169 | const+1 | endless | Original sweep hit its CPU limit; follow-up `limit` result `endless`. (`reasons7b/auto.jsonl`) |
| 96/L169 | invert | endless | Original sweep hit its CPU limit; follow-up `limit` result `endless`. (`reasons7b/auto.jsonl`) |
| 103/L26, 125/L77, 131/L88, 132/L90, 146/L111, 176/L168, 186/L195 | remove | same-code | Matching optimized code and data directives. (`packet-160b/equiv.jsonl`) |
| 142/L105, 177/L171 | remove | endless | Original sweep hit its CPU limit; follow-up `limit` result `endless`. (`reasons7b/auto.jsonl`) |
| 166/L149 | remove | claim-read | Same L150 cutoff without CMP; on both paths L67 or L155 fully replaces the flags before a boundary (+161B). (`packet-9/claims-read.txt`) |

### OVL_009E_02FA

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 121/L67, 123/L69, 125/L71, 127/L73, 129/L75, 131/L77, 133/L79, 249/L120, 251/L122, 253/L124, 255/L126, 257/L128, 259/L130, 313/L159, 315/L161, 317/L163, 319/L165, 321/L167, 323/L169 | const+1 | same-code | Matching optimized code and data directives. (`equiv/8b.jsonl`) |
| 247/L118 | const+1 | same-code | The optimized-code and data receipt says SAME. The mutation replaces sizeof(c7[0]) with sizeof(c7[1]); the array element type and size do not change. The original sweep logged a CPU limit, not a detected difference. (`equiv/8b.jsonl`) |

### OVL_0086_3092

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 3/L8 | remove | same-code | Matching optimized code and data directives. (`equiv/d7.jsonl`) |

### OVL_0025_054E

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 28/L107 | const+1 | claim-read | L107 flags overwritten by cmp at L112 (state1==0) or xor ah,ah L120; no call between (`cl-late1`) |
| 33/L128 | const+1 | claim-read | L128 flags overwritten by cmp L133 or cmp L169; no call between (`cl-late1`) |
| 35/L133 | const+1 | claim-read | L133 flags overwritten by cmp L136 or cmp L153 (`cl-late1`) |
| 51/L169 | const+1 | claim-read | L169 flags overwritten by xor L172 or cmp L185 (`cl-late1`) |
| 57/L199 | const+1 | claim-read | L199 flags overwritten by cmp L202 or cmp16 L217 (`cl-late1`) |
| 115/L107 | remove | claim-read | The reader gives the same flag lifetime as n28: CMP at L112 on the state1=0 arm, or XOR at L120 on the other arm, overwrites all six arithmetic flags before a call. (`cl-late1`) |
| 116/L109 | remove | claim-read | ES:DI already loaded at L104 from the same [bp+6], nothing written between (`cl-late1`) |
| 123/L128 | remove | claim-read | The reader gives the same flag lifetime as n33: CMP L133 or CMP L169 overwrites the flags of L128 before a call. (`cl-late1`) |
| 124/L130 | remove | claim-read | ES:DI loaded at L125, only reads between (`cl-late1`) |
| 125/L133 | remove | claim-read | The reader gives the same flag lifetime as n35: CMP L136 or CMP L153 overwrites the flags of L133. (`cl-late1`) |
| 133/L169 | remove | claim-read | The reader gives the same flag lifetime as n51: XOR L172 or CMP L185 overwrites the flags of L169. (`cl-late1`) |
| 135/L172 | remove | case | Stored case 33: unchanged C passed; this exact mutation failed. (`cl-late1/made.jsonl:1; mine case 1`) |
| 137/L176 | remove | claim-read | equal path returns with xor ah,ah flags (0 result) = cmp equal flags; unequal path cmp L185 overwrites (`cl-late1`) |
| 140/L199 | remove | claim-read | The reader gives the same flag lifetime as n57: CMP L202 or CMP L217 overwrites the flags of L199. (`cl-late1`) |
| 146/L214 | remove | claim-read | L211/L212 write DS:84EA/84E0, cannot alias DS:49D6..49D9; ES:DI same (`cl-late1`) |
| 152/L229 | remove | claim-read | AX already 3 from L227 (`cl-late1`) |
| 158/L238 | remove | claim-read | ES:DI from L214, only read/cmp between (`cl-late1`) |
| 159/L239 | remove | case | Stored case 34: unchanged C passed; this exact mutation failed. (`cl-late1/made.jsonl:2; mine case 2`) |

### OVL_0025_1A6F

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 80/L70, 128/L165, 131/L171 | remove | endless | Original sweep hit its CPU limit; follow-up `limit` result `endless`. (`reasons7b/auto.jsonl`) |
| 130/L170 | remove | claim-read | ES:DI from L167, L168 only reads (`cl-late1`) |
| 146/L196 | remove | case | Stored case 24: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:2; mine case 1`) |
| 158/L212 | remove | case | Stored case 25: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:3; mine case 2`) |
| 160/L214 | remove | case | Stored case 26: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:4; mine case 3`) |
| 163/L217 | remove | case | Stored case 27: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:5; mine case 4`) |
| 165/L219 | remove | case | Stored case 28: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:6; mine case 5`) |
| 167/L221 | remove | case | Stored case 29: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:7; mine case 6`) |
| 174/L230 | remove | case | Stored case 30: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:8; mine case 7`) |
| 182/L248 | remove | claim-read | ES:DI from L240, L241 only reads (`cl-late1`) |

### OVL_006F_01B8

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 32/L138 | const+1 | same-code | Matching optimized code and data directives. (`equiv/d7.jsonl`) |
| 94/L119 | remove | case | Stored case 22: unchanged C passed; this exact mutation failed. (`cl-late1/made.jsonl:10; mine case 1`) |
| 100/L130 | remove | claim-read | AX always equals word just written to [bp-4] (L124/L126 or L158/L160); or16 flags same (`cl-late1`) |
| 103/L138 | remove | claim-read | flags overwritten by xor16 L147 or or16 L131 before any call (`cl-late1`) |
| 115/L160 | remove | case | Stored case 17: unchanged C passed; this exact mutation failed. (`reasons7b/auto.jsonl`) |

### OVL_006F_02AE

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 18/L87 | const+1 | claim-read | status!=0: cmp L89 overwrites; status==0: cmp L96 overwrites; no call between (`cl-late1`) |
| 72/L87 | remove | same-code | Matching optimized code and data directives. (`equiv/d7.jsonl`) |
| 74/L95 | remove | case | Stored case 26: unchanged C passed; this exact mutation failed. (`cl-late1/made.jsonl:11; mine case 1`) |
| 75/L96 | remove | case | Stored case 27: unchanged C passed; this exact mutation failed. (`cl-late1/made.jsonl:12; mine case 2`) |

### OVL_03B9_00A2

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 64/L237, 66/L241, 73/L259, 80/L268, 84/L271, 89/L275, 92/L278, 110/L314, 115/L325, 127/L403 | const+1 | same-code | Matching optimized code and data directives. (`equiv/d7.jsonl`) |
| 72/L258 | const+1 | claim-read | AL overwritten by load_entry_ptr L264 or set_al L436 before any use; cmp uses literal 1 (`cl-late1`) |
| 75/L261 | const+1 | case | Stored case 23: unchanged C passed; this exact mutation failed. (`reasons7b/auto.jsonl`) |
| 90/L276 | const+1 | case | Stored case 37: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:11; mine case 4`) |
| 276/L226 | remove | claim-read | AX=0 from L218 and [bp-11]=0 from L219; writes L220-224 do not touch bp-11 (`cl-late1`) |
| 282/L237, 284/L241, 295/L259, 301/L275, 302/L278, 324/L314, 331/L325, 352/L354, 383/L400, 384/L403, 391/L411 | remove | same-code | Matching optimized code and data directives. (`equiv/d7.jsonl`) |
| 285/L243 | remove | claim-read | ES:DI from L239, only read/cmp between (`cl-late1`) |
| 291/L254 | remove | case | Stored case 38: unchanged C passed; this exact mutation failed. (`cl-late1/made.jsonl:13; mine case 1`) |
| 294/L258 | remove | claim-read | The reader gives the same AL lifetime as n72: load_entry_ptr at L264 or set_al at L436 replaces AL before use, and the comparison uses a literal 1. (`cl-late1`) |
| 296/L261 | remove | case | Stored case 23: unchanged C passed; this exact mutation failed. (`reasons7b/auto.jsonl`) |
| 318/L301 | remove | claim-read | ES:DI from L297, L298/L299 store exactly that DI/ES (`cl-late1`) |
| 332/L328 | remove | claim-read | bm12==1: inc16 L331 overwrites all but CF, CF=0 after cmp L325 (x,0) as after cmp(1,1); else add16 L350 (`cl-late1`) |
| 333/L330 | remove | claim-read | AX = value written to [bp-20] at L322 (`cl-late1`) |
| 368/L376 | remove | case | Stored case 39: unchanged C passed; this exact mutation failed. (`cl-late1/made.jsonl:15; mine case 2`) |
| 369/L378 | remove | flags-safe | No use of changed arithmetic flags before a complete replacement, per the flag-rule check. (`flagrule/flagsafe.py`) |
| 370/L380 | remove | endless | Original sweep hit its CPU limit; follow-up `limit` result `endless`. (`reasons7b/auto.jsonl`) |
| 382/L399 | remove | case | Stored case 40: unchanged C passed; this exact mutation failed. (`cl-late1/made.jsonl:16; mine case 3`) |
| 399/L428 | remove | claim-read | AL overwritten at L436 (break) or L264 entry_off (next round) before use (`cl-late1`) |
| 400/L429 | remove | claim-read | break: cmp L442 overwrites; else inc8 then shl16 (n=3) L71 overwrites all incl CF (`cl-late1`) |

### OVL_006A_0FBC

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 29/L81 | const+1 | case | Stored case 81: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:1; mine case 1`) |
| 33/L85 | const+1 | case | Stored case 82: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:2; mine case 2`) |
| 39/L91 | const+1 | case | Stored case 83: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:3; mine case 3`) |
| 49/L107 | const+1 | same-code | Matching optimized code and data directives. (`equiv/7c-3.jsonl`) |
| 51/L111 | const+1 | claim-read | L111 flags die at L122 on scan, or at L143 on the found exit; the index-limit exit bypasses L111. No intervening call or flag-consuming arithmetic. (`cl-late2`) |
| 70/L163 | const+1 | unused-element | The reader notes that L163 adds a zero-initialized element to the host array while L179 still visits only indices 0–13; the new element is never read. (`cl-late2`) |
| 114/L179 | const+1 | open-undefined | The change extends the loop to index 14; if no earlier entry matches, it reads map[14] past the 14-element array and the changed C has undefined behavior. The delivered C does not read that index. This mutation is open, not settled. (`coordinator`) |
| 135/L256 | const+1 | claim-read | L256: nonzero match gives CF=0 for either compare and L258 INC replaces the other five flags. Zero match skips the calls and L243 replaces all flags on the next test. (`cl-late2`) |
| 238/L107, 246/L122 | remove | flags-safe | No use of changed arithmetic flags before a complete replacement, per the flag-rule check. (`flagrule/flagsafe.py`) |
| 239/L111 | remove | claim-read | Same L111 lifetime as n51: L122 redefines flags on scan and L143 on the found exit, before any observer. (`cl-late2`) |
| 248/L125 | remove | same-code | Matching optimized code and data directives. (`equiv/7c-3.jsonl`) |
| 258/L138 | remove | endless | Original sweep hit its CPU limit; follow-up `limit` result `endless`. (`reasons7b/auto.jsonl`) |
| 291/L221 | remove | claim-read | L221 reloads the AX just stored to OUTER_OFF (L217 or L302–305 back edge); the intervening segment store is to distinct SS bytes and there is no call. (`cl-late2`) |
| 304/L242 | remove | claim-read | L242 reloads the AX just stored to NODE_OFF, on initial entry and on the back edge L273–277; the intervening segment store is disjoint and no call intervenes. (`cl-late2`) |
| 305/L243 | remove | case | Stored case 84: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:4; mine case 4`) |
| 337/L309 | remove | claim-read | The only path to L309 is the zero exit from L222–224, with AX=0 and the same six flags as XOR AX,AX. No intervening flag or AX change. (`cl-late2`) |

### OVL_006F_1602

| Mutation / C line | Kind | Ground | Reason and receipt |
| --- | --- | --- | --- |
| 66/L157 | const+1 | claim-read | At L157–160, 4Ah takes the exit and L165 replaces flags. Every continuing ch has identical CF for subtraction of 4Ah or 4Bh; INC replaces the remaining flags before the next slot call. (`cl-late2`) |
| 135/L291, 239/L537 | const+1 | same-code | Matching optimized code and data directives. (`equiv/7c-3.jsonl`) |
| 199/L434 | const+1 | case | Stored case 148: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:5; mine case 1`) |
| 205/L456 | const+1 | case | Stored case 149: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:6; mine case 2`) |
| 208/L472 | const+1 | case | Stored case 150: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:7; mine case 3`) |
| 209/L473 | const+1 | case | Stored case 151: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:8; mine case 4`) |
| 213/L481 | const+1 | case | Stored case 151: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:9; mine case 5`) |
| 232/L522 | const+1 | claim-read | L522 flags die on the nonnegative arm at L525–527 before the call, or on the negative arm at L537 before either loop continuation or exit. (`cl-late2`) |
| 233/L523 | const+1 | case | Stored case 150: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:10; mine case 6`) |
| 388/L193 | remove | claim-read | L193 OR leaves AL unchanged. Nonzero breaks to L205–206 letter CMP; zero goes through L197–198 letter CMP before any call, retry, or return. (`cl-late2`) |
| 418/L274 | remove | claim-read | L274 repeats L271 LES; intervening L273 writes DS:49F6, physically distinct from DS:49D2..49D5 even if the loaded ES pointer aliases either. (`cl-late2`) |
| 421/L277 | remove | claim-read | L277 repeats L274 LES; intervening L276 writes DS:49F5, disjoint from the pointer bytes. The ES read does not write RAM. (`cl-late2`) |
| 429/L291, 460/L342, 571/L537 | remove | flags-safe | No use of changed arithmetic flags before a complete replacement, per the flag-rule check. (`flagrule/flagsafe.py`) |
| 475/L383 | remove | claim-read | L383 reloads the AX just stored to LOC_PTR on entry and back edge; only the disjoint segment-word store intervenes. (`cl-late2`) |
| 501/L436 | remove | case | Stored case 152: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:11; mine case 7`) |
| 503/L443 | remove | case | Stored case 152: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:12; mine case 8`) |
| 507/L449 | remove | claim-read | L449 reloads AX from the DS:5D92 word just written on either entry or back edge; only the disjoint DS:5D94 store intervenes. (`cl-late2`) |
| 513/L458 | remove | case | Stored case 152: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:13; mine case 9`) |
| 515/L462 | remove | case | Stored case 152: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:14; mine case 10`) |
| 517/L464 | remove | case | Stored case 152: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:15; mine case 11`) |
| 523/L474 | remove | case | Stored case 150: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:16; mine case 12`) |
| 525/L479 | remove | case | Stored case 153: unchanged C passed; this exact mutation failed. (`cl-late2/made.jsonl:17; mine case 13`) |
| 544/L504 | remove | layout | L504 reloads the index read at L498 after the L502 word store at DS:[6AAEh + 4×idx]. In layouts 0 and 1, BP is 7FFEh or 6FFEh after PUSH BP: SS:[BP−1C9h] is 1 modulo 4, versus 2 or 3 for the store bytes. In layout 3, the pinned store range D7CDEh–D80DBh is disjoint from the index at E1F3Bh (BP=2104h). Open outside those pinned placements. (`cl-late2`) |
| 545/L505 | remove | coordinator-read | AH is 0 since L499; L500 to L502 change DI and RAM only, L504 changes AL only, so L505 leaves AX as it is, and L506 replaces all six flags (`coordinator`) |
| 556/L517 | remove | case | Stored case 154: unchanged C passed; this exact mutation failed. (`reasons7b/proof-20261226h.log:14; mine case 14`) |
| 557/L518 | remove | claim-read | L518 AH is already zero from L512; L513–517 do not change it. The two shifts overwrite the XOR flags even if L517 reloads an aliased index. (`cl-late2`) |
| 560/L522 | remove | claim-read | L522 removal changes only flags; L525–527 overwrite them before the nonnegative-arm call, and L537 overwrites them on the negative arm before the back edge or exit. (`cl-late2`) |
| 561/L524 | remove | claim-read | L524 repeats L517 with no intervening write or call (including on aliasing inputs). CMP does not modify AX. (`cl-late2`) |
| 562/L525 | remove | same-code | Matching optimized code and data directives. (`equiv/7c-3.jsonl`) |
| 567/L530 | remove | claim-read | L530 AH is already zero from L525; PUSH/AL changes leave AH alone and L531–532 replace XOR flags before the call. L529 still reloads idx if a push aliases it. (`cl-late2`) |

## Not verified

No live gameplay, original stream corpus audit, hardware timing, IRQ delivery, or arbitrary jump-table execution. A layout-limited mutation remains open outside pinned placements. Prior sweeps and equivalence comparisons were reused, not rerun wholesale. Full CI and independent PR review are not represented by these assembly receipts.
