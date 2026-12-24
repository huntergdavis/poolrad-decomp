# Eighteen routines in twelve overlay units: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP accepted all eighteen on 2026-12-23, on the version with SHA-256 `b39a7230580ab8c8e655702cc0caa61f7f245d8080ad56ab5f65243a68c7f3c1`; afterwards citations were added or made more exact in five rows as he asked (`OVL_0020_0B14`, `OVL_0020_12E8`, `OVL_002F_0880`, `OVL_006F_0482`, `OVL_03C6_0996`). `OVL_0020_12E8` is called only from `OVL_0020_1527`, so it falls if that row falls. The strict credit of eleven rests on the checker, `tests/recovered/check_dos16_handlers.py`, which runs the original instructions. The other seven have no credit yet: `OVL_001C_31B4`, `OVL_002F_0880`, `OVL_0038_0233`, `OVL_0038_1CAD`, `OVL_0077_1A8A`, `OVL_007D_0C9A` and `OVL_0086_1F41`. Each row stands or falls on its own.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001C_31B4` | [31B4h,32F8h) | 3EFAh | 324 | 107 | `5db8bb89466883304fea0f559b5e225dcc590c1ad255d2600c02eb789e7df9cc` |
| `OVL_0020_0B14` | [0B14h,0C06h) | 6092h | 242 | 109 | `95e93ea4175671ea3a91a273846a4e82b5d7c3bb8f3bd66d9eabb38b0f9ffcce` |
| `OVL_0020_12E8` | [12E8h,14CEh) | 6866h | 486 | 188 | `32321835d1b256abd18113c927eea966de8d45903993a4e733ff912e2491a938` |
| `OVL_0020_1527` | [1527h,1671h) | 6AA5h | 330 | 123 | `be580ab5beff718e5c252e1d29090ca9893d075d3e134c6c2cbcc4710f1e1f22` |
| `OVL_002F_0880` | [0880h,09B4h) | A087h | 308 | 108 | `0824a0a33190ad29101c11c696795bbcc2f2053cd3dcfb1bf48e45a25b1eed8b` |
| `OVL_0038_0233` | [0233h,0377h) | EE8Eh | 324 | 119 | `18b0cf6db70feb85e97737e9a9cccec0d5b66fec55423fc06a2638288990aa2c` |
| `OVL_0038_1CAD` | [1CADh,1E63h) | 10908h | 438 | 155 | `8c984ace9a0f459580655707da09108e1906b2464c7f420fabb88e92362a08c7` |
| `OVL_006A_036C` | [036Ch,0489h) | 17B9Dh | 285 | 114 | `f5ecb4619a156918423c9503c278ef676843c123fb2e1c22785e8d4afc98e13d` |
| `OVL_006F_0482` | [0482h,0674h) | 1E468h | 498 | 183 | `be72ede6980e67ba2ef0d51e84c154a281ab9b27b9d00070b7701fcf4bd0a4a3` |
| `OVL_006F_1262` | [1262h,1426h) | 1F248h | 452 | 174 | `f22447045d8935d2af21768c0a3a0052a321e0806d6d939adc4a4bc2d3816bd7` |
| `OVL_0077_0D70` | [0D70h,0E63h) | 21DAAh | 243 | 100 | `51617b8131eeec69d16b097a13aab2160e0903d50cb1771578fef70706406121` |
| `OVL_0077_1A8A` | [1A8Ah,1C8Bh) | 22AC4h | 513 | 180 | `01c32d1e4912c6e14013d28493abd4fcd53fd758be7d26da3c254be2dd52dc50` |
| `OVL_007D_0C9A` | [0C9Ah,0E60h) | 24A66h | 454 | 181 | `9964836108967641b80c7c0983446af0b66055ff0bb2ad2302c626846ed8d631` |
| `OVL_0086_1F41` | [1F41h,2063h) | 28F59h | 290 | 111 | `c37830754d10860577d3128fa6429575f9fb057ee75d6ce3dde94bd2ebf28ced` |
| `OVL_009E_0AE7` | [0AE7h,0C4Fh) | 2B9D1h | 360 | 164 | `bad22751f0d5011809bd77cbe3246e14e0e506858ddeb3162eb559a784bb3f3f` |
| `OVL_009E_0F06` | [0F06h,0FD2h) | 2BDF0h | 204 | 74 | `41267323981f3c1cb307c23fe6586f182626a4bc2621c026f548812e698e4d55` |
| `OVL_03B4_0000` | [0000h,00C7h) | 2DB87h | 199 | 72 | `4a0b67222fd84d903b9a817b68b7cd6398cbc864b7737e198427034682788880` |
| `OVL_03C6_0996` | [0996h,0AF8h) | 310D0h | 354 | 142 | `573e805d9a73efb7c32d2ce4358793831008396348737a186d0933421c9cdb65` |

## Factor 1: reached from game code

### Stored in a handler table by a credited installer

`OVL_0086_3413` stores the spell handlers ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)); spell ID = (cell - 6B84h) / 4. `OVL_0038_31A2` stores the effect handlers ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md)). Both have strict credit. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | Cell | Spell ID | Stub | Entry |
|---|---|---|---|---|---|
| `OVL_0038_0233` | +31F3h | `DS:6844h` | none | `0041:0043` | 7 |
| `OVL_0038_1CAD` | +35CFh | `DS:6974h` | none | `0041:0179` | 69 |
| `OVL_0086_1F41` | +35F4h | `DS:6C10h` | 35 | `0096:00DE` | 38 |

