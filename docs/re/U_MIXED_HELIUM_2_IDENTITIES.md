# Twenty-eight routines in six overlay units: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP ruled on them on 2026-12-23, on the version with SHA-256 `76249f22800c9122df0d8f5369986240e09a4ac62b9b31ff3c89c55a67640fae`: twenty-seven accepted, and `OVL_0038_1545` accepted on the condition that the ownership of its callers is recorded here. After a review corrected citations, the VP confirmed all twenty-eight on 2026-12-23, on the version with SHA-256 `0ccd0e08031e6b41df1fa1dd3083bc6c3930441541843e8a748c4b7270c35a23`. A later review of all twenty-eight rows corrected `OVL_0038_176F`, `OVL_005E_0000` and `OVL_0086_24D6` and the reasons for the rows left out. The strict credit of the twenty-eight rests on the checker, `tests/recovered/check_dos16_handlers.py`, which runs the original instructions; the twelve other routines in this change have no credit. Each row stands or falls on its own.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001C_0001` | [0001h,00F4h) | D47h | 243 | 91 | `9f2483f23b51d3dbc54a83592241cbd6f5bc27e1173e62f17c54c3b6672ca493` |
| `OVL_001C_02E0` | [02E0h,03B4h) | 1026h | 212 | 70 | `07903667cd47edfcd46ca97d08b10a6bb494b07008fd02290b22b642d7e42333` |
| `OVL_001C_0817` | [0817h,0851h) | 155Dh | 58 | 21 | `43796e27c5f066c72c390f219381f3da43fae497dcc79f557a028a3a6610f002` |
| `OVL_001C_2AA2` | [2AA2h,2AC1h) | 37E8h | 31 | 10 | `4b1715dc38485f2880c28b16c1e3e0a7887086d488173d70f9e70dd863f2b25c` |
| `OVL_0025_20CC` | [20CCh,2215h) | 959Fh | 329 | 130 | `97548dbe39d1db32a5e4e048c68ef36d5049a1591890bb942ededc547806b5ad` |
| `OVL_0031_0203` | [0203h,0255h) | ADC3h | 82 | 28 | `2236d3e64c814c02c2feeee7441449f84f91f20562670e67914e65ae0704f68e` |
| `OVL_0038_070F` | [070Fh,0764h) | F36Ah | 85 | 30 | `70cacbec006b41dbc5e3cf22ec2f3672c1a4b98009fdbf198d39d9c32a84fdea` |
| `OVL_0038_1545` | [1545h,15DEh) | 101A0h | 153 | 60 | `00c0966cfe6e76cc6f7d38a0168009d38d3b06e8f4a8d33efa0124463d7efa13` |
| `OVL_0038_15EB` | [15EBh,165Dh) | 10246h | 114 | 43 | `43cff4c17d026213e5b7fbc0ffeb0a549c481931bd8f3919dd92cf8e87f5444c` |
| `OVL_0038_176F` | [176Fh,18B5h) | 103CAh | 326 | 114 | `b9b32f3b481005292fc0aab2a23f5b2034f078eea8fae5127b5c5479b43f2720` |
| `OVL_0038_19D9` | [19D9h,1A19h) | 10634h | 64 | 26 | `e9e4b2dd61908e296217aa7d7e6fe79d427a67860495110e76b80c7bcc6cb938` |
| `OVL_0038_23A4` | [23A4h,23C2h) | 10FFFh | 30 | 12 | `23bdf12714731e6096b6388aa0d14f0ed327e72a6da1297aac9e7b1d50dd82c9` |
| `OVL_0038_23C2` | [23C2h,23E0h) | 1101Dh | 30 | 12 | `6449872ce0317073774b9d9a78fbfa478ac43711f766c821a3881e6befb89085` |
| `OVL_0038_2610` | [2610h,264Bh) | 1126Bh | 59 | 24 | `37f415d90bba2b117ab2e54e4e516fb872666fa160e6537cb12ed91110714b34` |
| `OVL_0038_2C1C` | [2C1Ch,2D38h) | 11877h | 284 | 105 | `adc47dd5fae3af9d74c00331c3176e7f2fc24d8752a31b2038ff2d8e2e7025e8` |
| `OVL_005E_0000` | [0000h,0123h) | 127FBh | 291 | 94 | `44ea1f12e71a47e54bf50ecb266000cebefb6c53d922ed0499353356141339f3` |
| `OVL_005E_2998` | [2998h,2A69h) | 15193h | 209 | 67 | `587680a47f557dd63459a6e137d79cf02b5711a2d15ed6083704c755e610bd25` |
| `OVL_0086_100F` | [100Fh,1036h) | 28027h | 39 | 18 | `30569bf8ff23b4e37f0591a3a7927589bcec962961f76c51717406ab06305807` |
| `OVL_0086_106B` | [106Bh,10A6h) | 28083h | 59 | 23 | `ea1922404ccd4ff2113495fbf5b025dec5141359d06266c5a06d664d7104e390` |
| `OVL_0086_10A7` | [10A7h,10DDh) | 280BFh | 54 | 29 | `1e2311b523380fd81782f5fea6714e4c6f82f773370b06662c65cb740f7511f7` |
| `OVL_0086_1190` | [1190h,11C4h) | 281A8h | 52 | 27 | `9eef27a6f14903a786734310f2e43e2cd4148d8d3c45501463ec7e059114efdd` |
| `OVL_0086_14C7` | [14C7h,150Eh) | 284DFh | 71 | 37 | `78a9f81cbc8a512cd25afd5ca0eb95a4f9a8a2eab3cbb63d4f70c0747d7d4611` |
| `OVL_0086_19C3` | [19C3h,1A09h) | 289DBh | 70 | 36 | `273751dc554a3001005f292e7bd2ed0654c1a771a5e107e5eec4cbcb7f6959ee` |
| `OVL_0086_1A8A` | [1A8Ah,1AC0h) | 28AA2h | 54 | 29 | `5ca95fd2fd07ce56729bcc01299bc0ab9fd627b56a62565ebac48bc0739cc535` |
| `OVL_0086_24D6` | [24D6h,251Eh) | 294EEh | 72 | 35 | `3e4e2aa29d08c500720cc0e2cd5e8c417c06b6f9c5877e28345e133af38371b5` |
| `OVL_0086_2892` | [2892h,28BCh) | 298AAh | 42 | 20 | `606f5d7e698a9f498172cfdc9506971b83b49bd6cf951bf62302405ce02b0ed5` |
| `OVL_0086_2E02` | [2E02h,2E43h) | 29E1Ah | 65 | 32 | `08b6aae92f51e7e201744bea20cb4eb409587f139b542ef32def577995c97877` |
| `OVL_0086_3058` | [3058h,3092h) | 2A070h | 58 | 32 | `4b07f3a5e15e2bcbd94515969297b7fd1b786eb970f5677556c2c4025264a99d` |

