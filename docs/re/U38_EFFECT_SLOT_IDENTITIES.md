# Unit 0x38 effect-table rows: identity arguments

This document gives the identity arguments for two handlers of the effect table at `DS:6828h`. Each row stands or falls on its own. The C, its checks and its limits are in each row's own document.

Standard: [two-factor identity](REVIEW_LANE_HANDOFF.md#identity-standard-two-factor-adopted-2026-10-20), with its table-entry rule. GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; unit 0x38 code starts at file offset EC5Bh.

## Status

| Row | Identity |
|---|---|
| `OVL_0038_1BA8` | accepted by the VP, 2026-12-22 (ruling on PR #2333) |
| `OVL_0038_23EC` | accepted by the VP, 2026-12-22 (ruling on PR #2333) |

## Bodies

| Row | Span in unit 0x38 | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_0038_1BA8` ([document](U38_HANDLER_1BA8.md)) | [1BA8h,1C8Dh) | 10803h | 229 | 86 | `b9c8e02ab99754575487bd7a3231c91f6ea3f21e9c226beb9f157c972058ac64` |
| `OVL_0038_23EC` ([document](U38_HANDLER_23EC.md)) | [23ECh,2490h) | 11047h | 164 | 66 | `009714765585a5b4a4dfeafb8b98082e7a4f3d706c9e2aeb77529926e33e6328` |

## Factor 1: reached from game code

Credited `OVL_0038_31A2` ([U38_EFFECTS_INSTALL_31A2.md](U38_EFFECTS_INSTALL_31A2.md)) installs both handlers. For each, it loads AX with the stub offset and DX with segment 0041h, then stores AX in the cell and DX in the next word. Slot = (cell - 6828h) / 4. Entry = (stub offset - 20h) / 5.

| Row | `MOV AX` | `MOV DX` | Store offset | Store segment | Cell | Slot | Stub | Entry | Relocated segment word |
|---|---|---|---|---|---|---|---|---|---|
| 1BA8 | +35C2h | +35C5h | +35C8h | +35CBh | `DS:6970h` | 82 | `0041:0174` | 68 | +35C6h |
| 23EC | +3603h | +3606h | +3609h | +360Ch | `DS:6984h` | 87 | `0041:018D` | 73 | +3607h |

A search of unit 0x38's code for the byte pairs of these four cell words finds one other match: 6970h at +2C13h, which lies in the data after the code of `OVL_0038_2BC8`. A computed address would not be found this way, and other units were not searched.

## Factor 2: operates on documented game state

**`OVL_0038_1BA8` walks the party list and reads each member's record.** It does not use its arguments for this.

| Step | Evidence |
|---|---|
| It loads the list head from `DS:5D96h/5D98h` | +1BAEh and +1BB1h. [U6F_PARTY_INSERT_1446_CPU.md](U6F_PARTY_INSERT_1446_CPU.md), the evidence document of credited `OVL_006F_1446`, defines this pair as the party list head |
| It follows each node's link at `+104h/+106h` until the pointer is null | +1C74h..+1C84h and +1BBBh..+1BC1h. The same document defines that link |
| It reads the node's bytes `+10Dh` and `+10Eh` | +1BDDh, +1BF6h and +1C04h. [RESIDENT_CHARACTER_FIELD_ZERO.md](RESIDENT_CHARACTER_FIELD_ZERO.md) documents both as character record bytes |

**`OVL_0038_23EC` stores and uses the unit's current-object pointer.**

| Step | Evidence |
|---|---|
| It takes a record from its argument at `[BP+0Ch]` and follows the far pointer at record `+108h`, then the far pointer at `+0Ah/+0Ch` of that object | +23F2h..+23FEh. [OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md) (entry 4) and [OVERLAY_UNIT38_WALK_ENTRIES.md](OVERLAY_UNIT38_WALK_ENTRIES.md) (entry 110) document this chain |
| It stores the result, Q, in `DS:6826h/6828h` | +2402h and +2405h. The same two documents define this pair as the unit's pointer Q |
| It passes Q to later calls by reading it back from `DS:6826h/6828h` | +2409h, +2422h, +243Ch and +2468h |

The accepted argument for credited `OVL_0038_1935` ([U38_HANDLER_1935.md](U38_HANDLER_1935.md)) rests on the same chain and the same store.

## Checks

`tests/recovered/check_overlay_u38_batch1.py` compares each row's C with the original instructions, over registers, FLAGS and memory, with the called routines replaced by stubs:

- `1ba8`: 168 cases, exit 0; `--bit-coverage 1ba8`: exit 0.
- `23ec`: 48 cases, exit 0; `--bit-coverage 23ec`: exit 0.

## Limits

- These arguments are static. They do not show that the dispatcher is ever called for slot 82 or slot 87.
- `DS:6826h/6828h` overlaps the table's base: 6828h is both Q's segment word and the address of slot 0, which the installer does not fill.
- Nothing is claimed about the called routines, or about the game meaning of the record bytes and constants.