### Called directly

Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_001C_31B4` | near, `OVL_001C_32F8` +341Bh, +3463h, +34F2h | `game_evidenced` |
| `OVL_0020_0B14` | near, `OVL_0020_0C06` +0C3Bh | `game_evidenced` |
| `OVL_0020_12E8` | near, `OVL_0020_1527` +1559h | `game_evidenced` |
| `OVL_0020_1527` | far (stub `0025:0025`), `OVL_001C_179B` +17EFh, +182Ch | strict credit |
| `OVL_002F_0880` | near, `OVL_002F_007A` +0124h | `game_evidenced` |
| `OVL_006A_036C` | near, `OVL_006A_04A1` +04BCh; near, `OVL_006A_090A` +0914h; near, `OVL_006A_0B5B` +0B65h | `game_evidenced`; `game_evidenced`; `game_evidenced` |
| `OVL_006F_0482` | far (stub `007C:002F`), `OVL_006C_306D` +3192h, +3233h; far (stub `007C:002F`), `OVL_006C_382D` +3862h, +38A3h, +3B52h, +3B69h, +3BA7h, +3C5Ah, +3CF9h; near, `OVL_006F_1262` +141Dh; near, `OVL_006F_1602` +1B99h | `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced` |
| `OVL_006F_1262` | far (stub `007C:0043`), `OVL_001C_2B7E` +2B9Bh | strict credit |
| `OVL_0077_0D70` | near, `OVL_0077_0EF8` +1339h, +1365h, +1443h | `game_evidenced` |
| `OVL_0077_1A8A` | far (stub `0085:0048`), `OVL_0031_03E4` +0533h; near, `OVL_0077_0EF8` +130Dh | `game_evidenced`; `game_evidenced` |
| `OVL_007D_0C9A` | far (stub `008C:002A`), `OVL_006A_077A` +07FDh | `game_evidenced` |
| `OVL_009E_0AE7` | far (stub `00B0:0034`), `OVL_002F_0880` +08C7h; far (stub `00B0:0034`), `OVL_002F_09DF` +0CE6h; far (stub `00B0:0034`), `OVL_0031_07F2` +0B22h; far (stub `00B0:0034`), `OVL_0086_1B11` +1F26h | `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced` |
| `OVL_009E_0F06` | far (stub `00B0:0057`), `OVL_0031_10D7` +1271h; far (stub `00B0:0057`), `OVL_0038_28BF` +28F6h; far (stub `00B0:0057`), `OVL_005E_0C6A` +0CF1h | `game_evidenced`; `game_evidenced`; `game_evidenced` |
| `OVL_03B4_0000` | near, `OVL_03B4_016D` +0299h | strict credit |
| `OVL_03C6_0996` | far (stub `03E0:0052`), `OVL_002F_0880` +0957h; far (stub `03E0:0052`), `OVL_002F_09DF` +0B3Ch; far (stub `03E0:0052`), `OVL_0031_0B3C` +0E62h; far (stub `03E0:0052`), `OVL_005E_0627` +06C1h; far (stub `03E0:0052`), `OVL_005E_0712` +0807h, +0853h; far (stub `03E0:0052`), `OVL_005E_2C3D` +2CDCh; far (stub `03E0:0052`), `OVL_005E_2DFA` +2E71h, +32CEh; far (stub `03E0:0052`), `OVL_005E_3558` +3766h; far (stub `03E0:0052`), `OVL_005E_3B93` +3C61h; far (stub `03E0:0052`), `OVL_0086_1B11` +1EE7h; far (stub `03E0:0052`), `OVL_0086_266B` +272Eh; near, `OVL_03C6_0AF8` +0B39h; near, `OVL_03C6_0E11` +0EB3h, +1062h; near, `OVL_03C6_1298` +12E2h | `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; strict credit; `game_evidenced`; strict credit; strict credit; `game_evidenced`; `game_evidenced` |

## Factor 2: operates on documented game state

