# Twenty-seven routines in eleven overlay units: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP accepted all twenty-seven on 2026-12-23, on the version with SHA-256 `430dc4113b188693a3d787bce493227d91d02fad46e23d80a3a2791038552910`; later reviews made the statements of nineteen rows more exact (`OVL_001C_03B4`, `OVL_001C_0856`, `OVL_001C_0F08`, `OVL_0038_18B5`, `OVL_0038_1A19`, `OVL_0038_1A4C`, `OVL_0038_2F57`, `OVL_005E_0123`, `OVL_0068_0818`, `OVL_006A_1E6F`, `OVL_006F_22D5`, `OVL_0077_299C`, `OVL_007D_0871`, `OVL_0086_13D8`, `OVL_0086_1439`, `OVL_0086_206F`, `OVL_0086_2BB7`, `OVL_0086_2EE5`, `OVL_03B4_016D`) and the paragraph on the character record, which now also cites a document for C+7Fh. No row, no caller and no documented state that a row rests on was removed or replaced. The strict credit of the twenty-seven rests on the checker, `tests/recovered/check_dos16_handlers.py`, which runs the original instructions; the eight other routines listed at the end have no credit. Each row stands or falls on its own.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001C_03B4` | [03B4h,044Bh) | 10FAh | 151 | 52 | `a7c263b02ce580669c4216dee83234a7e80c0da5aaa033f2543dc4e4ec70962c` |
| `OVL_001C_0856` | [0856h,0951h) | 159Ch | 251 | 91 | `51628c4f1c9879395122bd027bd60463b7ad58181b768d48be6f1b697ee17663` |
| `OVL_001C_0F08` | [0F08h,1085h) | 1C4Eh | 381 | 149 | `937fbfd3ae61653216beaff6084175a35be1b22c3f0c4158d5379463c7d12288` |
| `OVL_001C_2B7E` | [2B7Eh,2C03h) | 38C4h | 133 | 43 | `5b711971cd12bfbcd60d87f2ac6a6cb836292b4729229417fa73962d48efeca1` |
| `OVL_001C_2E10` | [2E10h,2E7Dh) | 3B56h | 109 | 40 | `839f9df6a713088c9889d3d9969424d858f757a7ab51e1d7e05f9a8f0bab100c` |
| `OVL_001E_0928` | [0928h,09B5h) | 4E9Fh | 141 | 46 | `fa09d46c72a29b082f29449372726758d9f1b4cd715c4c69bd8cd19c9c410ba3` |
| `OVL_0038_1168` | [1168h,11F9h) | FDC3h | 145 | 59 | `54bd66c5f8d3d495d5b87793566113472a5471908b4783b6cce79fbcfd7bdd0b` |
| `OVL_0038_18B5` | [18B5h,1928h) | 10510h | 115 | 45 | `1d451fd7d2299d1313dceff156a53f00040964f355870e67dc1c1c8fc42c7524` |
| `OVL_0038_1A19` | [1A19h,1A4Ch) | 10674h | 51 | 20 | `b6a4d6dd51c5ce55d7e7546b75a15cbbb3b82f8a2436c67fb522e451f908f3de` |
| `OVL_0038_1A4C` | [1A4Ch,1A7Fh) | 106A7h | 51 | 20 | `b1f1720911f57985b850a703d5fcf735f80cce37ace7655c4e3e0865d50faedc` |
| `OVL_0038_1AAA` | [1AAAh,1B91h) | 10705h | 231 | 94 | `7f0edda17913fe16133ea87f05e1f8d5181faab5193f6f03f754cb1950e07ca6` |
| `OVL_0038_1E77` | [1E77h,2002h) | 10AD2h | 395 | 144 | `eadd61aa6a5ca66f960f4bc52a0bb73c7b04bfcad0bc7186890b240c3fb10d30` |
| `OVL_0038_2F57` | [2F57h,30A5h) | 11BB2h | 334 | 124 | `170b709bfd126aacdf8975b67a6046e9eea320ccde923bce0e117582c90eb615` |
| `OVL_005E_0123` | [0123h,0191h) | 1291Eh | 110 | 36 | `adb2fe5a76a3a1ebad49a09614e60fc89080130eafab392b01bcfb2c70ba4f1e` |
| `OVL_0068_0818` | [0818h,097Ah) | 16EE3h | 354 | 144 | `ae61490d647b768a8ebd1036eefded80e6868aee6a1d29c5b2043672e6611456` |
| `OVL_006A_1E6F` | [1E6Fh,1FD9h) | 196A0h | 362 | 154 | `7dbde3d1fb76a60c2a4d4be2d0eac524908f9e82635996e831ad23dfb0d96d5b` |
| `OVL_006F_0010` | [0010h,0197h) | 1DFF6h | 391 | 147 | `3dd22f1389f59ad3481634a8cb455521b7aa619a991fe1fb8b32d71171d7cb36` |
| `OVL_006F_22D5` | [22D5h,23E0h) | 202BBh | 267 | 107 | `73493121c65dd753668b5009b3ba4bd6033e945cb6ad27bdfb0d6ff47cb1ca3b` |
| `OVL_0077_299C` | [299Ch,2B0Dh) | 239D6h | 369 | 164 | `04b04f1a72210df4e943e51139826ea6a1ab487b254dd717b7c20e9f4c361b99` |
| `OVL_007D_0871` | [0871h,0917h) | 2463Dh | 166 | 61 | `6589d27e9ba74fb829940c9dbd9caf7c21e5e3df1d243caeea51d1c38fdea346` |
| `OVL_0086_136E` | [136Eh,13CCh) | 28386h | 94 | 38 | `d59e2e2fd53ccc6e49f50007f32e9e1b8bd15172d3bfa56fb312c1c249788634` |
| `OVL_0086_13D8` | [13D8h,1438h) | 283F0h | 96 | 40 | `c963f38308859a71bb7a652ea2faf46979800380191b9cd2ab0f570b4c7e1466` |
| `OVL_0086_1439` | [1439h,148Dh) | 28451h | 84 | 41 | `fcf2cb554c56912f02effd1f55a3ccead0c91af6a242c9aeea75d9cb038e2fa3` |
| `OVL_0086_206F` | [206Fh,220Fh) | 29087h | 416 | 137 | `9d761aeb66a3db12151921ee212d2dbccf3e338c76df35f6b5077a2ece9b800d` |
| `OVL_0086_2BB7` | [2BB7h,2BFFh) | 29BCFh | 72 | 37 | `7381963ace78b63ed11b29176f8ded02fd0bcb8a7a34bf3fff86a2b9d1b9c8dd` |
| `OVL_0086_2EE5` | [2EE5h,2F4Dh) | 29EFDh | 104 | 46 | `1371e470df3671d5f2e8e0b63ef1d14071959ef5bc4576643de05e73d553b331` |
| `OVL_03B4_016D` | [016Dh,02A0h) | 2DCF4h | 307 | 114 | `c6bb0b220344d76f8924b0f96bcea506bb55dbdad753e2f945fa25bf782255e8` |

