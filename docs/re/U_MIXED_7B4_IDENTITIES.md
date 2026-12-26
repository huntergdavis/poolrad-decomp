# Packet 7b, part 4: identity arguments for 18 routines, names for 2

18 of 20 routines have an identity argument proposed under the two-factor standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md); the other two, `OVL_0025_156D` and `OVL_006A_04A1`, are by name ([CREDIT_WITHOUT_IDENTITY.md](CREDIT_WITHOUT_IDENTITY.md)). The VP approved the division into identities and names on 2026-12-25. `OVL_006A_04A1` is by name by the coordinator's later decision, after the VP's ruling on `OVL_006A_13F1`: no reasoning from uncredited callees. The texts of the eleven routines of packet 7b were written new for this document. The texts of the other nine are cut from the research helper's proposal for the 72 routines without a ruling, as the VP's ruling on that proposal says. This change gives no credit. Each row stands or falls on its own, with one exception: `OVL_0086_2F4D` rests on `OVL_0086_28BC`, which is in this change, and falls with it.

The C is by Gemini Helium (file headers), except `OVL_001C_1DB1`, `OVL_0077_1734`, `OVL_0086_228A` and `OVL_0086_2F4D`, which are by Qwen3.8-Flash-Next Coder. The coordinator made the C of `OVL_006A_13F1` more readable (file header, commit `2afbd26bd`). The two readings of the C are by opus-5-5 and opus-5-6, which are of the same family. The coordinator, also a Claude model, restructured the C of `OVL_006A_13F1`, so these two readings do not count as the second review for credit of that routine. A third reading, by gpt-6.2-sol (not Claude), compared all 82 instructions on 2026-12-25 and found both planted errors and no other; it is the second review that counts for this row.

The C and cases of eight routines were merged before, with no credit: `OVL_001E_0401` and `OVL_006C_34DF` (pull request #2346), `OVL_0077_1734` and `OVL_0086_228A` (#2347), `OVL_006A_13F1`, `OVL_0086_28BC` and `OVL_0086_2F4D` (#2350), `RES_00BA_2B5E` (#2356). This change does not touch their C. Their case files are unchanged.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`. START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`; it is packed, "Image" is the linear offset in the unpacked image.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001C_10D1` | [10D1h,125Dh) | 1E17h | 396 | 161 | `a8105d7ca5ec53c0877639cca6a545284777bc6b47bcc97490b97ea8f5a70e73` |
| `OVL_001C_1DB1` | [1DB1h,1E9Bh) | 2AF7h | 234 | 78 | `cc9350a5b825356c82a085b4cc7406242a9afe1fdc88292ee21f60344e14ba11` |
| `OVL_001E_0401` | [0401h,04F8h) | 4978h | 247 | 103 | `7ae333b82d36d8037a39f8c624e63368e90b91ddfc2d0785095aa8d350b0653c` |
| `OVL_0023_053E` | [053Eh,0798h) | 7212h | 602 | 258 | `8098b25bd0c0855864cd653786d906f01320ec44924a40037e32450dca88bd68` |
| `OVL_0025_156D` | [156Dh,1664h) | 8A40h | 247 | 98 | `eb9f88fcfcdfff0e1b561428c0dedaa730b51b400a64e2aa66d8954e9d8a21b8` |
| `OVL_005E_3558` | [3558h,37E4h) | 15D53h | 652 | 249 | `28758b9cd5ccd5953ce4e025b961636fb774eae03889b351cd2cc4e33b996eeb` |
| `OVL_006A_04A1` | [04A1h,056Eh) | 17CD2h | 205 | 89 | `03e6dea0f08e20bb0ceccf5144c6a516641852d2caf2c7bb93b3f6a016c39505` |
| `OVL_006A_13F1` | [13F1h,14A9h) | 18C22h | 184 | 82 | `86249c90195a22cbb52900f698e696c3ccda5ceac7056d10276e7e5a8a33203d` |
| `OVL_006C_306D` | [306Dh,3291h) | 1C9ECh | 548 | 205 | `13d8fa62a1ad94eb2715580888e481b6d5748414acc53c59312712055ad161eb` |
| `OVL_006C_33E7` | [33E7h,34DFh) | 1CD66h | 248 | 88 | `b68df170f955f48dfbc7eb4316ca204d0aecdcd2aac57788db41e2a36939ad13` |
| `OVL_006C_34DF` | [34DFh,35BEh) | 1CE5Eh | 223 | 102 | `abacb9e0ed1df7c75325c2a6287fe0c639e0035d78cdc97854f6387033f5f301` |
| `OVL_0077_1734` | [1734h,17DCh) | 2276Eh | 168 | 61 | `fa7de3611559b125992f89a9dbdf038f8f15279d594ef79a14f9e9617f1d9bbb` |
| `OVL_007D_03D5` | [03D5h,047Ah) | 241A1h | 165 | 67 | `7bd8c6d35073b0d7101c4a3fbe2154e916a1f72424636636fcf0b48718f148a4` |
| `OVL_0086_228A` | [228Ah,232Fh) | 292A2h | 165 | 61 | `f540d16a1f0e7a0c26ad697c0fc7dbf82bafebbd2c215ccddb5c50d6d22042b0` |
| `OVL_0086_2385` | [2385h,24CBh) | 2939Dh | 326 | 118 | `ca0f2667ba7b1090777f39001588ce500d8c3948163f6965851512ec5bcca452` |
| `OVL_0086_2764` | [2764h,2888h) | 2977Ch | 292 | 117 | `b33b0666e5d22aa963b3fd4d4eabdadf570964159cc78876ccd5bb6a2e1ab9bb` |
| `OVL_0086_28BC` | [28BCh,295Bh) | 298D4h | 159 | 61 | `2a44b3a27db091ec0abd2d3e085f6c2cf5b3acfc97b2b85de12cb32e8f3a68f1` |
| `OVL_0086_2F4D` | [2F4Dh,2F8Ch) | 29F65h | 63 | 35 | `2dbc72a703b6541f0c7a49a14bd843cc398e59204919989e962e9ed94db00955` |

| Routine of START.EXE | Span | Image | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `RES_00BA_2B5E` | [2B5Eh,2B87h) | 036FEh | 41 | 14 | `3de468d12bf7acabebe6a2eb77ee1e6818b8cb2065474be651e28cde1968830e` |
| `RES_042B_00A4` | [00A4h,0390h) | 04354h | 748 | 280 | `060bf1647b80367ebd6d9b732710759b8de1a0a0bb6939242073a0a895bebeea` |

## Factor 1: reached from game code

### Stored in a handler table by a credited installer

`OVL_0086_3413` stores the spell handlers ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)); spell ID = (cell - 6B84h) / 4. `OVL_0038_31A2` stores the handlers of the effect dispatcher ([OVL_009E_0000_HANDLERS.md](OVL_009E_0000_HANDLERS.md)); handler = (cell - 6828h) / 4. Both have strict credit.

