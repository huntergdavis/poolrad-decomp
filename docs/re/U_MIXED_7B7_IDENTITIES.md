# Packet 7b, part 7: evidence for 23 overlay routines

23 rows have proposed game identities under [the two-factor standard](REVIEW_LANE_HANDOFF.md); 0 are by address name only. This change gives no credit. Each row stands on its own.

The split follows the VP’s 2026-12-25 rulings on `PACKET-7B-IDENTITIES-2-5.md` and `identity-72/PROPOSAL.md` (`RULING-7B-IDENTITIES.md` and `RULING-IDENTITY-72.md`). The identity table states the ground for each row; it does not extend those rulings to any other row.

Synthetic cases run against GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` and START.EXE SHA-256 `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`. No supplied C body was edited. `OVL_005E_2C3D` was merged before this packet at zero credit in `7025ae820`; this packet changes only its cases. Its identity follows `RULING-PACKET-6-IDENTITIES.md`, as recorded in the identity-72 proposal.

The two Claude readers are separate sessions from the same model family. The owner’s second-Claude allowance is for Gemini-authored bodies. The table uses only reports that the reading ledger matches to the installed body, excluding readings of superseded C. Times are report file times.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
| --- | --- | --- | --- | --- | --- |
| `OVL_0017_0627` | [0627h,0809h) | 6FBh | 482 | 197 | `02adf3ddfc09a9cf558fe9735f53e78858bb4ec57471672d33be6082677f137d` |
| `OVL_001C_0450` | [0450h,0817h) | 1196h | 967 | 306 | `bf1903765b12e98cfc5749630f31e2bedcabc607346255cdfae6b641759716cd` |
| `OVL_001C_2775` | [2775h,2AA2h) | 34BBh | 813 | 296 | `17803589f5cff2f2a8d9dd7b38d608ae91648cd56b17103a6ecde039178b5f7b` |
| `OVL_001C_32F8` | [32F8h,3508h) | 403Eh | 528 | 164 | `a6f44cd9d3397ea0d96b03f45dfb82fa10c44071a9023a57d8e4979e2260ea79` |
| `OVL_0020_04C9` | [04C9h,083Ch) | 5A47h | 883 | 262 | `f963fa9c8acdaddf8bcae3399767be069c39af825df7a8e3d2f2a5ae230b2a0b` |
| `OVL_002F_031A` | [031Ah,05F9h) | 9B21h | 735 | 265 | `d0ffd0bdef67c0246ffcb5613be974bff682aa82dcd6985a9f97e1cdb96a2c5c` |
| `OVL_005E_0712` | [0712h,08B2h) | 12F0Dh | 416 | 150 | `0e4c47b71d7201fb022ce4b04081fabace2a62fa5f3851cab245bc6b4f2466b7` |
| `OVL_005E_08B2` | [08B2h,0C4Fh) | 130ADh | 925 | 331 | `41308f6a573e366f9d2541d08ebc403ffd9b5a3b7af1b84945a7df5a0d90089a` |
| `OVL_005E_1406` | [1406h,17F6h) | 13C01h | 1008 | 340 | `4d0a1fa91ee71fbc840153aa9737928bcca1479f222865d027dcf15c4e8c4235` |
| `OVL_005E_1E16` | [1E16h,20ADh) | 14611h | 663 | 230 | `1885c16f7d45c1ed2069f05efd1eb0751342108dc7f337e4c803e93d5be36b50` |
| `OVL_005E_2C3D` | [2C3Dh,2DA7h) | 15438h | 362 | 132 | `2e3305610d732ba384fe86df34de28385c4ee8aa4927d2566c6db65765936f79` |
| `OVL_0068_0294` | [0294h,04DFh) | 1695Fh | 587 | 247 | `8a2393e6e0632118ba5094510ee1d8aa5a0a3a2c84ef2eb1ad27a0f85844ef48` |
| `OVL_0068_0D6D` | [0D6Dh,10A7h) | 17438h | 826 | 350 | `a28055269b7373f984337022d88bfdea89993f8eb4a44ee69d6d8c23b2240c55` |
| `OVL_006C_42ED` | [42EDh,4454h) | 1DC6Ch | 359 | 127 | `c6e6d64b5bc9585934ecdd62ce2f7b5289a9401b74f4abc6d8c4fbd8dd7d3627` |
| `OVL_007F_0CEB` | [0CEBh,0F7Eh) | 25974h | 659 | 260 | `f2b17a80cfb0794d928164e140da866c3fe4c184a260939037f4782b42189dbd` |
| `OVL_03B0_03BD` | [03BDh,06FBh) | 2CC8Ch | 830 | 298 | `a57f673d31a3670482727d6d588c23b72d2881aa817e3f5e3243b228385bd703` |
| `OVL_03C6_0E11` | [0E11h,10A7h) | 3154Bh | 662 | 257 | `450a147caeed969c65989e055a0730da5b248d214bf3a4e2f77172e463c311be` |
| `OVL_0031_13CA` | [13CAh,1922h) | BF8Ah | 1368 | 449 | `611e5db3a69f2ace07d35edce6bd82d919b8ad4e9ad1e4bf0de64f1b8e002ab9` |
| `OVL_006F_069E` | [069Eh,0AC4h) | 1E684h | 1062 | 396 | `80968ff4b4bb1c02168aec5bb098e51a27008a3c68321a141e4d1ccaf36aaaca` |
| `OVL_0077_004A` | [004Ah,050Dh) | 21084h | 1219 | 495 | `7e7be04dc480cc0202f18d3c821c0e49058069aee70b5bea1cfb89f812320019` |
| `OVL_0077_0EF8` | [0EF8h,1494h) | 21F32h | 1436 | 566 | `7b0be8b7e5cd4823fe20bf51f45ca0f7aa10bd01743a91190ac92b6d39181525` |
| `OVL_0086_1B11` | [1B11h,1F35h) | 28B29h | 1060 | 402 | `32ace92d0cdef1da2d2a386fc0d7edc25f9f9eae13e2506c06edf18ca3f533e3` |
| `OVL_001C_2F2D` | [2F2Dh,3171h) | 3C73h | 580 | 273 | `a145b1fb2a0bf37ad106ea3f220756ba2820aa97aa72536fcef8f457141ccf51` |

## Who wrote and read the C

| Function | C author | Claude Opus 5.5 report (UTC) | Claude Opus 5.6 report (UTC) |
| --- | --- | --- | --- |
| `OVL_0017_0627` | Gemini Helium | 2026-12-25T01:06:38Z (`a-j1`, 1/1 plants) | 2026-12-25T01:04:44Z (`b-j1`, 2/2 plants) |
| `OVL_001C_0450` | Gemini Helium | 2026-12-25T00:13:42Z (`a-i15`, 1/1 plants) | 2026-12-25T00:11:24Z (`b-i15`, 2/2 plants) |
| `OVL_001C_2775` | Gemini Helium | 2026-12-24T22:49:47Z (`a-i12`, 1/1 plants) | 2026-12-24T22:47:22Z (`b-i12`, 2/2 plants) |
| `OVL_001C_32F8` | Gemini Helium | 2026-12-24T22:01:15Z (`a-i7`, 1/1 plants) | 2026-12-24T22:05:12Z (`b-i7`, 2/2 plants) |
| `OVL_0020_04C9` | Gemini Helium | 2026-12-24T23:42:56Z (`a-i14`, 1/1 plants) | 2026-12-25T00:05:48Z (`b-i14`, 2/2 plants) |
| `OVL_002F_031A` | Gemini Helium | 2026-12-24T22:30:10Z (`a-i11`, 1/1 plants) | 2026-12-24T22:36:51Z (`b-i11`, 2/2 plants) |
| `OVL_005E_0712` | Gemini Helium | 2026-12-24T21:37:14Z (`a-i4`, 1/1 plants) | 2026-12-24T21:41:01Z (`b-i4`, 2/2 plants) |
| `OVL_005E_08B2` | Gemini Helium | 2026-12-24T23:42:56Z (`a-i14`, 1/1 plants) | 2026-12-25T00:05:48Z (`b-i14`, 2/2 plants) |
| `OVL_005E_1406` | Gemini Helium | 2026-12-25T00:29:46Z (`a-i16`, 1/1 plants) | 2026-12-25T00:34:27Z (`b-i16`, 2/2 plants) |
| `OVL_005E_1E16` | Gemini Helium | 2026-12-24T22:21:28Z (`a-i10`, 1/1 plants) | 2026-12-24T22:21:53Z (`b-i10`, 2/2 plants) |
| `OVL_005E_2C3D` | Gemini Helium | 2026-12-25T18:02:29Z (`a-7c1`, 2/2 plants) | 2026-12-25T18:01:34Z (`b-7c1`, 2/2 plants) |
| `OVL_0068_0294` | Gemini Helium | 2026-12-25T01:06:38Z (`a-j1`, 1/1 plants) | 2026-12-25T01:04:44Z (`b-j1`, 2/2 plants) |
| `OVL_0068_0D6D` | Gemini Helium | 2026-12-26T00:51:40Z (`a-0d6d`, 2/2 plants) | 2026-12-26T00:56:44Z (`b-0d6d`, 2/2 plants) |
| `OVL_006C_42ED` | Gemini Helium | 2026-12-24T21:15:27Z (`a-i3`, 1/1 plants) | 2026-12-24T21:35:18Z (`b-i3`, 2/2 plants) |
| `OVL_007F_0CEB` | Gemini Helium | 2026-12-24T22:21:28Z (`a-i10`, 1/1 plants) | 2026-12-24T22:21:53Z (`b-i10`, 2/2 plants) |
| `OVL_03B0_03BD` | Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) | 2026-12-25T01:49:42Z (`a-j3`, 1/1 plants) | 2026-12-25T02:33:27Z (`b-j3`, 2/2 plants) |
| `OVL_03C6_0E11` | Gemini Helium | 2026-12-24T22:21:28Z (`a-i10`, 1/1 plants) | 2026-12-24T22:21:53Z (`b-i10`, 2/2 plants) |
| `OVL_0031_13CA` | Gemini Helium | 2026-12-25T18:17:14Z (`a-7c4`, 2/2 plants) | 2026-12-25T18:16:18Z (`b-7c4`, 2/2 plants) |
| `OVL_006F_069E` | Gemini Helium | 2026-12-25T18:23:07Z (`a-7c5`, 2/2 plants) | 2026-12-25T18:19:46Z (`b-7c5`, 2/2 plants) |
| `OVL_0077_004A` | Gemini Helium | 2026-12-25T18:44:04Z (`a-7c9`, 2/2 plants) | 2026-12-25T18:46:33Z (`b-7c9`, 2/2 plants) |
| `OVL_0077_0EF8` | Gemini Helium | 2026-12-25T18:47:15Z (`a-7c10`, 2/2 plants) | 2026-12-25T18:47:52Z (`b-7c10`, 2/2 plants) |
| `OVL_0086_1B11` | Gemini Helium | 2026-12-25T18:17:14Z (`a-7c4`, 2/2 plants) | 2026-12-25T18:16:18Z (`b-7c4`, 2/2 plants) |
| `OVL_001C_2F2D` | Gemini Helium | 2026-12-25T18:04:05Z (`a-7c2`, 2/2 plants) | 2026-12-25T18:01:34Z (`b-7c2`, 2/2 plants) |

## Factor 1: reached from game code

| Function | Caller or installer and site | Caller status |
| --- | --- | --- |
| `OVL_0017_0627` | Main program, image +011Dh, far via `0019:0025` ([gameplay path](GAMEPLAY_PATH.md)) | game program entry |
| `OVL_001C_0450` | `OVL_001C_2F2D` +2F9Ch (near) | game_verified |
| `OVL_001C_2775` | `OVL_001C_2F2D` +30E5h (near) | game_verified |
| `OVL_001C_32F8` | Main program, image +013Dh, far via `001F:0025` ([gameplay path](GAMEPLAY_PATH.md)) | game program entry |
| `OVL_0020_04C9` | `OVL_0020_1527` +1543h (near) | game_evidenced, strict credit |
| `OVL_002F_031A` | `OVL_002F_01F6` +02CFh (near) | game_evidenced, strict credit |
| `OVL_005E_0712` | `OVL_002F_09DF` +0CBFh (far via `0068:002F`); `OVL_0031_07F2` +0AFEh (far via `0068:002F`) | game_evidenced, strict credit; game_evidenced, strict credit |
| `OVL_005E_08B2` | `OVL_002F_09DF` +0C92h (far via `0068:0034`); `OVL_0031_07F2` +0ACBh (far via `0068:0034`) | game_evidenced, strict credit; game_evidenced, strict credit |
| `OVL_005E_1406` | `OVL_005E_1884` +19D6h (near) | game_evidenced, strict credit |
| `OVL_005E_1E16` | `OVL_005E_20C3` +213Dh, +2235h, +230Bh (near) | game_evidenced |
| `OVL_005E_2C3D` | `OVL_005E_2DFA` +31F7h (near); `OVL_005E_3558` +371Ah (near) | game_evidenced; game_evidenced, strict credit |
| `OVL_0068_0294` | `OVL_0068_0D6D` +0ECAh, +1009h (near) | game_evidenced |
| `OVL_0068_0D6D` | `OVL_001C_32F8` +348Dh (far via `0072:0025`) | game_evidenced |
| `OVL_006C_42ED` | `OVL_006C_29AE` +2ECFh (near) | game_evidenced |
| `OVL_007F_0CEB` | `OVL_001E_0D09` +0DD6h (far via `008F:0034`); `OVL_0020_0D38` +0D9Bh, +0E18h (far via `008F:0034`); `OVL_0023_053E` +0645h (far via `008F:0034`) | game_evidenced, strict credit; game_evidenced, strict credit without a game identity; game_evidenced, strict credit |
| `OVL_03B0_03BD` | `OVL_001E_0D09` +0DA5h (far via `03C5:002A`); `OVL_0020_0916` +0AF3h (far via `03C5:002A`); `OVL_0020_0D38` +0D8Ch (far via `03C5:002A`); `OVL_0020_0ECD` +101Fh (far via `03C5:002A`); `OVL_0020_12E8` +14C2h (far via `03C5:002A`); `OVL_0023_053E` +061Ah (far via `03C5:002A`); `OVL_0025_1684` +16E6h (far via `03C5:002A`); `OVL_002F_0666` +0814h (far via `03C5:002A`); `OVL_002F_09DF` +0AC3h (far via `03C5:002A`); `OVL_002F_0E45` +0F6Bh (far via `03C5:002A`); `OVL_002F_10F6` +1207h (far via `03C5:002A`); `OVL_005E_2AA0` +2C2Ch (far via `03C5:002A`); `OVL_005E_2DFA` +3173h (far via `03C5:002A`); `OVL_0068_0989` +09D0h, +0C40h (far via `03C5:002A`); `OVL_0068_0D6D` +0EBAh, +0FF9h (far via `03C5:002A`); `OVL_006A_13F1` +1442h (far via `03C5:002A`); `OVL_006A_1780` +17D5h (far via `03C5:002A`); `OVL_006A_1A97` +1B8Ch (far via `03C5:002A`); `OVL_006A_1C59` +1C9Fh, +1DDAh (far via `03C5:002A`); `OVL_006A_1E6F` +1F1Fh (far via `03C5:002A`); `OVL_006C_0161` +02F8h (far via `03C5:002A`); `OVL_006C_209F` +2169h (far via `03C5:002A`); `OVL_006C_33E7` +3444h (far via `03C5:002A`); `OVL_006C_382D` +39F9h (far via `03C5:002A`); `OVL_006F_1602` +16DDh (far via `03C5:002A`); `OVL_006F_1D58` +1D9Ch (far via `03C5:002A`); `OVL_006F_22D5` +236Ah (far via `03C5:002A`); `OVL_0077_0AB3` +0C97h (far via `03C5:002A`); `OVL_007D_0721` +0769h (far via `03C5:002A`); `OVL_007F_19B2` +1C42h, +1DBCh, +210Fh (far via `03C5:002A`); `OVL_03B0_0D9A` +0FDDh (near); `OVL_03B0_10D1` +111Bh (near) | game_evidenced, strict credit; game_evidenced, strict credit without a game identity; game_evidenced, strict credit without a game identity; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit without a game identity; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit without a game identity; game_evidenced, strict credit; game_evidenced, strict credit without a game identity; game_evidenced; game_evidenced, strict credit; game_evidenced; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced; game_evidenced, strict credit; game_evidenced; game_evidenced; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced; game_evidenced; game_evidenced, strict credit |
| `OVL_03C6_0E11` | `OVL_0038_0058` +00E4h (far via `03E0:0075`); `OVL_005E_02F9` +0610h (far via `03E0:0075`); `OVL_005E_116A` +12D3h (far via `03E0:0075`); `OVL_009E_1344` +1631h (far via `03E0:0075`) | game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit; game_evidenced, strict credit |
| `OVL_0031_13CA` | `OVL_0031_000F` +01A2h (near); `OVL_0031_0B3C` +0DF8h (near) | game_evidenced, strict credit; game_evidenced, strict credit |
| `OVL_006F_069E` | `OVL_006C_0161` +03E9h (far via `007C:0034`); `OVL_006C_056C` +1EADh (far via `007C:0034`); `OVL_006F_1D58` +213Eh (near) | game_evidenced, strict credit; game_evidenced; game_evidenced, strict credit |
| `OVL_0077_004A` | `OVL_006C_056C` +11FBh, +1E2Dh (far via `0085:0025`); `OVL_006C_209F` +20E2h (far via `0085:0025`); `OVL_0077_0AB3` +0AE0h, +0D03h (near); `OVL_0077_2156` +219Dh (near) | game_evidenced; game_evidenced; game_evidenced, strict credit; game_evidenced, strict credit |
| `OVL_0077_0EF8` | `OVL_002F_031A` +0405h (far via `0085:003E`); `OVL_0077_0AB3` +0CB1h (near) | game_evidenced; game_evidenced, strict credit |
| `OVL_0086_1B11` | `OVL_0086_3413` +35E7h stores stub `0096:00D9` in `DS:6C0Ch` | game_verified, strict credit |
| `OVL_001C_2F2D` | `OVL_001C_3171` +31A5h (near) | game_verified, strict credit |

## Factor 2: operates on documented game state

| Function | What it does | State it reads or changes |
| --- | --- | --- |
| `OVL_0017_0627` | Title-screen palette gate | The compare at `+070Eh` and the equal jump at `+0713h` gate entry to the palette path on the EGA flag `DS:4A1E` ([video initialization](RESIDENT_VIDEO_INIT_4426.md), [title palette gate](RESIDENT_PALETTE_2A0D_GATE.md)). This is the sole identity ground. `DS:49D1` at `+0690h` and the path buffer at `DS:547C` are not used as documented state. |
| `OVL_001C_0450` | Script's monster load and party attachment | `+0503h` and `+0506h` load the two words of the party head `DS:5D96/5D98` ([monster-load map](U1C_LOAD_MONSTER_0450_MAP.md)). The routine traverses that list and links new records to it, using the tail's links at offsets 104h and 106h. |
| `OVL_001C_2775` | Script DAMAGE handler | `+2790h` and `+2793h` load the party head `DS:5D96/5D98` ([party list](RESIDENT_PARTY_COUNT.md)). The opcode handler also sets and clears the runner gate `DS:49FF` at `+29E2h` and `+29FAh`, respectively ([runner writers](U1C_ECL_RUN_3171.md)). |
| `OVL_001C_32F8` | Main gameplay loop | `+3317h` writes 4 to the mode byte `DS:49F3`; at the loop tail `+34F5h` reads `DS:49FF`, and `+34FFh` clears it on the exit path ([main loop](GAMEPLAY_PATH.md)). |
| `OVL_0020_04C9` | Post-combat party/record pass | Starts a list pass by loading the party head `DS:5D96/5D98` at `+04DEh` and `+04E1h` ([party list](RESIDENT_PARTY_COUNT.md)). `+04D4h` sets the script exit gate and `+052Eh` and `+05AFh` can clear it ([gate writers](U1C_ECL_RUN_3171.md)). |
| `OVL_002F_031A` | Combat key dispatch | The routine checks a record's byte at offset 10Dh at `+0323h`, and has a separate party traversal that starts from the documented party head `DS:5D96/5D98`, loaded at `+04ECh` and `+04EFh` ([party list](RESIDENT_PARTY_COUNT.md)). The identity rests on that traversal, not an inferred meaning of the initial pointer argument. |
| `OVL_005E_0712` | Move a combatant | Reads slot coordinates from `DS:5F27/5F28` at `+0772h` and `+0784h` ([slot getters](U3C6_SLOT_GETTERS_CPU.md)) before applying movement deltas. |
| `OVL_005E_08B2` | Update a combat step | Adds the two movement deltas to indexed slot coordinates `DS:5F27/5F28` at `+0939h` and `+0953h` ([slot getters](U3C6_SLOT_GETTERS_CPU.md)); there is also a subtract path beginning at `+097Eh`. |
| `OVL_005E_1406` | Attack resolution | Clears `DS:6818` at `+1435h`, the byte used by the recovered effect code ([effect scale or clear](U38_EFFECT_SCALE_CLEAR_2D88.md)). This identity does not assign types to the output pointer or to intervening scratch fields. |
| `OVL_005E_1E16` | Resolve an aimed square | Loads a slot record from the combatant pointer table `DS:65B9` at `+1FBFh` ([slot getters](U3C6_SLOT_GETTERS_CPU.md)); `+1FC3h` reads record byte 10Eh from that result, not from the argument itself. |
| `OVL_005E_2C3D` | Resolve a shot using combat-map origins | `+2CC0h` and `+2CCDh` read map origin bytes +2 and +3 behind `DS:6716` ([map rebuild](U3C6_REBUILD_03A0.md)); `+2CB7h` clears byte +4 of the same structure, whose meaning is not used for the identity. |
| `OVL_0068_0294` | Party movement gate | `+02C8h`, `+02CCh` and `+02D0h` read party X, Y and facing `DS:6AAD/6AAE/6AAF` ([saved-game layout](../formats/DOS_SAVGAM.md)) before the tile query at `+02D4h` ([roll gate](U68_ROLL_GATE_0294.md)). |
| `OVL_0068_0D6D` | Map-key and obstacle dispatch | `+0D92h`, `+0D96h` and `+0D9Ah` read party X, Y and facing `DS:6AAD/6AAE/6AAF` ([saved-game layout](../formats/DOS_SAVGAM.md)) before the tile query at `+0D9Eh`. |
| `OVL_006C_42ED` | Coin conversion | The argument is a character record according to the caller `OVL_006C_29AE`, which pushes the segment and offset of the active character from `DS:5D94` and `DS:5D92` at `+2EC6h` and `+2ECAh`, then calls at `+2ECFh` ([active-character pointer](U_MIXED_7B5_IDENTITIES.md)). The routine reads the indexed coin words at `+435Bh` and `+4370h` and subtracts at `+43A8h` ([record coin words](U7F_RECORD_SUBTRACT_0020.md)); `DS:0D24` is not an independent ground. |
| `OVL_007F_0CEB` | Take pooled resources | Tests the high and low words of indexed paired amounts `DS:67F4/67F6` at `+0D46h` and `+0D52h` ([paired resource amounts](U7F_STATE_FLAGS_0F7E.md), [party transfer](U7F_RECORD_SUBTRACT_0020.md)). |
| `OVL_03B0_03BD` | Key-menu highlight movement | On the 2Ch key path, `+05C8h` tests `DS:6B2B` against 1; the equal case wraps to the saved last index at `+05D3h`, otherwise `+05D8h` decrements it. The 2Eh path wraps to 1 at `+05F5h` or increments at `+05FCh` ([highlight index](GAMEPLAY_PATH.md)). The window-0 word at +3FEh and `DS:6ABF` are not identity grounds; their meanings are not established here. |
| `OVL_03C6_0E11` | Clear a combat slot and rebuild the map | `+102Dh` looks up the slot, `+1038h` clears its shape byte `DS:5F2A+4*slot` ([rebuild state](U3C6_REBUILD_03A0.md)), and `+103Eh` calls the rebuild. |
| `OVL_0031_13CA` | Ready an item for the combatant | The identity rests on calls to the credited ready-item entry `OVL_0077_14D0`, for example the call via stub `0085:0043` at `+1792h`, not on assigning types to an arbitrary argument ([item routine](U_MIXED_7B5_IDENTITIES.md)). |
| `OVL_006F_069E` | Write the character's files | The save-game caller `OVL_006F_1D58` passes the current party record at `+213Eh`. The routine writes the 285-byte object at `+08B3h`–`+08C6h` and follows its companion lists from the head loads at `+092Eh` and `+0A23h` ([character file trace](../formats/DOS_CHARACTER.md), [effect list](EFFECT_LIST_NODE.md)). |
| `OVL_0077_004A` | Display the active character sheet | `+0051h` loads the active character `DS:5D92` and `+0058h` stores its pointer's offset word in the selection global ([active character](U_MIXED_7B5_IDENTITIES.md)). The display reads byte 10Ch of that record at `+04DEh`. |
| `OVL_0077_0EF8` | Offer item commands | Loads the active character `DS:5D92/5D94` at `+0EFFh` and `+0F02h` ([active character](U_MIXED_7B5_IDENTITIES.md)). Its saved pointer is used for the byte 10Dh test at `+0F90h`: equality to zero jumps over the extra commands at `+0F96h` ([record state](RESIDENT_PARTY_COUNT.md)). The command gate also tests the mode `DS:49F3` at `+0FA4h` through `+0FB9h` ([game mode](GAMEPLAY_PATH.md)). |
| `OVL_0086_1B11` | Cloud spell handler | The installed handler reads the spell ID `DS:681B` at `+1B1Ch` ([spell-ID handoff](DS_681B_SPELL_ID.md)). On the empty-list path, `+1B4Bh` stores AX to `DS:6DBB` and `+1B4Eh` stores DX to `DS:6DBD`, publishing the new list head. |
| `OVL_001C_2F2D` | Dispatch the current script opcode | Reads the script opcode latch `DS:6F7F` at `+2F30h`, which selects the handler; the script runner supplies that latch and invokes the dispatcher ([script runner](U1C_ECL_RUN_3171.md)). |

Original bytes run in Unicorn, with outside calls stubbed. The checker compares whole FLAGS at each outside call and at return. The processor leaves AF undefined after a shift; the checker takes AF as Unicorn leaves it (0).

## Checks

| Function | Cases and returning-case coverage | Refused calls | Memory sets (whole / per stretch) | Compilers | Conditional directions not seen |
| --- | --- | --- | --- | --- | --- |
| `OVL_0017_0627` | 94 cases; 196 instructions; +075Ah proved never run | all 29 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | `0758 not taken` |
| `OVL_001C_0450` | 70 cases; 306 instructions | all 18 sites | 17 differing cases / 17 differing cases | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_001C_2775` | 50 cases; 296 instructions | all 26 sites | 9 differing cases / 12 differing cases | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_001C_32F8` | 90 cases; 164 instructions | all 20 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0020_04C9` | 80 cases; 262 instructions | all 6 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_002F_031A` | 108 cases; 265 instructions | all 34 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_005E_0712` | 50 cases; 150 instructions | all 9 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_005E_08B2` | 82 cases; 331 instructions | all 15 sites | 22 differing cases / 51 differing cases | GCC -O0: PASS; Clang -O2: PASS | `08FC taken` |
| `OVL_005E_1406` | 98 cases; 340 instructions | all 20 sites | 28 differing cases / 29 differing cases | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_005E_1E16` | 77 cases; 230 instructions | all 15 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_005E_2C3D` | 62 cases; 132 instructions | all 13 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0068_0294` | 143 cases; 247 instructions | all 15 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | `0419 taken`, `0436 taken` |
| `OVL_0068_0D6D` | 136 cases; 350 instructions | all 46 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_006C_42ED` | 59 cases; 126 instructions; +43C0h proved never run | all 6 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | `43BE not taken`, `43C7 taken` |
| `OVL_007F_0CEB` | 51 cases; 260 instructions | all 20 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_03B0_03BD` | 126 cases; 298 instructions | all 21 sites | 91 differing cases / 98 differing cases | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_03C6_0E11` | 66 cases; 257 instructions | all 19 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0031_13CA` | 108 cases; 449 instructions | all 14 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_006F_069E` | 104 cases; 396 instructions | all 57 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0077_004A` | 100 cases; 495 instructions | all 51 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0077_0EF8` | 169 cases; 566 instructions | all 58 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_0086_1B11` | 109 cases; 402 instructions | all 12 sites | 1 differing cases / 2 differing cases | GCC -O0: PASS; Clang -O2: PASS | none |
| `OVL_001C_2F2D` | 121 cases; 273 instructions | all 49 sites | no difference / no difference | GCC -O0: PASS; Clang -O2: PASS | none |

