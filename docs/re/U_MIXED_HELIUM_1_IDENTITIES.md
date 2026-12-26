# Sixteen routines in ten overlay units: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP ruled on them on 2026-12-22, on the version with SHA-256 `ccf2bd9a162fb4e90db222259e04ad11f099692bd01fa97d19f4fbbb68488141`: fifteen accepted, and `OVL_03CE_0022` deferred. The strict credit of the fifteen rests on the checker under "C and checks", which runs the original instructions; `OVL_03CE_0022` has no credit. Each row stands or falls on its own.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`. Quoted texts are Pascal strings in the routine's own code segment unless the row says otherwise.

`OVL_001C_179B` and `OVL_03BD_10C7` are already `game_verified` in `function_backlog_reconciliation.csv`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001C_179B` | [179Bh,18F8h) | 24E1h | 349 | 121 | `a751d62b813afbb30bed8104f50a0d6fd95fc0964a41508f52c670711d48227f` |
| `OVL_0031_0FC1` | [0FC1h,10BAh) | BB81h | 249 | 83 | `4ecdbedd0064494e91c9bc2e52a1d47404dcba4f3f297295a9c05ca762889b39` |
| `OVL_0033_1E31` | [1E31h,1F8Dh) | E402h | 348 | 118 | `797107cfbd733790835c57d5161507aa4bf193241bf24a6df0df111582919c2d` |
| `OVL_0038_0058` | [0058h,010Dh) | ECB3h | 181 | 62 | `ed2a074c44f59bdc71e42390a0a536d41c3683bcf184d93d0204592b458401b1` |
| `OVL_005E_2414` | [2414h,2574h) | 14C0Fh | 352 | 130 | `ed3b49e21d2d800525cf1f8f63af4b66260f946fa8976ea9adcdf5a6f697d5cf` |
| `OVL_005E_3B93` | [3B93h,3C6Dh) | 1638Eh | 218 | 76 | `99f637eafd0666217edc0e2bc9006a769d910d4d00a8fa1d923cb405d37d08b7` |
| `OVL_0068_073B` | [073Bh,07F4h) | 16E06h | 185 | 66 | `342da33f91df7b31ba2aa2819f3e2fc6508f9d0b6634f7f22df616788d675fc5` |
| `OVL_006C_1F37` | [1F37h,2033h) | 1B8B6h | 252 | 105 | `27252aad865991775aaf57a0323adf12cd8cbe37be418d552a17eebbe772ccfc` |
| `OVL_007D_0BB2` | [0BB2h,0C6Ah) | 2497Eh | 184 | 66 | `95b00cf16917af98fc4eb0dbe34f6da122f580236441734ab5b4b32b438e6315` |
| `OVL_0086_0A91` | [0A91h,0BAEh) | 27AA9h | 285 | 101 | `6fe0a98cb913e734fd4c6401e1624b7b7c21b8e7b7eec2c9458b3367699b6057` |
| `OVL_0086_266B` | [266Bh,2764h) | 29683h | 249 | 104 | `6f3b35e0555eac1a06ead5e90d1d9b2d3fc01dfd290f309afa19030964bc18ee` |
| `OVL_0086_331A` | [331Ah,3413h) | 2A332h | 249 | 113 | `d3e0a0bb0b749aefa479df16e6334a626d3903a075c547c0d9c1abfdb061512d` |
| `OVL_009E_175D` | [175Dh,1848h) | 2C647h | 235 | 82 | `7ca9eb70e63344627dd9629cea9d8ee7968d4b73a35420135b97fe9dd5c998d5` |
| `OVL_009E_1869` | [1869h,1932h) | 2C753h | 201 | 75 | `0f1b7fab23a4f6f05881595ffee9cf280b8c94f62d36f996f367b80395011e57` |
| `OVL_03BD_10C7` | [10C7h,1206h) | 2F9BEh | 319 | 124 | `896cb77d4252e6948b83c9ef8f1888f68c5e01f11dde56bc6fa2719a61b1ac16` |
| `OVL_03CE_0022` | [0022h,00F1h) | 31A8Eh | 207 | 76 | `a5b556a0e92d93a9734a8f26f8775c34ad0a7bb6e5fb9cd3099b8d3266df482a` |

## Factor 1: reached from game code

Two rows are spell handlers or hooks stored by credited `OVL_0086_3413` ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)). Spell ID = (cell - 6B84h) / 4. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | Cell | Spell ID | Stub | Entry |
|---|---|---|---|---|---|
| `OVL_0086_0A91` | +3416h | `DS:6B84h` | none: `OVL_0086_0C20` calls this cell at +0D70h with the spell ID as an argument | `0096:0034` | 4 |
| `OVL_0086_266B` | +3690h | `DS:6C40h` | 2Fh, "Fireball" in the name table | `0096:0110` | 48 |
| `OVL_0086_266B` | +376Dh | `DS:6C84h` | 40h, no name | `0096:0110` | 48 |

Credited `OVL_002F_0000` also stores `0096:0034` in `DS:6B84h`, at +0069h. `OVL_0086_0C20` calls through `DS:[6B84h + 4*ID]` at +0EBDh.

The other fourteen are called directly. Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_001C_179B` | near, `OVL_001C_2F2D` +307Eh | `game_verified` |
| `OVL_0031_0FC1` | near, `OVL_0031_000F` +001Ch, +01ACh; `OVL_0031_07F2` +0849h | `game_evidenced`, both |
| `OVL_0033_1E31` | far (stub `003B:0025`), `OVL_002F_007A` +0092h | `game_evidenced` |
| `OVL_0038_0058` | 9 near sites, among them credited `OVL_0038_0775` +07ABh and `OVL_0038_0B1B` +0B49h | strict credit, both |
| `OVL_005E_2414` | far (stub `0068:006B`), `OVL_002F_031A` +0432h; `OVL_0031_0545` +065Bh | `game_evidenced`, both |
| `OVL_005E_3B93` | far (stub `0068:0098`), `OVL_002F_031A` +058Ah; `OVL_0031_0FC1` +10A3h | `game_evidenced`, both |
| `OVL_0068_073B` | near, `OVL_0068_0D6D` +102Eh | `game_evidenced` |
| `OVL_006C_1F37` | near, `OVL_006C_0161` +036Ah | `game_evidenced` |
| `OVL_007D_0BB2` | near, `OVL_007D_0C9A` +0DCCh | `game_evidenced` |
| `OVL_0086_331A` | near, `OVL_0086_0C20` +0D57h; far (stub `0096:0048`), `OVL_007D_0925` +09BAh, `OVL_007D_09E7` +0AD5h | `game_evidenced`, all |
| `OVL_009E_175D` | 9 far sites (stub `00B0:0089`), among them credited `OVL_0038_14EB` +1517h | strict credit |
| `OVL_009E_1869` | far (stub `00B0:008E`), `OVL_0038_19D9` +19EEh, `OVL_0038_2730` +278Bh, `OVL_0038_2866` +287Ah, `OVL_0086_206F` +21B6h | `game_evidenced`, all |
| `OVL_03BD_10C7` | far (stub `03D5:0043`), `OVL_001C_0C74` +0CE1h; `OVL_006F_1602` +1BDEh | `game_verified`; `game_evidenced` |
| `OVL_03CE_0022` | 5 far sites (stub `03E9:0025`), among them `OVL_001C_0C74` +0D18h, `OVL_001C_179B` +1852h and credited `OVL_0033_1244` +1266h, +1282h, +129Ch | `game_verified`, both; strict credit |