"C" is a character record. `C+00h`, the name length, `C+10h` and `C+16h`, the strength display inputs, `C+14h`, the constitution display input, `C+96h` to `C+9Dh`, the level display slots, `C+BFh`, the party slot, `C+104h`, the next pointer, and `C+108h`, a runtime pointer, are in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv); `C+10Dh`, which decides whether `RES_00BA_23DB` counts the record, and the party head `DS:5D96/5D98` in [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md). The windows 0 and 1 behind `DS:49D2` and `DS:49D6` are in [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md). Offsets without a citation, such as C+10Ch, C+84h and C+85h, are named so that the statement can be checked; no row rests on them.

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `OVL_001C_31B4` | Runs the script entries again | Repeats the following while `DS:442F` is not 0 at its end. Passes the party position bytes, two from `DS:6AAD` on ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), to `03D5:0034` and stores the byte it returns in `DS:6AB1`. Clears window 1 +5AAh ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)). Copies the post-load selector `DS:49FA` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) to `DS:49F9` and sets it to 1. Runs the script entry word `DS:49EB` with unit 0x1C `+3171`, the ECL run function; [GAMEPLAY_PATH.md](GAMEPLAY_PATH.md) defines both. Sets the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) to 4. If the window-0 word +1CCh is 0 and `DS:84DC` is 19h, 1Ah or 1Bh, sets `DS:49FA` to 2, 3 or 4 and the mode byte to 3; for 1Ah also passes 1 to `0082:002A` if window 0 +366h is FEh and +344h is 0. Calls `03F1:02E8` and `03CA:0025` depending on `DS:49F9`, `DS:49FA` and `DS:4431`. Clears `DS:442F` and runs the entry word `DS:49E3` ([GAMEPLAY_PATH.md](GAMEPLAY_PATH.md)). If `DS:442F` is still 0, runs `DS:49E5` ([GAMEPLAY_PATH.md](GAMEPLAY_PATH.md)), puts back the pointer to the active character `DS:5D92/5D94` that it had kept and passes it to `00BA:0767` | +31BAh..+31D0h; +31D5h..+31F2h; +31F5h..+3253h; +3258h..+32AFh; +32B4h..+32CDh; +32D0h..+32E5h; +32EAh..+32F1h |
| `OVL_0020_0B14` | Shows the item list, "Loot" | Loads "Loot" and calls `03F1:02E8`. Walks the list whose head is `DS:6810/6812` ([U1C_CLEARMONSTERS_125D.md](U1C_CLEARMONSTERS_125D.md)) by the pointer at +2Ah of each node; [OVL_0023_0239_CPU.md](OVL_0023_0239_CPU.md) defines the nodes, 63-byte records. It passes each node, with a null pointer and four zeros, to `00BA:0442`. Loads "Items: " and "Take". Passes both, the list head and three pointers to `03C5:0034`. Stores the byte it returns behind the pointer at `[BP+12h]` and copies the pointer that lies behind `[BP+0Ah]` to the place behind `[BP+0Eh]` | +0B1Eh..+0B3Fh; +0B44h..+0B87h; +0B89h..+0BE1h; +0BE6h..+0BFCh |
| `OVL_0020_12E8` | Subtracts shares from seven totals | Walks the party list from `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) by `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). For a record with C+84h above 7Fh and C+10Ch equal to 0, adds the low three bits of C+85h to two frame bytes; for any other record adds 1 to the second. If the first sum is not 0, takes each of the seven dwords from `DS:67F4` on ([OVL_007F_0A88_CPU.md](OVL_007F_0A88_CPU.md)) that is above 0 as a signed number, passes it and the second sum to `0AF8:0A76`, multiplies the low byte of the result by the first sum and subtracts the low word of the product, sign-extended to a dword. If the first sum was not 0 and at least one of the seven was above 0, even when what it subtracted was 0, calls `03F1:02E8` and walks the list again: for each record with C+84h above 7Fh, C+10Ch equal to 0 and C+85h not 0, passes the string at C+00h, joined with " takes and hides his share.", to `0709:0768`. Then loads "press <enter>/<return> to continue" and calls `03C5:002A` | +12F3h..+1358h; +135Ah..+13D5h; +13D7h..+1401h; +1406h..+148Eh; +1490h..+14C7h |
| `OVL_0020_1527` | Frees the item list or loads the end texts | Clears window 1 +58Eh ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), sets the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) to 6 and calls unit 0x20 `+04C9` and `+11AC`. If `DS:49FF` ([GAMEPLAY_PATH.md](GAMEPLAY_PATH.md)) is 0 or `DS:84D4` is not 0: calls `+12E8`, passes the pointer at `DS:84D6` to `+0916`, calls `+0ECD`, then passes every node of the list at `DS:6810/6812` ([U1C_CLEARMONSTERS_125D.md](U1C_CLEARMONSTERS_125D.md)) with 3Fh to `0AF8:0254` and clears the head. Otherwise sets window 1 +58Eh to 80h, loads "The END!" and calls `03F1:02E8`, sets the text cursor `DS:5E24` to 2 and `DS:5E25` to 6 ([RES_0709_TEXT_06A7_CPU.md](RES_0709_TEXT_06A7_CPU.md)), loads "The monsters rejoice for the party has been destroyed" and calls `0709:0768`, loads "Press any key to continue" and calls `0709:0BF5`. In both cases sets `DS:4A00` to 1 and clears the window-1 words +6E0h, +6E2h, +6E4h, +5C6h and +5CCh | +152Dh..+1547h; +154Ah..+1556h; +1558h..+1569h; +156Ch..+15B4h; +15B9h..+162Ch; +1631h..+1668h |
| `OVL_002F_0880` | Party walk, then "Continue Battle:" | Passes 1 and 1 to `008C:0025`, adds 1 to `DS:6DE3` and calls `0068:007F`. Walks the party list from `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) by `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)): passes each record with 13h to `00B0:002F` and alone to `00B0:0034`. If C+10Ch is 5, adds 1 to byte +0Eh behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) and, if that byte is then above 9, sets C+10Ch to 6. Passes 0 to unit 0x2F `+0FFF` and, if that returns nonzero, loads "Your Teammate is Dying" and calls `00BA:1693`. Calls `00BA:23DB`, which counts into `DS:6814` and `DS:6815` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)). Passes the bytes +2 and +3 behind the pointer `DS:6716` ([OVL_03C6_02D5_CPU.md](OVL_03C6_02D5_CPU.md)), each sign-extended to a word and then plus 3, with FFh and 8 to `03E0:0052`. Stores 1 behind the pointer at `[BP+6]` if one of the two counts is 0. If `DS:6814` is not 0 and `DS:6815` and `DS:49F4` are 0, loads "Continue Battle:", calls `03C5:0039` and on 59h stores 0 there instead | +0886h..+0895h; +089Ah..+0911h; +0913h..+092Dh; +0932h; +0937h..+0957h; +095Ch..+096Dh; +0971h..+09AAh |
| `OVL_0038_0233` | Unit 0x38 effect handler | Loads "is hardier" and calls `00BA:16EC`. Adds 1 to the constitution display input `C+14h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). If it is then 14h or more, passes the record, 3Eh, 3Ch, FFh and 1 to `00B0:0052`, the append routine ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md)), and ends. If it is below 0Fh, ends. Otherwise goes through the eight level display slots `C+96h` to `C+9Dh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) and adds up, for each value above 0 as a signed byte: in slot 2 the value times (C+14h - 0Fh); in the others twice the value, or the value itself if C+14h is 0Fh. Divides the low byte of C+32h minus C+B1h, taken before, by the low byte of that sum, or by 1 if it is 0. If C+14h is below 11h or C+98h is above 0, adds the quotient to `C+32h` and `C+11Bh` ([CHARACTER_FIELD_032.md](CHARACTER_FIELD_032.md)) | +0239h..+025Ch; +0260h..+0282h; +0285h..+02ADh; +02B0h..+0329h; +032Bh..+0344h; +0347h..+036Ch |
| `OVL_0038_1CAD` | Unit 0x38 effect handler | Copies the pointer at +0Ah/+0Ch behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) to `DS:6826/6828`; X is what it points to. Loads "gazes..." and calls `00BA:16EC`, passes 12h to `00BA:19DE`, and passes what `03E0:005C` and `03E0:0061` return for C and for X, 4 and 2Dh to `00BA:1A29`. Asks `RES_00BA_2199` for a node with key 7Fh in the effect list of C ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)). If there is one, walks the list whose head is at X+C8h by the pointer at +2Ah. At a node whose byte +34h is not 0 and that has 76h in byte +2Fh, +30h or +31h, loads "reflects it!", calls `00BA:16EC` for X and `00BA:1A29` in the other direction, writes the pointer to C to `DS:6826/6828`, reads the next pointer at +2Ah once more and ends the walk. Passes the record at `DS:6826/6828`, 1 and 0 to `00B0:0043` and, if that returns 0, passes the record, 7 and "is Stoned" to unit 0x38 `+0058` | +1CB3h..+1CC6h; +1CCAh..+1D2Ch; +1D31h..+1D48h; +1D4Fh..+1E25h; +1E28h..+1E5Ah |
| `OVL_006A_036C` | Tests the active character and loads a refusal | Starts with an empty text. If its byte argument is 1 and the window-0 word +1CAh ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is not 0, takes "cannot cast spells in this area". Otherwise, if C+10Ch of the active character `DS:5D92` is 1 or its `C+10Dh` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) is 0, takes "is in no condition to " and adds "cast any spells", "memorize spells" or "scribe any scrolls" for the argument 1, 2 or 3. Returns 1 if the text is still empty. Otherwise passes the active character and the text to `00BA:16EC` and returns 0 | +0373h..+039Ch; +039Fh..+03C8h; +03CDh..+0453h; +0458h..+0480h |
| `OVL_006F_0482` | Builds the picture of the active character ([U6F_0482_PICTURE_BUILD.md](U6F_0482_PICTURE_BUILD.md)) | Passes 3 to `0802:094A`. For the active character `DS:5D92` appends a letter, read from `DS:08C5` with the index C+C0h, to "CHEAD" and to "CBODY". Passes the first name with C+BDh and 0Bh, the second with C+BEh and the party slot `C+BFh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), to `03E9:0034`. Passes the picture pointers `DS:5EB2` and `DS:5EB6` with the two pointers of the slot, from `DS:5E5A` + 8 * slot ([U3CE_ENTRY4_01C8.md](U3CE_ENTRY4_01C8.md)), to unit 0x6F `+032F`. If its byte argument is not 0, builds two 16-byte tables, puts the low four bits of C+C1h to C+C6h into the second at places read from `DS:3CF5`, and the high four bits at those places plus 8, and passes both with each of the slot's pointers to `0464:1E5C`. Passes 0Bh to `03E9:002F` and calls `0802:095D` and `0899:0104` | +0489h..+048Ch; +0491h..+0520h; +0525h..+056Ah; +056Dh..+0600h; +0602h..+0657h; +065Ch..+0669h |
| `OVL_006F_1262` | Makes a character record and passes it to the party insert | Ends if the window-1 word +67Ch ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is above 7. Gets 11Dh bytes from `0AF8:023F` and passes its byte argument and the new record C to unit 0x6F `+0EC4`. Stores the low byte of what `0AF8:11C0` returns for 100h at C+ABh. Collects the numbers 0 to 6 of the level display slots `C+96h` to `C+9Ch` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) that are above 0 as signed bytes, or takes the number 2 if there is none. Passes 1 and how many there are to `00B0:0048`, and the number at the place it returns selects a table: `DS:08D7` for 0, `DS:08EB` for 5, `DS:08F5` for 6, `DS:08E1` for the others. Takes C+9Eh as a signed byte in what follows, and the low byte of each number that `00B0:0048` returns. Stores at C+BCh the byte of that table at 5 * C+9Eh plus what `00B0:0048` returns for 1 and 5, and at C+BBh the byte at `DS:08C7` + 8 * C+9Eh plus what it returns for 1 and 8. Passes C to `+1446`, the party insert ([U6F_PARTY_INSERT_1446.md](U6F_PARTY_INSERT_1446.md)), and 1 to `+0482` | +1268h..+1274h; +1277h..+1291h; +1294h..+12A9h; +12AEh..+12F3h; +12F7h..+1310h; +1314h..+13DEh; +13E3h..+140Ah; +140Fh..+141Dh |
| `OVL_0077_0D70` | Asks "is it Okay to lose it? " | I is what the pointer at `[BP+6]` points to. If byte I+34h is not 0, loads "Must be unreadied", calls `00BA:1693` and returns 0. Returns 1 if `0096:003E` returns 0 for I, or if none of the bytes I+3Ch, I+3Dh and I+3Eh is above 7Fh. Otherwise passes the active character `DS:5D92` to `00BA:1816` and sets the text cursor ([RES_0709_TEXT_06A7_CPU.md](RES_0709_TEXT_06A7_CPU.md)): `DS:5E24` to the name length `C+00h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of that character plus 2, `DS:5E25` to 15h. Loads " was going to scribe from that scroll" and calls `0709:0768`, loads "is it Okay to lose it? " and calls `03C5:0039`; returns 1 on 59h, else 0. Every path passes 1, 15h, 26h and 16h to `03F1:0137` before it returns | +0D7Ah..+0D98h; +0D9Bh..+0DAEh; +0DB1h..+0DCDh; +0DCFh..+0DF3h; +0DF8h..+0E3Fh; +0E45h; +0E49h..+0E5Ah |
| `OVL_0077_1A8A` | Works on an item, "uses an item" | I is what the pointer at `[BP+0Ah]` points to, R the byte behind `[BP+6]`. Clears `DS:6DBF`. If `0096:003E` returns nonzero for I, copies the pointer to `DS:6B80/6B82` and takes a number from unit 0x77 `+299C`. Otherwise, if I+3Dh is not 0 and I+3Eh is below 80h, sets `DS:6DBF` to 1 and takes the number I+3Dh. If the number is 0, sets R to 0. Otherwise calls `00BA:2B88` if the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is 5 and C+10Fh of the active character `DS:5D92` is 0. If `DS:6DBF` is not 0, lowers a number above 38h by 17h, passes the active character and "uses an item" to `00BA:16EC`, passes "Item:" to `0709:0626` if the mode byte is 5, passes the active character and I to `00BA:0442`, and calls `0709:0DBE` and `00BA:17E3`. Sets `DS:6DBF` to 1, passes the number, C+10Fh, 0 and the address of R to `0096:0039`, and sets `DS:6DBF` to 0. If the mode byte is 5 and the byte at `DS:3205` + 10h * number is not 0, sets R to what `00BA:2637` returns for the active character. If R is then not 0: for an I with a nonzero `0096:003E`, passes the active character, I and the number to `0096:0043`; for another I with I+3Ch not 0, lowers I+39h by 1 if it is above 1, or else lowers I+3Ch and passes the active character and I to `00BA:1509` when that becomes 0 | +1A95h..+1AF3h; +1AF6h..+1B03h; +1B06h..+1B19h; +1B1Eh..+1BBDh; +1BC2h..+1BE2h; +1BE7h..+1C10h; +1C13h..+1C80h |
| `OVL_007D_0C9A` | Loop that asks "Stop Resting? " | Walks the party list from `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) by `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) and clears the byte at `DS:6DCF` + n for the n-th record. Passes the address `DS:471E`, 48h and 1 to `0AF8:16A8`. Calls `0709:0DD3` and unit 0x7D `+05F0` and sets `DS:6DDA` to 1. Skips the loop if `+0721` returns 0. The loop runs while one of the words `DS:6DC4`, 6DC6h, 6DC8h and 6DCAh is not 0; [U7D_ENTRY_05F0_CPU.md](U7D_ENTRY_05F0_CPU.md) describes the array they lie in. Each pass begins with `0A40:02FD`. If that returns 0, there is no prompt. If not, passes 0 to `+05F0`, loads "Stop Resting? " and calls `03C5:0039`: the answer 59h ends the loop, any other answer calls `03C5:002F`. Then passes 5 and 1 to `+047A`, 0 to `+05F0` in every fifth pass, 5 and 1 to `+03D5`, and calls `+0871`, `+0B0A` and `+0BB2`. If the window-1 word +5A4h ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is not 0, adds 1 to `DS:49FB`; when that reaches +5A4h, clears it and, if `00B0:0048` returns for 1 and 64h at most the window-1 word +5A6h, loads "The Party is rudely interrupted!" and ends the loop. Calls `0709:0DD3`, clears `DS:6DDA` and returns 1 after that text, else 0 | +0CACh..+0CE3h; +0CE5h..+0D26h; +0D29h..+0D4Eh; +0D51h..+0D8Dh; +0D96h..+0DCCh; +0DCFh..+0E3Bh; +0E43h..+0E59h |
| `OVL_0086_1F41` | Handler of spell ID 35 | Reads the first entry of the target list `DS:6C95` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)). Passes to `00B0:0048` 1 and 4 if the level display slot `C+9Bh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) is above 0 as a signed byte, 1 and 6 if `C+96h` or `C+9Ch` is, 1 and 8 if `C+98h` is, and keeps the last byte it returned; if none is, uses a frame byte that it has not set. Adds the strength display input `C+10h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). If the low byte of the sum is above 12h, replaces it by 12h; in that case, and if C+98h is above 0, a second byte becomes the low byte of the strength suffix display input `C+16h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) plus 0Ah for each point above 12h, cut to its low byte and then limited to 64h, so that a sum of 104h gives 4; otherwise the second byte is 0. Passes the target, both bytes and a frame address to `00B0:007A` and, if that returns nonzero, loads "is stronger" and calls `00BA:16EC`. Passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) to unit 0x86 `+07D6`, and the target, 26h, the word that returns, the frame byte and 1 to `00B0:0052`, the append routine ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md)) | +1F4Bh..+1F55h; +1F58h..+1FABh; +1FAEh..+1FC0h; +1FC3h..+2001h; +2005h..+203Ch; +2041h..+205Ah |
| `OVL_009E_0AE7` | Effect check on a character, two texts | Ends if `C+10Dh` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) of the record at `[BP+6]` is 0. Passes the record, 8 and two frame addresses to `03E0:0070` and ends unless the byte stored at the second is 1Eh. Asks `RES_00BA_2199` for a node with key 1Eh, 1Fh, 20h, 6Fh and 7Dh in the effect list of C ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)) and ends at the first that is found. Passes the record, 0 and 0 to unit 0x9E `+0D63`. If that returns nonzero, passes the record, 1Eh, 1, FFh, 0, 0, the returned byte and "starts to cough" to `+1656`, and 1Eh, the record, the pointer in the search's output cell and 0 to the dispatcher `+0000` ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)). If it returns 0, does the same with 1Fh, "chokes and gags from nausea" and, in place of the 1 after the number, 1 plus the low byte of what `+0DE3` returns for 1 and 4 | +0AEDh..+0AF8h; +0AFBh..+0B19h; +0B1Ch..+0B9Bh; +0B9Eh..+0BB5h; +0BB7h..+0BF7h; +0BFCh..+0C46h |
| `OVL_009E_0F06` | Takes a character out of action with a text | Copies up to 28h characters of the text behind `[BP+6]` to the frame. Ends if `C+10Dh` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) of the record at `[BP+0Ch]` is 0. Keeps the byte n that `03E0:006B` returns for the record, passes the record, 3 and 0 to `03E0:007F`, and passes the record and the text to `00BA:16EC`. Clears `C+10Dh` and stores its byte argument `[BP+0Ah]` in C+10Ch. If that is not 3, clears `C+11Bh` ([CHARACTER_FIELD_032.md](CHARACTER_FIELD_032.md)). Passes 0, 0 and n to `03E0:0043`, calls `0464:1B52`, clears the byte at `DS:5F2A` + 4 * n ([U3C6_SLOT_GETTERS_CPU.md](U3C6_SLOT_GETTERS_CPU.md)) and calls `03E0:0039`. Passes the record to `00BA:2637` and, if that returns nonzero, to unit 0x9E `+100A` | +0F0Ch..+0F1Ah; +0F1Fh..+0F2Ah; +0F2Dh..+0F5Dh; +0F62h..+0F84h; +0F8Ah..+0FAEh; +0FB3h..+0FC9h |
| `OVL_03B4_0000` | Sorts the tile map position into bands | Adds the byte of `DS:3C76`, indexed by the post-load selector `DS:49FA` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), to the window-0 word +186h and keeps the low byte x; [U68_TILE_STEP_0818.md](U68_TILE_STEP_0818.md) describes +186h and +188h as the position on the tile map. A signed x below 2 stays, below 2Ah it becomes 2, at 2Ah 3 and above that 4. Takes the low byte of the window-0 word +188h if the word is below 2 without sign, else 2 below 22h, 3 at 22h and 4 above. Passes both bands, the party facing `DS:6AAF` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), the counter `DS:6DDC` modulo 2, and 9 plus half the counter to `03E9:0039`. Replaces the counter by the counter plus 1, modulo 6, and calls `0464:1B52` | +0006h..+001Ch; +001Fh..+003Fh; +0043h..+0081h; +0085h..+00A9h; +00AEh..+00BEh |
| `OVL_03C6_0996` | Goes through the record slots for one grid position | Adds the bytes at `DS:2736` and `DS:273F`, indexed by the byte at `[BP+6]`, to the bytes at `[BP+0Ch]` and `[BP+0Ah]` and keeps the low bytes X and Y. If unit 0x3C6 `+07D4` returns nonzero for X, Y and the byte at `[BP+8]`, goes through the slots n from 1 to the count `DS:5F2A` ([U3C6_SLOT_GETTERS_CPU.md](U3C6_SLOT_GETTERS_CPU.md)). For each record `DS:65B9` + 4 * n ([U3C6_SLOT_GETTERS_CPU.md](U3C6_SLOT_GETTERS_CPU.md)) with `C+10Dh` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) not 0, the byte at `DS:5F2A` + 4 * n not 0 and a nonzero result of `+071A`, passes the bytes at `DS:604A` + n and `DS:6092` + n ([OVL_03C6_02D5_CPU.md](OVL_03C6_02D5_CPU.md)), byte +9 behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), 0 and the party slot `C+BFh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) to `03E9:0039`. Passes the bytes at `[BP+0Ch]` and `[BP+0Ah]` to `+02D5`. Passes X and Y, less the bytes +2 and +3 behind the pointer `DS:6716` ([OVL_03C6_02D5_CPU.md](OVL_03C6_02D5_CPU.md)), to `+06E9`; if that returns 0, limits X to 0..31h and Y to 0..18h as signed bytes. Passes X and Y to `+0127` and calls `0464:1B52` | +099Ch..+09C7h; +09CAh..+09DEh; +09E1h..+0A3Eh; +0A40h..+0A7Eh; +0A81h..+0A8Ah; +0A8Dh..+0ADDh; +0AE1h..+0AEDh |