Fixture numbers: `integer-case audit: files=23, cases=2153, integers=115311, errors=0`. JSON object keys and hex poke bytes are text by schema; null is the no-stop sentinel.

Pre-merge C smoke test: 27,617 checks, zero failures.
The zero-filled C smoke fixture uses row-specific stub answers for the main-loop exit (`32F8`), ordinary attack path (`1406`), zero conversion (`42ED`), and Escape (`03BD`). These are synthetic harness choices, not changes to the supplied C bodies.

### Named instructions proved never run

Only these entries were approved for this packet. The main checker proves each on the pinned original bytes and rejects an entry if a case runs it. Coverage requires a returning case for every other instruction.
- `OVL_0017_0627` `+075Ah`: The jbe before it is always taken, because AL is 0 and no unsigned byte is below 0.
- `OVL_006C_42ED` `+43C0h`: The high word is nonpositive at +43B8h. JL at +43BCh takes the negative case, so JLE at +43BEh uses the same comparison on the zero case and skips +43C0h.

### Conditional directions not seen

- `OVL_0017_0627` `+0758h` not taken: the approved `guard-values` proof establishes that fall-through cannot run.
- `OVL_006C_42ED` `+43BEh` not taken: the signed high word is nonpositive at `+43B8h`. The `JL` at `+43BCh` takes the negative case, so `JLE` at `+43BEh` uses the same comparison on the zero case and skips `+43C0h`.
- `OVL_005E_08B2` `+08FCh` taken: the zero count exits via `+08EEh`. Otherwise `+08F1h`–`+08F4h` retain a nonzero unsigned count, with no call or intervening write to it before `+08F9h` compares it with 1. `JA` requires 1 to exceed that count.
- `OVL_0068_0294` `+0419h` taken and `+0436h` taken: the first is `JB` after comparing an unsigned byte with zero. The second follows `+041Dh` jumping on `AL > 32h`; `AL` is then at least 33h, so `JB` after the compare with 33h cannot be taken.
- `OVL_006C_42ED` `+43C7h` taken: `JB` follows `CMP` of an unsigned word with zero. Its target is reached by the distinct signed `JL` at `+43BCh`, so this direction adds no never-run instruction.

### Memory-set differences