`OVL_001C_2F2D` calls `OVL_001C_179B` after `CMP AL,24h` at +3079h. `OVL_007D_0C9A` calls `OVL_007D_0BB2` right after its call of credited `OVL_007D_0B0A` at +0DC3h.

## Factor 2: operates on documented game state

"C" is a character record. C+104h, the next pointer, and C+108h are documented in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv), the party head `DS:5D96/5D98` in [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md), and the mode byte `DS:49F3`, `DS:49FA`, `DS:5376` and the position bytes in [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md).

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `OVL_001C_179B` | Script opcode 24h, COMBAT | [ECL_CONTRACTS.md](ECL_CONTRACTS.md) lists opcode 24h, COMBAT, with this handler. Increments the script PC `DS:49ED`. Passes the party position and facing `DS:6AAD..6AAF` to unit 0x25. Sets the mode byte `DS:49F3` to 4 or 3 by the saved byte `DS:49FA` | +17A1h; +17F7h..+1803h; +18B1h..+18BFh |
| `OVL_0031_0FC1` | Keys pressed during a combat turn | Reads a key. 32h toggles `DS:6E30` and shows "Magic On" or "Magic Off". 20h walks the party list from `DS:5D96` by C+104h and clears C+10Fh in members whose C+84h is below 80h and C+10Ch is not 1. 2Dh calls `OVL_005E_3B93` | +0FF0h..+102Dh; +1034h..+107Fh; +109Fh..+10A3h |
| `OVL_0033_1E31` | Starts a battle | Shows "A battle begins...". Calls credited `OVL_0033_1244`. Puts the position of the party head `DS:5D96`, minus 3, in bytes 2 and 3 of the grid `DS:6716`. Walks the party list by C+104h, calling `00B0:002F` per member. Sets the mode byte `DS:49F3` to 5, the value the docs give for combat | +1E72h; +1EDEh; +1F10h..+1F42h; +1F47h..+1F7Dh; +1F84h |
| `OVL_0038_0058` | Takes a character out of action | Unless C+10Ch is already 6, 7 or 8: stores its argument there, clears C+10Dh, the byte that decides whether `RES_00BA_23DB` counts the record ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)), and clears C+11Bh. Compares the mode byte `DS:49F3` with 5; otherwise passes the active character `DS:5D92` to `00BA:0767` | +008Ah..+009Bh; +00A3h, +00ABh, +00B4h; +00F3h..+0102h |
| `OVL_005E_2414` | Casts a spell in combat | For the active character `DS:5D92`, takes a spell ID. Shows "Camp Only Spell" when byte 5 of the 16-byte spell row at `DS:3200h` + 10h * ID is 0. Divides row byte 6 by 3: at 0 it casts at once; otherwise it shows "Begins Casting", and through the pointer at C+108h stores the ID and takes the delay off byte 3 | +241Ah; +246Ch..+2482h; +24C6h..+24EBh; +250Dh..+2569h |
| `OVL_005E_3B93` | Hidden key that ends the fight | Compares with "STING" the string that `0AF8:16BC` returns for 1 (by its use, the first command-line argument). When they are equal, shows "The Gods intervene!", walks the party list from `DS:5D96` by C+104h, and for each member whose C+10Eh is 1 clears C+10Dh and sets C+10Ch to 6 | +3BA8h..+3BB9h; +3BCAh; +3BD4h, +3BECh..+3C00h, +3C2Fh |
| `OVL_0068_073B` | Moves the party one step | Adds the step from the tables `DS:2736` and `DS:273F`, indexed by the facing `DS:6AAF`, to the position `DS:6AAD/6AAE`, wrapping at 0 and 15. The three position bytes are in SAVGAM at 3201h ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)); [U68_COORDINATE_WRITER_073B.md](U68_COORDINATE_WRITER_073B.md) describes the routine | +0747h..+0790h |
| `OVL_006C_1F37` | Drops a character from the party | Shows "Drop ", the name of the active character `DS:5D92`, " forever? " and "Are you sure? ". After two answers of "Y" shows "You dump ... out back." when C+10Dh is 0, or "... bids you farewell." when it is not, and calls `OVL_006C_3291`, which unlinks a record. Otherwise "... breathes a sigh of relief." | +1F3Eh..+1F8Ah; +1FABh..+1FFFh; +200Bh; +2010h..+202Ah |
| `OVL_007D_0BB2` | Rest: counts down to a finished spell | On every twelfth call, walks the party list from `DS:5D96` by C+104h and decrements C+2Ch where it is above 0. When it reaches 0, calls `09E7`, then `0925` if that returned 0, and stores three times the result in the member's byte at `DS:6DCF` + position, the byte that credited `OVL_007D_0B0A` counts down | +0BB8h..+0BD1h; +0BD5h; +0BEDh..+0C1Bh; +0C33h..+0C47h; +0C4Eh |
| `OVL_0086_0A91` | Chooses the targets of a spell outside combat | Reads byte 1 of the spell row for its spell ID argument. 1: the active character `DS:5D92`. 2: asks "Cast Spell on whom" and takes the choice. 4: every member of the party list from `DS:5D96` by C+104h. Fills the target list `DS:6C95` and its count `DS:6C94`, which credited cure handlers read ([U86_CURE_LIGHT_WOUNDS_106B_CPU.md](U86_CURE_LIGHT_WOUNDS_106B_CPU.md)) | +0ACBh..+0AD3h; +0AAEh..+0ABCh; +0AE2h..+0B2Ch; +0B36h..+0B99h |
| `OVL_0086_266B` | Fireball, and spell ID 40h | Compares the current spell ID `DS:681B` with 40h ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)). When window-0 word +1CCh is 0, fills the target list `DS:6C95`, with its count `DS:6C94`, from the scan of the combat grid `DS:6716/6718`. Passes the spell ID to `00B0:004D`, then calls `OVL_0086_08C3`, which applies the effect | +2676h; +269Eh..+271Dh; +2733h, +275Dh |
| `OVL_0086_331A` | Announces a spell | Compares the mode byte `DS:49F3` with 5. In combat shows "Casts a Spell" and "Spell:" with the name from `DS:28E9h` + 29h * ID; otherwise shows the same name in a window | +3334h; +3345h, +337Ah, +3385h..+3397h; +33E3h..+33FEh |
| `OVL_009E_175D` | Heals a character | Only for C+10Ch in 0, 1, 4 and 5. Adds its argument to C+11Bh, an input of PARTYSTRENGTH ([U1C_PARTY_STRENGTH_12C6.md](U1C_PARTY_STRENGTH_12C6.md)), and caps it at C+32h. When C+10Dh is 0, changes C+10Ch from 5 to 4. Compares the mode byte `DS:49F3` with 5 | +176Ah..+177Ah; +17B9h..+17EFh; +17F4h..+180Dh; +181Eh |
| `OVL_009E_1869` | Returns a fallen character to the fight | If `03E0:007A` returns AL other than 0, sets C+10Ch to 0, C+10Dh to 1 and C+11Bh to its argument. Shows "stands up and grins" when C+10Eh is 1 and "gets back up" otherwise, and calls `RES_00BA_23DB`, which counts the party | +1895h..+18B4h; +18D4h..+18FFh; +191Ah |
| `OVL_03BD_10C7` | Loads a 3D map | Loads block ID from "GEO" + digit of the saved ECL file byte `DS:5376` + ".dax"; its error text is "Unable to load geo in Load3DMap.". Copies 400h bytes to the map at `DS:6A5C`, and stores the ID in window 0 at +18Ah, which SAVGAM holds. See [U3BD_WALLSET_ENTRY7.md](U3BD_WALLSET_ENTRY7.md) | +10CEh; +10E8h..+1120h; +113Ch; +1160h..+11DFh; +11F7h |
| `OVL_03CE_0022` | Loads 24x24 combat tiles | Its error text is "Start range error in Load24x24Set". Copies a loaded picture block into the tile set at `DS:5E52`, at a start index given by the caller, up to 7Fh. Credited `OVL_03CE_00F1` draws tiles from this set ([OVL_03CE_00F1_CPU.md](OVL_03CE_00F1_CPU.md)) | +003Dh..+0055h; +0088h..+00D6h |

