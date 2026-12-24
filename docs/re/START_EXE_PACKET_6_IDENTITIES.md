# Fourteen routines of START.EXE: identity arguments and checks

Six routines have an identity argument under the two-factor standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP accepted these six on 2026-12-24. For the other eight nothing documented was found; the VP approved them by name as rows without a game identity. Each row stands or falls on its own. The C was reviewed in PR #2364. Strict credit was approved by the VP on 2026-12-24, for the eight as rows of [credited_without_identity.csv](credited_without_identity.csv).

START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`. It is packed; spans are offsets in the segment of the unpacked image, and "Image" is the linear offset there.

## Bodies

| Function | Span | Image | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `RES_00BA_08EF` | [08EFh,0973h) | 0148Fh | 132 | 55 | `c4d1ffe64d255ff80f1f812284a6145df3b56815fdf4a4aadff777798e32cb0d` |
| `RES_00BA_10AD` | [10ADh,10E6h) | 01C4Dh | 57 | 25 | `54151f35bb97161a1e6c039d2cd5ca1afc5b13d4946362ac6d48d3f8a29f214d` |
| `RES_00BA_1892` | [1892h,19DEh) | 02432h | 332 | 131 | `d97b7d068f7b803307cf32204168adca549be5d00561f0465ce349607af6283e` |
| `RES_00BA_19DE` | [19DEh,1A29h) | 0257Eh | 75 | 44 | `1697db35ab7d0832bf7389aa12508349129ff87a2d593b81a174a858f8bd4979` |
| `RES_00BA_234A` | [234Ah,23B7h) | 02EEAh | 109 | 47 | `ebcdc334f8e00ef796d557c5b8fdd2d362c63dff39edb75c3894803945b7378b` |
| `RES_00BA_27D9` | [27D9h,28F2h) | 03379h | 281 | 130 | `49a9f1f5878be7a80a6840d98a589e500580cdde6e1a7f2795f96fe465d6d241` |
| `RES_00BA_2B88` | [2B88h,2C19h) | 03728h | 145 | 71 | `c0e97e3e2c9114ecf99c0211306cfbc77e48932d937ac12960d410fef556d7d5` |
| `RES_00BA_2C48` | [2C48h,2E03h) | 037E8h | 443 | 161 | `a61ad09ff4a24409825b0532eea137fbadf0609abfc9e26b069e236e26572a88` |
| `RES_03F1_02E8` | [02E8h,0367h) | 041F8h | 127 | 61 | `71dfae69a38bb9aadad319291d7218cd65523ba14162fb45e5e699ca2d6816d1` |
| `RES_0464_007B` | [007Bh,00CFh) | 046BBh | 84 | 37 | `d16625eb920138f29792a8d6587b923b03737a7d832585b9c0567492fbdce5d7` |
| `RES_0709_0C3F` | [0C3Fh,0CABh) | 07CCFh | 108 | 48 | `a8e33767ba204b74a7c909cb85a7580ddbbaa36d60dfafb5fb3425d8c16412ed` |
| `RES_0802_0212` | [0212h,025Dh) | 08232h | 75 | 32 | `d176bc96821e75cbb4a8fa2c6060081c39a2bccdf05ad7d895c0f46b131dab0c` |
| `RES_0802_0425` | [0425h,050Fh) | 08445h | 234 | 91 | `28c69009d8bd4218b1eb50754c3f32a6f36ef40d3927d630fc8481d10b99e5a3` |
| `RES_0899_0122` | [0122h,013Ch) | 08AB2h | 26 | 12 | `8bfb18849645ba7730d87c9e98e689c8ea91cec91e36ea0182829f1f65324cc6` |

## Factor 1: reached from game code

A far site is a far call whose operand is the segment and offset of the routine, in the code of an overlay unit of GAME.OVR. Where [resident_callable_ledger.csv](resident_callable_ledger.csv) lists the routine, its number of overlay sites is the same.

| Function | Call sites |
|---|---|
| `RES_00BA_08EF` | 1 far: `OVL_0077_0608` +0656h. Near: `RES_00BA_0767` +0875h; `RES_00BA_09E3` +0A8Fh |
| `RES_00BA_10AD` | 1 far: `OVL_0077_004A` +03E6h |
| `RES_00BA_1892` | 8 far: `OVL_005E_26B0` +2739h, +2757h, +2784h, +27EFh, +2806h; `OVL_005E_3558` +356Bh, +36E2h, +3729h |
| `RES_00BA_19DE` | 10 far: `OVL_0038_1CAD` +1CEDh (strict credit); `OVL_0038_1E77` +1F2Ch (strict credit); `OVL_0038_2C1C` +2C96h (strict credit); `OVL_005E_26B0` +27A1h, +27C1h; `OVL_0086_0C20` +0D91h; `OVL_0086_1658` +16EEh; `OVL_0086_28BC` +294Bh; `OVL_0086_295B` +2964h; `OVL_0086_30D9` +31B1h |
| `RES_00BA_234A` | 3 far: `OVL_0038_12FB` +1336h; `OVL_0038_14EB` +1526h (strict credit); `OVL_0086_106B` +109Fh (strict credit) |
| `RES_00BA_27D9` | 28 far: `OVL_001C_0C74` +0DD4h; `OVL_001C_179B` +18EFh (strict credit); `OVL_001C_2DD3` +2DF5h (strict credit); `OVL_001C_2E10` +2E4Fh (strict credit); `OVL_001C_32F8` +3378h; `OVL_001E_09D7` +0C29h; `OVL_001E_0D09` +0D14h, +0F02h, +0F13h; `OVL_0020_0C06` +0D17h; `OVL_0020_0D38` +0DA0h, +0E1Dh; `OVL_0020_0ECD` +0EDEh; `OVL_0023_053E` +054Ah, +0768h, +0779h; `OVL_006A_04A1` +0565h; `OVL_006A_090A` +0AB0h; `OVL_006A_0B5B` +0E2Eh; `OVL_006A_0FBC` +13C8h; `OVL_006A_1C59` +1CF3h; `OVL_006A_1E6F` +1E96h (strict credit); `OVL_0075_02A4` +0340h, +06AAh; `OVL_0077_0AB3` +0D15h; `OVL_0077_1734` +1747h; `OVL_0077_2156` +216Ah; `OVL_0086_0A91` +0AE2h (strict credit) |
| `RES_00BA_2B88` | 6 far: `OVL_002F_031A` +03CFh, +041Bh; `OVL_0033_1E31` +1F42h (strict credit); `OVL_0038_30A5` +30F6h (strict credit); `OVL_005E_2414` +2491h (strict credit); `OVL_0077_1A8A` +1B19h (strict credit) |
| `RES_00BA_2C48` | 4 far: `OVL_001C_2B33` +2B75h (strict credit); `OVL_0077_1734` +1763h; `OVL_0077_2156` +2187h; `OVL_0086_0A91` +0AFEh (strict credit) |
| `RES_03F1_02E8` | 27 far: `OVL_0017_0206` +022Dh, +0253h; `OVL_0019_00FD` +013Ah; `OVL_001C_0001` +002Fh, +0061h (strict credit); `OVL_001C_0856` +08A2h (strict credit); `OVL_001C_2775` +2A3Ch; `OVL_001C_31B4` +3287h (strict credit); `OVL_001E_09D7` +0A98h, +0ABEh, +0B20h; `OVL_0020_0916` +0944h; `OVL_0020_0B14` +0B3Fh (strict credit); `OVL_0020_12E8` +1401h (strict credit); `OVL_0020_1527` +15E5h (strict credit); `OVL_0023_0030` +0167h; `OVL_006A_0FBC` +1366h; `OVL_006C_0161` +01A9h; `OVL_006C_382D` +3855h; `OVL_0077_0EF8` +1218h; `OVL_0077_299C` +2AA0h (strict credit); `OVL_007F_0CEB` +0D14h; `OVL_0086_008A` +0173h; `OVL_03B6_0207` +022Eh, +0254h, +027Ah; `OVL_03B9_04F9` +053Bh (strict credit) |
| `RES_0464_007B` | Near: `RES_0464_02A5` (strict credit), `RES_0464_1E5C` and `RES_0464_2632` |
| `RES_0709_0C3F` | 11 far: `OVL_0017_0000` +0006h, +0025h; `OVL_0017_0627` +06FDh, +07E5h; `OVL_0075_0006` +0010h, +0093h; `OVL_03B0_03BD` +0432h, +043Dh, +04F0h, +0525h, +0540h |
| `RES_0802_0212` | Far site at image 0435Ah in `RES_IMAGE_04354`, the initialization of unit 042B, which the main code of START.EXE calls |
| `RES_0802_0425` | 5 far: `OVL_006F_069E` +07D1h; `OVL_006F_0AEC` +0B29h; `OVL_006F_1602` +196Fh, +1A4Ah; `OVL_006F_1D58` +2178h |
| `RES_0899_0122` | 4 far: `OVL_0033_19F5` +1C1Bh; `OVL_0033_1E31` +1EE1h, +1EEAh, +1EF3h (strict credit) |

`RES_00BA_08EF` has no caller with strict credit. That its argument is a character record is shown at a call: `RES_00BA_0767` starts with the party head `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) at +07C3h, pushes that pointer for the call at +0875h, and goes on to the next record by `C+104h` at +08BDh.
`RES_00BA_234A` is called by `OVL_0086_106B` (strict credit) with the target pointer, segment word `DS:6C97` pushed at +1097h and offset word `DS:6C95` at +109Bh ([U86_CURE_LIGHT_WOUNDS_106B_CPU.md](U86_CURE_LIGHT_WOUNDS_106B_CPU.md)).