The set observers are separate from the original-byte full-state comparison. Differences in reads or write sets are not called equivalent solely on that basis.
- `OVL_001C_0450`: 17 whole-case and 17 per-stretch differences. The original reads the just-written byte at `SS:[BP-1]` (`+0492h` write, `+0495h` read, stretch 2) and at `SS:[BP-2]` (`+04EBh` write, `+04EEh` read, stretch 5). Example linear locations are E2103h/E7FFDh and E2102h/E7FFCh, respectively. The C uses the just-written value. No intervening memory write or outside call lies between either pair.
- `OVL_001C_2775`: 9 whole-case and 12 per-stretch differences. The original writes `SS:[BP-1Bh]` at `+2933h` and reads it at `+2938h` in stretch 8 (example linear location E7FE3h); the C uses the written byte. No intervening memory write or outside call lies between the pair.
- `OVL_005E_08B2`: 22 whole-case and 51 per-stretch differences. The original writes and reads back `SS:[BP-25h]` at `+09B8h`/`+09BDh`, and `SS:[BP-24h]` at `+099Fh`/`+09A4h` or `+0A0Bh`/`+0A10h`. All are in stretch 4; example linear locations are E7FD9h and E7FDAh. The C uses the written bytes, with no intervening write or outside call.
- `OVL_005E_1406`: 28 whole-case and 29 per-stretch differences. The original writes and reads back `SS:[BP-16h]` at `+1667h`/`+166Ah` in stretches 6, 7 and 8 (example linear locations E20EEh and E7FE8h). The C uses the written byte, with no intervening write or outside call.
- `OVL_03B0_03BD`: 91 whole-case and 98 per-stretch differences. The extra reads are the plain-RAM word `DS:6B2E` (examples 36B2Eh and D7D5Eh). The original reads it at `+0539h` only when the high word is zero, and at `+0553h` only when the compared high words match. The C fetches the low word before each high-word check, but uses it only under those same conditions. No intervening write or call lies between either fetch and the corresponding conditional use. On the timeout path the original writes 1 to `SS:[BP-63h]` at `+055Fh` and jumps directly from `+0563h` to the read at `+06CFh`; the C exits the loop directly. The missing read was seen in stretches 12, 14, 15, 17, 20 and 22 (example linear locations 36F9Bh, E20A1h and E7F9Bh).
- `OVL_0086_1B11`: one whole-case and two per-stretch differences. The original writes `SS:[BP-13h]` at `+1DCDh` and reads it at `+1DD2h`; the C uses the written byte, with no intervening write or outside call. This was seen in stretches 5 through 8 (example linear locations 36FEBh and E7FEBh).

The checker reports no difference in registers, whole FLAGS, or RAM contents at the compared boundaries for these cases. The read-set differences do not establish equality of memory-access counts.

## Single changes to the C

The pinned sweeps record 7,524 changes: 6,514 detected, 141 that did not compile, and 869 accounted for here.

`case` identifies a stored case that passes unchanged C and detects the exact change on local replay. `same-code` compares optimized GCC output with opaque memory operations; neither a table declaration nor an initializer is included. `flags-safe` requires original flags to be replaced before observation. The sweep recorded only a CPU limit for the 149 `endless` entries. A second run with `reasons7b/auto.py` or its `autolimit.py` / `autolimit7c.py` variants probed every loop head and recorded identical CPU and RAM state twice with no outside call between. The results are in `reasons7b/auto.jsonl`; repeated state on the probed case is not equivalence. `claim-read` is a reader’s reason, not a proof. `layout` applies only to the disjoint placement stated for that change and is open outside it. Review moved `OVL_0020_04C9` n238, `OVL_005E_0712` n140, `OVL_007F_0CEB` n297 and `OVL_0086_1B11` n190 from `claim-read` to `layout`.

| Ground | Changes |
| --- | ---: |
| case | 205 |
| claim-read | 299 |
| coordinator-read | 6 |
| endless | 149 |
| flags-safe | 85 |
| layout | 13 |
| same-code | 111 |
| unused-element | 1 |

