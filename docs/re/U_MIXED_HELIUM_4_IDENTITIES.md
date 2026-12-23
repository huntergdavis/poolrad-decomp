# Twenty routines in seven overlay units: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP accepted eighteen on 2026-12-23, on the version with SHA-256 `76e480250dc831162f21c28f7d38ece545adaaff4d24b792ce6c73bf6e1d4e56`, `OVL_001C_2AC1` because it already was a verified identity; afterwards the row of `OVL_0086_11DD` became more exact. `OVL_007D_0925` and `OVL_03B0_10D1` were added after a review; the VP accepted both the same day, on the version with SHA-256 `593213353b03806b8d2d18c26b6a0ea8eb688784f807d956a55e759977996c72`. The strict credit of the twenty rests on the checker, `tests/recovered/check_dos16_handlers.py`, which runs the original instructions; the twelve other routines listed at the end have no credit. Each row stands or falls on its own. Five rows of unit 0x1C, all but `OVL_001C_2DD3`, already are verified identities.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001C_0951` | [0951h,0992h) | 1697h | 65 | 26 | `6b903fd5ca5b3680cdf3624ed8cf74916b6f4bcf861af46c7e3198a94704d79d` |
| `OVL_001C_0994` | [0994h,0A09h) | 16DAh | 117 | 49 | `cf8bd60da6a03799c2143ea2d71eb99dcf3a9ad994b31c2a5db01a771fb42ac9` |
| `OVL_001C_25CB` | [25CBh,266Ah) | 3311h | 159 | 66 | `30ed48ef60deea8ce7fd0b892738545b34677d461eceb13e9a31e1b7794b5734` |
| `OVL_001C_2AC1` | [2AC1h,2AEBh) | 3807h | 42 | 18 | `94a44f80f35c4b673eee1a45fe0869e383400087e6659a952b223c3df6d43420` |
| `OVL_001C_2B33` | [2B33h,2B7Eh) | 3879h | 75 | 36 | `b373a049e2df103b77382331370aefb2a5378b0f9d66b947333c16298e646083` |
| `OVL_001C_2DD3` | [2DD3h,2E10h) | 3B19h | 61 | 22 | `2097c463a248c594fa9d715b4c46d24335343fb630be7c9106df9a9369ae147e` |
| `OVL_002F_0D45` | [0D45h,0DFEh) | A54Ch | 185 | 67 | `d58e284b38da59930867c50b53d6f630100dda8b791e2fc9619e833526629a51` |
| `OVL_002F_0FFF` | [0FFFh,10AFh) | A806h | 176 | 57 | `2a5a0f24651e4a25b5b9bd4a16f14bc9a40eef7959e7763b44e6f2ad577b3d4e` |
| `OVL_0038_0A65` | [0A65h,0B11h) | F6C0h | 172 | 54 | `6e01f0bd068676f7cce373b86d65d381ae966a4049d86637537bfc9827f48886` |
| `OVL_0038_1399` | [1399h,1452h) | FFF4h | 185 | 72 | `5da4af9ab0211795d009df4e81fac0eaa104db6cf4d1d6028998aea3927900c6` |
| `OVL_0038_2730` | [2730h,27D9h) | 1138Bh | 169 | 61 | `4fa5b62c39592ed0c42bdd7b11c9207783a62a170354af5a0ac3991752e3c83f` |
| `OVL_005E_1085` | [1085h,1130h) | 13880h | 171 | 56 | `d5d1e1e689d6ffd63e932dacf1753d0147ccf582b08bc5497073811fdbc242cb` |
| `OVL_005E_39D2` | [39D2h,3A86h) | 161CDh | 180 | 61 | `eef9095f9aaf08d09f21d843c71b598aff0449547c7ca7f73c8db37ba9c7ec4e` |
| `OVL_007D_0925` | [0925h,09DBh) | 246F1h | 182 | 68 | `44f62c0693464251f040c5b74169421776d3e7f12acbec712ec99492ecee48c4` |
| `OVL_0086_0F4F` | [0F4Fh,1004h) | 27F67h | 181 | 75 | `ee81c597545beebfc583e4aa88c67782dde51837b89b6d597eb2a2ecb1fc14be` |
| `OVL_0086_11DD` | [11DDh,1299h) | 281F5h | 188 | 79 | `92a6bf621b30bbf73e5a3b14b25f3e59c687171aa348c3c8178d850f800bd9a7` |
| `OVL_0086_12A5` | [12A5h,135Dh) | 282BDh | 184 | 73 | `a3e3f481e850497829ac4813a2c6c2e16545518a06dee59f56f4db49b9de7f59` |
| `OVL_0086_185B` | [185Bh,1904h) | 28873h | 169 | 73 | `b003845742d81545739b3eab305c226c9f8962ec95c40f46bab2f17954860dba` |
| `OVL_0086_2540` | [2540h,25F3h) | 29558h | 179 | 63 | `f982243ed572f52d0de4f711fceb8194712a6bdd55b85ba0dce848b265b6dd69` |
| `OVL_03B0_10D1` | [10D1h,1140h) | 2D9A0h | 111 | 52 | `ab3b63bfda8e2cc1c3d5e7ae1f2a7804ed3ae6089700e2c90fbf1813379d4db5` |

