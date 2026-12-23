# Ten routines in units 0x1C, 0x33, 0x38, 0x7D, 0x9E and 0x3C6: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP ruled on them at `bb4e4b54` on 2026-12-22: nine accepted, and `OVL_03C6_00E3` rejected for now. The ruling is posted on PR #2341. The strict credit of the nine rests on the checker under "C and checks", which runs the original instructions; `OVL_03C6_00E3` has no credit. Each row stands or falls on its own.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001C_0BD1` | [0BD1h,0C6Dh) | 1917h | 156 | 59 | `1562b699f2492174f6d398a3d0b8208c4bf4a27f8e0b8fa24d8c5bab4f912699` |
| `OVL_0033_1244` | [1244h,12E1h) | D815h | 157 | 63 | `5d08e7bcabe9c7dd735f867acd4c25d2d807eb034bb705f2dba097b45a0caf01` |
| `OVL_0038_09C0` | [09C0h,0A3Dh) | F61Bh | 125 | 52 | `d089ea6db19457c4a3c0f720eb001eb6530247d6ed98f4c6e41b777483422601` |
| `OVL_0038_10DE` | [10DEh,1168h) | FD39h | 138 | 60 | `814e17d09ed4b1022515a5c2e1f9933048504b1b1ff44c6e6cddba49caa58b95` |
| `OVL_007D_0B0A` | [0B0Ah,0BB2h) | 248D6h | 168 | 63 | `4f5d07f8b77a45d5dc187bc856afbbd6b1d87d211b106dbea4d5bfc17f724dd6` |
| `OVL_009E_0C4F` | [0C4Fh,0CB7h) | 2BB39h | 104 | 41 | `6e70e2a2148a8607192e7504ec137040a45e28a52ca2e4079abd5c1a76b82ddf` |
| `OVL_009E_0CB7` | [0CB7h,0D63h) | 2BBA1h | 172 | 65 | `068649fe2460a0dbe49e10fc5792e8e03c6c7bf02bc70ae62d9ef3d64d7a4ab5` |
| `OVL_009E_0D63` | [0D63h,0DE3h) | 2BC4Dh | 128 | 53 | `8f4aced71a850dfa923a0baaf8d791144e3c18babe75007143729dda247e1485` |
| `OVL_03C6_00E3` | [00E3h,0105h) | 3081Dh | 34 | 17 | `ef7cbd4711c8a9a217975236f84b5647a8c5cf95050040bd56e9ce5acdef61b0` |
| `OVL_03C6_0AF8` | [0AF8h,0BE7h) | 31232h | 239 | 98 | `14146584bb1bcf13f463c8fad5cf991fc1ba50029fd17f7e21683cc9d800b674` |

## Factor 1: reached from game code

Two rows are handlers in the effect table at `DS:6828h`, stored by credited `OVL_0038_31A2` ([U38_EFFECTS_INSTALL_31A2.md](U38_EFFECTS_INSTALL_31A2.md)). Slot = (cell - 6828h) / 4. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | `MOV DX` | Store offset | Store segment | Cell | Slot | Stub | Entry | Relocated segment word |
|---|---|---|---|---|---|---|---|---|---|
| `OVL_0038_09C0` | +3304h | +3307h | +330Ah | +330Dh | `DS:6898h` | 28 | `0041:0098` | 24 | +3308h |
| `OVL_0038_10DE` | +33C7h | +33CAh | +33CDh | +33D0h | `DS:68D4h` | 43 | `0041:00D9` | 37 | +33CBh |

In unit 0x38's code, each of the four cell addresses `6898h`, `689Ah`, `68D4h` and `68D6h` occurs as a byte pair exactly once, in its store.

The other eight are called directly. Every far call listed carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status in `function_backlog_reconciliation.csv` |
|---|---|---|
| `OVL_001C_0BD1` | near, `OVL_001C_2F2D` +304Eh, after `CMP AL,20h` at +3049h | `game_verified` |
| `OVL_0033_1244` | near, `OVL_0033_1E31` +1EDEh | `game_evidenced` |
| `OVL_007D_0B0A` | near, `OVL_007D_0C9A` +0DC3h | `game_evidenced` |
| `OVL_009E_0C4F` (stub `00B0:0039`) | far, `OVL_001C_2775` +2998h | `game_verified` |
| `OVL_009E_0CB7` (stub `00B0:003E`) | far, `OVL_005E_1406` +16D3h; `OVL_0086_08C3` +09D7h | `game_evidenced`, both |
| `OVL_009E_0D63` (stub `00B0:0043`) | 15 sites, among them far, `OVL_001C_2775` +286Ch, +28BDh, +2916h, and credited `OVL_0038_1BA8` +1C31h | `game_verified`; strict credit |
| `OVL_03C6_00E3` (stub `03E0:002A`) | far, `OVL_006C_382D` +385Ah; `OVL_0077_0AB3` +0D10h | `game_evidenced`, both |
| `OVL_03C6_0AF8` (stub `03E0:0057`) | 9 far sites, among them `OVL_002F_09DF` +0BC3h, `OVL_0031_07F2` +0AB3h, `OVL_005E_1884` +18D4h, `OVL_0086_0C20` +0DE8h | `game_evidenced`, all |