## Factor 2: operates on documented game state

"C" is a character record.

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `RES_00BA_08EF` | Shows how far a character byte is from 3Ch | C is what the pointer at `[BP+0Ah]` points to. Passes a frame address and the difference between C+111h and 3Ch, without its sign, to `00BA:1037` (`C+111h` is a party-strength input in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)). If C+111h is above 3Ch, puts "-" before the text. Passes the bytes at `[BP+8]` and `[BP+6]`, 0Ah and the text to `0709:0626`. [RESIDENT_FIELD_08EF.md](RESIDENT_FIELD_08EF.md) describes the same routine | +08FCh..+0910h; +0922h..+0952h; +0957h..+0968h |
| `RES_00BA_1892` | Copies one picture into a bitmap object | Already accepted: [NEAR_ONLY_GAME_SEGMENT_IDENTITY.md](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md), second table "Entries". T is the bitmap object behind `DS:6E36`, the target. Reads its size word at +11h; if the display byte `DS:4A1E` is 1, shifts a second copy of the size right by 2. The source is the object whose pointer lies at `DS:5E5A` + 8 * byte `[BP+0Ch]` + 4 * byte `[BP+0Ah]`. If the byte at `[BP+6]` is 0, copies two blocks with `0AF8:1685` (source, target, count): from +17h of the source to T+17h, and from the block behind the source pointer +13h to the block behind T+13h; the second size counts for the second block. In T the place of each block is the byte at `[BP+8]` times the size of that block. If the byte at `[BP+6]` is not 0, first makes a temporary object with `0464:248E`, passes the source and it to `0464:15C7`, copies the two blocks out of the temporary object into the same places of T, and passes the address of its pointer to `0464:2595` | +1898h..+18B7h; +18BAh..+18C0h; +195Ch..+19D3h; +18C3h..+1955h |
| `RES_00BA_234A` | "is fully healed" or "is partially healed" | C is what the pointer at `[BP+6]` points to. Compares `C+11Bh` with `C+32h` ([CHARACTER_FIELD_032.md](CHARACTER_FIELD_032.md)). Equal: takes "is fully healed", otherwise "is partially healed". Passes the pointer, the text, 0Ah and 1 to `00BA:16EC`. If the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is not 5, passes the pointer to the active character, `DS:5D92/5D94` ([NEAR_ONLY_GAME_SEGMENT_IDENTITY.md](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md), row `27D9`), to `00BA:0767` | +2350h..+235Fh; +2361h..+2384h; +2389h..+239Bh; +239Eh..+23AEh |
| `RES_00BA_27D9` | Draws the screen for the game mode | Already accepted: [NEAR_ONLY_GAME_SEGMENT_IDENTITY.md](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md), which cites this routine by its branches on the mode byte `DS:49F3`. Mode 0: passes 1, 1, 26h, 16h, 0, 0Fh and an empty text to `03F1:02E8`. Mode 1: passes 1 to `00BA:272A`, the bytes `DS:49FD` and `DS:49FE` to `03D0:003E` and 3, 3, 1 to `03D0:0039`. Mode 2: passes 1 to `00BA:272A`, "PIC", 1Dh, 0 and the address `DS:6ABE` to `03D0:002A`, the pointer `DS:5D92/5D94` to `00BA:0767`, and calls `00BA:290B`. Modes 4 and 3: pass 1 and 0 to `00BA:272A`, call `03CA:0025`, then the same two calls. Mode 6: as mode 2 with 1 for 1Dh and without `00BA:290B`. Any other value: nothing | +27DFh..+2807h; +280Fh..+2830h; +2838h..+286Fh; +2874h..+28B3h; +28B8h..+28EBh |
| `RES_00BA_2B88` | Draws frames and passes the map origins on | Calls `03E0:002A`. Passes 1, 1, 15h, 15h, 0, 0 and then 17h, 1, 26h, 15h, 0, 0, each with an empty text, to `03F1:02E8`, and 0, 17h, 27h, 18h to `03F1:0137`. Reads the bytes +2 and +3 behind the pointer `DS:6716`, which are the two origins ([U3C6_REBUILD_03A0.md](U3C6_REBUILD_03A0.md), strict credit), extends each with its sign to a word, adds 3 to the word and passes the two words with FFh and 8 to `03E0:0052` | +2B8Eh; +2B93h..+2BDAh; +2BDFh..+2BEBh; +2BF0h..+2C10h |
| `RES_00BA_2C48` | Lets the player step through the party, "Select" | P is the pointer that lies behind the pointer at `[BP+6]`. The last key starts as 20h. Repeats as long as `0AF8:0DC0` returns ZF = 1 for it, that is, as long as it is not in the set at `00BA:2C1F`: passes P to `00BA:0767`; sets a byte to 1 if the mode byte `DS:49F3` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) is 2 or 6, else to 0; passes the caller's text with " " added, "Select", with " Exit" added if the byte at `[BP+0Ah]` is not 0, the constants 0Dh, 0Ah, 0Fh and 1, the byte set from the mode, and the address of an output byte in the frame, `[BP-2Bh]`, to `03C5:002A`, which returns a key. If the call also set that byte: on 4Fh, takes the next pointer `C+104h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of the record at P, or the party head `DS:5D96/5D98` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) if that is null; on 47h, goes from the head along `C+104h` to the record before P, or to the last one if P is the head. If the output byte is 0 and the key is 45h or 0, takes null. Stores the result as the new P | +2C83h..+2C93h; +2C96h..+2CA1h; +2CA4h..+2CB8h; +2CBCh..+2D0Ah; +2D0Dh..+2D26h; +2D2Dh..+2D52h; +2D5Bh..+2DD2h; +2DD6h..+2DE7h; +2DEAh..+2DFAh |