### Texts

Pascal strings in the code segment of the routine's unit. The body loads each offset.

| Function | Text offset | Text |
|---|---|---|
| `OVL_0020_0B14` | 0B02h | `Loot` |
| `OVL_0020_0B14` | 0B07h | `Items: ` |
| `OVL_0020_0B14` | 0B0Fh | `Take` |
| `OVL_0020_12E8` | 12A9h | ` takes and hides his share.` |
| `OVL_0020_12E8` | 12C5h | `press <enter>/<return> to continue` |
| `OVL_0020_1527` | 14CEh | `The END!` |
| `OVL_0020_1527` | 14D7h | `The monsters rejoice for the party has been destroyed` |
| `OVL_0020_1527` | 150Dh | `Press any key to continue` |
| `OVL_002F_0880` | 0858h | `Your Teammate is Dying` |
| `OVL_002F_0880` | 086Fh | `Continue Battle:` |
| `OVL_0038_0233` | 0228h | `is hardier` |
| `OVL_0038_1CAD` | 1C8Dh | `gazes...` |
| `OVL_0038_1CAD` | 1C96h | `reflects it!` |
| `OVL_0038_1CAD` | 1CA3h | `is Stoned` |
| `OVL_006A_036C` | 0302h | `cannot cast spells in this area` |
| `OVL_006A_036C` | 0322h | `is in no condition to ` |
| `OVL_006A_036C` | 0339h | `cast any spells` |
| `OVL_006A_036C` | 0349h | `memorize spells` |
| `OVL_006A_036C` | 0359h | `scribe any scrolls` |
| `OVL_006F_0482` | 0476h | `CHEAD` |
| `OVL_006F_0482` | 047Ch | `CBODY` |
| `OVL_0077_0D70` | 0D20h | `Must be unreadied` |
| `OVL_0077_0D70` | 0D32h | ` was going to scribe from that scroll` |
| `OVL_0077_0D70` | 0D58h | `is it Okay to lose it? ` |
| `OVL_0077_1A8A` | 1A77h | `uses an item` |
| `OVL_0077_1A8A` | 1A84h | `Item:` |
| `OVL_007D_0C9A` | 0C6Ah | `Stop Resting? ` |
| `OVL_007D_0C9A` | 0C79h | `The Party is rudely interrupted!` |
| `OVL_0086_1F41` | 1F35h | `is stronger` |
| `OVL_009E_0AE7` | 0ABBh | `starts to cough` |
| `OVL_009E_0AE7` | 0ACBh | `chokes and gags from nausea` |