## Factor 1: reached from game code

### Stored in a handler table by a credited installer

`OVL_0086_3413` stores the spell handlers ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)); spell ID = (cell - 6B84h) / 4. `OVL_0038_31A2` stores the unit 0x38 effect handlers ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md)). Both have strict credit. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | Cell | Spell ID | Stub | Entry |
|---|---|---|---|---|---|
| `OVL_0038_1168` | +33D4h | `DS:68D8h` | none | `0041:00DE` | 38 |
| `OVL_0038_18B5` | +3574h | `DS:6958h` | none | `0041:0156` | 62 |
| `OVL_0038_1A19` | +359Bh | `DS:6964h` | none | `0041:0165` | 65 |
| `OVL_0038_1A4C` | +35A8h | `DS:6968h` | none | `0041:016A` | 66 |
| `OVL_0038_1AAA` | +35B5h | `DS:696Ch` | none | `0041:016F` | 67 |
| `OVL_0038_1E77` | +35DCh | `DS:6978h` | none | `0041:017E` | 70 |
| `OVL_0038_2F57` | +3832h | `DS:6A34h` | none | `0041:0250` | 112 |
| `OVL_0086_136E` | +34D6h | `DS:6BB8h` | 13 | `0096:0089` | 21 |
| `OVL_0086_13D8` | +34E3h | `DS:6BBCh` | 14 | `0096:008E` | 22 |
| `OVL_0086_1439` | +34F0h | `DS:6BC0h` | 15 | `0096:0093` | 23 |
| `OVL_0086_206F` | +3601h | `DS:6C14h` | 36 | `0096:00E3` | 39 |
| `OVL_0086_2BB7` | +36C4h | `DS:6C50h` | 51 | `0096:011A` | 50 |
| `OVL_0086_2EE5` | +372Ch | `DS:6C70h` | 59 | `0096:0133` | 55 |

### Called directly

Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_001C_03B4` | near, `OVL_001C_2F2D` +2FA7h | `game_verified` |
| `OVL_001C_0856` | near, `OVL_001C_2F2D` +2FBDh | `game_verified` |
| `OVL_001C_0F08` | near, `OVL_001C_2F2D` +3003h | `game_verified` |
| `OVL_001C_2B7E` | near, `OVL_001C_2F2D` +3130h | `game_verified` |
| `OVL_001C_2E10` | near, `OVL_001C_2F2D` +313Ah | `game_verified` |
| `OVL_001E_0928` | near, `OVL_001E_09D7` +0BEDh | `game_evidenced` |
| `OVL_005E_0123` | far (stub `0068:002A`), `OVL_0031_10D7` +1204h; near, `OVL_005E_0000` +010Eh; near, `OVL_005E_0C6A` +0C93h; near, `OVL_005E_2908` +294Eh | `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced` |
| `OVL_0068_0818` | near, `OVL_0068_0D6D` +1066h | `game_evidenced` |
| `OVL_006A_1E6F` | far (stub `0075:0025`), `OVL_001C_2DD3` +2DEAh | `game_evidenced` |
| `OVL_006F_0010` | far (stub `007C:0025`), `OVL_006C_306D` +308Ah; near, `OVL_006F_069E` +06C8h | `game_evidenced`; `game_evidenced` |
| `OVL_006F_22D5` | far (stub `007C:0057`), `OVL_001C_0BD1` +0C47h | strict credit |
| `OVL_0077_299C` | far (stub `0085:005C`), `OVL_005E_2414` +2453h; far (stub `0085:005C`), `OVL_006A_04A1` +04D6h; far (stub `0085:005C`), `OVL_006A_090A` +0937h, +09D9h, +0A6Fh; far (stub `0085:005C`), `OVL_006A_0B5B` +0B88h, +0BF1h, +0DEDh; far (stub `0085:005C`), `OVL_006C_29AE` +2F81h; near, `OVL_0077_0AB3` +0CCBh; near, `OVL_0077_1A8A` +1ACBh | strict credit; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced` |
| `OVL_007D_0871` | near, `OVL_007D_0C9A` +0DBFh | `game_evidenced` |
| `OVL_03B4_016D` | far (stub `03CA:0025`), `OVL_001C_0856` +092Fh; far (stub `03CA:0025`), `OVL_001C_2AA2` +2AB0h; far (stub `03CA:0025`), `OVL_001C_2CCF` +2D38h; far (stub `03CA:0025`), `OVL_001C_2DD3` +2E02h; far (stub `03CA:0025`), `OVL_001C_31B4` +32AFh; far (stub `03CA:0025`), `OVL_001C_32F8` +3382h, +3406h, +3492h; far (stub `03CA:0025`), `OVL_0025_054E` +0567h, +0594h | `game_verified`; `game_verified`; `game_verified`; `game_evidenced`; `game_evidenced`; `game_evidenced`; `game_evidenced` |

