# Unit 0x38 handlers in the shared C file: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP accepted both on 2026-12-22, on condition that the reviewers recompute the installer facts, which they did; the ruling is posted on PR #2338. The strict credit of these rows rests on the checker described under Checks, which runs the original instructions. The C of these handlers is in `src/recovered/overlay_u38_handler_18b5_cpu.c`, which holds several handlers. Each row stands or falls on its own.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; unit 0x38 code starts at file offset EC5Bh.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_0038_2556` ([document](U38_HANDLER_2556_CPU.md)) | [2556h,25A2h) | 111B1h | 76 | 35 | `c22d21cf383de60217d841a6e8d46f6e3c0fa18c5289dac8469149a471066bba` |
| `OVL_0038_30A5` ([document](U38_HANDLER_30A5_CPU.md)) | [30A5h,311Bh) | 11D00h | 118 | 41 | `87555bc0a67742ce0d25cfb777c911ac4639c5000967bdbd2683f2ec20a5020d` |

## Factor 1: reached from game code

Credited `OVL_0038_31A2` ([U38_EFFECTS_INSTALL_31A2.md](U38_EFFECTS_INSTALL_31A2.md)) installs both in the effect table at `DS:6828h`. Slot = (cell - 6828h) / 4. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | `MOV DX` | Store offset | Store segment | Cell | Slot | Stub | Entry | Relocated segment word |
|---|---|---|---|---|---|---|---|---|---|
| `OVL_0038_2556` | +362Ah | +362Dh | +3630h | +3633h | `DS:6994h` | 91 | `0041:019C` | 76 | +362Eh |
| `OVL_0038_30A5` | +383Fh | +3842h | +3845h | +3848h | `DS:6A38h` | 132 | `0041:0255` | 113 | +3843h |

In unit 0x38's code, the byte pairs of these four cell words occur only in these stores.

## Factor 2: operates on documented game state

**`OVL_0038_2556` tests the current spell ID and the latch byte.** It does not use its arguments for this.

| Step | Evidence |
|---|---|
| It compares `DS:681B` with 0Fh and branches on the result | +255Ch, +2561h. [DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md) defines the byte as the ID of the spell being resolved |
| Otherwise it tests bit 2 of `DS:6819` and branches on the result | +258Ch..+2593h. Credited handlers test the same byte ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md), entries 18, 77, 98 and 102). Its game meaning is not established |
| On either positive result it calls the unit's helper at +0000h with key 0, which clears `DS:6817` and `DS:6818` | +2567h, +2599h. [OVERLAY_UNIT38_HELPER_0000.md](OVERLAY_UNIT38_HELPER_0000.md) |

**`OVL_0038_30A5` tests the saved-game mode byte and updates an item record.**

| Step | Evidence |
|---|---|
| It compares `DS:49F3` with 5 and calls resident `00BA:2B88` only when they are equal | +30EFh, +30F4h. [DOS_SAVGAM.md](../formats/DOS_SAVGAM.md) documents `DS:49F3` as the mode byte, loaded from SAVGAM offset 3207h |
| It reads byte +3Dh of the item record that its argument points to, and uses its low and high nibbles separately | +30C2h, +30DDh. [OVL_009E_0000_INDEX_REACHABILITY.md](OVL_009E_0000_INDEX_REACHABILITY.md), section 3, documents +3Dh as an item effect byte |
| It compares the low nibble with byte +A0h of the actor record, and skips the update when they are equal | +30CBh, +30D0h. The meaning of +A0h is not established |
| It clears byte +34h of the item record, and writes 8 to `DS:6819` and 1 to `DS:6821` | +30D5h, +30EAh, +3110h |

The mode byte alone was accepted for `RES_00BA_16EC` ([RES_00BA_16EC_CLOSURE_IDENTITY.md](RES_00BA_16EC_CLOSURE_IDENTITY.md)).

## Checks

`tests/recovered/check_overlay_u38_shared_handlers.py ROW` runs the original instructions of the whole relocated unit next to the C, and compares 1 MiB of RAM, all 14 CPU fields and the state at every outside call.

| Row | Cases | Instructions reached | Original code that also runs | Stubs |
|---|---|---|---|---|
| `2556` | 270 | 35 of 35 | the helper at +0000h and the string copy `0AF8:0B0B` | `00BA:16EC` |
| `30a5` | 126 | 41 of 41 | none | `00BA:2B88`, `00B0:007F` |

Wrong versions of the C, each with one change, all failed: 13 for `2556` and 17 for `30a5`. They include wrong addresses and constants, neighbouring bit masks, word compares in place of byte compares, inverted branches, and values kept across a call.

## Limits

- The arguments are static. They do not show that the dispatcher ever reaches slot 91 or slot 132.
- Nothing is claimed about the stubbed routines, or about what the handlers mean in play.
- The checker does not cover the C's own stops for a refused call, a wrong return address or damaged call bytes.