## Checks

`check_dos16_handlers.py ROW` passes for all twenty, with every instruction reached by cases that run to the end.

### Single-change mutants of thirteen routines

Each of 2,233 changes to the C of the other thirteen routines with an identity argument was made alone and run through the row's checker: every constant plus one, every condition inverted, every simple statement removed.

| Result | Mutants |
|---|---|
| The checker reports a difference | 1,993 |
| The changed C never ends: its loop comes back to an identical state | 30 |
| The changed C does not compile | 51 |
| Not noticed | 159 |

SHA-256 of the result file: `199611d670da94294963119ed9f18820e9db849880c755015f7f05e6d3d85c7a`. Review then found that a change in `OVL_0038_0233`, line 164, had a wrong reason here: DI no longer points to the record there. A new case makes the checker notice it. The runs found gaps in the cases of `OVL_0020_0B14`, `OVL_0020_12E8`, `OVL_006F_1262`, `OVL_0077_0D70` and `OVL_03C6_0996`: values just beside a limit, and a list node at offset 0. A case with a note closes each; the changes that had gone unnoticed were then run again on the cases of that time. The full sweep was not run again after the case for `OVL_0038_0233`.

The 30 are in the loops of `OVL_0020_12E8`, `OVL_006F_0482`, `OVL_006F_1262`, `OVL_03C6_0996`. A probe at the head of each loop compares the registers and the 1 MiB of RAM with those of an earlier pass, and starts afresh at every outside call. In every one of them a pass had exactly the state of an earlier one, with no outside call between. The C keeps no other state from one pass to the next.