## Factor 2: operates on documented game state

"C" is a character record. C+00h, the name length, C+10h and C+16h, the strength display inputs, C+15h, the charisma display input, C+104h, the next pointer, C+7Fh and C+108h, runtime pointers, C+10Eh and C+11Bh are in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv), and C+10Eh also in [RESIDENT_CHARACTER_FIELD_ZERO.md](RESIDENT_CHARACTER_FIELD_ZERO.md); C+10Dh, which decides whether `RES_00BA_23DB` counts the record, and the party head `DS:5D96/5D98` in [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md); the saved-game windows behind the pointers `DS:49D2` (window 0) and `DS:49D6` (window 1), the party position and facing `DS:6AAD..6AAF`, the post-load selector `DS:49FA`, the initial ECL file byte `DS:5376` and the mode byte `DS:49F3` in [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md); the script position `DS:49ED` in [FUNCTION_LEDGER.md](FUNCTION_LEDGER.md); the window cursor `DS:5E24` and `DS:5E25` in [RES_0709_TEXT_06A7_CPU.md](RES_0709_TEXT_06A7_CPU.md); the current spell ID `DS:681B` in [DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md); the target list `DS:6C95/6C97` and its count `DS:6C94`, which credited `OVL_0086_0A91` fills, in [U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md). `DS:5D92/5D94` points to the active character. We found no merged meaning for the window words +186h, +188h, +1CCh, +1F6h, +1FAh, +1FCh, +344h, +580h, +582h, +5C2h and +6E4h, or for the record fields C+17h to C+2Bh, C+32h, C+6Bh, C+72h, C+73h, C+76h, C+84h, C+9Fh, C+10Ch, C+10Fh and C+11Ch. The rows name these only to say what the body does, and no row rests on them. The layout table verifies C+7Fh and C+108h as pointers and leaves the meaning of what they point to unverified, so the rows that use them say what they read and write there, not what it means. "Passes" means that the body pushes the value, or its address, for a call; nothing is claimed about what the called routine does.

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `OVL_001C_03B4` | Script opcode 0Ch | Passes the party position and facing `DS:6AAD..6AAF` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) to `002B:003E`. Stores the returned byte as a word at window 1 +582h and lowers it to the word at window 1 +580h if it is larger; both words belong to the saved game, which holds the whole of window 1 ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), and the body sets both. Then passes `DS:6F81`, `DS:6F82`, the low byte of window 1 +582h and the address `DS:84C8` to `002B:0048` | +03E9h..+0400h; +03D9h, +0405h..+0426h; +042Bh..+0442h |
| `OVL_001C_0856` | Script opcode 0Eh | With operand byte n: if window 0 +1CCh is 0 and n is not FFh, loads an empty text and calls `03F1:02E8`. If n is not FFh, sets `DS:84C9` and `DS:84E0` to 1; then, if the word at window 1 +5C2h is FFh, loads "PIC" and calls `03D0:002A` and `03D0:0025`, otherwise passes its low byte and n to `002B:0043`. If n is FFh: when `DS:49F9` is above 1 or the post-load selector `DS:49FA` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is 1, and `DS:84E0` or `DS:84E3` is not 0, calls `03CA:0025`, clears `DS:84E0` and `DS:84E3` and sets `DS:84E1` to 1; with or without that call clears `DS:84C8` and `DS:84C9` | +086Fh..+08A2h; +08A7h..+08B2h; +08B7h..+090Ch; +0913h..+093Eh; +0943h..+0948h |
| `OVL_001C_0F08` | Script opcode 15h | Decrements the script position `DS:49ED` ([FUNCTION_LEDGER.md](FUNCTION_LEDGER.md)). Sets the window cursor `DS:5E24` to 1 and `DS:5E25` to 11h ([RES_0709_TEXT_06A7_CPU.md](RES_0709_TEXT_06A7_CPU.md)). Walks the list whose head `03C5:003E` was given the address to store, passing each node with 28h and the address `DS:6FC8 + 100h * k`, k a byte that counts from 1, to `0AF8:0B25`, and clearing node byte +29h. Passes `DS:5E25 + 1` and the list to `002B:0066`, then calls `002B:0052`, `03C5:0043` and `0709:0DD3` | +0F5Ah; +0F88h..+0F8Dh; +0F1Eh, +0F6Dh..+0F84h, +0FAFh..+0FF9h; +1029h..+107Ch |
| `OVL_001C_2B7E` | Script opcode 36h | On the active character sets `C+84h` to half of the second operand byte, with bit 7 set, and `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) to 1 if the first operand byte is 18h, otherwise to 0. Then passes the active character to `00BA:0BB8` and `00BA:0767` | +2BA3h..+2BC4h; +2BC9h..+2BDFh; +2BE5h..+2BFAh |
| `OVL_001C_2E10` | Script opcode 38h | If `DS:4430` is not 0, copies `DS:4436/4438` to the active character pointer `DS:5D92/5D94` and clears `DS:4430`. Chooses by operand byte: 0 calls `0078:0025` and `00BA:27D9`; 8 calls `0082:0025`; 9 saves the script position `DS:49ED` ([FUNCTION_LEDGER.md](FUNCTION_LEDGER.md)), calls near +2DD3h, restores it and calls near +0001h | +2E16h..+2E2Bh; +2E43h..+2E5Fh; +2E61h..+2E76h |
| `OVL_001E_0928` | Stone to Flesh | Compares `C+10Ch` of the active character with 7; if it differs, loads "is not stoned." and calls near +0013h, whose result replaces the default answer 59h. On 59h loads "Stone to Flesh" and calls near +00BFh with 7D0h. If that returns 59h and `C+10Ch` is 7, sets `C+10Ch` to 0, `C+10Dh` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) to 1 and `C+11Bh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) to 1 | +0934h..+0959h; +095Dh..+097Ch; +0980h..+09ABh |
| `OVL_0038_1168` | Unit 0x38 effect handler | Passes C, 2Ch, byte +3 of the record at `[BP+8]` and 0Ah to near +001Fh. If the result is not 0: with `C+11Bh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) above 1, clears `DS:6819`, calls `00B0:007F`, and, if the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is not 5, passes the active character to `00BA:0767`; otherwise calls `00BA:2199` with 1Fh and, if that returns 0, `00B0:0052` with 1Fh | +116Eh..+1189h; +118Bh..+11BEh; +11C5h..+11EEh |
| `OVL_0038_18B5` | Unit 0x38 effect handler | Through the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) copies the pointer at +0Ah/+0Ch to `DS:6826/6828`. Passes that pointer to `03E0:006B`, and the result with C, 4Bh and CFh to `00B0:0052`. Calls `00B0:0052` again and then `00B0:0025`, both with the pointer in `DS:6826/6828`, read again, and 3Ah | +18B8h..+18CBh; +18CFh..+18EDh; +18F2h..+191Fh |
| `OVL_0038_1A19` | Unit 0x38 effect handler | Sets `DS:6819` to 9. Through the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) passes the pointer at +0Ah/+0Ch, the result of `00B0:004D` with 2 and 0Ah, and twice AX with AL 0 to `00B0:007F` | +1A1Ch; +1A21h..+1A43h |
| `OVL_0038_1A4C` | Unit 0x38 effect handler | Sets `DS:6819` to 10h. Through the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) passes the pointer at +0Ah/+0Ch, the result of `00B0:004D` with 1 and 4, and twice AX with AL 0 to `00B0:007F` | +1A4Fh; +1A54h..+1A76h |
| `OVL_0038_1AAA` | Unit 0x38 effect handler, "is paralyzed with fear" | Walks the party list from `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) by `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). For each record whose `C+10Dh` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) is not 0 and whose `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) equals the result of `00BA:23B7`, calls `00B0:0043` with 4 and chooses by signed byte `C+73h`: 0 to 3 loads "is paralyzed with fear" and calls `00B0:0084` with 34h; 4 or 5 loads "is weakened by fear" and calls `00B0:0084` with 2 | +1AB0h..+1AD1h, +1B75h..+1B88h; +1AD6h..+1AE9h; +1AEEh..+1B70h |
| `OVL_0038_1E77` | Unit 0x38 effect handler, "Gazes..." | Through the runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) copies the pointer at +0Ah/+0Ch to `DS:6826/6828`. Ends if `0068:0048`, or then `03DB:0039` with `DS:6716/6718`, returns 0. Loads "Gazes..." and calls `00BA:16EC`, `00BA:19DE` and `00BA:1A29`. Sets the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) to 0Ah. Passes the copied pointer, 0Bh, 80h times signed `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) plus 0Ch, the result of `00B0:0043` with 4 and FEh, and "is charmed" to `00B0:0084`. Calls `00BA:2199` with 0Bh and, if the result is not 0, `00B0:0025` with 0Bh | +1E7Dh..+1E90h; +1EB4h..+1F06h; +1F09h..+1F6Bh; +1F70h; +1F75h..+1FC5h; +1FCAh..+1FF7h |
| `OVL_0038_2F57` | Unit 0x38 effect handler, "is stronger" | If byte argument `[BP+6]` is not 0, compares `C+10h` with 12h and `C+16h` with 64h ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), then walks the list at `C+7Fh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) by node +5/+7: a node whose byte 0 is 26h goes to `00B0:0075`, and depending on those comparisons, on the two bytes stored for it and, if both comparisons hold, on its byte 0, read again, being below 80h, to `00B0:002A`; after one call of `00B0:002A` the walk steps on once and ends. If `[BP+6]` is 0, calls `00B0:007A` with 12h and 64h; on a result other than 0 loads "is stronger" and calls `00BA:16EC`, with the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) changed from 5 to 2 during the call; whatever the result, sets `DS:6821` to 1 and calls `00B0:0052` with 26h | +2F5Dh..+2F96h; +2F9Ah..+3010h; +3015h..+307Dh; +3082h..+309Ah |
| `OVL_005E_0123` | Value from C+11Ch, doubled | Reads `C+11Ch`; if `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) is 0, adds the word at window 1 +6E4h. A byte result below 1 or above 60h becomes 1. Stores twice the value in `DS:681A`, passes 12h and C to `00B0:002F` with `DS:681D` set to 1 during the call, and returns `DS:681A`. `C+11Ch` and the word at window 1 +6E4h have no documented meaning; the row rests on `C+10Eh` alone, which decides whether that word is added | +0129h..+0131h; +0134h..+014Dh; +0155h..+0161h; +0165h..+016Ch, +0150h, +016Fh..+0188h |
| `OVL_0068_0818` | Step on a tile map | Adds the bytes at `DS:2736` and `DS:273F`, indexed by the party facing `DS:6AAF` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), to window 0 +186h and +188h, keeps the low byte of each sum and limits it, as a signed byte, to 0..0Fh and 0..23h. Reads the byte at `DS:3648 + 2Ch * row + column`, with the byte of `DS:3C76` indexed by the post-load selector `DS:49FA` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) added to the column and the sum taken as a signed byte. The values 4Eh, 7Eh to 80h, 82h to 84h, A8h to ACh, AEh to B3h, BCh, DDh, DEh, E1h to E9h and F5h end the routine. On 66h to 6Ch or 72h with window 0 +344h equal to 0, loads "The river's stench drives you back." and calls `0709:0D68`; otherwise stores the new pair in window 0 +186h and +188h and calls `008C:0025` with 0Ch and 3 | +081Eh..+0861h; +0864h..+0888h; +088Ch..+08B7h; +08BBh..+08F7h; +08F9h..+0928h; +092Ah..+0971h |
| `OVL_006A_1E6F` | Camp menu | Saves the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) and sets it to 2, and clears `DS:6DD8`. Loads "The party makes camp...". Until the byte behind the pointer at `[BP+6]` is not 0 or `0AF8:0DC0` accepts the last key, loads "Camp: ", calls `03C5:002A` and, unless that call stored a value other than 0 for its last argument, chooses by the key: S loads "Quit TO DOS " and on answer Y calls `0899:0000`; V calls `0085:0039`; M, R and A call near +13F1h, +077Ah and +1C59h. At the end clears `DS:6DB5` and `DS:6DB7` and restores `DS:49F3` | +1E75h..+1E82h; +1EBAh; +1ED8h..+1FAFh; +1FB6h..+1FC1h |
| `OVL_006F_0010` | Reads names from a text file and marks those of party members | Appends "charlist.txt" to the text at `DS:537A` and passes it to `0802:02EB`. If the result is not 0, builds at `[BP+6]` a list of 2Eh-byte nodes linked at +2Ah and passes each node to `0AF8:08E1` with the file variable. For each node walks the party list from `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) by `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), passing record and node, both texts, to `0AF8:0C10`; if the walk stops on a match, puts "* " before the text of the node | +0017h..+0048h; +008Fh..+0113h; +0118h..+0151h; +0153h..+017Eh |
| `OVL_006F_22D5` | Prompt to save, exit and change the disk | Copies up to 28h characters of the text behind the pointer at `[BP+6]`, passes the copy to `0802:02EB` and ends unless the result is 0. Puts the initial ECL file byte `DS:5376` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), as a number, after "Save and exit  Insert disk #" and calls `03C5:002A`. On key S, if that call stored 0 for its last argument, subtracts the bytes at `DS:2736` and `DS:273F`, indexed by the party facing `DS:6AAF`, from the party position `DS:6AAD..6AAE` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)); a value below 0 becomes 0Fh, one above 0Fh becomes 0. Then calls `0802:095D`, near +1D58h and `0899:0000` | +22DCh..+22FBh; +2300h..+236Fh; +2372h..+23C7h; +23CCh..+23D5h |
| `OVL_0077_299C` | Heads and shows a spell list | Chooses by byte argument `[BP+10h]` one of "in Memory", "in Spell Book", "on Scroll", "on Scrolls", "to choose from", "to be memorized" and "to be scribed", or an empty text (+2A57h) for a value above 6. Stores the result of `0096:002A` through the pointer at `[BP+6]`; if it is 0, returns 0. If the word behind the pointer at `[BP+0Ah]` is negative, passes the active character to `00BA:1816`, reads the name length `C+00h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of the active character, adds 4, joins "Spells " and the chosen text into one string in the frame (`0AF8:0B0B`, `0AF8:0B98`), and passes the sum, 1, 0Ah and that string to `0709:0626`. Returns the result of `0096:0025` | +29A3h..+2A57h; +2A5Bh..+2A73h, +2B00h; +2A76h..+2AE8h; +2AEDh..+2B04h |
| `OVL_007D_0871` | Party walk when a counter reaches 120h, "The Whole Party Is Healed" | Increments the word `DS:6DD8` and ends if the new value, unsigned, is below 120h. Walks the party list from `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) by `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), passing each record with 1 and 0 to `00B0:0089`. Passes 0 to near +05F0h. Loads "The Whole Party Is Healed" and calls `0709:0626`; if any result was not 0, passes the active character to `00BA:0767`. Calls `0709:0DBE` and `00BA:17E3` and clears `DS:6DD8` | +0877h..+0883h; +088Ah..+08D1h; +08D4h..+08FFh; +0904h..+0910h |
| `OVL_0086_136E` | Reduce | Does nothing if the target count `DS:6C94` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) is 0. Passes the target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) with 4 and 0 to `00B0:0043`; if the result is 0, with 0Ch to `00B0:006B`; if that is not 0, loads "has been reduced" and calls `00BA:16EC` | +1374h..+1379h; +137Bh..+13A4h; +13A6h..+13C3h |
| `OVL_0086_13D8` | Friends | Adds the result of `00B0:0048` with 2 and 4 to `C+15h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of the target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) as a byte sum (modulo 256) and lowers that byte to 19h if it is larger, unsigned. Passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), the old value of `C+15h`, 1, 0, 0 and the string "is friendly" to near +08C3h | +13DEh..+140Bh; +1410h..+1431h |
| `OVL_0086_1439` | Magic Missile | Passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) to `00BA:26C2`; h is half of the result. Passes h and 4 to `00B0:004D`, and the spell ID, 0, 0, that result plus h, 8 and an empty string to near +08C3h | +143Fh..+1448h; +144Bh..+1486h |
| `OVL_0086_206F` | Spell ID 36, "is animated" | Sets `DS:6820` to 1, passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) to `00BA:26C2`, whose result limits the number of records changed, and clears the target count `DS:6C94` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)). Walks the party list from `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) by `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). For a record with `C+10Ch` = 6 and `C+9Fh` = 0 for which `03E0:007A` returns a value other than 0: passes the spell ID to `00BA:26C2` again and keeps, for `00B0:0084`, the low byte of that result plus 10h times the old `C+10Eh` of the record; copies `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) from the active character; sets `C+10Fh` to 1, `C+76h` to 2, `C+6Bh` to 0 and `C+72h` to 6; clears `C+17h` to `C+2Bh`; sets `C+84h` to B2h if it was above 7Fh, otherwise to B3h, and `C+9Fh` to 4; if the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is 5, clears the words +0Ah and +0Ch behind `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). If `00B0:008E` then returns a value other than 0, loads "is animated", calls `00B0:0084` and sets `C+10Ch` to 1 | +2075h..+2086h, +20A3h, +21A5h; +208Bh..+209Eh, +21F5h..+2208h; +20ACh..+20F0h; +20F5h..+2111h; +2114h..+2162h; +2164h..+2186h; +218Ch..+21A1h; +21A8h..+21EFh |
| `OVL_0086_2BB7` | Lightning Bolt | Passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) to `00BA:26C2` and its result with 6 to `00B0:0048`. Keeps that result at BP-1. Passes `DS:6DB9`, `DS:6DBA`, the kept byte, 4 and the address SS:BP-2 to near +28BCh, then 8, the kept byte (read again), 4 and 1 to near +295Bh | +2BBDh..+2BCFh; +2BD2h..+2BE7h; +2BEAh..+2BF8h |
| `OVL_0086_2EE5` | Spell ID 59, "is stronger" | Passes the target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) with 15h, 0 and the address of the frame byte BP-1 to `00B0:007A`; if the result is not 0, loads "is stronger" and calls `00BA:16EC`. Passes the current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) to near +07D6h, and the target, 26h, that result, the byte at BP-1 and 1 to `00B0:0052` | +2EEBh..+2F05h; +2F07h..+2F24h; +2F29h..+2F44h |
| `OVL_03B4_016D` | Chooses a view by the post-load selector | Takes the post-load selector `DS:49FA` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), or 1 if window 0 +1CCh is not 0. On 1: passes the party position `DS:6AAD..6AAE` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) to `03D5:0034` and stores the result in `DS:6AB1`; loads `DS:6A60` from `DS:0C26`, indexed by window 0 +1FCh if that result is above 7Fh, otherwise +1FAh; if `DS:84E5` is not 0, sets `DS:6A61`, `DS:6A62` and `DS:6A63` from near calls; passes the four bytes to `03D5:0025`; if window 0 +1F6h is not 0, clears `DS:6AAC`; passes `DS:6AAD`, `DS:6AAE` and the facing `DS:6AAF` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) to `03D5:0039`. On 2 to 4: adds the byte at `DS:[3C76h + selector]` to window 0 +186h, subtracts 2 from the sum, keeps the low byte and limits it, signed, to 0..27h; subtracts 2 from window 0 +188h, keeps the low byte and limits it, signed, to 0..1Fh; passes both to `03CD:0025` and calls near +0000h | +0173h..+0185h; +0189h..+01A0h; +01A3h..+01C9h; +01CCh..+01F4h; +01F7h..+0218h; +021Dh..+0229h; +0230h..+0299h |

### Texts

Pascal strings in the code segment of the routine's unit. The body loads each offset. Several spell handlers also load an empty string.

| Function | Text offset | Text |
|---|---|---|
| `OVL_001C_0856` | 0852h | `PIC` |
| `OVL_001E_0928` | 090Ah | `is not stoned.` |
| `OVL_001E_0928` | 0919h | `Stone to Flesh` |
| `OVL_0038_1AAA` | 1A7Fh | `is paralyzed with fear` |
| `OVL_0038_1AAA` | 1A96h | `is weakened by fear` |
| `OVL_0038_2F57` | 2F4Bh | `is stronger` |
| `OVL_0068_0818` | 07F4h | `The river's stench drives you back.` |
| `OVL_006A_1E6F` | 1E23h | `The party makes camp...` |
| `OVL_006A_1E6F` | 1E5Bh | `Camp: ` |
| `OVL_006A_1E6F` | 1E62h | `Quit TO DOS ` |
| `OVL_006F_0010` | 0000h | `charlist.txt` |
| `OVL_006F_0010` | 000Dh | `* ` |
| `OVL_006F_22D5` | 22B7h | `Save and exit  Insert disk #` |
| `OVL_0077_299C` | 2939h | `in Memory` |
| `OVL_0077_299C` | 2943h | `in Spell Book` |
| `OVL_0077_299C` | 2951h | `on Scroll` |
| `OVL_0077_299C` | 295Bh | `on Scrolls` |
| `OVL_0077_299C` | 2966h | `to choose from` |
| `OVL_0077_299C` | 2975h | `to be memorized` |
| `OVL_0077_299C` | 2985h | `to be scribed` |
| `OVL_0077_299C` | 2994h | `Spells ` |
| `OVL_007D_0871` | 0857h | `The Whole Party Is Healed` |
| `OVL_0086_136E` | 135Dh | `has been reduced` |
| `OVL_0086_13D8` | 13CCh | `is friendly` |
| `OVL_0086_206F` | 2063h | `is animated` |
| `OVL_0086_2EE5` | 2ED9h | `is stronger` |
| `OVL_0038_1E77` | 1E63h | `Gazes...` |
| `OVL_0038_1E77` | 1E6Ch | `is charmed` |