## Without a game identity, by name

| Function | Looked for, not found |
|---|---|
| `RES_00BA_10AD` | Works only on its arguments and a text on the stack. No DS address and no record |
| `RES_00BA_19DE` | Passes constants and its byte argument to `RES_00BA_1892` four times. No state of its own |
| `RES_03F1_02E8` | [RES_03F1_02E8_IDENTITY.md](RES_03F1_02E8_IDENTITY.md) examined its call sites: no argument holds a game object, and the body has no DS operand |
| `RES_0464_007B` | Returns one nibble of its argument: copies eight bytes and picks the nibble by the index byte, high one first. Indexes above 0Fh are not checked and read past the copy. No DS operand. [NEAR_ONLY_GAME_SEGMENT_IDENTITY.md](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md) has it as BLOCKED, which means open, not refused: `RES_0464_1E5C` and `RES_0464_2632` call it too. If these two are cleared, it can get an argument |
| `RES_0709_0C3F` | Combines the four words that `0A32:00A2` stores into one 32-bit value. No game state |
| `RES_0802_0212` | Its only DS address is `DS:8608`, the Pascal `Output` file ([DECLARED_BOUNDARY_0AF8_00E2.md](DECLARED_BOUNDARY_0AF8_00E2.md)). It loads "game.ovr" and "Please insert overlay disk." |
| `RES_0802_0425` | Reads ten bytes from `DS:0D1A` on ([RESIDENT_STRING_0425.md](RESIDENT_STRING_0425.md)). They are a constant table: the initialized data of START.EXE holds the ten bytes whose SHA-256 [SLOT_A_NATIVE_0425_TABLE_INPUT.md](SLOT_A_NATIVE_0425_TABLE_INPUT.md) gives for the running game |
| `RES_0899_0122` | Two calls and one byte on the stack. No DS operand and no argument |