| Routine | Change | C line | Ground | Reader reason or case |
| --- | ---: | ---: | --- | --- |
| `OVL_0017_0627` | 21 | 75 | case | Case 91 |
| `OVL_0017_0627` | 25 | 88 | claim-read | reader: AL is overwritten by push_al(1) (line 44, first beep_step at 95) before any push or call; cmp at 90 uses its own literal 0. |
| `OVL_0017_0627` | 148 | 65 | case | Case 92 |
| `OVL_0017_0627` | 149 | 68 | case | Case 93 |
| `OVL_0017_0627` | 160 | 88 | claim-read | reader: Line 44 overwrites AL; AH untouched, FLAGS come from line 90. |
| `OVL_0017_0627` | 178 | 146 | claim-read | reader: AX already 0 and FLAGS already those of XOR=0 from line 143; the two wr16 between change neither. |
| `OVL_0017_0627` | 198 | 172 | claim-read | reader: Line 170 already gave AX=0 and the same FLAGS; push at 171 changes neither. |
| `OVL_0017_0627` | 227 | 214 | claim-read | reader: L214 AX already 0 from L212 xor; identical flags |
| `OVL_0017_0627` | 233 | 225 | case | Case 94 |
| `OVL_001C_0450` | 32 | 134 | case | Case 59 |
| `OVL_001C_0450` | 100 | 267 | endless |  |
| `OVL_001C_0450` | 101 | 268 | endless |  |
| `OVL_001C_0450` | 102 | 270 | endless |  |
| `OVL_001C_0450` | 108 | 289 | case | Case 60 |
| `OVL_001C_0450` | 109 | 290 | endless |  |
| `OVL_001C_0450` | 110 | 291 | endless |  |
| `OVL_001C_0450` | 111 | 294 | endless |  |
| `OVL_001C_0450` | 112 | 295 | endless |  |
| `OVL_001C_0450` | 113 | 297 | endless |  |
| `OVL_001C_0450` | 187 | 84 | claim-read | reader: L84: ES:DI already = tail from L56 (L57-58 only read) |
| `OVL_001C_0450` | 217 | 128 | same-code |  |
| `OVL_001C_0450` | 218 | 129 | claim-read | reader: L129: return path -> inc8 L325 sets all but CF; CF before is 0 (from xor16 L315 / or16 L52), same as cmp8 with idx>count; else cmp8 L133 |
| `OVL_001C_0450` | 224 | 144 | claim-read | reader: L144: AX was just stored to BP-0C at L141; L142 writes BP-0A only |
| `OVL_001C_0450` | 225 | 145 | claim-read | reader: L145: DX was just stored to BP-0A at L142 |
| `OVL_001C_0450` | 229 | 149 | case | Case 61 |
| `OVL_001C_0450` | 230 | 150 | case | Case 61 |
| `OVL_001C_0450` | 231 | 151 | case | Case 61 |
| `OVL_001C_0450` | 243 | 167 | case | Case 62 |
| `OVL_001C_0450` | 247 | 171 | case | Case 63 |
| `OVL_001C_0450` | 248 | 172 | same-code |  |
| `OVL_001C_0450` | 251 | 175 | case | Case 64 |
| `OVL_001C_0450` | 252 | 176 | same-code |  |
| `OVL_001C_0450` | 261 | 194 | case | Case 65 |
| `OVL_001C_0450` | 263 | 196 | case | Case 65 |
| `OVL_001C_0450` | 264 | 197 | case | Case 65 |
| `OVL_001C_0450` | 278 | 222 | claim-read | reader: L222: AX already 0 from L219, identical flags |
| `OVL_001C_0450` | 306 | 267 | endless |  |
| `OVL_001C_0450` | 307 | 268 | endless |  |
| `OVL_001C_0450` | 308 | 269 | endless |  |
| `OVL_001C_0450` | 309 | 270 | endless |  |
| `OVL_001C_0450` | 320 | 289 | endless |  |
| `OVL_001C_0450` | 321 | 290 | case | Case 66 |
| `OVL_001C_0450` | 322 | 293 | claim-read | reader: L293: ES:DI already = tail from L288 (L289-290 only read) |
| `OVL_001C_0450` | 323 | 294 | endless |  |
| `OVL_001C_0450` | 324 | 295 | endless |  |
| `OVL_001C_0450` | 325 | 296 | endless |  |
| `OVL_001C_0450` | 326 | 297 | endless |  |
| `OVL_001C_0450` | 329 | 302 | claim-read | reader: L302: the last loop pass ran L288, so ES:DI = tail; L300-301 only read |
| `OVL_001C_0450` | 332 | 305 | case | Case 67 |
| `OVL_001C_0450` | 333 | 306 | case | Case 67 |
| `OVL_001C_0450` | 334 | 307 | case | Case 67 |
| `OVL_001C_0450` | 340 | 314 | case | Case 68 |
| `OVL_001C_0450` | 350 | 329 | case | Case 69 |
| `OVL_001C_0450` | 351 | 330 | case | Case 69 |
| `OVL_001C_2775` | 24 | 43 | endless |  |
| `OVL_001C_2775` | 25 | 53 | endless |  |
| `OVL_001C_2775` | 28 | 77 | endless |  |
| `OVL_001C_2775` | 29 | 84 | endless |  |
| `OVL_001C_2775` | 52 | 168 | case | Case 42 |
| `OVL_001C_2775` | 58 | 183 | case | Case 42 |
| `OVL_001C_2775` | 62 | 192 | claim-read | reader: l192: or16 l196 or and8 l221 sets flags first |
| `OVL_001C_2775` | 66 | 200 | case | Case 43 |
| `OVL_001C_2775` | 72 | 221 | case | Case 44 |
| `OVL_001C_2775` | 80 | 251 | coordinator-read | AX is written whole by advance_node_ptr/copy_ds_ptr_to_frame, or AL by push_al, before any push, call or return; AH is not touched by the change. |
| `OVL_001C_2775` | 81 | 252 | case | Case 45 |
| `OVL_001C_2775` | 87 | 281 | same-code |  |
| `OVL_001C_2775` | 89 | 283 | case | Case 42 |
| `OVL_001C_2775` | 102 | 339 | case | Case 46 |
| `OVL_001C_2775` | 103 | 340 | endless |  |
| `OVL_001C_2775` | 105 | 344 | claim-read | reader: l344: or16 l339 sets flags next round, with no call between |
| `OVL_001C_2775` | 189 | 76 | endless |  |
| `OVL_001C_2775` | 190 | 77 | endless |  |
| `OVL_001C_2775` | 222 | 162 | same-code |  |
| `OVL_001C_2775` | 227 | 169 | claim-read | reader: l169: or8(r,r) gives the same value and flags as and8 l168 |
| `OVL_001C_2775` | 235 | 184 | claim-read | reader: or8(r,r) gives the same value and flags as and8 at C line 183. |
| `OVL_001C_2775` | 236 | 186 | case | Case 47 |
| `OVL_001C_2775` | 240 | 192 | claim-read | reader: l192: or16 l196 or and8 l221 sets flags first |
| `OVL_001C_2775` | 245 | 201 | claim-read | reader: or8(r,r) gives the same value and flags as and8 at C line 200. |
| `OVL_001C_2775` | 251 | 220 | coordinator-read | AX is written whole by advance_node_ptr/copy_ds_ptr_to_frame, or AL by push_al, before any push, call or return; AH is not touched by the change. |
| `OVL_001C_2775` | 252 | 221 | case | Case 44 |
| `OVL_001C_2775` | 253 | 222 | claim-read | reader: or8(r,r) gives the same value and flags as and8 at C line 221. |
| `OVL_001C_2775` | 258 | 232 | case | Case 48 |
| `OVL_001C_2775` | 266 | 251 | coordinator-read | AX is written whole by advance_node_ptr/copy_ds_ptr_to_frame, or AL by push_al, before any push, call or return; AH is not touched by the change. |
| `OVL_001C_2775` | 270 | 258 | coordinator-read | AX is written whole by advance_node_ptr/copy_ds_ptr_to_frame, or AL by push_al, before any push, call or return; AH is not touched by the change. |
| `OVL_001C_2775` | 272 | 263 | endless |  |
| `OVL_001C_2775` | 278 | 281 | coordinator-read | AX is written whole by advance_node_ptr/copy_ds_ptr_to_frame, or AL by push_al, before any push, call or return; AH is not touched by the change. |
| `OVL_001C_2775` | 287 | 296 | claim-read | reader: l296: AL is reset by push_al l305 (break) or advance_node_ptr l301 before it is seen |
| `OVL_001C_2775` | 290 | 302 | endless |  |
| `OVL_001C_2775` | 297 | 319 | same-code |  |
| `OVL_001C_2775` | 300 | 324 | claim-read | reader: l324: AL is reset by copy_ds_ptr l335 (break) or l286 before any call |
| `OVL_001C_2775` | 303 | 335 | endless |  |
| `OVL_001C_2775` | 305 | 338 | layout | Reader: the listed predecessors and back edge leave AX equal to the scan offset and the OR sets flags. This requires the DS:49FFh store not to overlap the BP-14h scan word, as in the pinned layout. The change is open under artificial overlap. |
| `OVL_001C_2775` | 307 | 342 | case | Case 49 |
| `OVL_001C_2775` | 308 | 344 | claim-read | reader: l344 removed: or16 l339 next round sets all flags first |
| `OVL_001C_2775` | 309 | 347 | endless |  |
| `OVL_001C_2775` | 317 | 371 | case | Case 50 |
| `OVL_001C_32F8` | 33 | 62 | same-code |  |
| `OVL_001C_32F8` | 34 | 63 | case | Case 84 |
| `OVL_001C_32F8` | 35 | 65 | same-code |  |
| `OVL_001C_32F8` | 37 | 69 | same-code |  |
| `OVL_001C_32F8` | 38 | 70 | case | Case 85 |
| `OVL_001C_32F8` | 40 | 75 | same-code |  |
| `OVL_001C_32F8` | 48 | 99 | same-code |  |
| `OVL_001C_32F8` | 64 | 154 | case | Case 86 |
| `OVL_001C_32F8` | 163 | 61 | claim-read | reader: L61 AL was written to DS:84DC at L58 and val reads back the same byte |
| `OVL_001C_32F8` | 164 | 62 | same-code |  |
| `OVL_001C_32F8` | 165 | 65 | flags-safe |  |
| `OVL_001C_32F8` | 167 | 69 | same-code |  |
| `OVL_001C_32F8` | 168 | 70 | case | Case 85 |
| `OVL_001C_32F8` | 169 | 73 | claim-read | reader: L73 ES:DI already loaded by the same LES at L56; only DS:84DC is written in between (no overlap with 49D2..49D5) |
| `OVL_001C_32F8` | 170 | 75 | same-code |  |
| `OVL_001C_32F8` | 172 | 87 | claim-read | reader: L87 AL already = DS:84DC since L61; nothing writes 84DC or AX in between |
| `OVL_001C_32F8` | 175 | 99 | same-code |  |
| `OVL_001C_32F8` | 197 | 174 | claim-read | reader: L174 only DS:84DD is written since the L170 LES; same pointer |
| `OVL_001C_32F8` | 220 | 239 | case | Case 87 |
| `OVL_001C_32F8` | 221 | 240 | claim-read | reader: L240 if done!=0, L301 recompares the same byte before return; if done==0, cmp(0,0) gives the same flags as L235 cmp(flag=0,0) at call 0072:0025 |
| `OVL_001C_32F8` | 228 | 251 | case | Case 88 |
| `OVL_0020_04C9` | 9 | 23 | endless |  |
| `OVL_0020_04C9` | 10 | 24 | endless |  |
| `OVL_0020_04C9` | 17 | 49 | endless |  |
| `OVL_0020_04C9` | 18 | 50 | endless |  |
| `OVL_0020_04C9` | 19 | 56 | endless |  |
| `OVL_0020_04C9` | 20 | 57 | endless |  |
| `OVL_0020_04C9` | 21 | 59 | endless |  |
| `OVL_0020_04C9` | 30 | 100 | same-code |  |
| `OVL_0020_04C9` | 33 | 112 | case | Case 71 |
| `OVL_0020_04C9` | 34 | 113 | same-code |  |
| `OVL_0020_04C9` | 35 | 114 | case | Case 71 |
| `OVL_0020_04C9` | 37 | 118 | same-code |  |
| `OVL_0020_04C9` | 39 | 123 | case | Case 72 |
| `OVL_0020_04C9` | 40 | 124 | claim-read | reader: flags overwritten by cmp16 l130 or cmp l136 |
| `OVL_0020_04C9` | 41 | 125 | case | Case 72 |
| `OVL_0020_04C9` | 43 | 130 | same-code |  |
| `OVL_0020_04C9` | 46 | 136 | claim-read | reader: flags overwritten by cmp l140/l148 |
| `OVL_0020_04C9` | 49 | 140 | flags-safe |  |
| `OVL_0020_04C9` | 53 | 148 | same-code |  |
| `OVL_0020_04C9` | 54 | 149 | claim-read | reader: v==1 path re-reads same byte (no write between l147-l151), DI/ES same; v==2 path skips identical re-read; flags overwritten l161 |
| `OVL_0020_04C9` | 56 | 152 | claim-read | reader: flags overwritten l161 |
| `OVL_0020_04C9` | 62 | 161 | claim-read | reader: CF kept by inc8 l169 but overwritten by or16 l49 after advance_ptr |
| `OVL_0020_04C9` | 65 | 165 | same-code |  |
| `OVL_0020_04C9` | 71 | 189 | claim-read | reader: flags overwritten by or16 l49 on both branches |
| `OVL_0020_04C9` | 73 | 193 | claim-read | reader: flags overwritten by cmp l197 or l228 |
| `OVL_0020_04C9` | 76 | 197 | claim-read | reader: flags overwritten by cmp l204 or or16 l49 |
| `OVL_0020_04C9` | 82 | 204 | same-code |  |
| `OVL_0020_04C9` | 86 | 209 | flags-safe |  |
| `OVL_0020_04C9` | 89 | 213 | claim-read | reader: flags overwritten by or16 l49 (branch uses value) |
| `OVL_0020_04C9` | 90 | 214 | case | Case 73 |
| `OVL_0020_04C9` | 106 | 248 | claim-read | reader: flags overwritten by cmp l67 or xor16 l261 |
| `OVL_0020_04C9` | 112 | 272 | same-code |  |
| `OVL_0020_04C9` | 115 | 276 | claim-read | reader: flags overwritten by cmp l280 or or16 l49 |
| `OVL_0020_04C9` | 124 | 295 | claim-read | reader: flags overwritten by cmp l308 |
| `OVL_0020_04C9` | 125 | 296 | claim-read | reader: re-read l298 gives same byte (no write since l294), DI/ES same; flags overwritten l308 |
| `OVL_0020_04C9` | 127 | 299 | claim-read | reader: flags overwritten l308 |
| `OVL_0020_04C9` | 133 | 308 | same-code |  |
| `OVL_0020_04C9` | 140 | 326 | claim-read | reader: flags overwritten by cmp l334; l327 uses value |
| `OVL_0020_04C9` | 144 | 334 | claim-read | reader: flags overwritten by or16 l49 in both paths |
| `OVL_0020_04C9` | 154 | 121 | case | Case 72 |
| `OVL_0020_04C9` | 161 | 149 | claim-read | reader: inverted re-read gives same byte/DI/ES (no write l146-l151); flags overwritten l161 |
| `OVL_0020_04C9` | 186 | 296 | claim-read | reader: same byte/DI/ES (no write l293-l298); flags overwritten l308 |
| `OVL_0020_04C9` | 194 | 40 | endless |  |
| `OVL_0020_04C9` | 195 | 41 | endless |  |
| `OVL_0020_04C9` | 196 | 42 | endless |  |
| `OVL_0020_04C9` | 197 | 43 | endless |  |
| `OVL_0020_04C9` | 198 | 48 | claim-read | reader: AX already equals word[BP-4] at every ptr_is_null call (load_head l40-42 / advance_ptr l56-58 set both, nothing changes them between) |
| `OVL_0020_04C9` | 201 | 56 | endless |  |
| `OVL_0020_04C9` | 202 | 57 | endless |  |
| `OVL_0020_04C9` | 203 | 58 | endless |  |
| `OVL_0020_04C9` | 204 | 59 | endless |  |
| `OVL_0020_04C9` | 214 | 86 | case | Case 74 |
| `OVL_0020_04C9` | 221 | 100 | claim-read | reader: flags overwritten (see n30) |
| `OVL_0020_04C9` | 222 | 103 | endless |  |
| `OVL_0020_04C9` | 223 | 111 | case | Case 71 |
| `OVL_0020_04C9` | 224 | 113 | claim-read | reader: flags overwritten by l118/l136 |
| `OVL_0020_04C9` | 225 | 116 | claim-read | reader: DI/ES identical to l111, no write between |
| `OVL_0020_04C9` | 226 | 117 | claim-read | reader: v identical to l112, no write between |
| `OVL_0020_04C9` | 227 | 118 | claim-read | reader: flags overwritten l124/l136 |
| `OVL_0020_04C9` | 228 | 122 | claim-read | reader: DI/ES identical to l116 |
| `OVL_0020_04C9` | 229 | 123 | claim-read | reader: v identical to l117 |
| `OVL_0020_04C9` | 230 | 124 | claim-read | reader: flags overwritten l130/l136 |
| `OVL_0020_04C9` | 232 | 130 | flags-safe |  |
| `OVL_0020_04C9` | 234 | 136 | claim-read | reader: flags overwritten l140/l148 |
| `OVL_0020_04C9` | 235 | 138 | claim-read | reader: DI/ES identical to l134 |
| `OVL_0020_04C9` | 236 | 140 | flags-safe |  |
| `OVL_0020_04C9` | 237 | 146 | case | Case 75 |
| `OVL_0020_04C9` | 238 | 147 | layout | If the record byte itself aliases the zero store at C line 142, reusing a cached 1 at line 147 still takes the same branch as a reloaded 0; any other cached value triggers the second reload. This needs DS:49FFh to miss the saved pointer at SS:BP-4 through BP-1, as it does in the pinned layouts. If the store changes the pointer, an old 1 can suppress a reload of a different record byte. Open outside the pinned layouts. |
| `OVL_0020_04C9` | 239 | 148 | claim-read | reader: flags: v!=1 -> cmp l152; v==1 -> overwritten l161 |
| `OVL_0020_04C9` | 240 | 150 | claim-read | reader: DI/ES identical to l146 |
| `OVL_0020_04C9` | 241 | 151 | claim-read | reader: v identical to l147 |
| `OVL_0020_04C9` | 242 | 152 | claim-read | reader: flags overwritten l161 |
| `OVL_0020_04C9` | 245 | 159 | layout | Reader: DI/ES equal to C line 146 or 150; C lines 155–156 write DS. The writes are disjoint from SS:BP-4 in the pinned layout. The change is open under artificial overlap. |
| `OVL_0020_04C9` | 246 | 161 | claim-read | reader: CF carried through inc8 l169, overwritten by or16 l49 |
| `OVL_0020_04C9` | 247 | 163 | claim-read | reader: DI/ES identical to l159 |
| `OVL_0020_04C9` | 248 | 164 | case | Case 76 |
| `OVL_0020_04C9` | 249 | 165 | claim-read | reader: CF via inc8 l167, overwritten by or16 l49 |
| `OVL_0020_04C9` | 251 | 172 | endless |  |
| `OVL_0020_04C9` | 255 | 189 | claim-read | reader: flags overwritten by or16 l49 |
| `OVL_0020_04C9` | 256 | 193 | claim-read | reader: flags overwritten l197/l228 |
| `OVL_0020_04C9` | 259 | 197 | claim-read | reader: flags overwritten l204 or or16 l49 |
| `OVL_0020_04C9` | 260 | 199 | claim-read | reader: DI/ES identical to l195 |
| `OVL_0020_04C9` | 262 | 201 | case | Case 77 |
| `OVL_0020_04C9` | 264 | 204 | flags-safe |  |
| `OVL_0020_04C9` | 265 | 206 | claim-read | reader: DI/ES identical to l195 |
| `OVL_0020_04C9` | 267 | 209 | flags-safe |  |
| `OVL_0020_04C9` | 268 | 211 | claim-read | reader: DI/ES identical to l195 |
| `OVL_0020_04C9` | 269 | 213 | claim-read | reader: flags overwritten by or16 l49 |
| `OVL_0020_04C9` | 270 | 215 | claim-read | reader: DI/ES identical to l211 |
| `OVL_0020_04C9` | 272 | 217 | case | Case 78 |
| `OVL_0020_04C9` | 278 | 230 | claim-read | reader: DI/ES identical to l226 (l225 write is before l226) |
| `OVL_0020_04C9` | 280 | 232 | case | Case 79 |
| `OVL_0020_04C9` | 282 | 239 | endless |  |
| `OVL_0020_04C9` | 283 | 244 | claim-read | reader: BP-4/BP-2, AX, DX already set by load_head l187, nothing changes them before l244 |
| `OVL_0020_04C9` | 285 | 248 | claim-read | reader: line 248 flags overwritten: break -> xor16 line 261; else cmp8 in ptr_has_flag13_eq_1 (line 67) before call 0078 |
| `OVL_0020_04C9` | 291 | 268 | layout | Reader: C line 331 already did the same load_head. The argument requires the two DS:5D96/5D98 words to be disjoint from the BP-4 frame pointer written by that helper. It is open under artificial overlap. |
| `OVL_0020_04C9` | 293 | 272 | claim-read | reader: line 272 flags overwritten by cmp8 line 276 or or16 in ptr_is_null (line 49) before any call |
| `OVL_0020_04C9` | 294 | 274 | claim-read | reader: line 274 ES:DI identical to line 270 les, no write in between |
| `OVL_0020_04C9` | 295 | 276 | claim-read | reader: line 276 flags overwritten by cmp8 line 280 or or16 line 49 before any call |
| `OVL_0020_04C9` | 296 | 278 | claim-read | reader: line 278 ES:DI identical to line 274/270, no write in between |
| `OVL_0020_04C9` | 299 | 288 | endless |  |
| `OVL_0020_04C9` | 302 | 295 | claim-read | reader: line 295 flags overwritten by cmp8 line 299 or cmp8 line 308; no call in this loop |
| `OVL_0020_04C9` | 303 | 297 | claim-read | reader: line 297 ES:DI identical to line 293, no write in between |
| `OVL_0020_04C9` | 304 | 298 | claim-read | reader: line 298 reread gives same v as line 294; no write in between |
| `OVL_0020_04C9` | 305 | 299 | claim-read | reader: line 299 flags overwritten by cmp8 line 308 on both paths |
| `OVL_0020_04C9` | 306 | 302 | claim-read | reader: line 302 ES:DI identical to line 297/293, no write in between |
| `OVL_0020_04C9` | 308 | 306 | case | Case 80 |
| `OVL_0020_04C9` | 309 | 307 | case | Case 80 |
| `OVL_0020_04C9` | 310 | 308 | flags-safe |  |
| `OVL_0020_04C9` | 311 | 310 | claim-read | reader: line 310 ES:DI identical to line 306, only a read in between |
| `OVL_0020_04C9` | 313 | 313 | endless |  |
| `OVL_0020_04C9` | 318 | 326 | same-code |  |
| `OVL_0020_04C9` | 321 | 333 | layout | Reader: between C lines 325 and 333, writes are only to 49FFh, 84DAh and SS:BP-4 through BP-1. The stack stores do not overlap DS:84D4h in the pinned layout. The change is open under artificial overlap. |
| `OVL_0020_04C9` | 322 | 334 | same-code |  |
| `OVL_002F_031A` | 2 | 33 | endless |  |
| `OVL_002F_031A` | 19 | 103 | claim-read | reader: L103 only CF via inc16 differs; L110 cmp overwrites |
| `OVL_002F_031A` | 30 | 120 | endless |  |
| `OVL_002F_031A` | 31 | 121 | endless |  |
| `OVL_002F_031A` | 32 | 122 | endless |  |
| `OVL_002F_031A` | 33 | 125 | endless |  |
| `OVL_002F_031A` | 34 | 126 | case | Case 99 |
| `OVL_002F_031A` | 35 | 127 | endless |  |
| `OVL_002F_031A` | 38 | 132 | flags-safe |  |
| `OVL_002F_031A` | 39 | 133 | case | Case 100 |
| `OVL_002F_031A` | 43 | 138 | endless |  |
| `OVL_002F_031A` | 44 | 139 | endless |  |
| `OVL_002F_031A` | 45 | 140 | endless |  |
| `OVL_002F_031A` | 46 | 141 | endless |  |
| `OVL_002F_031A` | 47 | 142 | endless |  |
| `OVL_002F_031A` | 110 | 253 | same-code |  |
| `OVL_002F_031A` | 112 | 257 | same-code |  |
| `OVL_002F_031A` | 114 | 262 | same-code |  |
| `OVL_002F_031A` | 135 | 304 | case | Case 101 |
| `OVL_002F_031A` | 192 | 258 | endless |  |
| `OVL_002F_031A` | 224 | 103 | same-code |  |
| `OVL_002F_031A` | 228 | 119 | endless |  |
| `OVL_002F_031A` | 229 | 120 | endless |  |
| `OVL_002F_031A` | 230 | 121 | endless |  |
| `OVL_002F_031A` | 231 | 122 | endless |  |
| `OVL_002F_031A` | 232 | 125 | claim-read | reader: L125 AX already = word just stored at bp-6 (L121/L141); only bp-4 is written in between |
| `OVL_002F_031A` | 233 | 126 | case | Case 99 |
| `OVL_002F_031A` | 235 | 132 | flags-safe |  |
| `OVL_002F_031A` | 236 | 134 | claim-read | reader: L134 same LES as L130; no writes in between |
| `OVL_002F_031A` | 238 | 138 | case | Case 102 |
| `OVL_002F_031A` | 239 | 139 | endless |  |
| `OVL_002F_031A` | 240 | 140 | endless |  |
| `OVL_002F_031A` | 241 | 141 | endless |  |
| `OVL_002F_031A` | 242 | 142 | endless |  |
| `OVL_002F_031A` | 250 | 159 | claim-read | reader: L159 AX = word stored at bp-6 (L155/L171); only bp-4 is written in between |
| `OVL_002F_031A` | 290 | 253 | same-code |  |
| `OVL_002F_031A` | 291 | 257 | same-code |  |
| `OVL_002F_031A` | 293 | 262 | same-code |  |
| `OVL_002F_031A` | 305 | 300 | claim-read | reader: L300 same LES as L289; no writes in between |
| `OVL_005E_0712` | 110 | 63 | case | Case 50 |
| `OVL_005E_0712` | 140 | 119 | layout | Removing C line 119 reuses the index, AX, DI and shift flags from line 115. The DS:5F27h+4*i byte store at line 116 cannot hit SS:BP-2 in the pinned frames: its offset is 3 mod 4, while BP-2 is 0 or 2 mod 4. An arbitrary BP need not preserve this; the change is open outside the pinned layouts. |
| `OVL_005E_0712` | 157 | 151 | claim-read | reader: AL=[bp-1] from L139; no write before L151 |
| `OVL_005E_0712` | 165 | 165 | claim-read | reader: L166 overwrites AL; DI/AH/flags as from L162 (L164 writes bp-5, not bp-2) |
| `OVL_005E_08B2` | 22 | 75 | claim-read | reader: array [3] with 2 initialisers; adjust_pair reads only k = 0, 1 (line 78) |
| `OVL_005E_08B2` | 25 | 76 | claim-read | reader: array [3] with 2 initialisers; only k = 0, 1 are read (line 78) |
| `OVL_005E_08B2` | 40 | 132 | claim-read | reader: lim1 >= 1 here (test in line 126), so line 137 loads AL |
| `OVL_005E_08B2` | 41 | 133 | same-code |  |
| `OVL_005E_08B2` | 47 | 162 | same-code |  |
| `OVL_005E_08B2` | 48 | 163 | same-code |  |
| `OVL_005E_08B2` | 52 | 170 | same-code |  |
| `OVL_005E_08B2` | 53 | 171 | same-code |  |
| `OVL_005E_08B2` | 58 | 191 | same-code |  |
| `OVL_005E_08B2` | 62 | 209 | claim-read | reader: only lim1 = 0 shows the FLAGS: 1-0 and 2-0 both give CF PF AF ZF SF OF = 0; else line 215 sets them |
| `OVL_005E_08B2` | 65 | 217 | same-code |  |
| `OVL_005E_08B2` | 68 | 221 | same-code |  |
| `OVL_005E_08B2` | 90 | 267 | same-code |  |
| `OVL_005E_08B2` | 93 | 272 | same-code |  |
| `OVL_005E_08B2` | 94 | 273 | case | Case 72 |
| `OVL_005E_08B2` | 106 | 314 | case | Case 73 |
| `OVL_005E_08B2` | 107 | 315 | claim-read | reader: FLAGS set at line 321 |
| `OVL_005E_08B2` | 109 | 317 | case | Case 72 |
| `OVL_005E_08B2` | 110 | 318 | case | Case 74 |
| `OVL_005E_08B2` | 112 | 325 | same-code |  |
| `OVL_005E_08B2` | 113 | 326 | case | Case 74 |
| `OVL_005E_08B2` | 114 | 329 | same-code |  |
| `OVL_005E_08B2` | 116 | 338 | case | Case 75 |
| `OVL_005E_08B2` | 117 | 339 | claim-read | reader: FLAGS set at line 342 or 361, before the next call |
| `OVL_005E_08B2` | 216 | 132 | claim-read | reader: lim1 >= 1, line 137 loads AL |
| `OVL_005E_08B2` | 217 | 133 | same-code |  |
| `OVL_005E_08B2` | 221 | 139 | claim-read | reader: line 137 loaded the same BP-18; only DL changed since; same AX DI FLAGS |
| `OVL_005E_08B2` | 223 | 142 | claim-read | reader: AL is i already (line 139); the write at BP-0D+di cannot reach BP-18 |
| `OVL_005E_08B2` | 224 | 143 | same-code |  |
| `OVL_005E_08B2` | 225 | 146 | endless |  |
| `OVL_005E_08B2` | 232 | 161 | case | Case 76 |
| `OVL_005E_08B2` | 233 | 162 | same-code |  |
| `OVL_005E_08B2` | 234 | 163 | same-code |  |
| `OVL_005E_08B2` | 238 | 170 | same-code |  |
| `OVL_005E_08B2` | 239 | 171 | same-code |  |
| `OVL_005E_08B2` | 244 | 179 | same-code |  |
| `OVL_005E_08B2` | 245 | 180 | same-code |  |
| `OVL_005E_08B2` | 246 | 184 | same-code |  |
| `OVL_005E_08B2` | 247 | 185 | same-code |  |
| `OVL_005E_08B2` | 248 | 188 | endless |  |
| `OVL_005E_08B2` | 249 | 191 | same-code |  |
| `OVL_005E_08B2` | 252 | 197 | same-code |  |
| `OVL_005E_08B2` | 253 | 198 | same-code |  |
| `OVL_005E_08B2` | 254 | 201 | endless |  |
| `OVL_005E_08B2` | 255 | 206 | claim-read | reader: lim1 of line 160 is the same: lines 161-201 write only BP-11, -17, -18, -24, -25 and BP-0D+0..FF, never BP-15 |
| `OVL_005E_08B2` | 256 | 207 | claim-read | reader: BP-24 has this value since line 161; lines 165-201 never write BP-24 or BP-15 |
| `OVL_005E_08B2` | 257 | 208 | claim-read | reader: lim1 = 0: loop was skipped, AL = 1 since line 162; else line 215 loads AL |
| `OVL_005E_08B2` | 258 | 209 | claim-read | reader: lim1 = 0: loop was skipped, FLAGS of the same 1-0 since line 163; else line 215 sets them |
| `OVL_005E_08B2` | 261 | 217 | same-code |  |
| `OVL_005E_08B2` | 263 | 221 | same-code |  |
| `OVL_005E_08B2` | 279 | 250 | same-code |  |
| `OVL_005E_08B2` | 282 | 255 | claim-read | reader: line 257 stores only AL (AH does not change it); line 260/261 reload AL, AH and FLAGS |
| `OVL_005E_08B2` | 285 | 259 | case | Case 77 |
| `OVL_005E_08B2` | 289 | 263 | same-code |  |
| `OVL_005E_08B2` | 291 | 267 | same-code |  |
| `OVL_005E_08B2` | 293 | 272 | same-code |  |
| `OVL_005E_08B2` | 294 | 274 | claim-read | reader: line 270 loaded the same ES:DI; no write between, so overlap changes nothing |
| `OVL_005E_08B2` | 312 | 305 | same-code |  |
| `OVL_005E_08B2` | 314 | 313 | case | Case 72 |
| `OVL_005E_08B2` | 315 | 315 | same-code |  |
| `OVL_005E_08B2` | 318 | 321 | case | Case 78 |
| `OVL_005E_08B2` | 321 | 325 | same-code |  |
| `OVL_005E_08B2` | 322 | 329 | same-code |  |
| `OVL_005E_08B2` | 323 | 332 | endless |  |
| `OVL_005E_08B2` | 324 | 334 | case | Case 79 |
| `OVL_005E_08B2` | 325 | 335 | same-code |  |
| `OVL_005E_08B2` | 328 | 339 | same-code |  |
| `OVL_005E_08B2` | 329 | 341 | claim-read | reader: AL still PICK from line 334, no write in between |
| `OVL_005E_08B2` | 330 | 342 | same-code |  |
| `OVL_005E_08B2` | 334 | 347 | claim-read | reader: AL is PICK from 334/341; the write at 345 cannot hit BP-1Ah, because that byte would be pv = 0 and PICK is always 1 or 2 |
| `OVL_005E_08B2` | 337 | 352 | case | Case 80 |
| `OVL_005E_08B2` | 356 | 375 | case | Case 81 |
| `OVL_005E_08B2` | 357 | 376 | case | Case 82 |
| `OVL_005E_08B2` | 362 | 390 | same-code |  |
| `OVL_005E_08B2` | 363 | 393 | endless |  |
| `OVL_005E_08B2` | 366 | 407 | endless |  |
| `OVL_005E_1406` | 30 | 84 | claim-read | reader: cnt!=0: xor8 l.96; cnt==0: dec8 l.90 keeps CF but xor8 l.80 of the next round sets all FLAGS; no call between |
| `OVL_005E_1406` | 32 | 88 | endless |  |
| `OVL_005E_1406` | 33 | 89 | endless |  |
| `OVL_005E_1406` | 46 | 126 | same-code |  |
| `OVL_005E_1406` | 53 | 147 | case | Case 84 |
| `OVL_005E_1406` | 54 | 148 | flags-safe |  |
| `OVL_005E_1406` | 55 | 149 | case | Case 85 |
| `OVL_005E_1406` | 59 | 153 | case | Case 86 |
| `OVL_005E_1406` | 80 | 217 | case | Case 87 |
| `OVL_005E_1406` | 86 | 230 | same-code |  |
| `OVL_005E_1406` | 87 | 231 | case | Case 88 |
| `OVL_005E_1406` | 89 | 236 | claim-read | reader: add16 l.242 sets all FLAGS before the next call; the branch uses f13, not FLAGS |
| `OVL_005E_1406` | 103 | 276 | claim-read | reader: al<1: cmp8 l.389; else xor8 l.284; no call between |
| `OVL_005E_1406` | 105 | 287 | case | Case 89 |
| `OVL_005E_1406` | 106 | 288 | claim-read | reader: cnt==0: cmp8 l.378; else cmp8 l.293 |
| `OVL_005E_1406` | 107 | 289 | case | Case 89 |
| `OVL_005E_1406` | 108 | 293 | claim-read | reader: stop!=0: cmp8 l.378; else xor8 l.298 |
| `OVL_005E_1406` | 124 | 360 | claim-read | reader: alive!=0: xor8 l.363 (inc16 keeps that CF=0); else cmp8 l.372 |
| `OVL_005E_1406` | 128 | 372 | claim-read | reader: both branches go to xor8 l.284 without a call |
| `OVL_005E_1406` | 131 | 378 | claim-read | reader: s==1: cmp8 l.389; else dec8 l.381 keeps CF, then xor8 l.284 sets all |
| `OVL_005E_1406` | 140 | 405 | case | Case 85 |
| `OVL_005E_1406` | 141 | 406 | case | Case 90 |
| `OVL_005E_1406` | 142 | 412 | case | Case 85 |
| `OVL_005E_1406` | 143 | 413 | claim-read | reader: cmp8(s,2) l.419 follows on both branches |
| `OVL_005E_1406` | 144 | 414 | case | Case 91 |
| `OVL_005E_1406` | 146 | 419 | same-code |  |
| `OVL_005E_1406` | 172 | 85 | endless |  |
| `OVL_005E_1406` | 236 | 84 | claim-read | reader: FLAGS only: cnt!=0: xor8 l.96; cnt==0: dec8 l.90 keeps CF but xor8 l.80 of the next round sets all FLAGS; no call between |
| `OVL_005E_1406` | 237 | 87 | endless |  |
| `OVL_005E_1406` | 238 | 88 | endless |  |
| `OVL_005E_1406` | 242 | 95 | claim-read | reader: AL is still the byte read at l.79; the last round has no write between l.79 and l.95, so also with overlap the same byte |
| `OVL_005E_1406` | 243 | 96 | claim-read | reader: AH is 0 from l.80; CF is 0 from cmp8(cnt,0) as from xor8, inc8 l.99 sets the rest |
| `OVL_005E_1406` | 251 | 106 | claim-read | reader: AH is 0 from l.96, push_al(3) changes only AL; add16 l.107 sets all FLAGS |
| `OVL_005E_1406` | 263 | 126 | flags-safe |  |
| `OVL_005E_1406` | 264 | 129 | endless |  |
| `OVL_005E_1406` | 272 | 148 | flags-safe |  |
| `OVL_005E_1406` | 273 | 150 | claim-read | reader: ES:DI already loaded at l.146 from the same argument, no write or call between |
| `OVL_005E_1406` | 293 | 178 | case | Case 92 |
| `OVL_005E_1406` | 301 | 187 | case | Case 93 |
| `OVL_005E_1406` | 306 | 192 | claim-read | reader: ES:DI already loaded at l.187; l.188-191 write no memory and not DI/ES |
| `OVL_005E_1406` | 311 | 204 | claim-read | reader: al!=0: xor8 l.208 before dec16; al==0: cmp8 l.216; no call between |
| `OVL_005E_1406` | 325 | 225 | flags-safe |  |
| `OVL_005E_1406` | 328 | 230 | flags-safe |  |
| `OVL_005E_1406` | 329 | 236 | claim-read | reader: FLAGS only: add16 l.242 sets all FLAGS before the next call; the branch uses f13, not FLAGS |
| `OVL_005E_1406` | 343 | 263 | claim-read | reader: next FLAGS setter is cmp8 l.276, no call between |
| `OVL_005E_1406` | 348 | 276 | claim-read | reader: FLAGS only: al<1: cmp8 l.389; else xor8 l.284; no call between |
| `OVL_005E_1406` | 354 | 288 | claim-read | reader: FLAGS only: cnt==0: cmp8 l.378; else cmp8 l.293 |
| `OVL_005E_1406` | 355 | 293 | claim-read | reader: FLAGS only: stop!=0: cmp8 l.378; else xor8 l.298 |
| `OVL_005E_1406` | 356 | 297 | claim-read | reader: AL is still the slot byte from l.283, no write between |
| `OVL_005E_1406` | 357 | 298 | claim-read | reader: AH is 0 from l.284; add16 l.300 sets all FLAGS |
| `OVL_005E_1406` | 361 | 304 | case | Case 94 |
| `OVL_005E_1406` | 365 | 309 | claim-read | reader: AL is the slot from l.304; the only write between (l.307) stores that same AL, so even on top of BP-15 the slot byte stays equal to AL |
| `OVL_005E_1406` | 366 | 310 | case | Case 95 |
| `OVL_005E_1406` | 374 | 326 | claim-read | reader: hit: xor8 l.333 before inc8; no hit: xor8 l.284 |
| `OVL_005E_1406` | 393 | 360 | claim-read | reader: FLAGS only: alive!=0: xor8 l.363 (inc16 keeps that CF=0); else cmp8 l.372 |
| `OVL_005E_1406` | 401 | 372 | claim-read | reader: FLAGS only: both branches go to xor8 l.284 without a call |
| `OVL_005E_1406` | 402 | 378 | claim-read | reader: FLAGS only: s==1: cmp8 l.389; else dec8 l.381 keeps CF, then xor8 l.284 sets all |
| `OVL_005E_1406` | 403 | 381 | endless |  |
| `OVL_005E_1406` | 413 | 405 | case | Case 96 |
| `OVL_005E_1406` | 414 | 406 | case | Case 97 |
| `OVL_005E_1406` | 417 | 410 | case | Case 98 |
| `OVL_005E_1406` | 418 | 411 | case | Case 98 |
| `OVL_005E_1406` | 419 | 413 | claim-read | reader: FLAGS only: cmp8(s,2) l.419 follows on both branches |
| `OVL_005E_1406` | 422 | 419 | flags-safe |  |
| `OVL_005E_1406` | 423 | 422 | endless |  |
| `OVL_005E_1E16` | 52 | 151 | case | Case 74 |
| `OVL_005E_1E16` | 56 | 173 | case | Case 75 |
| `OVL_005E_1E16` | 60 | 185 | same-code |  |
| `OVL_005E_1E16` | 85 | 239 | claim-read | reader: 1E16 l.239: the next flag op is the l.249 or l.270 cmp |
| `OVL_005E_1E16` | 99 | 270 | claim-read | reader: 1E16 l.270: the next flag op is the l.285 or l.274 cmp |
| `OVL_005E_1E16` | 161 | 67 | case | Case 76 |
| `OVL_005E_1E16` | 174 | 91 | claim-read | reader: 1E16 l.91: AL==0 leads through dec8 to the l.270 cmp; AL!=0 leads to xor8 in idx_e_shift4 |
| `OVL_005E_1E16` | 212 | 147 | same-code |  |
| `OVL_005E_1E16` | 217 | 152 | claim-read | reader: 1E16 l.152: overwritten by the l.159 cmp |
| `OVL_005E_1E16` | 224 | 171 | claim-read | reader: 1E16 l.171: overwritten by xor8 at l.176 or by the l.193 cmp |
| `OVL_005E_1E16` | 227 | 176 | case | Case 75 |
| `OVL_005E_1E16` | 232 | 181 | claim-read | reader: 1E16 l.181: overwritten by the l.185 cmp |
| `OVL_005E_1E16` | 233 | 185 | flags-safe |  |
| `OVL_005E_1E16` | 234 | 188 | endless |  |
| `OVL_005E_1E16` | 265 | 239 | claim-read | reader: The next flag op is the C line 249 or 270 cmp. |
| `OVL_005E_1E16` | 274 | 253 | case | Case 77 |
| `OVL_005E_1E16` | 279 | 270 | claim-read | reader: The next flag op is the C line 285 or 274 cmp. |
| `OVL_005E_1E16` | 287 | 291 | layout | Reader: only DS:6DB9h is written between the loads at C lines 288 and 291; ES:DI is unchanged. The byte's low nibble is 9; the four argument-pointer bytes end in 4–7 or A–D in the pinned frames. The change is open under artificial overlap. |
| `OVL_005E_2C3D` | 128 | 34 | claim-read | reader: mode=1: flags at call 2998 from xor16 L27 = same zero flags; else L51 overwrites |
| `OVL_005E_2C3D` | 133 | 42 | same-code |  |
| `OVL_005E_2C3D` | 159 | 85 | case | Case 62 |
| `OVL_005E_2C3D` | 164 | 91 | layout | The load at C line 91 follows the stack push at C line 89. The push cannot change the four pointer bytes at DS:6716h in the pinned layout. A returning outside call that moves DS so those bytes overlap the stack word being pushed invalidates the argument; n164 is open outside the pinned layout. |
| `OVL_0068_0294` | 10 | 50 | flags-safe |  |
| `OVL_0068_0294` | 13 | 55 | same-code |  |
| `OVL_0068_0294` | 23 | 59 | case | Case 137 |
| `OVL_0068_0294` | 39 | 67 | case | Case 138 |
| `OVL_0068_0294` | 44 | 70 | case | Case 139 |
| `OVL_0068_0294` | 49 | 73 | case | Case 140 |
| `OVL_0068_0294` | 51 | 74 | same-code |  |
| `OVL_0068_0294` | 57 | 89 | same-code |  |
| `OVL_0068_0294` | 64 | 91 | same-code |  |
| `OVL_0068_0294` | 69 | 92 | case | Case 141 |
| `OVL_0068_0294` | 71 | 93 | coordinator-read | Only the constant inside cmp8 changes (17 for 10h), not the test; t >= 10h: the next cmp8 sets all FLAGS, t < 10h: line 96 does. |
| `OVL_0068_0294` | 78 | 96 | same-code |  |
| `OVL_0068_0294` | 81 | 102 | same-code |  |
| `OVL_0068_0294` | 87 | 104 | same-code |  |
| `OVL_0068_0294` | 97 | 108 | case | Case 142 |
| `OVL_0068_0294` | 109 | 141 | same-code |  |
| `OVL_0068_0294` | 162 | 38 | claim-read | reader: l38: every path after roll_and_check goes to or16 l123 (all flags) before any call or return |
| `OVL_0068_0294` | 165 | 50 | flags-safe |  |
| `OVL_0068_0294` | 166 | 52 | claim-read | reader: l52: same les as l46 with no write between, so ES:DI are the same |
| `OVL_0068_0294` | 172 | 74 | flags-safe |  |
| `OVL_0068_0294` | 177 | 96 | flags-safe |  |
| `OVL_0068_0294` | 178 | 98 | claim-read | reader: l98: same les as l85 with no write between |
| `OVL_0068_0294` | 186 | 122 | claim-read | reader: l122: AX already equals the word just written to [bp-5] (l118/l153; [bp-3] does not overlap) |
| `OVL_0068_0294` | 195 | 141 | flags-safe |  |
| `OVL_0068_0294` | 201 | 158 | case | Case 143 |
| `OVL_0068_0294` | 217 | 179 | layout | Reader: C lines 168 and 179 use the same DS:6AAFh byte, with no intervening call or DI change. The stack push after C line 175 is disjoint from that byte in the pinned layout. The change is open under artificial overlap. |
| `OVL_0068_0294` | 236 | 204 | claim-read | reader: l204: AL already equals the byte written to [bp-1] at l203 |
| `OVL_0068_0D6D` | 103 | 256 | flags-safe |  |
| `OVL_0068_0D6D` | 106 | 260 | claim-read | reader: Case 2 enters 79 cmp before any call; other cases execute 265 cmp. Branch uses res, not flags. |
| `OVL_0068_0D6D` | 108 | 265 | same-code |  |
| `OVL_0068_0D6D` | 118 | 291 | flags-safe |  |
| `OVL_0068_0D6D` | 120 | 296 | claim-read | reader: 296: mode 0 gives same six flags for FE and FD (both odd parity); 1 bypasses, >=2 compares again at 298. |
| `OVL_0068_0D6D` | 127 | 303 | case | Case 136 |
| `OVL_0068_0D6D` | 249 | 156 | claim-read | reader: 105 stores AL to KEY; nothing changes either before 156 on any prompt return. |
| `OVL_0068_0D6D` | 266 | 221 | claim-read | reader: 105 stores AL to KEY; nothing changes either before 221 on any prompt return. |
| `OVL_0068_0D6D` | 273 | 243 | claim-read | reader: 239–245: only read and compare before repeated LES; even overlapping reset happens later. |
| `OVL_0068_0D6D` | 279 | 256 | flags-safe |  |
| `OVL_0068_0D6D` | 281 | 260 | claim-read | reader: Case 2 enters 79 cmp before any call; other cases execute 265 cmp. Branch uses res, not flags. |
| `OVL_0068_0D6D` | 282 | 265 | flags-safe |  |
| `OVL_0068_0D6D` | 287 | 291 | flags-safe |  |
| `OVL_0068_0D6D` | 292 | 309 | claim-read | reader: 300–311: reset arm has no intervening write or call; other arm bypasses reload. |
| `OVL_006C_42ED` | 14 | 39 | case | Case 59 |
| `OVL_006C_42ED` | 27 | 76 | claim-read | reader: DX from C line 76 is dead: the unconditional load_entry call at line 79 overwrites its flags (shl16 at line 29, add16 at line 31); DX is set by xor16 at line 91 before the outside call at line 92 (return IP 4394h). |
| `OVL_006C_42ED` | 31 | 113 | claim-read | reader: Loop exit means hi<0 or (hi==0 and lo==0); hi==1 never happens and cmp16(0,0)==cmp16(hi=0,0). |
| `OVL_006C_42ED` | 47 | 113 | claim-read | reader: At the else, hi==0 and lo==0, so the FLAGS and is_neg are the same. |
| `OVL_006C_42ED` | 67 | 44 | claim-read | reader: lo>0 path: load_divisor shl16 (L18) overwrites; lo==0 path: cmp16(hi=0,0) is the same as cmp16(0,0). |
| `OVL_006C_42ED` | 82 | 76 | claim-read | reader: DX is dead (L91 xor) and FLAGS are overwritten by shl16 at L29 before the call at L92. |
| `OVL_006C_42ED` | 86 | 82 | flags-safe |  |
| `OVL_006C_42ED` | 87 | 84 | claim-read | reader: ES:DI already the same from L79 (no write); AX is reloaded at L85; FLAGS are overwritten by L18 shl16. |
| `OVL_006C_42ED` | 101 | 109 | claim-read | reader: The last val_positive cmp16 (hi<0: the same hi; hi==0: lo==0) gives the same FLAGS, with no write in between. |
| `OVL_006C_42ED` | 104 | 116 | claim-read | reader: CF of cmp16(lo,0) is always 0, so is_neg stays false. |
| `OVL_007F_0CEB` | 24 | 89 | flags-safe |  |
| `OVL_007F_0CEB` | 28 | 94 | flags-safe |  |
| `OVL_007F_0CEB` | 29 | 95 | case | Case 46 |
| `OVL_007F_0CEB` | 99 | 290 | case | Case 47 |
| `OVL_007F_0CEB` | 100 | 291 | case | Case 47 |
| `OVL_007F_0CEB` | 101 | 292 | case | Case 48 |
| `OVL_007F_0CEB` | 102 | 296 | case | Case 47 |
| `OVL_007F_0CEB` | 103 | 297 | flags-safe |  |
| `OVL_007F_0CEB` | 104 | 299 | case | Case 49 |
| `OVL_007F_0CEB` | 105 | 301 | case | Case 50 |
| `OVL_007F_0CEB` | 106 | 302 | case | Case 50 |
| `OVL_007F_0CEB` | 107 | 303 | flags-safe |  |
| `OVL_007F_0CEB` | 108 | 304 | case | Case 48 |
| `OVL_007F_0CEB` | 112 | 312 | same-code |  |
| `OVL_007F_0CEB` | 113 | 313 | case | Case 47 |
| `OVL_007F_0CEB` | 114 | 319 | claim-read | reader: l.319 FLAGS: done!=0 leads to l.323 cmp8; done==0 leads to l.76 xor16, both before any call. The branch uses the C value |
| `OVL_007F_0CEB` | 147 | 299 | case | Case 47 |
| `OVL_007F_0CEB` | 148 | 301 | case | Case 48 |
| `OVL_007F_0CEB` | 149 | 304 | case | Case 47 |
| `OVL_007F_0CEB` | 150 | 307 | case | Case 47 |
| `OVL_007F_0CEB` | 169 | 79 | same-code |  |
| `OVL_007F_0CEB` | 173 | 89 | same-code |  |
| `OVL_007F_0CEB` | 175 | 94 | flags-safe |  |
| `OVL_007F_0CEB` | 227 | 177 | endless |  |
| `OVL_007F_0CEB` | 288 | 290 | case | Case 47 |
| `OVL_007F_0CEB` | 289 | 291 | case | Case 47 |
| `OVL_007F_0CEB` | 290 | 292 | case | Case 51 |
| `OVL_007F_0CEB` | 292 | 297 | same-code |  |
| `OVL_007F_0CEB` | 294 | 303 | flags-safe |  |
| `OVL_007F_0CEB` | 297 | 311 | layout | Removing the reload at C line 311 reuses the index from line 294. The write at line 309 is to a different fixed frame offset; the DS:6DC0h write at line 308 misses SS:BP-1 in the pinned layouts. For arbitrary DS, SS and BP it can overwrite the index; the change is open outside the pinned layouts. |
| `OVL_007F_0CEB` | 298 | 312 | flags-safe |  |
| `OVL_007F_0CEB` | 299 | 315 | endless |  |
| `OVL_007F_0CEB` | 300 | 319 | same-code |  |
| `OVL_03B0_03BD` | 16 | 34 | endless |  |
| `OVL_03B0_03BD` | 71 | 171 | case | Case 120 |
| `OVL_03B0_03BD` | 72 | 172 | same-code |  |
| `OVL_03B0_03BD` | 74 | 175 | same-code |  |
| `OVL_03B0_03BD` | 76 | 181 | same-code |  |
| `OVL_03B0_03BD` | 87 | 229 | case | Case 121 |
| `OVL_03B0_03BD` | 88 | 230 | same-code |  |
| `OVL_03B0_03BD` | 97 | 263 | same-code |  |
| `OVL_03B0_03BD` | 101 | 273 | same-code |  |
| `OVL_03B0_03BD` | 105 | 280 | same-code |  |
| `OVL_03B0_03BD` | 107 | 283 | same-code |  |
| `OVL_03B0_03BD` | 111 | 291 | same-code |  |
| `OVL_03B0_03BD` | 123 | 326 | same-code |  |
| `OVL_03B0_03BD` | 128 | 346 | case | Case 122 |
| `OVL_03B0_03BD` | 135 | 387 | same-code |  |
| `OVL_03B0_03BD` | 151 | 440 | same-code |  |
| `OVL_03B0_03BD` | 190 | 324 | endless |  |
| `OVL_03B0_03BD` | 249 | 139 | case | Case 123 |
| `OVL_03B0_03BD` | 252 | 143 | claim-read | reader: AX is still the word written at 140; 141 writes other bytes |
| `OVL_03B0_03BD` | 253 | 144 | claim-read | reader: DX is still the word written at 141, nothing between |
| `OVL_03B0_03BD` | 255 | 146 | case | Case 124 |
| `OVL_03B0_03BD` | 268 | 172 | claim-read | reader: FLAGS die: cmp8 at 175 or 181 follows on every path |
| `OVL_03B0_03BD` | 269 | 175 | claim-read | reader: FLAGS die: cmp16 at 413 or cmp8 at 181 |
| `OVL_03B0_03BD` | 270 | 181 | claim-read | reader: FLAGS die: cmp16 at 413 or xor8 at 189 |
| `OVL_03B0_03BD` | 273 | 186 | same-code |  |
| `OVL_03B0_03BD` | 277 | 189 | claim-read | reader: AH is already 0 (AX=3 at 186, then only AL is set); FLAGS set again by shl16 (count 3) at 192 |
| `OVL_03B0_03BD` | 298 | 218 | claim-read | reader: FLAGS die: 223, 230 or 235/239 before any call; the branches test the registers |
| `OVL_03B0_03BD` | 300 | 223 | claim-read | reader: FLAGS die: 230 or 235/239 before any call |
| `OVL_03B0_03BD` | 302 | 230 | claim-read | reader: FLAGS die: 413 (return) or 235/239 before call 243 |
| `OVL_03B0_03BD` | 311 | 263 | claim-read | reader: FLAGS die: both branches return to cmp8 at 440 |
| `OVL_03B0_03BD` | 315 | 272 | claim-read | reader: AL already is k: 254 wrote AL to LOC_KEY and 256 read it back |
| `OVL_03B0_03BD` | 316 | 273 | flags-safe |  |
| `OVL_03B0_03BD` | 319 | 280 | flags-safe |  |
| `OVL_03B0_03BD` | 320 | 283 | claim-read | reader: FLAGS die: both branches return to cmp8 at 440 |
| `OVL_03B0_03BD` | 321 | 285 | claim-read | reader: LOC_KEY already is 0Dh (read at 256, tested at 281), no write between |
| `OVL_03B0_03BD` | 323 | 291 | flags-safe |  |
| `OVL_03B0_03BD` | 332 | 326 | flags-safe |  |
| `OVL_03B0_03BD` | 337 | 334 | claim-read | reader: FLAGS die: xor8 at 339 or cmp8 at 375 |
| `OVL_03B0_03BD` | 342 | 341 | endless |  |
| `OVL_03B0_03BD` | 343 | 343 | claim-read | reader: FLAGS die: xor8 at 349 (then 350, 353 before call 360) or cmp8 at 365 |
| `OVL_03B0_03BD` | 346 | 348 | endless |  |
| `OVL_03B0_03BD` | 347 | 349 | claim-read | reader: AH is already 0 from line 339, only AL set since; FLAGS set again by shl16 (count 1) at 350 |
| `OVL_03B0_03BD` | 348 | 350 | endless |  |
| `OVL_03B0_03BD` | 351 | 356 | endless |  |
| `OVL_03B0_03BD` | 353 | 363 | endless |  |
| `OVL_03B0_03BD` | 354 | 364 | case | Case 125 |
| `OVL_03B0_03BD` | 355 | 365 | claim-read | reader: FLAGS die: cmp8 at 375 after the break, or inc8 at 368 and xor8 at 339 |
| `OVL_03B0_03BD` | 356 | 368 | endless |  |
| `OVL_03B0_03BD` | 361 | 387 | flags-safe |  |
| `OVL_03B0_03BD` | 374 | 421 | case | Case 126 |
| `OVL_03B0_03BD` | 379 | 440 | claim-read | reader: FLAGS die: xor16 at 446 or, next round, cmp16 at 172 |
| `OVL_03B0_03BD` | 387 | 452 | layout | Reader: AL already equals the saved RET byte at C lines 448–452, and the output is only read. The DS:6B2Ch write is disjoint from BP-1 in the pinned layout. The change is open under artificial overlap. |
| `OVL_03C6_0E11` | 16 | 109 | same-code |  |
| `OVL_03C6_0E11` | 52 | 186 | same-code |  |
| `OVL_03C6_0E11` | 63 | 209 | unused-element | Only the declaration length grows. The sole access, offs[i] at C line 213, is in the loop at C line 210 with 0 <= i < 4; the added element 4 is never read. |
| `OVL_03C6_0E11` | 183 | 109 | claim-read | reader: mul16 / cmp8 L127 set all flags |
| `OVL_03C6_0E11` | 187 | 117 | flags-safe |  |
| `OVL_03C6_0E11` | 188 | 120 | flags-safe |  |
| `OVL_03C6_0E11` | 189 | 124 | endless |  |
| `OVL_03C6_0E11` | 200 | 146 | claim-read | reader: branch on AL in C; add16 in mul3_coord / cmp8 L161 overwrite |
| `OVL_03C6_0E11` | 220 | 186 | flags-safe |  |
| `OVL_03C6_0E11` | 221 | 188 | claim-read | reader: registers equal the L184 cell_offset result, nothing written between (harness SAME) |
| `OVL_03C6_0E11` | 229 | 199 | case | Case 66 |
| `OVL_03C6_0E11` | 232 | 203 | claim-read | reader: L200 cannot hit 6715 (7n != 3Bh), so DI/AX/DX/flags equal (harness SAME) |
| `OVL_03C6_0E11` | 274 | 310 | layout | Reader: the push between C lines 304 and 310 is disjoint from the pointer at DS:6716h–6719h in the pinned layout, so the reload leaves ES:DI the same. The change is open under artificial overlap. |
| `OVL_0031_13CA` | 39 | 127 | claim-read | reader: L127: 128 tests bonus directly; 132 or 147 replaces flags before observation |
| `OVL_0031_13CA` | 40 | 128 | case | Case 90 |
| `OVL_0031_13CA` | 44 | 142 | endless |  |
| `OVL_0031_13CA` | 45 | 143 | endless |  |
| `OVL_0031_13CA` | 48 | 154 | claim-read | reader: L154: 155 tests kind directly; 156 or 189 resets flags |
| `OVL_0031_13CA` | 59 | 191 | flags-safe |  |
| `OVL_0031_13CA` | 62 | 198 | case | Case 91 |
| `OVL_0031_13CA` | 63 | 200 | case | Case 91 |
| `OVL_0031_13CA` | 64 | 201 | claim-read | reader: L201: 202 tests v directly; even INC carry is replaced by 211/91 on both paths |
| `OVL_0031_13CA` | 65 | 202 | case | Case 91 |
| `OVL_0031_13CA` | 72 | 231 | flags-safe |  |
| `OVL_0031_13CA` | 73 | 232 | case | Case 92 |
| `OVL_0031_13CA` | 76 | 236 | flags-safe |  |
| `OVL_0031_13CA` | 100 | 288 | claim-read | reader: L288: 289 independently compares with 0A; 294/57 replaces flags |
| `OVL_0031_13CA` | 104 | 304 | claim-read | reader: L304: 305 tests byte directly; 307 before call or 337 on fallback replaces flags |
| `OVL_0031_13CA` | 115 | 336 | case | Case 93 |
| `OVL_0031_13CA` | 120 | 343 | flags-safe |  |
| `OVL_0031_13CA` | 124 | 353 | claim-read | reader: L353: 354 uses lock directly; 362 replaces flags after either decision |
| `OVL_0031_13CA` | 136 | 379 | case | Case 94 |
| `OVL_0031_13CA` | 141 | 385 | claim-read | reader: L385: 386 tests lock directly; 387/75 or 390/57 replaces flags |
| `OVL_0031_13CA` | 154 | 414 | flags-safe |  |
| `OVL_0031_13CA` | 155 | 415 | case | Case 95 |
| `OVL_0031_13CA` | 158 | 424 | claim-read | reader: L424: 425 tests lock directly; 434 replaces flags regardless of 429 |
| `OVL_0031_13CA` | 176 | 459 | case | Case 96 |
| `OVL_0031_13CA` | 192 | 501 | case | Case 97 |
| `OVL_0031_13CA` | 196 | 507 | case | Case 98 |
| `OVL_0031_13CA` | 244 | 415 | case | Case 95 |
| `OVL_0031_13CA` | 245 | 417 | case | Case 94 |
| `OVL_0031_13CA` | 282 | 77 | claim-read | reader: L77: 75/64 already cleared AH; 76 changes only AL; 81/82 replace flags |
| `OVL_0031_13CA` | 286 | 81 | claim-read | reader: L81: 77 cleared AH; 82 replaces flags |
| `OVL_0031_13CA` | 288 | 83 | claim-read | reader: L83: 79 still supplies record ES:DI; no write until 84 even if cost aliases argument |
| `OVL_0031_13CA` | 291 | 91 | flags-safe |  |
| `OVL_0031_13CA` | 301 | 107 | claim-read | reader: L107: 104 zero survives all intervening stores; identical XOR flags |
| `OVL_0031_13CA` | 304 | 110 | claim-read | reader: L110: 104 zero survives all intervening stores; identical XOR flags |
| `OVL_0031_13CA` | 308 | 115 | case | Case 99 |
| `OVL_0031_13CA` | 310 | 117 | claim-read | reader: L117: 110 cleared AX; 116 changes AL only; 121 resets flags |
| `OVL_0031_13CA` | 312 | 119 | claim-read | reader: L119: 115 still supplies record; no intervening write |
| `OVL_0031_13CA` | 314 | 121 | claim-read | reader: L121: 117 cleared AH; 122 MUL defines modeled flags |
| `OVL_0031_13CA` | 317 | 125 | claim-read | reader: L125: 119 still supplies record; 123 writes BP-16h not BP+6 |
| `OVL_0031_13CA` | 318 | 127 | claim-read | reader: L127: 128 tests bonus directly; 132 or 147 replaces flags before observation |
| `OVL_0031_13CA` | 319 | 129 | claim-read | reader: L129: 125 still supplies record with no intervening store |
| `OVL_0031_13CA` | 321 | 131 | claim-read | reader: L131: 132-137 low byte independent of AH; 142-143 replace AX/DX and 147 flags |
| `OVL_0031_13CA` | 325 | 135 | claim-read | reader: L135: positive signed bonus doubled is at most 254 after 131-132; AH zero; 136 sets flags |
| `OVL_0031_13CA` | 329 | 141 | claim-read | reader: L141: 125 and optional 129 leave record loaded; local writes cannot touch BP+6 |
| `OVL_0031_13CA` | 337 | 154 | claim-read | reader: L154: 155 tests kind directly; 156 or 189 resets flags |
| `OVL_0031_13CA` | 338 | 156 | claim-read | reader: L156: 152 already computed identical index and registers; 159 replaces flags |
| `OVL_0031_13CA` | 342 | 160 | claim-read | reader: L160: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 346 | 168 | case | Case 100 |
| `OVL_0031_13CA` | 348 | 170 | claim-read | reader: L170: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 349 | 173 | claim-read | reader: L173: 168 computed same table after call; 169-172 leave DI/CL/AH intact; 174 resets AL/flags |
| `OVL_0031_13CA` | 351 | 175 | claim-read | reader: L175: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 353 | 181 | claim-read | reader: L181: 168/173 table still valid; 95-98 cannot touch BP-19h; 182 resets AL/flags and 189 resets AH before next call |
| `OVL_0031_13CA` | 355 | 183 | claim-read | reader: L183: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 356 | 189 | claim-read | reader: L189: 152 or post-call 168-181 supplies same tbl; stores exclude BP-19h; 191 resets flags, 193 or 215-217 replaces DI/AX; CL already 4 |
| `OVL_0031_13CA` | 357 | 190 | case | Case 101 |
| `OVL_0031_13CA` | 358 | 191 | flags-safe |  |
| `OVL_0031_13CA` | 359 | 193 | claim-read | reader: L193: 189 identical table and registers; no intervening store; 196 resets flags |
| `OVL_0031_13CA` | 360 | 194 | case | Case 102 |
| `OVL_0031_13CA` | 363 | 197 | claim-read | reader: L197: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 365 | 201 | claim-read | reader: L201: 202 tests v directly; even INC carry is replaced by 211/91 on both paths |
| `OVL_0031_13CA` | 366 | 203 | claim-read | reader: L203: 199 still supplies CUR with no write |
| `OVL_0031_13CA` | 368 | 205 | claim-read | reader: L205: 193 cleared AH and v is nonnegative; 205 sign extension redundant |
| `OVL_0031_13CA` | 374 | 216 | endless |  |
| `OVL_0031_13CA` | 379 | 231 | flags-safe |  |
| `OVL_0031_13CA` | 380 | 233 | case | Case 92 |
| `OVL_0031_13CA` | 381 | 234 | claim-read | reader: L234: 229 same tbl with no write; 235 resets AL/flags; 248 necessarily nonnull since 241-246 miss BEST_B, so 249 restores DI |
| `OVL_0031_13CA` | 383 | 236 | flags-safe |  |
| `OVL_0031_13CA` | 386 | 243 | case | Case 103 |
| `OVL_0031_13CA` | 394 | 255 | claim-read | reader: L255: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 400 | 264 | claim-read | reader: L264: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 402 | 267 | claim-read | reader: L267: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 409 | 276 | claim-read | reader: L276: preceding AND produced identical AL and all six dos16_logic flags |
| `OVL_0031_13CA` | 421 | 300 | claim-read | reader: L300: 296-297 leave AH zero; 299 changes AL only; 301 resets flags |
| `OVL_0031_13CA` | 422 | 301 | flags-safe |  |
| `OVL_0031_13CA` | 423 | 304 | claim-read | reader: L304: 305 tests byte directly; 307 before call or 337 on fallback replaces flags |
| `OVL_0031_13CA` | 428 | 315 | claim-read | reader: L315: 316 uses unchanged AL directly; 323 and 337 replace AX and flags |
| `OVL_0031_13CA` | 438 | 337 | case | Case 104 |
| `OVL_0031_13CA` | 439 | 339 | claim-read | reader: L339: 335 still supplies record; 336-349 only read memory |
| `OVL_0031_13CA` | 442 | 343 | flags-safe |  |
| `OVL_0031_13CA` | 443 | 345 | flags-safe |  |
| `OVL_0031_13CA` | 444 | 350 | claim-read | reader: L350: 335 still supplies record; 336-349 only read memory |
| `OVL_0031_13CA` | 446 | 353 | claim-read | reader: L353: 354 uses lock directly; 362 replaces flags after either decision |
| `OVL_0031_13CA` | 449 | 365 | claim-read | reader: L365: null CC leaves AX zero at 337; otherwise 340 holds low word; 358 cannot execute on swap path, so even aliased CC unchanged |
| `OVL_0031_13CA` | 451 | 368 | claim-read | reader: L368: 364 still supplies record before either push |
| `OVL_0031_13CA` | 457 | 380 | case | Case 99 |
| `OVL_0031_13CA` | 458 | 382 | claim-read | reader: L382: 378 reloaded record after call; 379-381 read only |
| `OVL_0031_13CA` | 460 | 385 | claim-read | reader: L385: 386 tests lock directly; 387/75 or 390/57 replaces flags |
| `OVL_0031_13CA` | 469 | 410 | claim-read | reader: L410: 406 loaded record after 405; 407-420 read only |
| `OVL_0031_13CA` | 472 | 414 | flags-safe |  |
| `OVL_0031_13CA` | 473 | 416 | flags-safe |  |
| `OVL_0031_13CA` | 474 | 421 | claim-read | reader: L421: 406 loaded record after 405; 407-420 read only |
| `OVL_0031_13CA` | 476 | 424 | claim-read | reader: L424: 425 tests lock directly; 434 replaces flags regardless of 429 |
| `OVL_0031_13CA` | 479 | 436 | claim-read | reader: L436: 432 loaded record after possible 429; cost and swap tests change neither pointer nor RAM |
| `OVL_0031_13CA` | 480 | 437 | case | Case 105 |
| `OVL_0031_13CA` | 482 | 441 | claim-read | reader: L441: 436 still supplies record; 437-440 read only |
| `OVL_0031_13CA` | 493 | 463 | claim-read | reader: L463: 432 loaded record after possible 429; cost and swap tests change neither pointer nor RAM |
| `OVL_0031_13CA` | 494 | 464 | claim-read | reader: L464: null D0 leaves AX zero at 408; otherwise 411 holds low word; 429 would disable swap so cannot alter aliased D0 on this path |
| `OVL_0031_13CA` | 496 | 467 | claim-read | reader: L467: 463 still supplies record before pushes |
| `OVL_0031_13CA` | 507 | 502 | case | Case 106 |
| `OVL_0031_13CA` | 508 | 506 | case | Case 107 |
| `OVL_0031_13CA` | 510 | 508 | case | Case 108 |
| `OVL_006F_069E` | 11 | 42 | endless |  |
| `OVL_006F_069E` | 12 | 43 | endless |  |
| `OVL_006F_069E` | 13 | 44 | endless |  |
| `OVL_006F_069E` | 14 | 45 | endless |  |
| `OVL_006F_069E` | 25 | 113 | endless |  |
| `OVL_006F_069E` | 29 | 121 | endless |  |
| `OVL_006F_069E` | 30 | 122 | endless |  |
| `OVL_006F_069E` | 207 | 105 | endless |  |
| `OVL_006F_069E` | 208 | 106 | endless |  |
| `OVL_006F_069E` | 209 | 107 | endless |  |
| `OVL_006F_069E` | 210 | 108 | endless |  |
| `OVL_006F_069E` | 211 | 111 | claim-read | reader: AX already holds BP-C9h: line 105/107 in the first round, 121/123 later; the segment write is to other bytes |
| `OVL_006F_069E` | 216 | 120 | claim-read | reader: same LES as line 115, only reads in between |
| `OVL_006F_069E` | 217 | 121 | endless |  |
| `OVL_006F_069E` | 218 | 122 | endless |  |
| `OVL_006F_069E` | 219 | 123 | endless |  |
| `OVL_006F_069E` | 220 | 124 | endless |  |
| `OVL_006F_069E` | 312 | 339 | claim-read | reader: AX already holds the node offset: lines 333/335, later 355/357 |
| `OVL_0077_004A` | 17 | 102 | claim-read | reader: line 114 lets only idx < 6 index the table |
| `OVL_0077_004A` | 24 | 103 | claim-read | reader: line 114 lets only idx < 6 index the table |
| `OVL_0077_004A` | 33 | 109 | claim-read | reader: extra compare only for idx >= 6; FLAGS replaced by add16 line 126 before a call |
| `OVL_0077_004A` | 34 | 114 | claim-read | reader: idx = 6 cannot reach line 107: it is 0 or (idx != 5) + 1, no call between lines 138 and 107 |
| `OVL_0077_004A` | 49 | 159 | claim-read | reader: FLAGS replaced by line 162 or 201 before any use |
| `OVL_0077_004A` | 102 | 273 | flags-safe |  |
| `OVL_0077_004A` | 103 | 274 | case | Case 100 |
| `OVL_0077_004A` | 283 | 93 | same-code |  |
| `OVL_0077_004A` | 288 | 108 | claim-read | reader: AL replaced at line 117 or 123 before any use; AH is not touched |
| `OVL_0077_004A` | 313 | 159 | claim-read | reader: FLAGS replaced by line 162 or 201 |
| `OVL_0077_004A` | 334 | 204 | endless |  |
| `OVL_0077_004A` | 371 | 273 | flags-safe |  |
| `OVL_0077_004A` | 372 | 275 | claim-read | reader: same LES as line 271, only reads in between |
| `OVL_0077_0EF8` | 27 | 102 | claim-read | reader: line 537 tests only < 0 |
| `OVL_0077_0EF8` | 35 | 115 | claim-read | reader: lines 537 and 539 test only < 0 and == 0 |
| `OVL_0077_0EF8` | 37 | 121 | case | Case 162 |
| `OVL_0077_0EF8` | 38 | 122 | claim-read | reader: FLAGS replaced by line 128 or 153 |
| `OVL_0077_0EF8` | 41 | 128 | flags-safe |  |
| `OVL_0077_0EF8` | 49 | 139 | same-code |  |
| `OVL_0077_0EF8` | 56 | 153 | claim-read | reader: FLAGS replaced by line 159, or 185 / 208 in the caller |
| `OVL_0077_0EF8` | 57 | 154 | case | Case 163 |
| `OVL_0077_0EF8` | 59 | 159 | claim-read | reader: FLAGS replaced by line 165, or 185 / 208 in the caller |
| `OVL_0077_0EF8` | 83 | 198 | case | Case 163 |
| `OVL_0077_0EF8` | 168 | 359 | same-code |  |
| `OVL_0077_0EF8` | 214 | 457 | same-code |  |
| `OVL_0077_0EF8` | 359 | 594 | case | Case 164 |
| `OVL_0077_0EF8` | 379 | 114 | claim-read | reader: c7 > 0: replaced by or16 line 547; c7 = 0: line 108 left the same FLAGS (0 - 0), so the return is equal too |
| `OVL_0077_0EF8` | 380 | 120 | case | Case 165 |
| `OVL_0077_0EF8` | 381 | 122 | claim-read | reader: FLAGS replaced by line 128 or 153 |
| `OVL_0077_0EF8` | 383 | 128 | flags-safe |  |
| `OVL_0077_0EF8` | 384 | 133 | claim-read | reader: mode = 2: call 0FDF sees FLAGS of 2 - 2, the same as line 128 left (0 - 0); otherwise replaced by line 135 |
| `OVL_0077_0EF8` | 387 | 139 | claim-read | reader: FLAGS replaced by line 145 or 153 |
| `OVL_0077_0EF8` | 392 | 153 | claim-read | reader: FLAGS replaced by line 159, or 185 / 208 |
| `OVL_0077_0EF8` | 393 | 157 | claim-read | reader: same LES as line 151, only reads in between |
| `OVL_0077_0EF8` | 394 | 159 | claim-read | reader: FLAGS replaced by line 165, or 185 / 208 |
| `OVL_0077_0EF8` | 395 | 163 | claim-read | reader: same LES as lines 151/157, only reads in between |
| `OVL_0077_0EF8` | 404 | 208 | case | Case 166 |
| `OVL_0077_0EF8` | 411 | 233 | claim-read | reader: AX already holds the node offset: lines 227/229, later 248/250 |
| `OVL_0077_0EF8` | 455 | 312 | case | Case 167 |
| `OVL_0077_0EF8` | 466 | 341 | claim-read | reader: b3d = 0: call 147A sees FLAGS of 0 - 0, the same as or8 line 337 with AL = 0; otherwise replaced by line 346 |
| `OVL_0077_0EF8` | 467 | 344 | claim-read | reader: same LES as line 339, only reads in between |
| `OVL_0077_0EF8` | 473 | 359 | claim-read | reader: FLAGS replaced by line 367, no call in between |
| `OVL_0077_0EF8` | 475 | 362 | case | Case 168 |
| `OVL_0077_0EF8` | 508 | 433 | case | Case 169 |
| `OVL_0077_0EF8` | 518 | 457 | flags-safe |  |
| `OVL_0077_0EF8` | 552 | 542 | claim-read | reader: ES:DI from line 112 (always run when keep = 1), only FLAGS changed since |
| `OVL_0077_0EF8` | 554 | 545 | claim-read | reader: ES:DI from line 542; the write at 543 is BP-40h, the pointer is BP-3Fh to BP-3Ch |
| `OVL_0086_1B11` | 29 | 51 | endless |  |
| `OVL_0086_1B11` | 30 | 52 | endless |  |
| `OVL_0086_1B11` | 31 | 86 | endless |  |
| `OVL_0086_1B11` | 32 | 90 | endless |  |
| `OVL_0086_1B11` | 36 | 102 | case | Case 81 |
| `OVL_0086_1B11` | 37 | 103 | endless |  |
| `OVL_0086_1B11` | 38 | 104 | endless |  |
| `OVL_0086_1B11` | 40 | 117 | endless |  |
| `OVL_0086_1B11` | 41 | 118 | endless |  |
| `OVL_0086_1B11` | 42 | 120 | endless |  |
| `OVL_0086_1B11` | 53 | 147 | endless |  |
| `OVL_0086_1B11` | 54 | 151 | endless |  |
| `OVL_0086_1B11` | 55 | 152 | endless |  |
| `OVL_0086_1B11` | 57 | 158 | flags-safe |  |
| `OVL_0086_1B11` | 61 | 172 | flags-safe |  |
| `OVL_0086_1B11` | 63 | 185 | case | Case 82 |
| `OVL_0086_1B11` | 65 | 210 | case | Case 82 |
| `OVL_0086_1B11` | 66 | 211 | flags-safe |  |
| `OVL_0086_1B11` | 67 | 212 | case | Case 83 |
| `OVL_0086_1B11` | 69 | 224 | claim-read | reader: L224: L225 tests j directly. Continuing overwrites flags at L168 after INC; exit reaches L151 OR before any observer |
| `OVL_0086_1B11` | 71 | 231 | endless |  |
| `OVL_0086_1B11` | 72 | 232 | endless |  |
| `OVL_0086_1B11` | 73 | 234 | endless |  |
| `OVL_0086_1B11` | 74 | 242 | flags-safe |  |
| `OVL_0086_1B11` | 76 | 246 | case | Case 84 |
| `OVL_0086_1B11` | 93 | 343 | flags-safe |  |
| `OVL_0086_1B11` | 102 | 362 | flags-safe |  |
| `OVL_0086_1B11` | 104 | 365 | claim-read | reader: L365: L365 tests cell directly; helper L242 or common L370 replaces all comparison flags |
| `OVL_0086_1B11` | 107 | 379 | claim-read | reader: L379: L380 reads unchanged field independently; L381 helper or L391 comparison kills flags before either loop edge |
| `OVL_0086_1B11` | 108 | 379 | claim-read | reader: L379: L380 reads unchanged field independently; L381 helper or L391 comparison kills flags before either loop edge |
| `OVL_0086_1B11` | 127 | 420 | flags-safe |  |
| `OVL_0086_1B11` | 160 | 363 | endless |  |
| `OVL_0086_1B11` | 186 | 83 | endless |  |
| `OVL_0086_1B11` | 187 | 84 | endless |  |
| `OVL_0086_1B11` | 188 | 85 | endless |  |
| `OVL_0086_1B11` | 189 | 86 | endless |  |
| `OVL_0086_1B11` | 190 | 88 | layout | Removing C line 88 reuses AX from line 83 only if the frame stores at lines 85–86 leave DS:6DBBh–6DBCh unchanged. The actual linear addresses are disjoint in the pinned layouts, not for arbitrary BP. For example, DS=SS, BP=6DC2h and head 0000:0001h make the original reload zero and enter the allocator while the change skips it. Open outside the pinned layouts. |
| `OVL_0086_1B11` | 196 | 95 | claim-read | reader: L95: L93–94 store unchanged AX:DX in disjoint words; L97–98 use identical values |
| `OVL_0086_1B11` | 197 | 96 | claim-read | reader: L96: L93–94 store unchanged AX:DX in disjoint words; L97–98 use identical values |
| `OVL_0086_1B11` | 201 | 102 | endless |  |
| `OVL_0086_1B11` | 203 | 106 | claim-read | reader: L106: L101 already loaded NODE; only possible write before L116 is COUNT, outside pointer |
| `OVL_0086_1B11` | 206 | 109 | flags-safe |  |
| `OVL_0086_1B11` | 207 | 111 | flags-safe |  |
| `OVL_0086_1B11` | 208 | 116 | claim-read | reader: L116: L101 already loaded NODE; only possible write before L116 is COUNT, outside pointer |
| `OVL_0086_1B11` | 209 | 117 | endless |  |
| `OVL_0086_1B11` | 210 | 118 | endless |  |
| `OVL_0086_1B11` | 211 | 119 | endless |  |
| `OVL_0086_1B11` | 212 | 120 | endless |  |
| `OVL_0086_1B11` | 218 | 127 | case | Case 85 |
| `OVL_0086_1B11` | 219 | 128 | case | Case 85 |
| `OVL_0086_1B11` | 220 | 129 | case | Case 85 |
| `OVL_0086_1B11` | 229 | 144 | endless |  |
| `OVL_0086_1B11` | 230 | 145 | endless |  |
| `OVL_0086_1B11` | 231 | 146 | endless |  |
| `OVL_0086_1B11` | 232 | 147 | endless |  |
| `OVL_0086_1B11` | 233 | 150 | claim-read | reader: L150: AX:DX already SCAN from L144–147 or L231–234; OR changes AX only, restored L155; zero exits |
| `OVL_0086_1B11` | 236 | 156 | claim-read | reader: L156: AX:DX already SCAN from L144–147 or L231–234; OR changes AX only, restored L155; zero exits |
| `OVL_0086_1B11` | 237 | 158 | flags-safe |  |
| `OVL_0086_1B11` | 238 | 160 | flags-safe |  |
| `OVL_0086_1B11` | 241 | 168 | case | Case 82 |
| `OVL_0086_1B11` | 244 | 172 | flags-safe |  |
| `OVL_0086_1B11` | 247 | 176 | case | Case 86 |
| `OVL_0086_1B11` | 250 | 179 | claim-read | reader: L179: AH already zero from L176 or L192; MOV AL preserves it, ADD/CMP replace flags before branching |
| `OVL_0086_1B11` | 252 | 181 | case | Case 87 |
| `OVL_0086_1B11` | 253 | 182 | case | Case 88 |
| `OVL_0086_1B11` | 254 | 183 | case | Case 89 |
| `OVL_0086_1B11` | 255 | 184 | case | Case 90 |
| `OVL_0086_1B11` | 256 | 185 | case | Case 91 |
| `OVL_0086_1B11` | 257 | 186 | case | Case 92 |
| `OVL_0086_1B11` | 258 | 187 | case | Case 93 |
| `OVL_0086_1B11` | 259 | 188 | flags-safe |  |
| `OVL_0086_1B11` | 260 | 190 | case | Case 94 |
| `OVL_0086_1B11` | 262 | 192 | case | Case 95 |
| `OVL_0086_1B11` | 265 | 195 | claim-read | reader: L195: AH already zero from L176 or L192; MOV AL preserves it, ADD/CMP replace flags before branching |
| `OVL_0086_1B11` | 267 | 197 | case | Case 87 |
| `OVL_0086_1B11` | 268 | 198 | case | Case 96 |
| `OVL_0086_1B11` | 269 | 199 | case | Case 97 |
| `OVL_0086_1B11` | 270 | 200 | case | Case 98 |
| `OVL_0086_1B11` | 271 | 201 | case | Case 94 |
| `OVL_0086_1B11` | 272 | 202 | case | Case 99 |
| `OVL_0086_1B11` | 273 | 203 | case | Case 100 |
| `OVL_0086_1B11` | 274 | 204 | flags-safe |  |
| `OVL_0086_1B11` | 275 | 206 | case | Case 101 |
| `OVL_0086_1B11` | 276 | 207 | case | Case 102 |
| `OVL_0086_1B11` | 277 | 208 | claim-read | reader: L208: L200 leaves SCAN in ES:DI; L206–207 already form zero-extended IDS, unchanged through L213. L209/216 replace flags |
| `OVL_0086_1B11` | 278 | 209 | case | Case 101 |
| `OVL_0086_1B11` | 279 | 211 | flags-safe |  |
| `OVL_0086_1B11` | 280 | 213 | claim-read | reader: L213: L200 leaves SCAN in ES:DI; L206–207 already form zero-extended IDS, unchanged through L213. L209/216 replace flags |
| `OVL_0086_1B11` | 281 | 214 | claim-read | reader: L214: L200 leaves SCAN in ES:DI; L206–207 already form zero-extended IDS, unchanged through L213. L209/216 replace flags |
| `OVL_0086_1B11` | 285 | 224 | claim-read | reader: L224: L225 tests j directly. Continuing overwrites flags at L168 after INC; exit reaches L151 OR before any observer |
| `OVL_0086_1B11` | 286 | 227 | endless |  |
| `OVL_0086_1B11` | 287 | 230 | endless |  |
| `OVL_0086_1B11` | 288 | 231 | endless |  |
| `OVL_0086_1B11` | 289 | 232 | endless |  |
| `OVL_0086_1B11` | 290 | 233 | endless |  |
| `OVL_0086_1B11` | 291 | 234 | endless |  |
| `OVL_0086_1B11` | 293 | 242 | flags-safe |  |
| `OVL_0086_1B11` | 297 | 250 | case | Case 103 |
| `OVL_0086_1B11` | 302 | 254 | case | Case 104 |
| `OVL_0086_1B11` | 303 | 255 | flags-safe |  |
| `OVL_0086_1B11` | 312 | 264 | flags-safe |  |
| `OVL_0086_1B11` | 317 | 269 | claim-read | reader: L269: L261 already set DI=7*j; no intervening IDS write before L269; comparison and multiply leave DI intact |
| `OVL_0086_1B11` | 319 | 275 | claim-read | reader: L275: limit saved L241 never altered: only distinct IDS/CELL writes in loop, no callbacks |
| `OVL_0086_1B11` | 320 | 276 | flags-safe |  |
| `OVL_0086_1B11` | 321 | 279 | endless |  |
| `OVL_0086_1B11` | 333 | 301 | claim-read | reader: L301: L298 zeroes AH; only stack push and AL load before L301; shift and L307 replace flags |
| `OVL_0086_1B11` | 348 | 318 | case | Case 105 |
| `OVL_0086_1B11` | 351 | 321 | case | Case 106 |
| `OVL_0086_1B11` | 354 | 324 | case | Case 107 |
| `OVL_0086_1B11` | 367 | 343 | flags-safe |  |
| `OVL_0086_1B11` | 372 | 351 | flags-safe |  |
| `OVL_0086_1B11` | 378 | 361 | case | Case 108 |
| `OVL_0086_1B11` | 379 | 362 | flags-safe |  |
| `OVL_0086_1B11` | 386 | 375 | case | Case 109 |
| `OVL_0086_1B11` | 387 | 376 | claim-read | reader: L376: L370 already cleared AH; intervening LES/ADD DI/store/AL load preserve AH; L378 overwrites flags |
| `OVL_0086_1B11` | 414 | 420 | flags-safe |  |
| `OVL_0086_1B11` | 416 | 423 | claim-read | reader: L423: L417 clears AH each iteration; nonzero id changes AL only, L424–425 replace flags before call |