### Texts

Pascal strings in the code segment of the routine's unit. The body loads each offset.

| Function | Text offset | Text |
|---|---|---|
| `OVL_001C_179B` | 178Fh | `BACPAC` |
| `OVL_001C_179B` | 1796h | `ICON` |
| `OVL_0031_0FC1` | 0FAEh | `Magic On` |
| `OVL_0031_0FC1` | 0FB7h | `Magic Off` |
| `OVL_0033_1E31` | 1E1Eh | `A battle begins...` |
| `OVL_005E_2414` | 23F5h | `Camp Only Spell` |
| `OVL_005E_2414` | 2405h | `Begins Casting` |
| `OVL_005E_3B93` | 3B79h | `STING` |
| `OVL_005E_3B93` | 3B7Fh | `The Gods intervene!` |
| `OVL_006C_1F37` | 1ED2h | `Drop ` |
| `OVL_006C_1F37` | 1ED8h | ` forever? ` |
| `OVL_006C_1F37` | 1EE3h | `Are you sure? ` |
| `OVL_006C_1F37` | 1EF2h | `You dump ` |
| `OVL_006C_1F37` | 1EFCh | ` out back.` |
| `OVL_006C_1F37` | 1F07h | ` bids you farewell.` |
| `OVL_006C_1F37` | 1F1Bh | ` breathes a sigh of relief.` |
| `OVL_0086_0A91` | 0A7Eh | `Cast Spell on whom` |
| `OVL_0086_331A` | 3305h | `Casts a Spell` |
| `OVL_0086_331A` | 3313h | `Spell:` |
| `OVL_009E_1869` | 1848h | `stands up and grins` |
| `OVL_009E_1869` | 185Ch | `gets back up` |
| `OVL_03BD_10C7` | 109Dh | `GEO` |
| `OVL_03BD_10C7` | 10A1h | `.dax` |
| `OVL_03BD_10C7` | 10A6h | `Unable to load geo in Load3DMap.` |
| `OVL_03CE_0022` | 0000h | `Start range error in Load24x24Set` |

