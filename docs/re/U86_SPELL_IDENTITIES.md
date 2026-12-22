# Unit 0x86 spell handlers: identity arguments for +10E9h, +1123h and +1822h

Identity arguments under the two-factor standard in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP accepted all three on 2026-12-22; the ruling is posted on PR #2335. The strict credit of these rows rests on the test described under Checks, which compares the C with the generated lift of the original bytes, not directly with the original instructions. [DS_681B_SPELL_ID.md](DS_681B_SPELL_ID.md) defines the spell ID byte and covers 13 more handlers of the same shape, covered in [U86_SPELL_IDENTITIES_2.md](U86_SPELL_IDENTITIES_2.md).

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; unit 0x86 code starts at file offset 27018h.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_0086_10E9` ([document](U86_DETECTION_10E9_CPU.md)) | [10E9h,1116h) | 28101h | 45 | 25 | `472198e319531a4e79d811afba7bbe309e854615bc34f932c01ab69a7cab1e96` |
| `OVL_0086_1123` ([document](U86_PROTECTION_1123_CPU.md)) | [1123h,1150h) | 2813Bh | 45 | 25 | `d649e598c6d989eafa115393a2957814dab35bd8ad5f1314e6e846bb73870a9f` |
| `OVL_0086_1822` ([document](U86_SILENCE_1822_CPU.md)) | [1822h,184Fh) | 2883Ah | 45 | 25 | `30ea689fc89682578511cff4d78f11179301b414b3f93573cfefa2f9dad5964b` |

## Factor 1: reached from game code

Credited `OVL_0086_3413` ([U86_PROCVARS_3413.md](U86_PROCVARS_3413.md)) installs each handler in the table of spell handlers. `OVL_0086_0C20` calls through that table at +0EBDh. Stub offset = `20h + 5*entry`; spell ID = (cell - `6B84h`) / 4. The segment word of every installed pointer is `0096h`, the unit's stub segment, and is relocated.

| Function | Stub | Entry | Cells (spell IDs) | Offset-word stores in `OVL_0086_3413` |
|---|---|---|---|---|
| `OVL_0086_10E9` | `0096:006B` | 15 | 6B98h (5), 6BB0h (11), 6BCCh (18), 6BDCh (22), 6BF8h (29) | +3474h, +34C2h, +351Dh, +3551h, +35ACh |
| `OVL_0086_1123` | `0096:0070` | 16 | 6B9Ch (6), 6BA0h (7), 6BC4h (16), 6BC8h (17), 6C54h (52), 6C58h (53), 6C5Ch (54) | +3481h, +348Eh, +3503h, +3510h, +36D7h, +36E4h, +36F1h |
| `OVL_0086_1822` | `0096:00B1` | 29 | 6BE8h (25) | +3578h |

## Factor 2: operates on documented game state

Each body loads `DS:681B`, the ID of the spell being resolved, with its own instruction and passes it as the first of five words to the unit's shared worker at +08C3h. The load does not depend on an argument. The other four words have a zero low byte and keep the entry AH. Each body also copies the string literal that precedes it into its stack frame and passes a far pointer to the copy.

| Function | Load of `DS:681B` | Literal | Destination | Copy call | Worker call |
|---|---|---|---|---|---|
| `OVL_0086_10E9` | +10EFh | CS:10DDh | [BP-0Ch] | +1109h | +110Fh |
| `OVL_0086_1123` | +1129h | CS:1116h | [BP-0Dh] | +1143h | +1149h |
| `OVL_0086_1822` | +1828h | CS:1816h | [BP-0Ch] | +1842h | +1848h |

The weak point: the body passes the ID on and does not test or change it. The argument rests on the body reading a documented global itself, not on receiving it.

## Checks

`tests/recovered/test_overlay_u86_spell_callers.c` runs each C model against the generated lift of the same bytes: nine cases per function, comparing all 14 CPU fields, 1 MiB of RAM and the state at the worker call, plus two error checks per function. For each function, six wrong versions of the C failed the test: a wrong spell ID address, a nonzero option byte, a wrong final return, a wrong literal offset, a cleared AH, and a smaller stack frame.

## Limits

- The test compares with the lift, not directly with the original instructions. The older original-byte replays described in the function documents are not in the repository's test suite.
- The worker at +08C3h is a stub in the test. Nothing is claimed about it, or about what any spell does.
- Entry FLAGS in the test always have reserved bit 1 set, as on the 8086. The lift forces that bit and the models keep it as given.
- Of these 13 spell IDs, only ID 5 has a retained capture of the original game reaching its handler.