### Texts

Pascal strings in the code segment of the routine.

| Function | Text offset | Text |
|---|---|---|
| `RES_00BA_08EF` | 08EDh | `-` |
| `RES_00BA_234A` | 2326h | `is fully healed` |
| `RES_00BA_234A` | 2336h | `is partially healed` |
| `RES_00BA_27D9` | 27D4h | empty |
| `RES_00BA_27D9` | 27D5h | `PIC` |
| `RES_00BA_2B88` | 2B87h | empty |
| `RES_00BA_2C48` | 2C19h | ` Exit` |
| `RES_00BA_2C48` | 2C3Fh | ` ` |
| `RES_00BA_2C48` | 2C41h | `Select` |
| `RES_0802_0212` | 01EDh | `game.ovr` |
| `RES_0802_0212` | 01F6h | `Please insert overlay disk.` |

The set at `00BA:2C1F` that `RES_00BA_2C48` tests its key against is a Pascal set of 32 bytes, not a text. It holds 0Dh, 1Bh, "E" and "S".

## Checks

`check_dos16_handlers.py ROW` passes for all fourteen, with every instruction reached by cases that run to the end.

### Single-change mutants

Each of 1,071 changes to the C was made alone and run through the row's checker: every constant plus one, every condition inverted, every simple statement removed.