### The spell tables

Both are initialized data in START.EXE, unpacked, data segment paragraph 0C7Ch.

- **Names:** 41-byte Pascal strings at `DS:28E9h` + 29h * ID. ID 1 is "Bless", 3 "Cure Light Wounds", 2Fh "Fireball", 30h "Haste", 33h "Lightning Bolt".
- **Rows:** 16 bytes at `DS:3200h` + 10h * ID. Byte 1 is the target kind that `OVL_0086_0A91` tests: 4 for Bless and Haste, 2 for Cure Light Wounds. That matches the rules, where the first two affect a group and the third one person.

### Fields these rows suggest

These are inferences from the code above, and no row needs them to be accepted:

- **C+11Bh:** current hit points. **C+32h:** maximum hit points. `175D` adds healing to the first and caps it at the second.
- **C+10Ch:** condition. 0 is up, and 6 is the value the "Gods" routine gives to its victims.
- **C+10Dh:** takes part in the fight.
- **C+10Eh:** side.

### `OVL_03CE_0022` is deferred

The VP's reason: factor 2 needs a merged document that defines the structure the body works on. [OVL_03CE_00F1_CPU.md](OVL_03CE_00F1_CPU.md) only names the tile set `DS:5E52/5E54`, and says itself that forwarding it is not a game-state use. An error text and callers are not factor 2. The C stays at zero credit. The row reopens with a document, from evidenced code, on who allocates `DS:5E52`, its tile size and count, and its use in combat.