## Checks

`check_dos16_handlers.py ROW` passes for all twenty-seven, with every instruction reached.

### Single-change mutants

Each of 3,299 changes to the C of the twenty-seven routines was made alone and run through the row's checker: every constant plus one, every condition inverted, every simple statement removed.

| Result | Mutants |
|---|---|
| The checker reports a difference | 3,038 |
| The changed C never ends: its loop comes back to an identical state | 23 |
| The changed C does not compile | 76 |
| Not noticed | 162 |

SHA-256 of the result file: `885e5513d6ad6dfe515028e713e681f38de546b310e286276706651ea515bae1`. The first run left 177 unnoticed. Fifteen of those were gaps in the cases of `OVL_001C_0F08`, `OVL_0038_2F57`, `OVL_0068_0818`, `OVL_006F_22D5`, `OVL_007D_0871` and `OVL_03B4_016D`; ten cases with a note were added, no C was changed, and all unnoticed changes were run again.

The 23 are in the loops of `OVL_0038_2F57` and `OVL_0086_206F`. A probe at the head of each loop compares the registers and the 1 MiB of RAM with those of an earlier pass, and starts afresh at every outside call. The C variables in these loops are read again on each pass, so that is the whole state. In every one of them a pass had exactly the state of an earlier one, with no outside call between.