## Factor 1: reached from game code

### Stored in a handler table by a credited installer

`OVL_0086_3413` stores the spell handlers ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)); spell ID = (cell - 6B84h) / 4. `OVL_0038_31A2` stores the unit 0x38 effect handlers ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md)). Both have strict credit. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | Cell | Spell ID | Stub | Entry |
|---|---|---|---|---|---|
| `OVL_0038_070F` | +32A9h | `DS:687Ch` | none | `0041:007F` | 19 |
| `OVL_0038_176F` | +3567h | `DS:6954h` | none | `0041:0151` | 61 |
| `OVL_0038_19D9` | +358Eh | `DS:6960h` | none | `0041:0160` | 64 |
| `OVL_0038_23A4` | +35E9h | `DS:697Ch` | none | `0041:0183` | 71 |
| `OVL_0038_23C2` | +35F6h | `DS:6980h` | none | `0041:0188` | 72 |
| `OVL_0038_2610` | +365Eh | `DS:69A4h` | none | `0041:01AB` | 79 |
| `OVL_0038_2C1C` | +37B0h | `DS:6A0Ch` | none | `0041:022D` | 105 |
| `OVL_0086_100F` | +343Ah | `DS:6B88h` | 1 | `0096:0057` | 11 |
| `OVL_0086_106B` | +3454h | `DS:6B90h` | 3 | `0096:0061` | 13 |
| `OVL_0086_10A7` | +3461h | `DS:6B94h` | 4 | `0096:0066` | 14 |
| `OVL_0086_1190` | +34A2h | `DS:6BA8h` | 9 | `0096:007A` | 18 |
| `OVL_0086_14C7` | +3531h | `DS:6BD4h` | 20 | `0096:009D` | 25 |
| `OVL_0086_19C3` | +3599h | `DS:6BF4h` | 28 | `0096:00C0` | 32 |
| `OVL_0086_1A8A` | +35CDh | `DS:6C04h` | 32 | `0096:00CF` | 35 |
| `OVL_0086_24D6` | +364Fh | `DS:6C2Ch` | 42 | `0096:0101` | 45 |
| `OVL_0086_2892` | +369Dh | `DS:6C44h` | 48 | `0096:0115` | 49 |
| `OVL_0086_2E02` | +3712h | `DS:6C68h` | 57 | `0096:0129` | 53 |
| `OVL_0086_3058` | +377Ah | `DS:6C88h` | 65 | `0096:014C` | 60 |