## C and checks

`OVL_0038_0058`, `OVL_0068_073B`, `OVL_009E_1869` and `OVL_03CE_0022` are by Qwen3.8-Flash-Next Coder, run locally. The other twelve are by Gemini Helium. The coordinator wrote the helpers, the C test and this document, and corrected comments and names in `OVL_0068_073B` and comments in `OVL_0038_0058`.

`check_dos16_handlers.py ROW` passes for all sixteen, with every instruction reached. No generated case was dropped. One was changed: a case of `OVL_0038_0058` told the second and third outside call to change the bytes at 106898h and 106899h, past the 1 MiB of memory. Those two changes were removed from it, and its other inputs were kept.

After the credit, one entry of the case file of `OVL_001C_179B` was corrected: its outside call `0035:0025` removes no bytes from the stack, where the file said 4. The C was not changed, and its 63 cases pass.

The registered C for `OVL_009E_175D` was subsequently [rewritten with structured value tests](U_1C_02E0_9E_175D_READABLE_REWRITE.md). The mutation results and C line numbers below for this row describe the originally credited source, not the current C. Its identity and original machine-code span are unchanged.

### Single-change mutants

Each of 2,020 changes to the sixteen C files was made alone and run through the row's checker: every constant plus one, every condition inverted, every simple statement removed.

| Result | Mutants |
|---|---|
| The checker reports a difference | 1,860 |
| The changed C never ends: its loop comes back to an identical state | 54 |
| The changed C was still running after 240 CPU seconds | 1 |
| The changed C does not compile | 44 |
| Not noticed | 61 |