## Factor 1: reached from game code

### Stored in a handler table by a credited installer

`OVL_0086_3413` stores the spell handlers ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)); spell ID = (cell - 6B84h) / 4. `OVL_0038_31A2` stores the effect handlers ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md)). Both have strict credit. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | Cell | Spell ID | Stub | Entry |
|---|---|---|---|---|---|
| `OVL_0038_0A65` | +331Eh | `DS:68A0h` | none | `0041:00A2` | 26 |
| `OVL_0038_1399` | +347Dh | `DS:690Ch` | none | `0041:010B` | 47 |
| `OVL_0038_2730` | +3692h | `DS:69B4h` | none | `0041:01BF` | 83 |
| `OVL_005E_39D2` | +354Dh | `DS:694Ch` | none | `0068:008E` | 22 |
| `OVL_0086_11DD` | +34AFh | `DS:6BACh` | 10 | `0096:007F` | 19 |
| `OVL_0086_12A5` | +34C9h | `DS:6BB4h` | 12 | `0096:0084` | 20 |
| `OVL_0086_185B` | +357Fh | `DS:6BECh` | 26 | `0096:00B6` | 30 |
| `OVL_0086_2540` | +365Ch | `DS:6C30h` | 43 | `0096:004D` | 9 |

### Called directly

Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_001C_0951` | near, `OVL_001C_2F2D` +2FC8h | `game_verified` |
| `OVL_001C_0994` | near, `OVL_001C_2F2D` +2FD3h | `game_verified` |
| `OVL_001C_25CB` | near, `OVL_001C_2F2D` +30CFh | `game_verified` |
| `OVL_001C_2AC1` | near, `OVL_001C_2F2D` +311Ch | `game_verified` |
| `OVL_001C_2B33` | near, `OVL_001C_2F2D` +3144h | `game_verified` |
| `OVL_001C_2DD3` | near, `OVL_001C_2E10` +2E6Ch; near, `OVL_001C_32F8` +33E7h | strict credit; `game_evidenced` |
| `OVL_002F_0D45` | near, `OVL_002F_09DF` +0C06h | `game_evidenced` |
| `OVL_002F_0FFF` | near, `OVL_002F_0880` +0917h; near, `OVL_002F_0E45` +0EC9h, +0FC6h | `game_evidenced`; `game_evidenced` |
| `OVL_005E_1085` | far (stub `0068:0048`), `OVL_0031_0B3C` +0CC3h, +0E22h; far (stub `0068:0048`), `OVL_0038_1E77` +1EC2h; near, `OVL_005E_08B2` +0A81h; near, `OVL_005E_2DFA` +3083h; near, `OVL_005E_3558` +3641h; near, `OVL_005E_37E4` +3844h, +3933h | `game_evidenced`; strict credit; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced` |
| `OVL_007D_0925` | near, `OVL_007D_0B0A` +0B77h; near, `OVL_007D_0BB2` +0C2Dh | strict credit; strict credit |
| `OVL_0086_0F4F` | near, `OVL_0086_100F` +102Fh; near, `OVL_0086_1040` +1064h | strict credit; `game_evidenced` |
| `OVL_03B0_10D1` | far (stub `03C5:0039`), `OVL_001E_0013` +0060h; far (stub `03C5:0039`), `OVL_001E_00BF` +0157h; far (stub `03C5:0039`), `OVL_002F_0880` +099Eh; far (stub `03C5:0039`), `OVL_002F_09DF` +0C2Ah; far (stub `03C5:0039`), `OVL_005E_2998` +29DDh; far (stub `03C5:0039`), `OVL_006A_090A` +0961h, +0A95h; far (stub `03C5:0039`), `OVL_006A_0B5B` +0BB2h, +0E13h; far (stub `03C5:0039`), `OVL_006A_18E5` +1926h, +1981h; far (stub `03C5:0039`), `OVL_006A_1E6F` +1F69h; far (stub `03C5:0039`), `OVL_006C_0161` +0481h; far (stub `03C5:0039`), `OVL_006C_056C` +1E1Ch; far (stub `03C5:0039`), `OVL_006C_1F37` +1F81h, +1FA6h; far (stub `03C5:0039`), `OVL_006C_29AE` +2E98h; far (stub `03C5:0039`), `OVL_006C_382D` +3F17h; far (stub `03C5:0039`), `OVL_0077_0D70` +0E36h; far (stub `03C5:0039`), `OVL_0077_0EF8` +13DFh; far (stub `03C5:0039`), `OVL_0077_1CEE` +1DDAh; far (stub `03C5:0039`), `OVL_0077_1F52` +1FC5h; far (stub `03C5:0039`), `OVL_007D_0C9A` +0D79h; far (stub `03C5:0039`), `OVL_0086_0C20` +0CB2h, +0D18h, +0EF8h | `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; strict credit; `game_evidenced`; `game_evidenced`; `game_evidenced`; strict credit; `game_evidenced`; `game_evidenced`; strict credit; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced` |