### Blind-claim reports

Plant counts are for entire packs. The last column counts only claims used in this packet. `cl-fin-c` (gpt-6.2-sol, 16/17) contributes no verdict; only supported case inputs may be used.
| Pack | Reader | Plants found | Claims used |
| --- | --- | ---: | ---: |
| `a-c13` | Claude Opus 5.5 | 11/11 | 7 |
| `a-c27` | Claude Opus 5.5 | 4/4 | 11 |
| `a-c3` | Claude Opus 5.5 | 5/5 | 7 |
| `a2-c26` | Claude Opus 5.5 | 11/11 | 46 |
| `a2-c4` | Claude Opus 5.5 | 10/10 | 7 |
| `a2-c5` | Claude Opus 5.5 | 11/11 | 8 |
| `a2-c7` | Claude Opus 5.5 | 12/12 | 1 |
| `a2-c8` | Claude Opus 5.5 | 11/11 | 12 |
| `a2-c9` | Claude Opus 5.5 | 10/10 | 15 |
| `b-c18` | Claude Opus 5.6 | 7/7 | 18 |
| `b-c2` | Claude Opus 5.6 | 5/5 | 4 |
| `b-c20` | Claude Opus 5.6 | 9/9 | 29 |
| `b2-c24` | Claude Opus 5.6 | 12/12 | 15 |
| `b2-c25` | Claude Opus 5.6 | 11/11 | 32 |
| `cl-fin-a` | gpt-6.3-astra | 9/9 | 7 |
| `cl-fin-b` | gpt-6.3-astra | 14/14 | 21 |
| `cl-find` | gpt-6.3-astra | 12/12 | 59 |

## Not verified

Targeted local replays recorded for 23/23 rows (including rows with no case-ground mutations). GitHub runs full CI.
No targeted local mutation replay reached its time limit.

## Limits

- Calls must return with the caller’s BP or the C stops with `PR_DOS16_TRANSFER` ([outside-call boundary](DOS16_OUTSIDE_CALLS.md)).
- Synthetic cases and static identity evidence do not show that every path is taken in play. No behavior of an outside routine is claimed beyond its cited evidence.