## Factor 2: operates on documented game state

"C" is a character record. "N" is the effect node that the dispatcher passes at [BP+8].

| Function | What the body itself does with documented state | Where |
|---|---|---|
| `OVL_001C_0BD1` | It is script opcode 20h, NEWECL ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)). Copies the map ID `DS:84DC` into window 0 at +1E4h, and later stores a new map ID in `DS:84DC` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md) documents both). Sets the script stop byte `DS:442E` | +0BE0h..+0BE9h, +0BFCh; +0C5Ah |
| `OVL_0033_1244` | Compares `DS:49FA`, a byte saved in SAVGAM at 3206h ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), with 1 twice, and branches. Allocates the grid whose pointer is `DS:6716/6718`, which credited `OVL_0033_11B4` reads ([U33_GRID_DRIVER_11B4.md](U33_GRID_DRIVER_11B4.md)), and sets its bytes 4 to 6 | +124Ah, +12CCh; +12AAh..+12C7h |
| `OVL_0038_09C0` | Compares the current spell ID `DS:681B` with 0 and branches ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)). Reads N+3, decrements it and tests the result; credited `OVL_009E_0E52` writes that byte ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md)) | +09DDh; +09CCh, +0A15h, +0A1Ch |
| `OVL_0038_10DE` | Compares C+10h, the byte shown as STR ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), with 3, and decrements it when it is above 3 | +1104h, +112Eh |
| `OVL_007D_0B0A` | Walks the party list from its head `DS:5D96/5D98` through each record's next pointer at C+104h ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md), [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), counting down one byte per member at `DS:6DCF` + position | +0B14h, +0B98h; +0B33h |
| `OVL_009E_0C4F` | Reads C+111h, an input of PARTYSTRENGTH ([U1C_PARTY_STRENGTH_12C6.md](U1C_PARTY_STRENGTH_12C6.md)), and compares it with a sum that includes the roll in `DS:6822`. The caller takes C from the party list, starting at `DS:5D96` | +0C90h, +0CA6h |
| `OVL_009E_0CB7` | Tests C+10Eh, the byte by which `RES_00BA_23DB` counts the party ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)), and adds C+110h, also an input of PARTYSTRENGTH, to the roll in `DS:6822`. `OVL_0086_08C3` passes the active character `DS:5D92/5D94` as C | +0D08h; +0D41h |
| `OVL_009E_0D63` | It is the saving throw, described below. Adds signed C+101h and an argument to the roll in `DS:6816` and compares the total with C+6Dh + index. Credited `OVL_009B_0255` fills the five bytes at +6Dh from a table ([U9B_RECORD_TABLE_0255.md](U9B_RECORD_TABLE_0255.md)). `OVL_001C_2775` +28BDh passes the active character as C | +0D90h..+0DA7h; +0DC6h, +0DCAh |
| `OVL_03C6_00E3` | Compares the EGA flag `DS:4A1E` with 1, and sets two palette registers only then ([RESIDENT_VIDEO_INIT_4426.md](RESIDENT_VIDEO_INIT_4426.md) sets the flag and describes this routine) | +00E6h, +00E9h |
| `OVL_03C6_0AF8` | Reads C+BFh, the party slot, and follows the pointer at C+108h ([DOS_CHARACTER.md](../formats/DOS_CHARACTER.md) documents both). Compares byte 9 of the record it points to with its argument, and stores the argument there when they differ | +0BD1h; +0B4Ah, +0B7Dh..+0B93h |

### `OVL_009E_0D63` is the saving throw

The VP identified it in the ruling. The body follows the AD&D rule step by step:

| Step | Where |
|---|---|
| Rolls 1 to 20: calls `OVL_009E_0DE3` with 1 and 14h | +0D69h..+0D73h |
| A roll of 1 always fails | +0D79h..+0D7Dh |
| A roll of 20 always succeeds | +0D83h..+0D87h |
| Otherwise adds signed C+101h and a signed argument to the roll | +0D8Dh..+0DA7h |
| Succeeds when the byte at C+6Dh + category is not above the total | +0DBDh..+0DD0h |

This names three pieces of state for later rows:

- **C+6Dh..+71h:** the five saving throws, one per category.
- **C+101h:** the saving-throw bonus, signed.
- **`DS:6816`:** the modified roll.

The caller passes the category in [BP+8] and the argument that is added in [BP+6]. The effect handlers called at +0DBAh can change `DS:6816` before the comparison.

### `OVL_03C6_00E3` is rejected for now