### Called directly

Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_001C_0001` | near, `OVL_001C_2E10` +2E76h; near, `OVL_001C_2F2D` +2F38h | `game_verified`; `game_verified` |
| `OVL_001C_02E0` | near, `OVL_001C_2F2D` +2F91h | `game_verified` |
| `OVL_001C_0817` | near, `OVL_001C_2F2D` +2FB2h | `game_verified` |
| `OVL_001C_2AA2` | near, `OVL_001C_2F2D` +30FEh | `game_verified` |
| `OVL_0025_20CC` | far (stub `002B:0098`), `OVL_001C_2775` +2857h, +287Eh, +28D1h, +2928h, +29AAh | `game_verified` |
| `OVL_0031_0203` | near, `OVL_0031_000F` +0170h | `game_evidenced` |
| `OVL_0038_1545` | near, `OVL_0038_165D` +166Ah; near, `OVL_0038_1671` +167Eh; near, `OVL_0038_1685` +1692h; near, `OVL_0038_170B` +1718h | `game_or_other_library_unresolved`; `game_or_other_library_unresolved`; `game_or_other_library_unresolved`; `game_or_other_library_unresolved` |
| `OVL_0038_15EB` | near, `OVL_0038_1699` +16B4h; near, `OVL_0038_16BB` +16DFh; near, `OVL_0038_16E6` +1704h | `game_evidenced`; strict credit; `game_evidenced` |
| `OVL_005E_0000` | far (stub `0068:0025`), `OVL_002F_007A` +00D3h | `game_evidenced` |
| `OVL_005E_2998` | far (stub `0068:0070`), `OVL_002F_0D45` +0D8Bh; near, `OVL_005E_2C3D` +2C65h | `game_evidenced`; `game_evidenced` |

### The four callers of `OVL_0038_1545`

The backlog table lists them as `game_or_other_library_unresolved`. By the table-entry rule they are game-owned: credited `OVL_0038_31A2` stores the stub of each in the unit 0x38 effect table at `DS:6828h`. Stub offset = 20h + 5 * entry, and slot = (cell - 6828h) / 4. This records ownership only. None of the four gets credit or an identity here.

| Caller | Entry | Stub | Store | Cell | Slot | Its call of `OVL_0038_1545` |
|---|---|---|---|---|---|---|
| OVL_0038_165D | 52 | `0041:0124` | +34D8h | `DS:6928h` | 64 | +166Ah |
| OVL_0038_1671 | 53 | `0041:0129` | +34E5h | `DS:692Ch` | 65 | +167Eh |
| OVL_0038_1685 | 54 | `0041:012E` | +34F2h | `DS:6930h` | 66 | +1692h |
| OVL_0038_170B | 58 | `0041:0142` | +3526h | `DS:6940h` | 70 | +1718h |

## Factor 2: operates on documented game state

"C" is a character record. C+104h, the next pointer, C+108h, the runtime pointer, C+10Eh and C+11Bh are in [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv); C+10Dh, which decides whether `RES_00BA_23DB` counts the record, and the party head `DS:5D96/5D98` in [RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md); the saved-game windows behind the pointers `DS:49D2` (window 0) and `DS:49D6` (window 1) in [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md); the current spell ID `DS:681B` in [DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md); the target list `DS:6C95/6C97` and its count `DS:6C94`, which credited `OVL_0086_0A91` fills, in [U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md). Those documents do not give a meaning to the window words +1CCh, +582h, +596h and +666h, or to the record fields C+6Bh, C+84h, C+A2h, C+10Ch, C+10Fh and C+114h. The rows name these only to say what the body does, and no row rests on them. The layout table verifies C+108h as a pointer and leaves the meaning of what it points to unverified, so the rows that use it say what they read and write there, not what it means. `DS:5D92/5D94` points to the active character. "Passes" means that the body pushes the value for a call; nothing is claimed about what the called routine does.

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `OVL_001C_0001` | Script opcode 00h, EXIT | [ECL_CONTRACTS.md](ECL_CONTRACTS.md) lists opcode 00h, EXIT, with this handler. Tests window 0 word `+1CCh` via `[49D2]` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)). If `DS:4430` is nonzero, copies `DS:4436/4438` into active character pointer `DS:5D92/5D94` and clears `DS:4430`. Clears `DS:84E0`/`DS:84E2`, sets `DS:442E` to 1, increments script PC `DS:49ED` ([FUNCTION_LEDGER.md](FUNCTION_LEDGER.md)), walks the list at `DS:6F70/6F72` by node `+2/+4`, passing each node with 6 to `0AF8:0254`, sets `DS:5E25` to 11h, `DS:5E24` to 1, and clears `DS:84DE` | +0034h..+003Eh; +0066h..+007Bh; +0091h..+00A0h; +00A4h..+00DFh; +00E1h..+00EBh |
| `OVL_001C_02E0` | Script opcode 0Ah, LOAD CHARACTER | [ECL_CONTRACTS.md](ECL_CONTRACTS.md) lists opcode 0Ah, LOAD CHARACTER, with this handler. Sets `DS:4430` to 1. Walks the party list from `DS:5D96/5D98` by `C+104h` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md), [DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) for the count in the low 7 bits of `002B:0025`'s return value. If non-null, stores the reached record into `DS:5D92/5D94`. When bit 7 is set and `DS:84D2`/`DS:84D3` are nonzero, compares `DS:4436/4438` with `DS:5D92/5D94` and clears `DS:4430` if equal, forwards `DS:5D92/5D94` to `00BA:0767` without dereferencing it, and clears `DS:84D2`/`DS:84D3` | +02E6h, +0302h..+034Bh; +034Dh..+035Eh; +0362h..+0389h; +0399h..+03ABh |
| `OVL_001C_0817` | Script opcode 0Dh, APPROACH | [ECL_CONTRACTS.md](ECL_CONTRACTS.md) lists opcode 0Dh, APPROACH, with this handler. Through window 1 pointer `[49D6]` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), decrements word `+582h` if it is above 0 and passes its low byte with `DS:6F81`/`DS:6F82` and `DS:84C8` to `002B:0048`. Increments script PC `DS:49ED` ([FUNCTION_LEDGER.md](FUNCTION_LEDGER.md)) | +081Ah..+0846h; +084Bh |
| `OVL_001C_2AA2` | Script opcode 31h, SPRITE OFF | [ECL_CONTRACTS.md](ECL_CONTRACTS.md) lists opcode 31h, SPRITE OFF, with this handler. Increments script PC `DS:49ED` ([FUNCTION_LEDGER.md](FUNCTION_LEDGER.md)). When `DS:84E3` is nonzero, calls `03CA:0025` and clears `DS:84E3` and `DS:84E0` | +2AA5h; +2AA9h..+2ABAh |
| `OVL_0025_20CC` | Damage message | Reads `C+10Ch` (returns if 6) and `C+11Bh`, an input of `PARTYSTRENGTH` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv), [U1C_PARTY_STRENGTH_12C6.md](U1C_PARTY_STRENGTH_12C6.md)), and compares `C+11Bh + 10` with its word argument `[BP+0Ah]`: below it, builds a text with " dies. "; otherwise one with " is hit FOR " and " points of Damage.". When `DS:5E25` exceeds 16h, resets it to 11h and loads "press <enter>/<return> to continue". Sets `DS:5E24` to 26h, forwards `[BP+6/+8]` to `00BA:2228`, and forwards `DS:5D92/5D94` to `00BA:0767` without dereferencing it | +20D3h..+20DEh; +20FFh..+2189h; +218Eh..+21BEh; +21E2h..+220Ah |
| `OVL_0031_0203` | Predicate on `C+108h` and `C+96h` | Through runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), checks byte `+11h` is 0, and checks `C+96h` is positive as a signed byte. If so, forwards `[BP+6/+8]` and the address `SS:BP-5` to `0068:0052` and, if AL is nonzero, forwards `[BP+6/+8]` alone to `0068:004D` and returns 1; else returns 0 | +0209h..+0216h; +0218h..+0221h; +0223h..+024Ch |
| `OVL_0038_070F` | Clears `C+108h` bytes 2 and 1 | Installed in `DS:687C` (`0041:007F`). Through runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), tests byte `+2`. If nonzero, loads "is silenced" and passes `[BP+0Ch/+0Eh]`, the text, 0Ah and 1 to `00BA:16EC`. Clears bytes `+2` and `+1` of the `C+108h` target | +0715h..+073Fh; +0744h..+0759h |
| `OVL_0038_1545` | Poison effect | Through runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), copies `+0Ah/+0Ch` into `DS:6826/6828` and passes it to `00B0:0043`. If AL is 0, loads "is Poisoned", calls `00B0:0052`, loads "is killed", and calls unit 0x38 `+0058` | +154Bh..+155Eh; +1562h..+1578h; +157Ah..+15D5h |
| `OVL_0038_15EB` | Paralyzes | Through runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), copies `+0Ah/+0Ch` into `DS:6826/6828` and passes it to `00B0:0043`. If AL is 0, loads "is Paralyzed", calls `00BA:1FEB`, and calls `00B0:0052` with 34h and `[BP+8]` | +15F1h..+1604h; +1608h..+161Dh; +161Fh..+1652h |
| `OVL_0038_176F` | Sucks blood | Installed in `DS:6954` (`0041:0151`). Indexes `DS:65B9` by byte `+3` of `[BP+8]` (`*4`) into `DS:6826/6828`. Checks `C+10Dh`, the byte that decides whether `RES_00BA_23DB` counts the record ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)), on `[BP+0Ch]` and `DS:6826/6828`. When byte argument `[BP+6]` is not 0, or either record's `C+10Dh` is 0, calls `00B0:002A`; if `[BP+6]` is 0 it also clears `[BP+8]+4`; then, if both `C+10Dh`, read again, are nonzero, it sets `C+108h` byte `+10h` to 1. Otherwise loads "Sucks some Blood", calls `00B0:004D` with 1 and 4, clears `DS:6819`, and passes the result r of `00B0:004D` to `00B0:007F`, then calls `00BA:2637`. If `C+10Dh` of the record at `DS:6826/6828` is not 0 and the word at `[BP+8]+1`, shifted right by 4, is above r, subtracts `r<<4` from that word; otherwise calls `00B0:002A` | +1775h..+178Fh; +1793h..+17AEh; +17B0h..+180Ch; +180Fh..+18AAh |
| `OVL_0038_19D9` | Conditional unit 0x38 `+001F` call | Installed in `DS:6960` (`0041:0160`). Passes `[BP+0Ch/+0Eh]` and its `C+11Bh`, an input of `PARTYSTRENGTH` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)), to `00B0:008E`. If AL is 0, calls unit 0x38 `+001F` with the record, 4Eh, byte `[BP+8]+3` and 1 | +19DFh..+19F5h; +19F7h..+1A10h |
| `OVL_0038_23A4` | Wrapper to unit 0x38 `+2122` (arg 1) | Installed in `DS:697C` (`0041:0183`). Through runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of `[BP+0Ch]`, forwards `+0Ah/+0Ch` and byte 1 to unit 0x38 `+2122` | +23A7h..+23BBh |
| `OVL_0038_23C2` | Wrapper to unit 0x38 `+2122` (arg 2) | Installed in `DS:6980` (`0041:0188`). Through runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of `[BP+0Ch]`, forwards `+0Ah/+0Ch` and byte 2 to unit 0x38 `+2122` | +23C5h..+23D9h |
| `OVL_0038_2610` | Falls dead | Installed in `DS:69A4` (`0041:01AB`). Clears byte `[BP+8]+4`. If `C+10Dh` on `[BP+0Ch]`, the byte that decides whether `RES_00BA_23DB` counts the record ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)), is nonzero, loads "Falls dead" and calls unit 0x38 `+0058` | +2616h..+2619h; +261Eh..+2642h |
| `OVL_0038_2C1C` | Spits acid | Installed in `DS:6A0C` (`0041:022D`). Through runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of `[BP+0Ch]`, copies `+0Ah/+0Ch` into `DS:6826/6828`. If `00B0:0048(1, 100) <= 25` and `00BA:255B < 4`, calls `00BA:2637`, loads "Spits Acid", calls `00BA:16EC`, `00BA:19DE`, `03E0:005C` and `03E0:0061` twice each, `00BA:1A29`, `00B0:004D(8, 4)`, `00B0:0043`, `00B0:007F`, and `00B0:002A` twice, with 79h and with 50h | +2C22h..+2C35h; +2C39h..+2C62h; +2C65h..+2D2Dh |
| `OVL_005E_0000` | Initializes character `C+108h` record | Through runtime pointer `C+108h` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) of `[BP+6]`, initializes bytes `+0=0`, `+1=1`, `+2=1`, `+8=0`, `+4=2`. Copies `C+A2h` to `DS:681A`, clears `DS:681D`, stores unit 0x5E `+0E52` result into `C+114h`, copies `C+6Bh` to `C+108h+5`. If `C+10Dh` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) is nonzero, sets `C+108h+3` to the low byte of AL of `00BA:1168`, sign-extended, plus AL of `00B0:0048(1, 6)` (then raised to 1 if below 1, lowered by 6 if the low byte of `(C+10Eh + 1) & [49D6]+596h` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)), with `C+10Eh` sign-extended, is nonzero, zeroed if outside 0..20); else sets `+3=0`. Stores unit 0x5E `+0123` result into `C+108h+6` | +0006h..+0036h; +0045h..+007Dh; +0081h..+0102h; +0107h..+0119h |
| `OVL_005E_2998` | Asks before attacking an ally | Compares `00BA:23B7` result with `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) and checks `C+10Fh`; if either matches/is nonzero, returns 1. Otherwise prompts "Attack Ally: "; on "Y", sets `DS:6DE2` to 1, sets window 1 word `+666h` via `[49D6]` ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)) to 1, walks the party list from `DS:5D96/5D98` by `C+104h` ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)) setting `C+10Eh=1` and zeroing `C+108h+0Ah/0Ch` for members with `C+10Ch==0` and `C+84h>7Fh`, and calls `RES_00BA_23DB` | +299Eh..+29C2h; +29C5h..+29EAh; +29ECh..+2A5Bh |
| `OVL_0086_100F` | Bless, spell ID 1 | Installed in `DS:6B88` (`0096:0057`, spell ID 1 per [U86_PROCVARS_3413.md](U86_PROCVARS_3413.md) / [DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)). Reads `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) from active character `DS:5D92/5D94`, loads "is Blessed", and calls unit 0x86 `+0F4Fh` | +1015h..+102Fh |
| `OVL_0086_106B` | Cure Light Wounds spell handler | Installed in `DS:6B90` (`0096:0061`, spell ID 3 per [U86_CURE_LIGHT_WOUNDS_106B_CPU.md](U86_CURE_LIGHT_WOUNDS_106B_CPU.md)). Returns if target count `DS:6C94` is 0. Otherwise pushes target pointer `DS:6C95/6C97`, calls `00B0:0048(1, 8)` and `00B0:0089`, and if AL is nonzero pushes `DS:6C95/6C97` again for `00BA:234A` | +106Eh..+1075h; +1077h..+10A4h |
| `OVL_0086_10A7` | Spell handler (cell `DS:6B94`) | Installed in `DS:6B94` (`0096:0066`, spell ID 4). Reads current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), passes it with `00B0:004D(1, 8)` and an empty string to unit 0x86 `+08C3h` | +10ADh..+10D6h |
| `OVL_0086_1190` | Spell handler (cell `DS:6BA8`) | Installed in `DS:6BA8` (`0096:007A`, spell ID 9). Reads current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), passes it with `00BA:26C2(DS:681B)` and an empty string to unit 0x86 `+08C3h` | +1196h..+11BDh |
| `OVL_0086_14C7` | Spell handler (cell `DS:6BD4`) | Installed in `DS:6BD4` (`0096:009D`, spell ID 20). Reads current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), passes it with the sum of AL of `00BA:26C2(DS:681B)` and AL of `00B0:004D(1, 8)`, each extended with 0, and an empty string to unit 0x86 `+08C3h` | +14CDh..+1507h |
| `OVL_0086_19C3` | Spell handler (cell `DS:6BF4`) | Installed in `DS:6BF4` (`0096:00C0`, spell ID 28). Reads current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), calls unit 0x86 `+08C3h` with an empty string, then forwards target pointer `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) without dereferencing it to `00B0:0025` with 17h | +19C9h..+1A00h |
| `OVL_0086_1A8A` | Spell handler: "is duplicated" | Installed in `DS:6C04` (`0096:00CF`, spell ID 32). Reads current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), rolls `00B0:0048(1, 4)`, loads "is duplicated", and calls unit 0x86 `+08C3h` | +1A90h..+1AB9h |
| `OVL_0086_24D6` | Spell handler: "is praying" | Installed in `DS:6C2C` (`0096:0101`, spell ID 42). Reads current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)) and `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) from active character `DS:5D92/5D94`, computes `(C+10Eh << 4) + 00BA:26C2(DS:681B)`, with `C+10Eh` sign-extended to a word before the shift and only AL of the result, extended with 0, added, loads "is praying", and calls unit 0x86 `+08C3h` | +24DCh..+2517h |
| `OVL_0086_2892` | Spell handler: "is Hasted" | Installed in `DS:6C44` (`0096:0115`, spell ID 48). Reads `C+10Eh` ([DOS_CHARACTER_EDITOR_LAYOUT.csv](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv)) from active character `DS:5D92/5D94`, loads "is Hasted", and calls unit 0x86 `+2764h` with 2Ah | +2898h..+28B5h |
| `OVL_0086_2E02` | Spell handler: "is Speedy" | Installed in `DS:6C68` (`0096:0129`, spell ID 57). Forwards target pointer `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) without dereferencing it to `00B0:006B` with 2Ah; if AL is 0, reads current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), loads "is Speedy", and calls unit 0x86 `+08C3h` | +2E08h..+2E3Ch |
| `OVL_0086_3058` | Spell handler (cell `DS:6C88`) | Installed in `DS:6C88` (`0096:014C`, spell ID 65). Reads current spell ID `DS:681B` ([DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md)), passes it with AL of `00B0:004D(2, 4)`, extended with 0, plus 2 and an empty string to unit 0x86 `+08C3h` | +305Eh..+308Bh |