| Function | Installer | `MOV AX` | Cell | Number | Stub |
|---|---|---|---|---|---|
| `OVL_0086_2385` | `OVL_0086_3413` | +3642h | `DS:6C28h` | spell ID 41 | `0096:00FC` |
| `OVL_0086_2385` | `OVL_0086_3413` | +3683h | `DS:6C3Ch` | spell ID 46 | `0096:00FC` |
| `OVL_0086_2F4D` | `OVL_0086_3413` | +3739h | `DS:6C74h` | spell ID 60 | `0096:0138` |

### Called directly

Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_001C_10D1` | near, `OVL_001C_2F2D` +30C4h | `game_verified` |
| `OVL_001C_1DB1` | near, `OVL_001C_2F2D` +30A3h | `game_verified` |
| `OVL_001E_0401` | near, `OVL_001E_09D7` +0BA5h, +0BB3h, +0BC1h | `game_evidenced` |
| `OVL_0023_053E` | far (stub `0028:0025`), `OVL_001C_179B` +17CAh | strict credit |
| `OVL_0025_156D` | near, `OVL_0025_1684` +16BFh; near, `OVL_0025_1788` +17C3h | `game_evidenced`; strict credit without a game identity |
| `OVL_005E_3558` | far (stub `0068:0075`), `OVL_002F_031A` +03F4h; near, `OVL_005E_1E16` +1E4Ah | `game_evidenced`; `game_evidenced` |
| `OVL_006A_04A1` | far (stub `0075:002A`), `OVL_0068_0989` +0A3Dh, +0C55h; near, `OVL_006A_13F1` +1470h | `game_evidenced`; `game_evidenced` |
| `OVL_006A_13F1` | near, `OVL_006A_1E6F` +1F93h | strict credit |
| `OVL_006C_306D` | near, `OVL_006C_0161` +03B8h | `game_evidenced` |
| `OVL_006C_33E7` | near, `OVL_006C_056C` +1E91h | `game_evidenced` |
| `OVL_006C_34DF` | near, `OVL_006C_382D` +38F0h, +396Fh | `game_evidenced` |
| `OVL_0077_1734` | near, `OVL_0077_0EF8` +1347h | `game_evidenced` |
| `OVL_007D_03D5` | far (stub `008C:0025`), `OVL_001C_2AC1` +2AE2h; far (stub `008C:0025`), `OVL_002F_0880` +088Ch; far (stub `008C:0025`), `OVL_0068_073B` +07E0h, +07EDh; far (stub `008C:0025`), `OVL_0068_0818` +094Ah, +0971h; far (stub `008C:0025`), `OVL_0068_0989` +0A98h, +0CB0h; near, `OVL_007D_0C9A` +0DBBh | strict credit; strict credit; strict credit; strict credit; `game_evidenced`; strict credit |
| `OVL_0086_228A` | near, `OVL_0086_232F` +2336h; near, `OVL_0086_2E4D` +2E8Ah | strict credit without a game identity; strict credit |
| `OVL_0086_2764` | near, `OVL_0086_2892` +28B5h; near, `OVL_0086_2C09` +2C30h | strict credit; strict credit without a game identity |
| `OVL_0086_28BC` | near, `OVL_0086_295B` +2B05h; near, `OVL_0086_2BB7` +2BE7h; near, `OVL_0086_2F4D` +2F75h; near, `OVL_0086_30D9` +31EAh | `game_evidenced`; strict credit; `game_evidenced`; `game_evidenced` |

| Routine of START.EXE | Call sites |
|---|---|
| `RES_00BA_2B5E` | 1 far in GAME.OVR: `OVL_0068_0989` +0C0Fh |
| `RES_042B_00A4` | far, image 0002Eh in START.EXE |

## Factor 2: operates on documented game state

Written from the instructions of each routine, not from the C; every cited address was checked by script to touch the named cell or field. "C" is a character record, the pointer in the arguments unless the row says otherwise. Addresses are offsets in the routine's unit (START.EXE segment for `RES_` rows). Offsets and cells written as "no document" are named so that the statement can be checked; no row rests on them.

| Function | What it does | State it reads or changes |
|---|---|---|
| `OVL_001C_10D1` | Script instruction 2Bh, horizontal menu ([U1C_HORIZONTAL_MENU_10D1.md](U1C_HORIZONTAL_MENU_10D1.md), [ECL_CONTRACTS.md](ECL_CONTRACTS.md)): builds the menu from the script's text operands, asks, and stores the choice for the script. | `+10E8h`/`+10ECh` read the destination from the operand bytes `DS:7086` and `DS:7046` ([U1C_GOTO_00F4_CPU.md](U1C_GOTO_00F4_CPU.md)), and `+1103h` steps the script position `DS:49ED` back by one. The item texts are taken from the string buffers at `DS:6FC8` + 100h * i (`+11ACh`, `+11FCh`; [U1C_HORIZONTAL_MENU_10D1.md](U1C_HORIZONTAL_MENU_10D1.md)), and `+1158h`/`+115Fh` pass on whether `DS:84E0` and `DS:84E1` are both set ([U_MIXED_HELIUM_3_IDENTITIES.md](U_MIXED_HELIUM_3_IDENTITIES.md)). `+1243h` stores the chosen number at the destination through the script's store word ([OVL_0025_0C77_CPU.md](OVL_0025_0C77_CPU.md)). |
| `OVL_006C_33E7` | "Head Body Keep": changes the head and body numbers of the active character's icon. | Reads the bytes `C+BBh` and `C+BCh` of the active character `DS:5D92` (`+33FAh`, `+3405h`), which `03B9:04F9` reads from the same pointer to build what it draws ([U3B9_HANDLER_04F9.md](U3B9_HANDLER_04F9.md)). Key H raises the first from 1 to 14 and round again (`+345Ch`..`+3471h`), key B the second from 1 to 12 (`+3480h`..`+3495h`); `+34C6h` and `+34D1h` write the kept values back. The layout table gives no meaning for these two offsets. |
| `OVL_007D_03D5` | Advances the seven time words by a number of steps in one column. | Copies the seven words at window-0 offsets 18Ch to 198h into the frame through `DS:49D2` (`+03EDh`..`+03F3h`), adds 1 to the chosen word as many times as the argument says (`+0426h`), normalizing each time, and writes the seven words back (`+045Dh`). The window words are named in [U7D_ENTRY1.md](U7D_ENTRY1.md), the carry in [U7D_CARRY_02F2.md](U7D_CARRY_02F2.md). |
| `OVL_0086_2385` | Dispel handler: may remove the effects of the target and reports "is affected". | Takes the target `DS:6C95/6C97` and the target count `DS:6C94` (`+239Ch`, `+23B8h`, `+23BBh`; [U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)); the pointer read is the first entry in every pass. Walks its effect list from `C+7Fh` by the node's `+5` (`+23C8h`, `+23E5h`) and `+2481h` removes a node, chosen by a percentile roll, through `009E:0026` ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)). The node byte `+3`, which sets the chance, has no documented meaning. |
| `OVL_0023_053E` | The shop: "Buy View Take Pool Share Appraise Exit". | `+0545h` sets the mode byte `DS:49F3` to 1 ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), `+0568h` clears the money pool `DS:67F4` ([OVL_007F_0A88_CPU.md](OVL_007F_0A88_CPU.md)) and `+0571h` clears `DS:6DC0` ([U7F_CLEAR_0508.md](U7F_CLEAR_0508.md)). `+057Ah`/`+057Dh` walk the list whose head is `DS:6810/6812` ([U1C_CLEARMONSTERS_125D.md](U1C_CLEARMONSTERS_125D.md)) and show each entry. |
| `OVL_005E_3558` | Chooses a target or square for an attack: sets the range, then "Next Prev Manual Center". | `+3599h`..`+35A8h` test and follow the link `C+CCh` of the record at `[BP+14h]`, `+35ADh` reads the linked byte `+2Eh` and `+35B9h` the byte `DS:558E` + 16 * that value ([RES_00BA_2E03_CPU.md](RES_00BA_2E03_CPU.md), [RESIDENT_CHARACTER_LINK_FLAGS.md](RESIDENT_CHARACTER_LINK_FLAGS.md)). When the argument `[BP+12h]` is FFh, the range is that byte less 1, or 1 without a link; any other argument is the range itself. In both cases a range of 0 or FFh then becomes 1 (`+358Fh`..`+35D9h`). It goes to the aiming routines (`+367Ch`, `+36D3h`) and so decides what can be aimed at. |
| `OVL_006C_306D` | "Add a character:": picks a saved character from the list and puts it into the party. | `+3170h`/`+3173h` test the party head `DS:5D96/5D98` and `+31E3h` walks the party by `C+104h` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md), [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). With an empty party `+317Fh` clears the window-1 word `+67Ch`, and `+321Dh` and `+326Dh` compare it with 8 and 7 before another is added ([U6F_PARTY_INSERT_1446_CPU.md](U6F_PARTY_INSERT_1446_CPU.md)). `+318Ah` or `+322Bh` inserts the loaded record into the party (same document). |
| `OVL_0086_2764` | Spell on a limited number of targets, only those whose `C+10Eh` equals the argument: a target that has a given effect only loses it, the others get the spell. | `+278Eh` and `+27B1h` read the target count `DS:6C94` and the targets from `DS:6C95/6C97` on ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)). `+27B5h` compares each target's `C+10Eh` with the argument ([RESIDENT_CHARACTER_FIELD_ZERO.md](RESIDENT_CHARACTER_FIELD_ZERO.md)); `+27DFh` asks `009E:1081` to remove the effect with the given key ([SEVEN_OVERLAY_ROUTINES_IDENTITIES.md](SEVEN_OVERLAY_ROUTINES_IDENTITIES.md)). Entries that do not match, those whose effect was removed, and all after the count from `00BA:26C2` is used up (`+27BFh`) are cleared (`+27F5h`, `+280Ch`), so the spell applied at `+2832h` reaches only the rest. |
| `RES_042B_00A4` | Start of the program: reads POOL.CFG, sets up the display, checks memory and sets the sound mode and paths. | `+018Bh`/`+0191h` store the startup video mode in `DS:4A1C/4A1D`, and `+019Bh`, `+01CAh` or `+01F9h` set the display flag `DS:4A1E` to 1, 2 or 0 ([RESIDENT_VIDEO_INIT_4426.md](RESIDENT_VIDEO_INIT_4426.md)). `+02CBh`..`+02DDh` set the sound mode `DS:5372` ([DRIVER_INTERNAL_CLASS.md](DRIVER_INTERNAL_CLASS.md)). `+033Fh`..`+0358h` fill the save path `DS:537A` ([SLOT_A_NATIVE_1983_FILENAME.md](SLOT_A_NATIVE_1983_FILENAME.md)), and `+0376h`/`+037Dh` set `DS:49D1`, which the title screen tests ([NATIVE_COLD_START_TITLE_FLAG_PRODUCER_GATE.md](NATIVE_COLD_START_TITLE_FLAG_PRODUCER_GATE.md)). |

### Rows of the proposal for the 72 routines

"What the proposal says" is cut word for word from the research helper's proposal, except for `OVL_006A_13F1` and `OVL_0086_2F4D`: their cells are put together from several places of it. The proposal says that the C was not read for any of its rows; the VP approved it without checking the instructions behind each row. Each address in these rows was looked up in the instructions before this document was written.

| Function | Case | What the proposal says |
|---|---|---|
| `OVL_001C_1DB1` | clear, (a, c) | Script instruction: walks the party from DS:5D96/5D98 (+1E37) by C+104h (+1E85), or takes the active character DS:5D92 (+1E17); scales their coins and removes items |
| `OVL_001E_0401` | clear, (c) | Heals the active character: passes DS:5D92/5D94 (+43C, +48B, +4DB) with a rolled amount to 009E_175D, only after the payment answer 59h (+428, +474, +4C2). The result of 175D (BP-3) is not read; (c) does not need it |
| `OVL_006A_13F1` | borderline, (c) | Magic menu. 0077_27DF: moves the active character (+1454) |
| `OVL_006C_34DF` | clear, (a) | DS:4A1E (EGA flag, RESIDENT_VIDEO_INIT_4426.md) at +34E2 decides which drawing path runs, the whole body |
| `OVL_0077_1734` | clear, (a, c) | Trade: reads recipient pointer DS:471A/471C (+173A, U77_TRADE_1734_CPU.md), passes it as start of the pick, writes the choice back (+1776); removes the item from the active character DS:5D92 (+17B8..+17C6) and appends it to the recipient (+17B3) |
| `OVL_0086_228A` | clear, (b, c) | Target DS:6C95/6C97 (EFFECT_LIST_NODE.md) at +2299.. goes with keys 22h, 2Bh, 32h to 009E_1081 and its result decides the branches (+22A9, +22C1, +2305); nodes 2Ch, 1Fh, 39h are removed (+22DA, +22F0, +231E). DS:681F is set and cleared (+2294, +2323), no meaning documented |
| `OVL_0086_28BC` | clear, (a, c) | Takes the combatant record from the slot table DS:65B9 + 4*n (+2910, U3C6_CALLER_10A7_CPU.md, U3C6_SLOT_GETTERS_CPU.md) and damages it after a saving throw; DS:6819 := 0Ch around it, then 0 (+291E, +2950) |
| `OVL_0086_2F4D` | borderline, (c) | Spell handler. 0086_28BC: damage at a square |
| `RES_00BA_2B5E` | clear, (c) | Writes the game mode DS:49F3 := 3 (+2B61, DOS_SAVGAM.md / RESIDENT_ROUTE_290B.md); redraws view and status line; hands DS:5D92 to the party list |

### Rows with less ground than the others
- `OVL_006C_33E7` rests on `C+BBh`/`C+BCh`, which one handler document names as "two byte fields"; the layout table gives them no meaning.
- `OVL_0086_2F4D` rests on its call of `OVL_0086_28BC` only.
- `OVL_006A_13F1` rests on one arm of its menu, the call of `0077_27DF`; no ground is taken from its other callees.
- `OVL_006C_34DF`: the flag decides between `+34E9h`..`+351Dh` and `+351Fh`..`+357Fh`; the end of the routine, from `+3584h` on, runs on both paths.
- `OVL_0086_228A`: the proposal cites `EFFECT_LIST_NODE.md` for `DS:6C95/6C97`, but that document names the words only in its note on `OVL_0086_11DD`. [U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md) says what they are (row `OVL_0086_0A91`: fills the target list `DS:6C95` and its count `DS:6C94`).

## Without a game identity, by name

| Name | Reason |
|---|---|
| `OVL_0025_156D` | Takes the hotkeys out of a menu text: adds 20h to each character of a fixed set, deletes a `~`, passes the character that then stands in its place through `0AF8:182A` (UpCase) and appends it to a second string of at most 28h characters ([U25_TILDE_CAPS_156D.md](U25_TILDE_CAPS_156D.md)). It touches only its arguments and its frame, no documented game state. |
| `OVL_006A_04A1` | Shows the memorized spells and hands the chosen one to unit 0x86 +0C20h, which casts it. The words DS:6DB5/6DB7 that it clears have no documented meaning; it reads no field itself. |

## Checks

- `check_dos16_handlers.py ROW` passes for all 20, with every instruction reached by cases that run to the end.
- **Refused calls.** For each of the 234 call instructions there is a case in which the called routine does not come back.
- **Memory accesses.** For each case the SET of bytes that the C reads and writes was compared with that of the original (`width.py`), and again separately for every stretch between two outside calls (`order.py`). The sets differ for: `OVL_007D_03D5`, `OVL_0086_2385`, `OVL_005E_3558` in the first comparison, `OVL_007D_03D5`, `OVL_0086_2385`, `OVL_005E_3558` in the second. It does not count how often a byte is read. The coordinator read the differences of `OVL_007D_03D5`, `OVL_0086_2385` and `OVL_005E_3558` against the instructions. `OVL_007D_03D5`: the original writes [bp-11h] at +040Ch and reads it back at +0411h. `OVL_0086_2385`: the original writes [bp-10h] at +239Fh and reads it back at +23A4h. `OVL_005E_3558`: the original writes [bp-DCh] at +35EEh and reads it back at +35F3h. No outside call lies between the write and the read, and the C uses the value that it has just written.
- **Single changes to the C.** Each of 2,784 changes was made alone and run through the row's checker: every constant plus one, every condition inverted, every simple statement removed.

| Result | Changes |
|---|---|
| The checker reports a difference | 2,586 |
| The changed C never ends: its loop comes back to an identical state | 6 |
| The changed C does not compile | 89 |
| Not noticed | 103 |

20 of the first line were noticed only by a case that was added for them.

The 103 that go unnoticed, by line of the C file. `same-code`: gcc 15.2 with -O2 -fno-ivopts -fno-tree-vectorize -fno-tree-slp-vectorize makes the same code for both versions, compared after the tree optimizations, with every access to RAM as an opaque instruction, so that none is merged or removed (a plain -O2 build of the file can differ in the order of instructions). `flags-safe`: FLAGS are set again on every path of the original before anything can use them. `read`: a reason that Gemini Helium wrote after reading the C, checked line by line by the coordinator (Claude). `claim-read`: a written claim that no case can show the change. A reviewer who did not see the claim's reason decided it from the C and the original instructions, with false claims planted among the real ones (opus-5-6 for 10 of the 34, opus-5-5 for 24; all 20 planted claims in the three packs were found). It is not a proof by a run. Where no written reason of a claim is on file, the Text column gives what the reader wrote, marked `reader:`, with wrong line numbers corrected; in the claim for `OVL_0023_053E` line 122 one line number was corrected too.

| Routine | Line of the C file | Settled by | Text |
|---|---|---|---|
| `OVL_001C_10D1` | 184 | flags-safe |  |
| `OVL_001C_10D1` | 184, 189 | same-code |  |
| `OVL_001C_10D1` | 209 | claim-read | reader: L206 just stored AL to [bp-2]; L209 only reloads it (push of the handle writes far below the frame) |
| `OVL_0025_156D` | 54, 63 | same-code |  |
| `OVL_0025_156D` | 57 | read | ES:DI still holds src_char_di from line 52 with no calls or memory writes between; src_char_di on line 61 immediately overwrites AX, ES:DI, and all FLAGS (xor8/add16) before any call or return. |
| `OVL_0025_156D` | 70 | read | AL still holds LOC_IDX loaded by src_char_di on line 61 (line 34) with no call between, and set_al changes no FLAGS. |
| `OVL_0025_156D` | 71 | claim-read | reader: AH already 0 from src_char_di (L35); flags at call 0CBC: cmp8(0x7E,0x7E) L63 give the same zero flags as xor |
| `OVL_006A_04A1` | 75 | claim-read | reader: b3=0 path: flags at call 0B0B from cmp8(b6=0,0) L50 are the same zero flags; b3!=0: L95 overwrites |
| `OVL_006C_33E7` | 94, 98, 102, 106 | same-code |  |
| `OVL_006C_33E7` | 47 | claim-read | reader: flags overwritten by inc8 / then cmp8 L120 (all six) before any call |
| `OVL_006C_33E7` | 48 | read | ES:DI still holds LOC_PTR loaded on line 45 with no calls or memory writes between (lines 46-47 only read es:[di+field_off] and compare), and les changes no FLAGS. |
| `OVL_006C_33E7` | 65 | read | ES:DI still holds the pointer loaded from DS:5D92 on line 61 and stored to LOC_PTR/LOC_PTR_HI on lines 62-63 with no call between, and les changes no FLAGS. |
| `OVL_006C_33E7` | 69 | read | ES:DI still holds LOC_PTR loaded on line 65 with no call between; only ss:[LOC_B3] is written on line 67, and les changes no FLAGS. |
| `OVL_006C_33E7` | 97 | read | AL still holds the value just written to ss:[LOC_B1] on line 92 with no call between, and set_al changes no FLAGS. |
| `OVL_006C_33E7` | 106 | claim-read | reader: cmp8 L120 overwrites flags on both paths |
| `OVL_006C_33E7` | 111 | read | ES:DI still holds LOC_PTR loaded on line 108 with no call between; only ss:[LOC_B3] is written on line 110, and les changes no FLAGS. |
| `OVL_007D_03D5` | 40, 72 | same-code |  |
| `OVL_007D_03D5` | 71 | read | AL is never read before being overwritten: if 1 > limit returns true (line 74), copy_to_49d2 sets AL on line 52; otherwise the loop sets AL on line 78 before call_near_02F2 (line 88). set_al changes no FLAGS. |
| `OVL_007D_03D5` | 40 | claim-read | reader: CF after inc8 differs, but add16 in slot_addr / cmp8 L72 overwrite all flags before any call |
| `OVL_007D_03D5` | 69 | read | AL is immediately overwritten by set_al(c, 1) on line 71, and set_al changes no FLAGS. |
| `OVL_007D_03D5` | 72, 94 | flags-safe |  |
| `OVL_007D_03D5` | 93 | read | cmp8 on line 94 uses local step, not AL. If step == limit returns true (line 96), copy_to_49d2 overwrites AL on line 52; otherwise the next iteration overwrites AL on line 78 before call_near_02F2 (line 88). set_al changes no FLAGS. |
| `OVL_0086_2385` | 71 | read | On the first loop pass, AX already holds [BP - 0x0B] from line 64 (stored at line 66); on every later pass, AX already holds [BP - 0x0B] from line 141 (stored at line 143). Assigning c->ax changes no flags, and line 72 immediately sets flags via or16. |
| `OVL_0086_2385` | 82 | read | ES:DI still holds [BP - 0x0B] loaded at line 76; between lines 76 and 82 there are no calls, only wr16 to [BP - 0x0F] (line 79) and [BP - 0x0D] (line 80), which do not affect ES:DI or [BP - 0x0B]. les changes no flags. |
| `OVL_0086_2385` | 84 | flags-safe |  |
| `OVL_0086_2385` | 86 | read | ES:DI still holds [BP - 0x0B] loaded at line 82 (or line 76); between lines 82 and 86 there are no calls and no memory writes (only rd8, cmp8, and the branch at line 85), and les changes no flags. |
| `OVL_0086_2385` | 88 | read | AL set at line 88 is never read before being overwritten by set_al(c, v) at line 92, with no calls in between, and set_al changes no flags. |
| `OVL_0086_2385` | 92 | read | AL set at line 92 is never read before being overwritten with no intervening calls: if v > low (line 94), line 95 calls zero_ext_byte (set_al at line 31); otherwise line 107 runs set_al(c, cur). set_al changes no flags. |
| `OVL_0086_2385` | 93 | claim-read | reader: both branches set all flags (xor8 L32 / cmp8 L108) before the next call |
| `OVL_0086_2385` | 107 | read | AL set at line 107 is never read before being overwritten with no intervening calls: if cur < rhs (line 109), line 110 calls zero_ext_byte (set_al at line 31); otherwise line 123 runs push_al(m, c, 0x01) (set_al at line 19). set_al changes no flags. |
| `OVL_0086_2385` | 108 | claim-read | reader: else path reaches call 0048 with cur==low; cmp8(v,low) L93 gave identical zero flags (overlap 4845/bp-2 also gives equal values) |
| `OVL_0023_053E` | 122 | claim-read | GAP text is wrong; removing c->ax = rd16(m, c->ss, frame_off(c, LOC_NODE_OFF)) at line 122 makes no difference — on iteration 1 lines 116-119 load c->ax from ds:0x6810 and write it to LOC_NODE_OFF (bp-0x36) followed only by writing c->dx to non-overlapping LOC_NODE_SEG (bp-0x34), and on every later iteration lines 140-143 load c->ax from es:[di+0x2A] and write it to LOC_NODE_OFF followed only by writing c->dx to non-overlapping LOC_NODE_SEG before looping back to line 122, with no call or other write to c->ax or LOC_NODE_OFF in between (disassembly 057A..058A and 05AF..05BD). |
| `OVL_0023_053E` | 198 | claim-read | GAP text is wrong; removing set_al(c, key) at line 198 makes no difference — line 280 writes get_al(c) to LOC_KEY (bp-0x2E) immediately before calling dispatch_key, and line 197 reads key = rd8(m, c->ss, frame_off(c, LOC_KEY)) with no call or write to AL, SS, BP, or LOC_KEY in between, so AL already equals key on every path (disassembly 061A..0627). |
| `OVL_0023_053E` | 214 | same-code |  |
| `OVL_0023_053E` | 217 | claim-read | removing cmp8(c, f, 0) at line 217 makes no difference — reached only when key == 'P' so FLAGS hold cmp8(c, 'P', 'P') from line 214 (result 0: CF=0, PF=1, AF=0, ZF=1, SF=0, OF=0); if f != 0, dispatch_key returns true and line 287 cmp8(c, key, 'B') overwrites FLAGS immediately; if f == 0, cmp8(c, 0, 0) produces the exact same result 0 and identical arithmetic flags (CF=0, PF=1, AF=0, ZF=1, SF=0, OF=0) reaching call_008F_002A at line 219 (disassembly 064D..0657). |
| `OVL_005E_3558` | 28, 130, 144 | same-code |  |
| `OVL_005E_3558` | 136 | claim-read | removing c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_14)); at line 136 (35A5: les di, [bp+0x14]) makes no difference — line 132 (3596: les di, [bp+0x14]) already loaded the exact same ES:DI, lines 133-135 only read memory and modify AX/flags with no outside call, and les does not modify flags. |
| `OVL_005E_3558` | 161 | claim-read | removing set_al(c, key); at line 161 (3683: mov al, byte ptr [bp-0xe6]) makes no difference — handle_key is called at line 283 immediately after call_near_2AA0 (line 279, 367C: call 0x2aa0) and wr8(m, c->ss, frame_off(c, LOC_KEY), get_al(c)); (line 281, 367F: mov byte ptr [bp-0xe6], al) with no calls or changes to AL or [bp-0xe6] in between; line 160 reads key straight back from [bp-0xe6], so key == get_al(c) always holds on entry to handle_key and set_al(c, key) writes the value AL already holds (no flags changed). |
| `OVL_006C_306D` | 158, 165, 188, 239, 306, 309 | flags-safe |  |
| `OVL_006C_306D` | 306, 309 | same-code |  |
| `OVL_006C_306D` | 139 | claim-read | removing c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x10)) at line 139 makes no difference — on iteration 1 lines 133-136 load c->ax from ds:0x5D96 and write it to [bp-0x10] followed only by writing c->dx to non-overlapping [bp-0x0E], and on every later iteration lines 170-174 load c->ax from es:[di+0x104] and write it to [bp-0x10] followed only by writing c->dx to non-overlapping [bp-0x0E] before looping back to line 139, with no call or other write to c->ax or [bp-0x10] in between; rd16 changes no flags (disassembly 319A..31AA and 31E0..31F3). |
| `OVL_006C_306D` | 170 | claim-read | removing c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x10)) at line 170 makes no difference — line 163 already executed the same les into c->es:c->di, the only write between lines 163 and 170 is ss:[bp-0x16] at line 167 which does not overlap [bp-0x10..bp-0x0D], there are no calls, and les changes no flags (disassembly 31D2..31E0). |
| `OVL_006C_306D` | 196 | claim-read | removing c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x0C)) at line 196 makes no difference — line 186 already executed the same les into c->es:c->di, there are no calls or memory writes between lines 186 and 196, and les changes no flags (disassembly 31FD..320E). |
| `OVL_006C_306D` | 197 | claim-read | removing b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84)) at line 197 makes no difference — line 187 already read es:[di+0x84] into b84, there are no calls, memory writes, or writes to b84/c->es/c->di between lines 187 and 197, and rd8 changes no flags (disassembly 3200..3211). |
| `OVL_006C_306D` | 219 | claim-read | removing c->ax = xor16(c, c->ax, c->ax) at line 219 makes no difference — reached only when or16 at line 216 returned 0 (branch c->ax == 0 at line 217), line 218 les changes neither c->ax nor FLAGS, so c->ax is already 0 and or16 (result 0) and xor16(0, 0) set identical arithmetic flags (CF=0, OF=0, SF=0, ZF=1, PF=1, AF=0) (disassembly 3170..317F). |
| `OVL_0086_2764` | 75 | read | set_al changes no flags, AL is never read after line 75, and both branches immediately overwrite AL (line 31 via table_index on line 81 when 1 <= limit1, or line 120 when 1 > limit1) before any call or return. |
| `OVL_0086_2764` | 77 | claim-read | changing 1 to 2 in cmp8(c, 1, limit1); at line 77 (2796: cmp al, byte ptr [bp - 0x2c]) makes no difference — line 78 if (1 <= limit1) tests the C local uint8_t limit1 rather than c->flags; when limit1 >= 1, table_index at line 81 (27A9: xor ah, ah) and cmp8(c, b, arg_a) at line 86 (27BA) overwrite all 6 arithmetic flags (0x08D5) before any outside call or return; when limit1 == 0 (the only uint8_t value with 1 > limit1), cmp8(1, 0) and cmp8(2, 0) both produce identical flags (CF=0, PF=0, AF=0, ZF=0, SF=0, OF=0) at call_near_08C3 (line 129, 2832: call 0x8c3). |
| `OVL_0086_2764` | 91, 103 | same-code |  |
| `OVL_0086_2764` | 138 | claim-read | changing 1 to 2 in cmp8(c, 1, limit2); at line 138 (283D: cmp al, byte ptr [bp - 0x2c]) makes no difference — line 139 if (1 <= limit2) tests the C local uint8_t limit2 rather than c->flags; when limit2 >= 1, table_index at line 142 (284D: xor ah, ah) and or16 at line 144 (2859: or ax, [di+0x6c93]) overwrite all 6 arithmetic flags (0x08D5) before any outside call or return; when limit2 == 0 (the only uint8_t value with 1 > limit2), cmp8(1, 0) and cmp8(2, 0) both produce identical flags (CF=0, PF=0, AF=0, ZF=0, SF=0, OF=0) at return. |
| `OVL_0086_2764` | 71 | read | set_al changes no flags, line 72 stores count1 directly rather than AL, and line 75 immediately overwrites AL with 1 before any read or call. |
| `OVL_0086_2764` | 84 | read | set_al changes no flags, AL is never read after line 84, and all three branches (lines 88, 93, and 96) call table_index, which overwrites AL on line 31 before any outside call or return. |
| `OVL_0086_2764` | 86 | claim-read | removing cmp8(c, b, arg_a); at line 86 (27BA: cmp al, byte ptr [bp + 0xa]) makes no difference — line 87 if (b != arg_a) tests the C locals b and arg_a rather than c->flags; when b != arg_a, clear_table_entry at line 88 executes xor16(c, c->ax, c->ax) (280A: xor ax, ax) overwriting all 6 arithmetic flags (0x08D5); when b == arg_a, line 91 cmp8(c, rem, 0) (27BF: cmp byte ptr [bp - 0x2a], 0) overwrites all 6 arithmetic flags (0x08D5) before any outside call or return. |
| `OVL_0086_2764` | 110 | read | set_al changes no flags, AL is never read after line 110, and both branches overwrite AL (line 120 on break, or line 31 via table_index on line 81 on the next pass) before any outside call or return. |
| `OVL_0086_2764` | 112 | claim-read | removing cmp8(c, cur, lim); at line 112 (2817: cmp al, byte ptr [bp - 0x2c]) makes no difference — line 113 if (cur == lim) tests the C locals cur and lim rather than c->flags; when cur != lim, table_index (27A9: xor ah, ah) and cmp8(c, b, arg_a) (27BA) on the next iteration overwrite all 6 arithmetic flags (0x08D5) before any call or return; when cur == lim, all 4 incoming paths to line 112 end with dos16_logic(..., 0, ...) (clear_table_entry xor16 at 27F3/280A, or or8(0, 0) at 27E4), producing (CF=0, PF=1, AF=0, ZF=1, SF=0, OF=0), which is identical bit-for-bit to cmp8(cur, lim) when cur == lim at call_near_08C3 (line 129, 2832: call 0x8c3). |
| `OVL_0086_2764` | 134 | read | set_al changes no flags, line 135 stores count2 directly rather than AL, and line 136 immediately overwrites AL with 1 before any read or call. |
| `RES_042B_00A4` | 159, 332, 333, 337 | same-code |  |
| `RES_042B_00A4` | 83 | claim-read | removing c->ax = rd16(m, c->ds, DS_4848); at line 83 (01E1/02F4: mov ax, word ptr [0x4848]) makes no difference — adjust_4408_440a line 80 loads DS:0x4408 into AX, line 81 writes AX to DS:0x4848..0x4849, and line 82 writes DX to non-overlapping DS:0x484A..0x484B without modifying AX or flags, so AX already equals rd16(m, c->ds, DS_4848). |
| `RES_042B_00A4` | 84 | claim-read | removing c->dx = rd16(m, c->ds, DS_484A); at line 84 (01E4/02F7: mov dx, word ptr [0x484a]) makes no difference — adjust_4408_440a line 79 sets DX and line 82 writes DX to DS:0x484A..0x484B, while lines 80-83 only read DS:0x4408/DS:0x4848 and write non-overlapping DS:0x4848..0x4849 without modifying DX or flags, so DX already equals rd16(m, c->ds, DS_484A). |
| `RES_042B_00A4` | 85 | claim-read | removing wr16(m, c->ds, DS_4408, c->ax); at line 85 (01E8/02FB: mov word ptr [0x4408], ax) makes no difference — adjust_4408_440a line 80 (01D7/02EA) loaded DS:0x4408 into AX, lines 81-82 (01DA-01DD/02ED-02F0) only wrote non-overlapping DS:0x4848..0x484B, and line 83 (01E1/02F4) reloaded that same value into AX, so DS:0x4408..0x4409 already holds AX and wr16 does not modify registers or flags. |
| `RES_042B_00A4` | 210 | claim-read | removing v = rd8(m, c->ds, DS_4A1C); at line 210 (018E: mov al, byte ptr [0x4a1c]) makes no difference — line 208 loaded v from DS_4A02 and line 209 wrote v to DS_4A1C with nothing modifying v or DS_4A1C in between, and rd8 has no register or flag side effects. |
| `RES_042B_00A4` | 215 | claim-read | removing set_al(c, ch); at line 215 (0194: mov al, byte ptr [0x484c]) makes no difference in the C code (the old b13 GAP note was wrong) — lines 216-232 test the C local ch rather than AL, and all three branches overwrite AL before any read or outside call: ch == 0x45 executes push_al(m, c, 0x0D) (01A0: mov al, 0xd) before call_0464_00CF (01A3); ch == 0x54 executes adjust_4408_440a (01CF) and push_al(m, c, 9) (01EF: mov al, 9) before call_0464_00CF (01F2); otherwise line 240 executes push_al(m, c, 4) (01FE: mov al, 4) before call_0464_00CF (0201). |
| `OVL_001C_1DB1` | 73 | claim-read | reader: AL just stored to [bp-2] at L65 |
| `OVL_001C_1DB1` | 124 | claim-read | reader: AX = [bp-7] from L176/L153; L156 writes bp-5 only |
| `OVL_001E_0401` | 52 | claim-read | reader: bonus==2 never; bonus 1 then takes add16(AL,1) with AH=0: same AX, CF=0 like inc16 after xor |
| `OVL_006A_13F1` | 80 | claim-read | reader: flags at each call are zero-result flags either way (cmp8(other=0,0) L127); fall-through is overwritten by L112 (harness SAME for C,D,R,X) |
| `OVL_006A_13F1` | 87 | claim-read | reader: AL was stored to [bp-1] at L62, only bp-2 read since |
| `OVL_0086_28BC` | 34 | claim-read | reader: branch is on v6 in C; xor8 L37 / cmp8 L50 overwrite flags |
| `OVL_0086_28BC` | 42 | flags-safe |  |

One change that goes unnoticed is not in this table: `RES_042B_00A4`, line 266, `fits = true;` removed. It leaves `fits` without a value: if that counts as true, the C does what the unchanged C does; if it counts as false, a stored case fails at -O0 and -O2 (call 38, `0464:00FF` instead of `0AA2:01A3`), and the unchanged C passes that case. It is settled by that case and is not counted as noticed.

## Open branch directions

No branch direction is left untaken by the cases of these 20 routines.

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