It only tests a display flag and sets two palette registers, and its unit has no settled owner (`game_or_other_library_unresolved`). Nothing in the body separates game code from a graphics library. Its C stays at zero credit. The row reopens if the owner of unit 0x3C6 is settled, or if a caller shows a game-specific purpose. The accepted `OVL_03C6_0AF8` is in the same unit and counts as evidence for that.

## C and checks

All ten are by Qwen3.8-Flash-Next Coder, run locally from the disassembly. The checker is `check_dos16_handlers.py ROW`.

| Function | C | Cases | Instructions reached |
|---|---|---|---|
| `OVL_001C_0BD1` | `overlay_u1c_handler_0bd1_dos16.c` | 28 | 59 of 59 |
| `OVL_0033_1244` | `overlay_u33_handler_1244_dos16.c` | 49 | 63 of 63 |
| `OVL_0038_09C0` | `overlay_u38_handler_09c0_dos16.c` | 48 | 52 of 52 |
| `OVL_0038_10DE` | `overlay_u38_handler_10de_dos16.c` | 48 | 60 of 60 |
| `OVL_007D_0B0A` | `overlay_u7d_handler_0b0a_dos16.c` | 45 | 63 of 63 |
| `OVL_009E_0C4F` | `overlay_u9e_handler_0c4f_dos16.c` | 40 | 41 of 41 |
| `OVL_009E_0CB7` | `overlay_u9e_handler_0cb7_dos16.c` | 44 | 65 of 65 |
| `OVL_009E_0D63` | `overlay_u9e_handler_0d63_dos16.c` | 42 | 53 of 53 |
| `OVL_03C6_00E3` | `overlay_u3c6_handler_00e3_dos16.c` | 42 | 17 of 17 |
| `OVL_03C6_0AF8` | `overlay_u3c6_handler_0af8_dos16.c` | 53 | 98 of 98 |

It runs the original instructions and the C from the same state, and compares 1 MiB of RAM, all 14 CPU fields and the state at every outside call. Outside calls are stubs.

The coordinator wrote the checker, the helpers in `src/recovered/dos16.h` (this change adds `cbw`, `dec8`, `inc8`, `or16`, `flag_c`, `get_dl` and `set_dl`), the public functions, the C test and this document, and, in the C of `OVL_001C_0BD1`, removed one unused helper function and three unused constants and rewrote the comment on the stack frame, which was wrong.

Changes to the generated cases:

- 32 cases were dropped because the original reads or writes past 1 MiB in them, which this checker does not model: 22 of `001C_0BD1`, 4 of `03C6_0AF8`, 3 of `009E_0CB7`, 2 of `009E_0C4F` and 1 of `009E_0D63`. Every instruction is still reached without them.
- All 9 generated cases of `007D_0B0A` were replaced. 8 of them had the same problem, and the ninth reached only 31 of 63 instructions. The 45 new cases build party lists of 0 to 8 members.

- 2 cases were added to `0038_10DE` (C+10h is 3 and 4) and 3 to `03C6_0AF8`, because single-change mutants showed gaps there.
- 1 case was added to `009E_0CB7`, in which the two values compared at +0D52h are equal. A reviewer's mutant (`>=` changed to `>`) passed without it.

Each C file was also changed in one place at a time: every constant plus 1, every branch inverted, and every call and assignment statement removed. That made 793 changed versions:

- 731 were rejected with a mismatch.
- 27 did not compile.
- 5, all of `007D_0B0A`, never finish, because the walk no longer reaches the end of the list.
- 30 passed. Each was read, and none changes the result:

| What the change does | Where |
|---|---|
| Changes a named constant that nothing uses, or the size of an array | `0033_1244` line 75; `009E_0CB7` line 13 (two); `03C6_0AF8` line 17 |
| Removes a load that repeats a value still in place | `001C_0BD1` 72; `0038_09C0` 112; `007D_0B0A` 65, 72 and 95; `009E_0C4F` 42; `009E_0CB7` 73; `009E_0D63` 91; `03C6_0AF8` 132, 133 and 161 |
| Changes or removes an operation whose FLAGS are overwritten, or set to the same values, before anything reads them | `001C_0BD1` 32 and 38; `007D_0B0A` 24; `009E_0C4F` 63 and 68; `009E_0CB7` 39 and 93 (two); `009E_0D63` 39; `03C6_0AF8` 130 |
| Clears or sign-extends into an AH that is already 0 | `009E_0C4F` 69 and 73; `009E_0CB7` 123; `03C6_0AF8` 66 and 160 |

The second group assumes that no record lies over the routine's own stack frame.

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that the dispatcher ever reaches slot 28 or 43.
- Nothing is claimed about the called routines, or about what the routines mean in play beyond the documents cited.
- `0AF8:023F` has two exits, removing 2 and 0 argument bytes. The stub removes 2, its normal exit.
- AF after a shift is undefined and not checked.