The 162, by line of the C file (129 lines; on 33 of them both the constant and the statement went unnoticed). The statements stay in the C because the original has them. "Use" in the reasons means that the value can be observed: it reaches memory, an outside call, a branch or the return. A value that only feeds another value which is itself never observed is not used in this sense.

| Routine | Line of the C file | Why the checker cannot tell |
|---|---|---|
| `OVL_001C_03B4` | 59, 75 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_001C_03B4` | 62, 66, 68 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_001C_03B4` | 67 | The register already holds this value |
| `OVL_001C_0856` | 34, 62, 111 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_001C_0856` | 94 | The register already holds this value |
| `OVL_001C_0856` | 103 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_001C_0F08` | 97 | `SHL DI,8` drops the high byte, and AX and FLAGS are set again before use |
| `OVL_001C_0F08` | 115 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_001C_0F08` | 135 | The register already holds this value |
| `OVL_001C_0F08` | 144 | AH and CF are 0 already, and `INC` sets the other FLAGS |
| `OVL_001C_2B7E` | 42, 53, 57, 60 | The register already holds this value |
| `OVL_001C_2B7E` | 70, 73 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_001C_2E10` | 47 | The register already holds this value |
| `OVL_001E_0928` | 76 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_001E_0928` | 78, 80 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0038_1AAA` | 71 | The register already holds this value |
| `OVL_0038_1E77` | 143 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0038_2F57` | 36 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0038_2F57` | 38, 43, 76, 86, 89 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0038_2F57` | 41 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0038_2F57` | 49 | The register already holds this value |
| `OVL_0038_2F57` | 61 | If the byte is 26h, the compare of 0 with 0 before it left the same FLAGS; otherwise FLAGS are set again before use |
| `OVL_0038_2F57` | 92 | If the byte is 0, the compare of 64h with 64h before it left the same FLAGS; otherwise FLAGS are set again before use |
| `OVL_0038_2F57` | 127 | `OR AL,AL` keeps AL, the branch tests AL itself, and FLAGS are set again before use |
| `OVL_005E_0123` | 27 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_005E_0123` | 29, 41, 45 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_005E_0123` | 31, 67 | The register already holds this value |
| `OVL_005E_0123` | 32 | Only the low byte of the sum is stored, and AH and FLAGS are set again before use |
| `OVL_005E_0123` | 42 | With 2 instead of 1, the value 1 is replaced by 1 |
| `OVL_0068_0818` | 19, 21, 23, 25, 29, 31, 39, 40, 78, 81, 85, 88 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0068_0818` | 51, 98 | Only the low byte of the sum is stored, and the high byte and FLAGS are set again before use |
| `OVL_0068_0818` | 52, 54, 57, 59, 72, 74 | These values only feed the high word of the sum, in DX. The low byte of AX is all that is stored, and DX, BX and FLAGS are set again before use |
| `OVL_0068_0818` | 79, 86 | With 1 instead of 0, the value 0 is replaced by 0 |
| `OVL_0068_0818` | 80 | The variable already holds this byte, unless the line before wrote 0. Then the old value was negative, and neither value is above 0Fh |
| `OVL_0068_0818` | 87 | The variable already holds this byte, unless the line before wrote 0. Then the old value was negative, and neither value is above 23h |
| `OVL_0068_0818` | 95 | AH is 0 already, and FLAGS are set again before use |
| `OVL_0068_0818` | 102 | The register already holds this value |
| `OVL_0068_0818` | 142 | AH is 0 already, and the byte in AL is 0 to 23h after the clamps. It would matter only if the write just before had changed that byte |
| `OVL_0068_0818` | 143 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_006A_1E6F` | 135 | The register already holds this value |
| `OVL_006A_1E6F` | 136 | If the byte is 53h, the compare of 0 with 0 before it left the same FLAGS; otherwise FLAGS are set again before use |
| `OVL_006F_0010` | 113 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_006F_0010` | 117, 129 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_006F_0010` | 118, 119, 130, 131 | The register already holds this value, written there just before. It would matter only if that write had changed the stored pointer itself |
| `OVL_006F_0010` | 155 | The register already holds this value |
| `OVL_006F_22D5` | 122, 126, 136 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_006F_22D5` | 125 | The variable already holds this byte, unless the line before wrote 0Fh. Then the old value was negative, and neither value is above 0Fh |
| `OVL_006F_22D5` | 131 | AH is 0 already, and FLAGS are set again before use |
| `OVL_006F_22D5` | 132 | The register already holds this value |
| `OVL_0077_299C` | 36 | AL is set again before use |
| `OVL_0077_299C` | 67 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0077_299C` | 135 | AL already holds this value: the byte stored at line 132, or the 0 that line 68 read back. It would matter only if the write at line 65 had changed the stored pointer itself |
| `OVL_007D_0871` | 44 | With 2 instead of 1, the loop condition is still true |
| `OVL_007D_0871` | 45 | The register already holds this value |
| `OVL_007D_0871` | 56 | `OR AL,AL` keeps AL, the branch tests AL itself, and FLAGS are set again before use |
| `OVL_0086_13D8` | 48 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0086_13D8` | 52 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0086_206F` | 34 | The register already holds this value |
| `OVL_0086_206F` | 46, 104, 112 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_0086_206F` | 48, 114, 117 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_0086_206F` | 50 | If the byte is 0, the compare of 6 with 6 before it left the same FLAGS; otherwise FLAGS are set again before use |
| `OVL_0086_206F` | 76 | Only the low byte of the sum is stored, and AH and FLAGS are set again before use |
| `OVL_0086_206F` | 86, 88, 90, 92, 121, 127 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_0086_206F` | 125 | Of these FLAGS only CF survives the `DEC` that follows. A compare with 5 and one with 6 give the same CF for every byte but 5, and for 5 an `XOR` sets FLAGS again |
| `OVL_0086_206F` | 142 | `OR AL,AL` keeps AL, the branch tests AL itself, and FLAGS are set again before use |
| `OVL_03B4_016D` | 27, 42, 114, 118, 128 | The branch tests the value itself, and FLAGS are set again before use |
| `OVL_03B4_016D` | 32 | AL already holds this byte, unless line 29 wrote 1; then AL is set again before use |
| `OVL_03B4_016D` | 96 | Only the byte 0 returns here, and 0 - 2 and 0 - 3 set the same FLAGS; for the others FLAGS are set again before use |
| `OVL_03B4_016D` | 103 | The register already holds this value |
| `OVL_03B4_016D` | 107 | AH is 0 already, and FLAGS are set again before use |
| `OVL_03B4_016D` | 115, 129 | With 1 instead of 0, the value 0 is replaced by 0 |
| `OVL_03B4_016D` | 117 | The variable already holds this byte, unless the line before wrote 0. Then the old value was negative, and neither value is above 27h |
| `OVL_03B4_016D` | 122 | Reload of a pointer that is still in ES:DI. It would matter only if a write since then had changed the stored pointer itself |
| `OVL_03B4_016D` | 140 | AH is 0 already, and the byte in AL is 0 to 1Fh after the clamps |

## Rows with C but without an argument

Eight more routines have C in the same change, at zero credit:

- **They only pass documented state on, or work on input and frame data:** `OVL_001E_0013` ([U1E_CURE_CONFIRM_0013_CPU.md](U1E_CURE_CONFIRM_0013_CPU.md)) and `OVL_001E_0249` ([U1E_CURE_BLINDNESS_0249_CPU.md](U1E_CURE_BLINDNESS_0249_CPU.md)) pass the active character on and work on locals and call results; `OVL_0025_1684` ([U25_ENTRY13_1684.md](U25_ENTRY13_1684.md)) works on menu input and strings in the frame and passes the active character on.
- **They use DS state or a record directly, but this document gives no definition of it from outside the routine's own document:** `OVL_0077_1734` ([U77_TRADE_1734_CPU.md](U77_TRADE_1734_CPU.md)) copies the pointer `DS:471A/471C`, tests the copy and writes it back; `OVL_0086_228A` ([U86_DISEASE_REMOVAL_228A_CPU.md](U86_DISEASE_REMOVAL_228A_CPU.md)) passes the target on and sets the byte `DS:681F` to 1 and later to 0; `OVL_03C6_1298` ([U3C6_1298_RECORD.md](U3C6_1298_RECORD.md)) writes the bytes +4 and +5 behind a pointer.
- **They only pass the target pointer on:** `OVL_0086_2E4D` and `OVL_0086_2FD0` push it for calls and never read the record. `OVL_0086_2E4D` also sets `DS:681F` to 1 and later to 0 on one path.

## Changes to shared C in this packet

- `dos16.h` gains `adc16`, add with carry, which `OVL_0068_0818` needs. The C test checks its result and flags against twenty fixed cases whose expected values come from Unicorn (`test_dos16_adc16.c`).
- `OVL_0086_1439` lost parameters that its body never used.
- The C test changes the answer of outside calls after 32 calls, because `OVL_0025_1684` and `OVL_006A_1E6F` wait for a key and would not end otherwise. No routine from an earlier packet makes more than 19 outside calls in that test, so none is affected: their call counts and numbers of checks are the same with and without the change.
- `OVL_0086_206F` reads its loop counter from the frame each time, as the original does. An earlier version kept it in a C variable. The two differ only when the record overlaps the frame. In a simulation of the loop over 66,564 placements near the frame, every placement that separates them makes the original loop forever, so no test case can show the difference.

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
- `OVL_0038_1A19` and `OVL_0038_1A4C` got their C in the previous packet ([U_MIXED_HELIUM_2_IDENTITIES.md](U_MIXED_HELIUM_2_IDENTITIES.md)).