### Texts

Pascal strings in the code segment of the routine's unit. The body loads each offset. Several spell handlers also load an empty string.

| Function | Text offset | Text |
|---|---|---|
| `OVL_0025_20CC` | 207Eh | `  ` |
| `OVL_0025_20CC` | 2081h | ` dies. ` |
| `OVL_0025_20CC` | 2089h | ` is hit FOR ` |
| `OVL_0025_20CC` | 2096h | ` points of Damage.` |
| `OVL_0025_20CC` | 20A9h | `press <enter>/<return> to continue` |
| `OVL_0038_070F` | 0703h | `is silenced` |
| `OVL_0038_1545` | 152Fh | `is Poisoned` |
| `OVL_0038_1545` | 153Bh | `is killed` |
| `OVL_0038_15EB` | 15DEh | `is Paralyzed` |
| `OVL_0038_176F` | 175Eh | `Sucks some Blood` |
| `OVL_0038_2610` | 2605h | `Falls dead` |
| `OVL_0038_2C1C` | 2C11h | `Spits Acid` |
| `OVL_005E_2998` | 298Ah | `Attack Ally: ` |
| `OVL_0086_100F` | 1004h | `is Blessed` |
| `OVL_0086_1A8A` | 1A7Ch | `is duplicated` |
| `OVL_0086_24D6` | 24CBh | `is praying` |
| `OVL_0086_2892` | 2888h | `is Hasted` |
| `OVL_0086_2E02` | 2DF8h | `is Speedy` |