SHA-256 of the result file: `026889c67fbb4105e23d0bf6560210e215cedb628f4431b686957114fc8ac41a`. The first run left 68 unnoticed. Seven of those were gaps in the cases of `OVL_001C_179B`, `OVL_0031_0FC1`, `OVL_0086_0A91` and `OVL_03CE_0022`; seven cases with a note were added, no C was changed, and the 554 mutants of those four routines were run again. The reviewers rerun all unnoticed mutants and a sample of the others.

The result file lists those 55 as `timeout`, measured with a clock on a busy PC, which does not prove that a loop is endless. So they were run again without a clock. They are in `OVL_0031_0FC1`, `OVL_0086_0A91` and `OVL_0086_266B`. Each has one loop, with no outside call and no C local variable in it, so the registers and the 1 MiB of RAM are its whole state. A probe at the head of the loop compares both with an earlier pass of the same call. In 54 mutants a pass had exactly the state of an earlier one, so the loop never ends. The last one, `OVL_0086_0A91` line 120 with `c->ax = inc16(c, c->ax);` removed, showed no repeat and had not ended after 240 CPU seconds; that is a limit, not a proof. Without the increment each pass advances a different one of the stored pointers, so the whole state repeats only after a very long time. With the same probe, the three unchanged routines pass and all 363 other mutants of the three routines get their recorded result.

The 61, by line of the C file. The statements stay in the C because the original has them.

| Routine | Line of the C file | Why the checker cannot tell |
|---|---|---|
| `OVL_001C_179B` | 61, 67, 70, 95, 145 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_001C_179B` | 90, 94 | The register already holds this value |
| `OVL_0031_0FC1` | 46, 91 | The register already holds this value |
| `OVL_0031_0FC1` | 99, 102, 117 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0031_0FC1` | 107 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_0033_1E31` | 85 | The register already holds this value (0), and FLAGS are set again before use |
| `OVL_0033_1E31` | 99 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_0033_1E31` | 102 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0033_1E31` | 159 | The register already holds this value |
| `OVL_0038_0058` | 35 | The constant `RECORD` is not used |
| `OVL_0038_0058` | 95 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0038_0058` | 97, 99 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_005E_2414` | 125 | The register already holds this value (AH is 0), and FLAGS are set again before use |
| `OVL_005E_3B93` | 78 | The register already holds this value |
| `OVL_005E_3B93` | 86 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_005E_3B93` | 89, 121 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_0068_073B` | 119 | `OR AX,AX` after `AND`: FLAGS and AX are the same already |
| `OVL_0068_073B` | 125, 130 | The register already holds this value |
| `OVL_007D_0BB2` | 38, 66 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_007D_0BB2` | 43, 62 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_007D_0BB2` | 54, 81 | The register already holds this value |
| `OVL_007D_0BB2` | 67 | `DEC` just before it set ZF the same way, and only ZF is used |
| `OVL_0086_0A91` | 81 | The register already holds this value (0), and FLAGS are set again before use |
| `OVL_0086_0A91` | 106 | DI already holds this offset. It would matter only when the count `DS:6C94` wraps from FFh to 0; FLAGS are set again before use |
| `OVL_0086_0A91` | 118 | The register already holds this value |
| `OVL_0086_0A91` | 119 | The register already holds this value (AH is 0), and FLAGS are set again before use |
| `OVL_0086_266B` | 78, 86 | The register already holds this value (AH is 0), and FLAGS are set again before use |
| `OVL_0086_266B` | 93 | The register already holds this value |
| `OVL_009E_175D` | 43, 79, 85, 88, 90, 98, 101 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_009E_175D` | 77 | The register already holds this value (AH is 0), and FLAGS are set again before use |
| `OVL_009E_175D` | 83, 95, 105 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_009E_175D` | 84 | The register already holds this value |
| `OVL_009E_1869` | 82 | The register already holds this value |
| `OVL_009E_1869` | 89, 92 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_03CE_0022` | 100, 107 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_03CE_0022` | 117 | The register already holds this value |

`tools/overlay/review_facts.py` checks the tables of this document against the game files. `tests/recovered/test_review_facts.py` shows that it notices wrong claims.

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