The 159, by line of the C file (131 lines; on 28 of them both the constant and the statement went unnoticed). The statements stay in the C because the original has them. "Use" in the reasons means that the value can be observed: it reaches memory, an outside call, a branch or the return.

| Routine | Line of the C file | Why the checker cannot tell |
|---|---|---|
| `OVL_0020_0B14` | 41 | The register already holds this value |
| `OVL_0020_12E8` | 51, 136, 170, 198, 281, 283 | The register already holds this value |
| `OVL_0020_12E8` | 59, 63, 95, 109, 114, 158, 206, 210, 214 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0020_12E8` | 61, 69, 74, 84, 208, 212 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0020_12E8` | 75 | AL already holds the low three bits of this byte, and the next line keeps only those. It would matter only if the write to the frame byte just before had changed the record byte itself, that is, if the record lay over the frame |
| `OVL_0020_12E8` | 140 | AH is 0 already, and FLAGS are set again before use |
| `OVL_0020_1527` | 82, 144, 147, 150, 153 | AX is 0 already, and FLAGS are already those of a zero result |
| `OVL_0020_1527` | 143, 146, 149, 152 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0038_0233` | 44, 47, 66, 89, 95, 166 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0038_0233` | 46, 148, 165 | The variable already holds this value. It would matter only if a write since the first read had changed it |
| `OVL_0038_0233` | 49, 68, 78, 175, 179 | The register already holds this value |
| `OVL_0038_0233` | 50, 54, 69, 73, 79 | AH already holds what `CBW` would put there |
| `OVL_0038_0233` | 58, 142, 156, 159 | AH is 0 already, and FLAGS are set again before use |
| `OVL_0038_0233` | 70, 80, 122, 136, 140, 147, 168, 176, 180 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_006A_036C` | 59 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_006A_036C` | 79 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_006F_0482` | 80, 144, 145, 147 | The register already holds this value |
| `OVL_006F_0482` | 84, 146, 167, 170, 175, 180, 185, 188 | AH is 0 already, and FLAGS are set again before use |
| `OVL_006F_0482` | 121 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_006F_0482` | 143 | The variable already holds this value. It would matter only if a write since the first read had changed it |
| `OVL_006F_0482` | 179 | The shift by 4 that follows drops the four low bits, the only ones that differ; FLAGS are set again before use |
| `OVL_006F_1262` | 68, 100 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_006F_1262` | 74, 92 | AH is 0 already, and FLAGS are set again before use |
| `OVL_006F_1262` | 179 | The register already holds this value |
| `OVL_006F_1262` | 183 | Every branch of `dispatch_index` sets AL again before it is used |
| `OVL_0077_0D70` | 52, 58 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0086_1F41` | 44, 81, 91 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0086_1F41` | 74 | AH is 0 already, and FLAGS are set again before use |
| `OVL_0086_1F41` | 85 | The register already holds this value |
| `OVL_009E_0AE7` | 64, 65 | The number is the size of the array; a sixth element is never read |
| `OVL_009E_0F06` | 66, 68, 72 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_03B4_0000` | 40, 102 | AH is 0 already, and FLAGS are set again before use |
| `OVL_03B4_0000` | 47, 49, 53, 64, 72, 78 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_03B4_0000` | 48 | With 3 instead of 2, the value 2 is not replaced; the replacement would be 2 |
| `OVL_03B4_0000` | 62, 66, 70, 76 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_03B4_0000` | 65 | With 3 instead of 2, the value 2 takes the first branch, which stores its low byte, 2; the other branch stores 2 as well |
| `OVL_03B4_0000` | 71, 77 | The variable already holds this value. It would matter only if a write since the first read had changed it |
| `OVL_03C6_0996` | 51, 54 | Only the low byte of the sum is stored, and it does not depend on AH; FLAGS are set again before use |
| `OVL_03C6_0996` | 60, 119 | The register already holds this value |
| `OVL_03C6_0996` | 73 | AL is set again two lines below, before anything uses it |
| `OVL_03C6_0996` | 94, 148, 153, 158 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_03C6_0996` | 110 | `OR AL,AL` keeps AL, the test reads AL itself, and FLAGS are set again before use |
| `OVL_03C6_0996` | 118 | AH is 0 already, and FLAGS are set again before use |
| `OVL_03C6_0996` | 152 | If the byte was replaced since the first read, it is now 31h; neither value is negative |
| `OVL_03C6_0996` | 154, 164 | With 1 instead of 0, the value 0 is replaced by 0 |
| `OVL_03C6_0996` | 198 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |

### Single-change mutants of the five rewritten routines

`OVL_001C_31B4`, `OVL_002F_0880`, `OVL_0038_1CAD`, `OVL_0077_1A8A` and `OVL_007D_0C9A` were rewritten last. The same check on that C: 1,055 changes.

| Result | Mutants |
|---|---|
| The checker reports a difference | 876 |
| The changed C never ends: its loop comes back to an identical state | 19 |
| The changed C does not compile | 106 |
| Not noticed | 54 |

SHA-256 of the result file: `9ca46dfcd09b48b7cd8a30a5661dd0986a9b68405bf3d66cb504d3f71b8bad3b`. The run found a gap in the cases of `OVL_0038_1CAD`: no list node had a byte of exactly 1 at +34h. A case with a note closes it; the changes to that routine that had gone unnoticed were then run again on that case, and three of them are now noticed.

Review found three repeated reads that a write in between can change, when a pointer of the caller leads to the routine's own data. Each has a case with a note now, and leaving the read out is noticed: `OVL_002F_0880` line 164 (the pointer argument is `DS:6814`), `OVL_0077_1A8A` line 156 (the item pointer leads 3Ch below its own argument slot) and `OVL_007D_0C9A` line 215 (the limit word is at `DS:49FC`). The changes were run again on these cases only. The cases show what the instructions do; they do not claim that the game ever has such pointers.

`OVL_007D_0C9A` tests its four counters twice in a row: in the loop and again at the start of `run_tick` (line 145). The original does it once. Nothing is written between the two, so the second test cannot change the result.

The 54, by line of the C file (42 lines; on 12 of them both the constant and the statement went unnoticed):

| Routine | Line of the C file | Why the checker cannot tell |
|---|---|---|
| `OVL_001C_31B4` | 35, 41, 48, 54, 67, 105, 131, 139 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_001C_31B4` | 52, 56 | Reload of a pointer that is still in ES:DI. The only writes since then go to `DS:49FA` and `DS:49F3`, not to the pointer at `DS:49D2` |
| `OVL_001C_31B4` | 58 | On the way to the call both this and the comparison on line 54 found equal values, which leaves the same FLAGS; otherwise FLAGS are set again before use |
| `OVL_001C_31B4` | 148 | The variable already holds this value; nothing is written since the first read |
| `OVL_002F_0880` | 60 | AX already holds this value |
| `OVL_002F_0880` | 78, 88, 151, 155 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_002F_0880` | 80 | Reload of a pointer that is still in ES:DI; nothing is written since then |
| `OVL_002F_0880` | 140 | Reload of a pointer that is still in ES:DI. The only write since then is one push; it would matter only if one of the two pushed bytes were one of the four bytes of the pointer at `DS:6716`. No case has such a stack |
| `OVL_002F_0880` | 165 | If the byte is 0, the comparison on line 151 left the same FLAGS; if not, FLAGS are set again on line 168. That also holds when line 161 has written 1 to the byte |
| `OVL_0038_1CAD` | 121 | AX already holds this value |
| `OVL_0038_1CAD` | 132 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0038_1CAD` | 135 | The number is the size of the array; a fourth element is never read |
| `OVL_0038_1CAD` | 137 | Reload of a pointer that is still in ES:DI; nothing is written since then |
| `OVL_0077_1A8A` | 141 | If the byte is 0, AL was 0 and the `OR` on line 131 left the same FLAGS; if not, FLAGS are set again before use. The FLAGS are those of the checker's model: a processor may leave AF undefined after `OR`. |
| `OVL_0077_1A8A` | 145, 149, 154, 195 | Reload of a pointer that is still in ES:DI; nothing is written since then |
| `OVL_0077_1A8A` | 200 | Reload of a pointer that is still in ES:DI. The only write since then goes to `DS:6DBF`; it would matter only if that byte were part of the argument slot at `[BP+0Ah]`. No case has such a stack |
| `OVL_0077_1A8A` | 147, 193, 197, 208, 214, 245 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0077_1A8A` | 218 | If the byte is 0, the comparison on line 214 found equal values and left the same FLAGS; if not, FLAGS are set again before use |
| `OVL_007D_0C9A` | 83 | AX already holds this value |
| `OVL_007D_0C9A` | 133 | The number is the size of the array; a fifth element is never read |
| `OVL_007D_0C9A` | 208, 216 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_007D_0C9A` | 214 | Reload of a pointer that is still in ES:DI. The only write since then goes to `DS:49FB`, not to the pointer at `DS:49D6` |

## Rows with C but without an argument

- `OVL_005E_26B0` has C in the same change, at zero credit. It reads `DS:6E36`, `DS:4A1E`, `DS:2620` and `DS:262C`, calls sound and picture routines, and compares a byte at +2Eh behind a pointer argument. No merged document defines a game state that it uses.
- `OVL_005E_2C3D` has C in the same change, at zero credit. It reads the bytes +2 and +3 behind the pointer `DS:6716` and clears byte +4 there. [OVL_03C6_02D5_CPU.md](OVL_03C6_02D5_CPU.md) uses +2 and +3 as the origin of two coordinate differences; no merged document says what +4 is, and this is not enough for an argument.

## Limits

- `OVL_0038_0233` and `OVL_0086_1F41` enter `+0E52` of unit 0x9E, through `00B0:0052`, with SP 20h and 26h below their own entry SP. The limit of `+0E52` for the entry SPs 000Eh, 000Fh, FFFEh and FFFFh is therefore one of `OVL_0038_0233` for 002Eh, 002Fh, 001Eh and 001Fh, and of `OVL_0086_1F41` for 0034h, 0035h, 0024h and 0025h. [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md) asks for this window; it was not run. The game's own stack does not reach it ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md), "Reachability").
- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