## C and checks

`check_dos16_handlers.py ROW` passes for all forty routines, with every instruction reached. The coordinator wrote the helpers, the C test and this document, and corrected comments and names in the C.

The registered C for `OVL_001C_02E0` was subsequently [rewritten with structured value tests](U_1C_02E0_9E_175D_READABLE_REWRITE.md). The mutation results and C line numbers below for this row describe the originally credited source, not the current C. Its identity and original machine-code span are unchanged.

### Single-change mutants

Each of 1,795 changes to the C of the twenty-eight routines was made alone and run through the row's checker: every constant plus one, every condition inverted, every simple statement removed.

| Result | Mutants |
|---|---|
| The checker reports a difference | 1,670 |
| The changed C never ends: its loop comes back to an identical state | 16 |
| The changed C does not compile | 75 |
| Not noticed | 34 |

SHA-256 of the result file: `5f027d8cbd1448bfab9e3acd0f1688398fed20ae69cb1762f6479e4089a02a84`. The first run left 36 unnoticed. Two of those were gaps in the cases of `OVL_001C_02E0` and `OVL_005E_2998`; one case with a note was added to each, no C was changed, and all unnoticed changes were run again.

The sixteen are in the loops of `OVL_001C_02E0` and `OVL_005E_2998`. Neither loop has an outside call, and the C variables used in it hold frame addresses that do not change, so the registers and the 1 MiB of RAM are its whole state. A probe at the head of the loop compares both with an earlier pass of the same call. In all sixteen a pass had exactly the state of an earlier one. With the same probe the two unchanged routines pass.