| Result | Mutants |
|---|---|
| The checker reports a difference | 963 |
| The changed C never ends: its loop comes back to an identical state | 25 |
| Stopped by the limit of 300 seconds of CPU time; no difference was shown | 4 |
| The changed C does not compile | 47 |
| Not noticed | 32 |

An unchanged copy of each of the other thirteen routines went through the same run and passed. The run of `RES_00BA_2C48` had no such copy; its unchanged C passes the same checker on the final cases (69 cases).

SHA-256 of the result files: `65984788fb8d2c36a5d15d22af6b96fdac14774cf575278b17edd0b25ddcbcce` (thirteen routines), `df74b0f9ede36f7b255e1f7d0a1800dd0f358744b9b4ba42f0472709cbf27c97` (`RES_00BA_2C48`, first run) and `340123fdcad62e93e6e7ad76fe5672a81f2868eca39f0e67610e0aa4baf91a34` (`RES_00BA_2C48`, second run of the 47 changes that the first did not notice or stopped at its limit). Between the two runs three cases were added, with a party list of five. Of the 22 changes the first run did not notice, the second noticed 2 and stopped 4 at the limit. One more, a next-pointer offset plus one in line 105, is noticed by a case added after the second run, with the next pointer 0000:00FFh. It counts as noticed.

An earlier run of `RES_0802_0425` had tested nothing: its C had an unused parameter, so no changed copy compiled. The parameter is gone.

The 25 that never end are in the list walks of `RES_00BA_2C48`. A probe at the head of each loop compares the registers and the 1 MiB of RAM with those of an earlier pass, and starts afresh at every outside call.

The 32 that are not noticed, by line of the C file. The statements stay in the C because the original has them.

| Routine | Line of the C file | Why the checker cannot tell |
|---|---|---|
| `RES_00BA_1892` | 148, 154 | The register already holds this value |
| `RES_00BA_1892` | 152 | The branch tests the value itself, and FLAGS are set again before use |
| `RES_00BA_234A` | 56 | Reload of a pointer that is still in ES:DI. No write since the last load goes to the stored pointer, so the reload gives the same value |
| `RES_00BA_2C48` | 86, 120, 137, 160, 166, 246 | The branch tests the value itself, and FLAGS are set again before use |
| `RES_00BA_2C48` | 89 | The branch tests the value itself; for two equal words the comparison just before has left the same FLAGS |
| `RES_00BA_2C48` | 94, 95, 143 | The register already holds this value |
| `RES_00BA_2C48` | 109, 156 | Reload of a pointer that is still in ES:DI. No write since the last load goes to the stored pointer, so the reload gives the same value |
| `RES_0464_007B` | 46 | `load_packed_byte` sets AL again before use |
| `RES_0464_007B` | 47 | The branch tests the value itself; AL and FLAGS are set again before use |
| `RES_0464_007B` | 54 | The changed bit is the lowest one; the shift right by 4 drops it, and FLAGS are set again before use |
| `RES_0464_007B` | 55 | AH is 0 already, and FLAGS are set again before use |
| `RES_0464_007B` | 61 | The register already holds this value |
| `RES_0709_0C3F` | 69, 70 | The register already holds this value |
| `RES_0802_0212` | 39 | The branch tests the value itself, and FLAGS are set again before use |
| `RES_0802_0425` | 125 | AL already holds the byte. The store in between goes to `[BP-100h]` + n with n from 0 to FFh, which never is `[BP-101h]` |
| `RES_0802_0425` | 126 | If the two bytes are equal, the `XOR` of AH in `counter_to_di` left the same FLAGS; if not, FLAGS are set again before use. The FLAGS are those of the checker's model: a processor may leave AF undefined after `XOR` |

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