## Factor 2: operates on documented game state

"C" is a character record. `C+15h`, the charisma display input, `C+C8h` and `C+108h`, runtime pointers, `C+104h`, the next pointer, `C+10Eh`, `C+111h` and `C+11Bh` are in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv); `C+10Dh`, which decides whether `RES_00BA_23DB` counts the record, and the party head `DS:5D96/5D98` in [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md); the mode byte `DS:49F3` in [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md); the current spell ID `DS:681B` in [DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md); the target list `DS:6C95/6C97` and its count `DS:6C94`, which credited `OVL_0086_0A91` fills, in [U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md); the spell slots `C+17h` to `C+2Bh` in [RES_00BA_SPELL_SLOT_CLEAR_148B_CPU.md](RES_00BA_SPELL_SLOT_CLEAR_148B_CPU.md); the highlight index `DS:6B2B` and the script entry words `DS:49E7` and `DS:49E9` in [GAMEPLAY_PATH.md](GAMEPLAY_PATH.md); the script opcodes and the operand bytes `DS:7045+i` and `DS:7085+i` in [ECL_CONTRACTS.md](ECL_CONTRACTS.md). `DS:5D92/5D94` points to the active character. We found no merged meaning for `DS:4844`, `DS:4845`, `DS:557D`, `DS:681E`, `DS:681F`, `DS:6820`, `DS:6823` and the table at `DS:31FBh`, or for the record fields C+6Ch, C+9Fh, C+10Ch, C+112h, C+113h, C+114h, C+116h and C+118h. The rows name these only to say what the body does, and no row rests on them. The layout table verifies C+C8h and C+108h as pointers and leaves the meaning of what they point to unverified, so the rows that use them say what they read and write there, not what it means. `OVL_002F_0D45`, `OVL_0038_2730` and `OVL_005E_1085` rest on C+108h alone, as accepted rows of earlier packets do (for example `OVL_0038_070F` and `OVL_0038_18B5`). "Passes" means that the body pushes the value, or its address, for a call; nothing is claimed about what the called routine does.

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `OVL_001C_0951` | Script opcode 0Fh, INPUT NUMBER ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)) | Passes 2 to `002B:002A`. Passes the two bytes of operand 2, `DS:7085+2` and `DS:7045+2` ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)), to `002B:004D` and keeps the word it returns. Passes the address of a frame byte set to 0, and 0Ah, to `0709:0B66`. Passes both returned words to `002B:0052` | +0957h..+095Ah; +0963h..+0970h; +095Fh, +0973h..+0980h; +0983h..+0989h |
| `OVL_001C_0994` | Script opcode 10h, INPUT STRING ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)) | Passes 2 to `002B:002A`. Passes the two bytes of operand 2, `DS:7085+2` and `DS:7045+2` ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)), to `002B:004D` and keeps the word it returns. Calls `0709:09E3` with two frame addresses, 0Ah and 28h, and `0AF8:0B25` with a second buffer and FFh. If the first byte of that buffer is 0, calls `0AF8:0B25` again with the text of one space. Passes the kept word and the buffer to `002B:005C` | +099Bh..+099Eh; +09A7h..+09B4h; +09B7h..+09D7h; +09DCh..+09F2h; +09F7h..+0A00h |
| `OVL_001C_25CB` | Script opcode 2Ch, PARLAY ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)) | Passes 6 to `002B:002A`. For n from 0 to 4 passes n + 1 to `002B:0025` and keeps the byte it returns in a table of five in the frame. Loads "~HAUGHTY ~SLY ~NICE ~MEEK ~ABUSIVE" and calls `002B:0061`; the byte it returns selects one of the kept bytes. Passes the two bytes of operand 6, `DS:7085+6` and `DS:7045+6` ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)), to `002B:004D`, and the word it returns with the selected byte to `002B:0052` | +25D2h..+25D5h; +25DEh..+2603h; +2614h..+2638h, +264Bh..+2655h; +263Bh..+2648h; +2658h..+2661h |
| `OVL_001C_2AC1` | Script opcode 34h, ECL CLOCK ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)) | Passes 1 to `002B:002A`. Passes a frame byte that it has not set to `002B:0025`. Passes the byte that call returns, and 1, to `008C:0025`. The body itself reads no fixed DS address | +2AC7h..+2ACAh; +2ACFh..+2AD8h; +2ADBh..+2AE2h |
| `OVL_001C_2B33` | Script opcode 39h, WHO ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)) | Passes 1 to `002B:002A` and 1, 11h, 26h, 16h to `0709:0DD3`. Passes the address `DS:70C8`, the string buffer of operand 1 ([ECL_CONTRACTS.md](ECL_CONTRACTS.md)), with a frame buffer and FFh to `0AF8:0B25`. Passes the frame buffer, 0 and the address `DS:5D92`, where the pointer to the active character is stored, to `00BA:2C48` | +2B3Ah..+2B3Dh; +2B42h..+2B4Eh; +2B53h..+2B62h; +2B67h..+2B75h |
| `OVL_001C_2DD3` | Runs two of the script entries | Passes the script entry word `DS:49E7` to unit 0x1C `+3171`, the ECL run function; [GAMEPLAY_PATH.md](GAMEPLAY_PATH.md) defines both, and `DS:49E9` as the next entry word. Passes the address of a frame byte set to 0 to `0075:0025`. If the byte is then not 0, calls `00BA:27D9` and passes `DS:49E9` to `+3171`. On both paths calls `03CA:0025` and clears `DS:557D` | +2DDDh..+2DE2h; +2DD9h, +2DE5h..+2DEAh; +2DEFh..+2DFFh; +2E02h..+2E07h |
| `OVL_002F_0D45` | Stores a pointer behind `C+108h` | Takes C and a second pointer X. If `00BA:2E03` returns nonzero for C and `00BA:2E46` returns 0, loads "Not with that weapon" and calls `00BA:1693`. Otherwise passes C and X to `0068:0070`; if that returns nonzero, stores X at +0Ah/+0Ch behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) and passes C and X to `0068:0043`. If that returns nonzero, sets the byte behind its last argument to 1, else calls `0068:0057` and `0068:005C` | +0D4Bh..+0D7Dh; +0D7Fh..+0D92h; +0D94h..+0DA6h; +0DAAh..+0DC2h; +0DC8h..+0DF3h |
| `OVL_002F_0FFF` | Party walk that loads "is bandaged" | Walks the party list from `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) by `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). Looks for records where byte +13h behind the runtime pointer `C+108h` is 0, `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) is 0 and `C+10Ch` is 5, and returns 1 if there is one, else 0. When its byte argument is not 0, sets `C+10Ch` of the first such record to 4, clears byte +0Eh behind `C+108h`, loads "is bandaged", calls `00BA:16EC` and clears the argument | +1009h..+101Ch, +108Ah..+109Dh; +1021h..+1046h, +10A0h..+10A6h; +104Ah..+1086h |
| `OVL_0038_0A65` | Unit 0x38 effect handler | If byte +2 behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) is not 0, loads "is coughing" and calls `00BA:16EC`. Clears bytes +2 and +1 there and passes C to `00BA:0BB8`. Lowers `C+112h` by 2 if it is above 34h, otherwise sets it to 32h, and copies it to `C+111h`, an input of PARTYSTRENGTH ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). If C is the active character `DS:5D92/5D94`, passes it to `00BA:09E3` | +0A6Bh..+0A95h; +0A9Ah..+0ABAh; +0ABFh..+0AE9h; +0AEEh..+0B06h |
| `OVL_0038_1399` | Unit 0x38 effect handler | Returns at once if `DS:681F` is not 0. Loads "Rots..." and calls `00BA:16EC`. Lowers the charisma display input `C+15h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) by 2, but not below 3; a value below 3 becomes 3. If the high four bits of byte +3 behind the pointer at `[BP+8]` are above 1, lowers that byte by 10h and passes C, 39h, the byte and A8C0h to unit 0x38 `+001F`. Otherwise loads "Dies rots away" and calls unit 0x38 `+0058` | +139Fh..+13A6h; +13A9h..+13C4h; +13C9h..+13F2h; +13F7h..+1427h; +1430h..+1449h |
| `OVL_0038_2730` | Unit 0x38 effect handler | Takes a value from the record: 6 if `C+10Ch` is 4; 6 minus byte +0Eh behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) if `C+10Ch` is 5 and that byte is below 6; otherwise 0. If the value is not 0 and `00B0:008E` returns nonzero for C and the value, passes 1 and 4 to `00B0:0048`, passes C, 5Fh, the byte it returns plus 1, FFh and 1 to `00B0:0052`, clears byte +4 behind the pointer at `[BP+8]`, and passes C, 63h and that pointer to `00B0:002A` | +2736h..+2777h; +277Bh..+2792h; +2794h..+27B2h; +27B7h..+27CEh |
| `OVL_005E_1085` | Exchanges a pointer behind `C+108h` for one call | Takes C and a second pointer X. Returns 0 if X is null and 1 if X equals C. Otherwise clears `DS:681E` and passes 1 and X to `00B0:002F`. If `DS:681E` is still 0, saves the pointer at +0Ah/+0Ch behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), stores X there, passes 0 and C to `00B0:002F`, and puts the saved pointer back. Returns 1 if `DS:681E` is 0, else 0 | +108Fh..+10AEh; +10B0h..+10C8h; +10CAh..+1116h; +111Ah..+1127h |
| `OVL_005E_39D2` | Unit 0x5E handler in the same table | Goes on only if `DS:6823` is 2 and the record whose pointer is at +0Ah/+0Ch behind the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) has a nonzero byte +10Dh, the byte that decides whether `RES_00BA_23DB` counts it ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)). Then sets byte +4 behind `C+108h` to 2, `C+114h` and `C+116h` to 2, `C+118h` to 4 and `C+113h` to 0, loads "Rakes...", calls `00BA:16EC`, passes C and the pointer at +0Ah/+0Ch to unit 0x5E `+1884`, and passes C to `00BA:2637` | +39D8h..+39F6h; +39F9h..+3A24h; +3A2Ah..+3A45h; +3A4Ah..+3A7Dh |
| `OVL_007D_0925` | Works on the pending spell slots | Goes through the 21 spell slots `C+17h` to `C+2Bh` ([RES_00BA_SPELL_SLOT_CLEAR_148B_CPU.md](RES_00BA_SPELL_SLOT_CLEAR_148B_CPU.md)) of the record at `[BP+0Ah]` as long as a frame byte is 0, and looks at slots above 7Fh. If the byte behind the pointer at `[BP+6]` is not 0, it sets the frame byte from `DS:31FBh` + 10h * the low seven bits of the slot. If it is 0, it lowers the slot by 80h, calls unit 0x7D `+05F0`, loads "has memorized", passes the record, the text and the slot, read again, to `0096:0048`, and sets the byte behind `[BP+6]` to 1. Returns the frame byte | +092Bh..+0954h, +09C6h..+09C9h; +0956h..+097Bh; +0980h..+09C2h; +09CCh..+09D2h |
| `OVL_0086_0F4F` | Filters the target list | Goes through the target list from entry 1 to the count `DS:6C94` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)). Clears an entry if `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of its record differs from the byte argument at `[BP+0Ah]`. Also clears an entry where they are equal if the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) is 1, the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is 5 and `00BA:2433` returns a nonzero byte for the record and 1. Sets `DS:6820` to 1 before the loop, and after it passes the spell ID, four words with a zero low byte and its copy of the text argument to unit 0x86 `+08C3` | +0F68h..+0F82h, +0FDDh..+0FE3h; +0F85h..+0F99h, +0FC8h..+0FD9h; +0F9Bh..+0FC6h; +0FE5h..+0FFBh |
| `OVL_0086_11DD` | Handler of spell ID 10 | Reads the first target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)). If its byte `C+9Fh` or `C+6Ch` is above 1, loads "is unaffected" and calls `00BA:16EC`. Otherwise passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) to `00BA:26C2`, adds 80h times `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of the active character `DS:5D92`, taken as a signed byte, to the byte it returns, loads "is charmed", and passes the spell ID, that sum, words with 1, 0 and 0 in the low byte, and the text to unit 0x86 `+08C3`. Then passes the target and 0Bh to `00BA:2199` and, if that returns nonzero, calls `00B0:0025` | +11E3h..+1203h; +1205h..+1225h; +1227h..+1262h; +1265h..+1290h |
| `OVL_0086_12A5` | Handler of spell ID 12 | Sets `DS:4844` to 12h. Passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) to `00BA:26C2` and for a returned byte of 1 to 6 sets `DS:4845` to 0, 1, 33h, 4Ch, 5Bh or 64h; for any other it leaves `DS:4845` alone. Passes the first target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)), both bytes and a frame address to `00B0:007A`; if that returns nonzero, loads "is stronger" and calls `00BA:16EC`. Passes the spell ID to unit 0x86 `+07D6` and the target, 0Ch, the word it returns, the frame byte and 1 to `00B0:0052` | +12ABh; +12B0h..+12F4h; +12F9h..+1315h; +1317h..+1334h; +1339h..+1354h |
| `OVL_0086_185B` | Handler of spell ID 26 | Reads the first target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)). If its `C+10Ch` is 1, clears `DS:6C95/6C97` and returns. Passes the target and 37h to `00BA:2199` and returns if that gives 0. Sets `C+11Bh`, an input of PARTYSTRENGTH ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), to 1 if it is 0. Loads "is affected" and passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), words with FFh, 1, 0 and 0 in the low byte, and the text to unit 0x86 `+08C3`. Then calls `00B0:0025` with 4Eh and `00B0:0052` with 0Fh and 0Ah, both with the target | +1861h..+1881h; +1883h..+1898h; +189Ah..+18A8h; +18AEh..+18CEh; +18D1h..+18FBh |
| `OVL_0086_2540` | Handler of spell ID 43 | Passes the first target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) and 24h to `00B0:006B`. If that returns nonzero, loads "is un-cursed" and calls `00BA:1FEB`. Otherwise walks the list whose head is the runtime pointer at `C+C8h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of the target, by the pointer at +2Ah of each node, up to the first node with a nonzero byte +36h, and clears that byte; if there was one, loads "'s item is un-cursed" and calls `00BA:1FEB` | +2546h..+2558h; +255Ah..+2579h; +257Bh..+25C8h; +25CAh..+25EAh |
| `OVL_03B0_10D1` | Asks a Yes/No question | Passes the text at `[BP+0Ch]`, a frame buffer and 28h to `0AF8:0B25`. Sets the highlight index of the key input, `DS:6B2B` ([GAMEPLAY_PATH.md](GAMEPLAY_PATH.md)), to 2. Then loads "Yes No" and calls unit 0x3B0 `+03BD`, the key input that [GAMEPLAY_PATH.md](GAMEPLAY_PATH.md) section 2.4 describes for its main-menu caller, with both texts, its byte arguments at `[BP+0Ah]`, `[BP+8]` and `[BP+6]`, two words with a zero low byte and the address of a frame byte. Passes the byte it returns to `0AF8:0DC0` with the set at 10B1h, asks again while the zero flag comes back set, and returns the byte | +10D7h..+10E5h; +10EAh; +10EFh..+111Bh; +111Eh..+112Fh, +1131h..+1137h |

### Texts

Pascal strings in the code segment of the routine's unit. The body loads each offset.

| Function | Text offset | Text |
|---|---|---|
| `OVL_001C_0994` | 0992h | ` ` |
| `OVL_001C_25CB` | 25A8h | `~HAUGHTY ~SLY ~NICE ~MEEK ~ABUSIVE` |
| `OVL_002F_0D45` | 0D30h | `Not with that weapon` |
| `OVL_002F_0FFF` | 0FF3h | `is bandaged` |
| `OVL_0038_0A65` | 0A59h | `is coughing` |
| `OVL_0038_1399` | 1382h | `Rots...` |
| `OVL_0038_1399` | 138Ah | `Dies rots away` |
| `OVL_005E_39D2` | 39C9h | `Rakes...` |
| `OVL_007D_0925` | 0917h | `has memorized` |
| `OVL_0086_11DD` | 11C4h | `is unaffected` |
| `OVL_0086_11DD` | 11D2h | `is charmed` |
| `OVL_0086_12A5` | 1299h | `is stronger` |
| `OVL_0086_185B` | 184Fh | `is affected` |
| `OVL_0086_2540` | 251Eh | `is un-cursed` |
| `OVL_0086_2540` | 252Bh | `'s item is un-cursed` |
| `OVL_03B0_10D1` | 10AAh | `Yes No` |