The 34, by line of the C file. The statements stay in the C because the original has them.

| Routine | Line of the C file | Why the checker cannot tell |
|---|---|---|
| `OVL_001C_02E0` | 48 | `AND` just before it set ZF the same way and CF to 0, and FLAGS are set again before the next use |
| `OVL_001C_02E0` | 74 | The register already holds this value |
| `OVL_001C_0817` | 31 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_001C_0817` | 37 | Reload of a pointer that is still in ES:DI. It would matter only if one of the writes since then, the `DEC` or the two pushes, had changed the stored pointer itself |
| `OVL_0038_176F` | 36, 42 | The branch tests the byte itself, and FLAGS are set again before use |
| `OVL_0038_176F` | 161 | The register already holds this value (CL is 4) |
| `OVL_0038_176F` | 163 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_005E_0000` | 41 | Reload of the pointer that was stored here just before from ES:DI |
| `OVL_005E_0000` | 43, 45, 47, 49, 101 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_005E_0000` | 75 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_005E_0000` | 105, 128, 131, 135 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_005E_0000` | 94 | Only the low byte of the sum is stored, AH is set again before use, and FLAGS are set again before use |
| `OVL_005E_0000` | 103 | The branch tests the byte itself, and FLAGS are set again before use |
| `OVL_005E_0000` | 104 | With 2 instead of 1, the value 1 is replaced by 1 |
| `OVL_005E_0000` | 116 | The branch tests AL itself, and FLAGS are set again before use |
| `OVL_005E_0000` | 132 | The variable already holds this byte; nothing was written since it was read |
| `OVL_005E_2998` | 40, 87, 90 | Reload of a pointer that is still in ES:DI; nothing was written since it was loaded |
| `OVL_005E_2998` | 79 | The register already holds this value |
| `OVL_005E_2998` | 92 | Reload of a pointer that is still in ES:DI. It would matter only if the write just before it had changed the stored pointer itself |
| `OVL_0086_19C3` | 26, 53 | The register already holds this value (AL is 0) |

## Rows with C but without an argument

Twelve more routines have C in the same change, at zero credit:

- **Merged documents name some of their state, but we have no argument yet:** `OVL_0038_0FAC` tests the words C+CCh/C+CEh of the active character ([RESIDENT_CHARACTER_LINK_FLAGS.md](RESIDENT_CHARACTER_LINK_FLAGS.md)), `OVL_006C_34DF` tests the video state `DS:4A1E` ([RES_0464_COMPOSE_08D4_CPU.md](RES_0464_COMPOSE_08D4_CPU.md)), and `OVL_009E_1656` writes and tests the latch `DS:6817` ([U38_CLEAR_CYCLE_2E08_CPU.md](U38_CLEAR_CYCLE_2E08_CPU.md)).
- **They have a document of their own, so the argument needs more work:** `OVL_001E_0401` ([U1E_TREAT_WOUNDS_0401_CPU.md](U1E_TREAT_WOUNDS_0401_CPU.md)), `OVL_001E_0751` ([U1E_NEUTRALIZE_POISON_0751_CPU.md](U1E_NEUTRALIZE_POISON_0751_CPU.md)), `OVL_001E_083A` ([U1E_REMOVE_CURSE_083A_CPU.md](U1E_REMOVE_CURSE_083A_CPU.md)) and `OVL_03C6_02D5` ([OVL_03C6_02D5_CPU.md](OVL_03C6_02D5_CPU.md)). They come in a later packet.
- **They only pass a pointer on:** `OVL_0086_1040`, `OVL_0086_2217`, `OVL_0086_2C09`. Each pushes the active character or the target pointer for a call and never reads the record. They are installed spell handlers and load a text, but neither is a use of game state.
- **They come in a later packet:** `OVL_0038_1A19`, `OVL_0038_1A4C`.

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
