# Nine more routines with C on main: identity arguments, and names without one

Five of the nine have an identity argument under the two-factor standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). For the other four nothing documented was found; the VP approved them by name as rows without a game identity ([CREDIT_WITHOUT_IDENTITY.md](CREDIT_WITHOUT_IDENTITY.md)). Each row stands or falls on its own. The C was merged earlier and does not change here.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_001E_0013` | [0013h,0076h) | 458Ah | 99 | 42 | `e8bcdf2d84bbe3bb2972cb9170ba20320fb645e51f99812dc3cf30303ee4c48d` |
| `OVL_001E_0249` | [0249h,02CFh) | 47C0h | 134 | 53 | `890addb4c132979eee837e1865454067ae9e3ac6786fae83c51cb71deb1da8c4` |
| `OVL_0086_1040` | [1040h,106Bh) | 28058h | 43 | 19 | `4291c6c49f3f9ec72464c21c31939a3e6031b91d5fb539ac2c8d89e9722c447d` |
| `OVL_0086_2217` | [2217h,2254h) | 2922Fh | 61 | 25 | `280fea8e1713235d2d1b01273ad3ba4516d45e3005684b7ef6815d724ed9694f` |
| `OVL_0086_2C09` | [2C09h,2C37h) | 29C21h | 46 | 21 | `763c3a1a078dc7e2262f1929a33afa98205a9133ba64104dd4d368327cc5f1f7` |
| `OVL_0086_2E4D` | [2E4Dh,2ED9h) | 29E65h | 140 | 56 | `b3275233af3456189f049a245a3b667deed71df8baff848582735616a071a41c` |
| `OVL_0086_2FD0` | [2FD0h,301Dh) | 29FE8h | 77 | 34 | `27a004326a280c47f7b45c0d34d9bf56b8cc384a9c9db36df06f735c50414e1d` |
| `OVL_03C6_00E3` | [00E3h,0105h) | 3081Dh | 34 | 17 | `ef7cbd4711c8a9a217975236f84b5647a8c5cf95050040bd56e9ce5acdef61b0` |
| `OVL_03CE_0022` | [0022h,00F1h) | 31A8Eh | 207 | 76 | `a5b556a0e92d93a9734a8f26f8775c34ad0a7bb6e5fb9cd3099b8d3266df482a` |

## Factor 1: reached from game code

### Stored in a handler table by a credited installer

`OVL_0086_3413` stores the spell handlers ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)) and has strict credit; spell ID = (cell - 6B84h) / 4. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | Cell | Spell ID | Stub | Entry |
|---|---|---|---|---|---|
| `OVL_0086_1040` | +3447h | `DS:6B8Ch` | 2 | `0096:005C` | 12 |
| `OVL_0086_2217` | +360Eh | `DS:6C18h` | 37 | `0096:00E8` | 40 |
| `OVL_0086_2C09` | +36F8h | `DS:6C60h` | 55 | `0096:011F` | 51 |
| `OVL_0086_2E4D` | +371Fh | `DS:6C6Ch` | 58 | `0096:012E` | 54 |
| `OVL_0086_2FD0` | +3753h | `DS:6C7Ch` | 62 | `0096:0142` | 58 |

### Called directly

Every far call carries a relocation on its segment word, and every site is an instruction reached from its caller's entry.

| Function | Call sites | Caller status |
|---|---|---|
| `OVL_001E_0013` | near, `OVL_001E_0249` +0284h; near, `OVL_001E_02ED` +0355h; near, `OVL_001E_0510` +056Ah; near, `OVL_001E_0751` +079Dh; near, `OVL_001E_083A` +08C2h; near, `OVL_001E_0928` +0956h | `game_evidenced`; `game_evidenced`; `game_evidenced`; strict credit; strict credit; strict credit |
| `OVL_001E_0249` | near, `OVL_001E_09D7` +0B8Ch | `game_evidenced` |
| `OVL_03C6_00E3` | far (stub `03E0:002A`), `OVL_006C_382D` +385Ah; far (stub `03E0:002A`), `OVL_0077_0AB3` +0D10h | `game_evidenced`; `game_evidenced` |
| `OVL_03CE_0022` | far (stub `03E9:0025`), `OVL_001C_0C74` +0D18h; far (stub `03E9:0025`), `OVL_001C_179B` +1852h; far (stub `03E9:0025`), `OVL_0033_1244` +1266h, +1282h, +129Ch | `game_verified`; strict credit; strict credit |

The classes are those of [function_backlog_reconciliation.csv](function_backlog_reconciliation.csv), "strict credit" is from [strict_full_c_addresses.csv](strict_full_c_addresses.csv), both before this credit.

## Factor 2: operates on documented game state

| Function | What it is | What the body itself does | Where |
|---|---|---|---|
| `OVL_001E_0249` | "Cure Blindness" | Asks `RES_00BA_2199` for a node with key 21h in the effect list ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)) of the active character `DS:5D92/5D94` ([NEAR_ONLY_GAME_SEGMENT_IDENTITY.md](NEAR_ONLY_GAME_SEGMENT_IDENTITY.md), row `27D9`). If there is none, passes "is not blind." to unit 0x1E `+0013` and keeps its answer; otherwise the answer is 59h. If the answer is 59h, passes "Cure Blindness" and 3E8h to `+00BF`. If that returns 59h too, calls `00B0:002A`, which looks for a node with key 21h in that list by itself, because the pointer it gets is null, and removes it if there is one. So the call also runs when the first search found nothing and `+0013` returned 59h; then there is no node to remove | +025Ah..+0271h; +0273h..+0287h; +028Bh..+02B3h; +02B5h..+02C6h |
| `OVL_0086_2217` | "can see" | Passes the target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) and key 21h to `00B0:006B`, which is `OVL_009E_1081`: it searches the effect list ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)) of that record for the key, has the node removed and returns 1, or returns 0 ([SEVEN_OVERLAY_ROUTINES_IDENTITIES.md](SEVEN_OVERLAY_ROUTINES_IDENTITIES.md)). Only if the result is not 0, passes the target, 1 and "can see" to `00BA:1FEB`. The body has no call of the removal routine of its own | +221Dh..+222Fh; +2231h..+224Bh |
| `OVL_0086_2E4D` | "is Healed" | Passes the target `DS:6C95/6C97` ([U_MIXED_HELIUM_1_IDENTITIES.md](U_MIXED_HELIUM_1_IDENTITIES.md)) and key 37h to `00B0:006B`, which is `OVL_009E_1081` ([SEVEN_OVERLAY_ROUTINES_IDENTITIES.md](SEVEN_OVERLAY_ROUTINES_IDENTITIES.md)). Two paths. If the result is not 0: sets `DS:681F` to 1, calls `00B0:002A` for the target with key 16h and a null pointer, which removes the first node with that key from the effect list ([EFFECT_LIST_NODE.md](EFFECT_LIST_NODE.md)) of the target if there is one, sets `DS:681F` to 0 and ends. If the result is 0: calls unit 0x86 `+228A` and ends if that does not return 0; otherwise passes the target, what `00B0:0048` returns for 1 and 4, plus 8, and 0 to `00B0:0089`, and if that does not return 0, the target, 1 and "is Healed" to `00BA:1FEB` | +2E53h..+2E65h; +2E67h..+2E82h; +2E89h..+2E8Fh; +2E91h..+2EB4h; +2EB6h..+2ED0h |
| `OVL_03C6_00E3` | Sets two palette registers in one display mode | Compares the display byte `DS:4A1E` ([RESIDENT_VIDEO_INIT_4426.md](RESIDENT_VIDEO_INIT_4426.md)) with 1. Only if it is 1, passes 0 and 8, then 8 and 0, to `0464:2A0D` | +00E6h..+00EBh; +00EDh..+00FEh |
| `OVL_03CE_0022` | Loads a picture block into the 24x24 tile set | Copies the caller's text. If the byte at `[BP+8]` is above 7Fh, prints an error text and calls `0899:0000`. Loads a picture block with `0464:0111` into a pointer in its frame, and if `DS:5E52/5E54` is not null, copies its data, byte +8 times word +11h of the block, to the tile set at `DS:5E52`, at +17h plus the byte at `[BP+8]` times that word. `OVL_03CE_00F1` (strict credit) draws tiles from this set ([OVL_03CE_00F1_CPU.md](OVL_03CE_00F1_CPU.md)) | +003Dh..+0055h; +0064h..+0083h; +0088h..+00ABh; +00AFh..+00D6h |

## Without a game identity, by name

| Name | Looked for, not found |
|---|---|
| `OVL_001E_0013` | Passes the active character and the caller's text to `00BA:16EC`, passes "cast cure anyway: " with 0Dh, 0Ah and 0Fh to `03C5:0039` and returns what that returns. It reads the pointer `DS:5D92/5D94` only to pass it on. No field |
| `OVL_0086_1040` | Passes the active character `DS:5D92/5D94` to `00BA:23B7`, and what that returns with "is Cursed" to unit 0x86 `+0F4F`. Reads the pointer only to pass it on. No field |
| `OVL_0086_2C09` | Passes the active character `DS:5D92/5D94` to `00BA:23B7`, and 27h and what that returns with "is Slowed" to unit 0x86 `+2764`. Reads the pointer only to pass it on. No field |
| `OVL_0086_2FD0` | Passes the target `DS:6C95/6C97` and what `00B0:0048` returns for 2 and 4, plus 2, and 0 to `00B0:0089`. If that does not return 0, passes the target, 1 and "is Healed" to `00BA:1FEB`. Reads the pointer only to pass it on. No field |

### Texts

Pascal strings in the code segment of the routine's unit. The body loads each offset.

| Function | Text offset | Text |
|---|---|---|
| `OVL_001E_0013` | 0000h | `cast cure anyway: ` |
| `OVL_001E_0249` | 022Ch | `is not blind.` |
| `OVL_001E_0249` | 023Ah | `Cure Blindness` |
| `OVL_0086_1040` | 1036h | `is Cursed` |
| `OVL_0086_2217` | 220Fh | `can see` |
| `OVL_0086_2C09` | 2BFFh | `is Slowed` |
| `OVL_0086_2E4D` | 2E43h | `is Healed` |
| `OVL_0086_2FD0` | 2FC6h | `is Healed` |
| `OVL_03CE_0022` | 0000h | `Start range error in Load24x24Set` |

## Checks

`check_dos16_handlers.py ROW` passes for all nine, 405 cases, with every instruction reached by cases that run to the end.

Two readers compared the whole C of each row with every original instruction, first to last: claude-opus-5-5 and Gemini Helium, on 2026-12-24. Each constant plus one, each condition inverted and each simple statement removed, one at a time: for eight rows the checker notices every such change that compiles. For `OVL_03CE_0022` it does not notice three removals, by line of the C file:

| Line | Why the checker cannot tell |
|---|---|
| 100 | Reload of the pointer at `[BP-104h]`, which is still in ES:DI; nothing was written since |
| 107 | The same reload. The only write since is the product at +009Ah to `[BP-106h]`, the word just below the pointer, so it does not change it |
| 117 | DI still holds the offset word of that pointer; the write at +00ABh goes to `[BP-108h]` |

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that any path is taken in play.
- Nothing is claimed about the called routines beyond the documents cited.