## Checks

`check_dos16_handlers.py ROW` passes for all thirty-two, with every instruction reached.

### Single-change mutants

Each of 2,411 changes to the C of the thirty-two routines was made alone and run through the row's checker: every constant plus one, every condition inverted, every simple statement removed.

| Result | Mutants |
|---|---|
| The checker reports a difference | 2,237 |
| The changed C never ends: its loop comes back to an identical state | 26 |
| The changed C does not compile | 63 |
| Not noticed | 85 |

SHA-256 of the result file: `448e66cef407555063d720b564904606bae0a25a7de68af018c159f00b5fb1e6`. The runs found three gaps in the cases, two in `OVL_0086_0F4F` and one in `OVL_0086_28BC`; a case with a note closes each. A reviewer found the second one in `OVL_0086_0F4F` behind a wrong reason in this table. `OVL_0038_2730`, `OVL_006A_13F1`, `OVL_0086_0F4F` and `OVL_0086_12A5` have newer C than the first run; all their changes were run on the present C.

The 26 are in the loops of `OVL_002F_0FFF`, `OVL_007D_0925`, `OVL_0086_0F4F`, `OVL_0086_2540`. A probe at the head of each loop compares the registers and the 1 MiB of RAM with those of an earlier pass, and starts afresh at every outside call. In every one of them a pass had exactly the state of an earlier one, with no outside call between. The C keeps no other state from one pass to the next.

The 85, by line of the C file (69 lines; on 16 of them both the constant and the statement went unnoticed). The statements stay in the C because the original has them. "Use" in the reasons means that the value can be observed: it reaches memory, an outside call, a branch or the return.

| Routine | Line of the C file | Why the checker cannot tell |
|---|---|---|
| `OVL_001C_25CB` | 47 | If the byte is 4, the `XOR AH,AH` before it left the same FLAGS; otherwise FLAGS are set again before use |
| `OVL_001C_25CB` | 93 | The register already holds this value |
| `OVL_001C_25CB` | 94 | AH is 0 already, and the `XOR AH,AH` before it left the same FLAGS |
| `OVL_001C_2AC1` | 37 | The register already holds this value |
| `OVL_002F_0FFF` | 27, 105 | The register already holds this value |
| `OVL_002F_0FFF` | 36, 40, 44 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_002F_0FFF` | 42 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_002F_0FFF` | 51, 53 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0038_0A65` | 59, 80 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0038_0A65` | 69 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0038_0A65` | 71, 74, 82 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0038_12FB` | 40 | The register already holds this value |
| `OVL_0038_1399` | 50, 62 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0038_1399` | 51 | With 3 instead of 2, the value 3 becomes 0 instead of 1. Line 61 reads that byte, but both are below 3, so line 63 takes the same branch and line 65 stores 3 |
| `OVL_0038_1399` | 52, 55, 64, 75 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0038_1399` | 53 | The byte becomes 1 instead of 0, or stays 0, 1 or 2. Line 61 reads it, but every such value is below 3, so line 63 takes the same branch and line 65 stores 3 |
| `OVL_0038_1399` | 60, 81 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0038_1399` | 63 | With 4 instead of 3, the value 3 is replaced by 3 |
| `OVL_0038_2730` | 42, 47, 63 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0038_2730` | 44 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_005E_0C6A` | 50, 59, 130 | The register already holds this value |
| `OVL_005E_0C6A` | 52, 70 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_005E_0C6A` | 61 | Line 52 has just compared the same two bytes, and nothing has set FLAGS since; on equality the call at line 67 sees the same FLAGS. Otherwise FLAGS are set again before use |
| `OVL_005E_0C6A` | 60 | The variable already holds this byte; nothing was written since it was read |
| `OVL_005E_39D2` | 30, 33, 36 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_006A_13F1` | 80 | On a match the FLAGS are those that the comparison of the byte OTHER with 0 left; otherwise FLAGS are set again before use |
| `OVL_006A_13F1` | 87 | The register already holds this value |
| `OVL_007D_0925` | 128 | The register already holds this value |
| `OVL_007D_0925` | 33 | AH is 0 already, and FLAGS are set again before use |
| `OVL_007D_0925` | 85, 91 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0086_0F4F` | 109, 111, 113 | The register already holds this value |
| `OVL_0086_0F4F` | 42, 47, 50 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0086_0F4F` | 54 | `OR AL,AL` keeps AL, the test reads AL itself, and FLAGS are set again before use |
| `OVL_0086_0F4F` | 96 | The variable already holds this byte. It would matter only if a write in the loop had changed the byte |
| `OVL_0086_11DD` | 25 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0086_11DD` | 51, 69 | The register already holds this value |
| `OVL_0086_12A5` | 32 | The number is the size of the array; a seventh element is never read |
| `OVL_0086_185B` | 65 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0086_2540` | 43 | The register already holds this value |
| `OVL_0086_2540` | 55, 59 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0086_28BC` | 34, 42 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_03B0_10D1` | 77 | The register already holds this value |

## Rows with C but without an argument

Twelve more routines have C in the same change, at zero credit:

- **They pass the record on and never read it:** `OVL_0038_017F` ([OVL_0038_017F_STATIC_EVIDENCE.md](OVL_0038_017F_STATIC_EVIDENCE.md)), `OVL_0038_12FB` ([U38_HANDLER_12FB_CPU.md](U38_HANDLER_12FB_CPU.md)), `OVL_0038_1699` ([U38_ROLL_DISPATCH_1699.md](U38_ROLL_DISPATCH_1699.md)), `OVL_0038_16E6` ([U38_ROLL_DISPATCH_16E6.md](U38_ROLL_DISPATCH_16E6.md)), `OVL_0038_28BF` ([U38_HANDLER_28BF_CPU.md](U38_HANDLER_28BF_CPU.md)), `OVL_0038_2EDA` ([U38_HANDLER_2EDA_CPU.md](U38_HANDLER_2EDA_CPU.md)), `OVL_005E_0C6A`, `OVL_009E_1081` ([U9E_ENTRY_1081_SOURCE_GATE.md](U9E_ENTRY_1081_SOURCE_GATE.md)). Some also load a text, or read or change bytes behind the pointer at `[BP+8]`, which no merged document defines.
- **It reads a record field without a merged meaning:** `OVL_0038_2866` ([U38_HANDLER_2866_CPU.md](U38_HANDLER_2866_CPU.md)) reads C+32h ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md) suggests what it is, but as an inference that no row may rest on).
- **They use fixed DS addresses that this document cannot define from a merged document:** `OVL_0086_28BC` ([U86_MAP_TARGET_28BC_CPU.md](U86_MAP_TARGET_28BC_CPU.md)) reads the tables at `DS:2744` and `DS:65B9` and sets `DS:6819`; `OVL_0086_2F4D` ([U86_COORDINATE_EFFECT_2F4D_CPU.md](U86_COORDINATE_EFFECT_2F4D_CPU.md)) passes `DS:6DB9` and `DS:6DBA` on, which only its own document describes; `OVL_006A_13F1` works on a menu key, passes the address `DS:0531` and passes the active character on.

## Shared C and tests in this packet

- The C test's callee tables and expected numbers of outside calls gain the new rows.
- `OVL_0086_0F4F`, `OVL_006A_13F1` and `OVL_0086_12A5` were rewritten by the coordinator after a reviewer found them hard to read: named steps, tests of values instead of FLAGS, and comments. They pass the same cases as before.
- `OVL_0038_2730` compares its count without sign, as the original's `JBE` does. An earlier version compared it with sign. The count is always 0 to 6, so the two never differ.

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
