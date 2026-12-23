# Unit 0x38 handlers +05EBh, +0775h, +0B1Bh and +0C4Bh: identity arguments

Identity arguments under the two-factor standard, with its table-entry rule, in [REVIEW_LANE_HANDOFF.md](REVIEW_LANE_HANDOFF.md). The VP accepted all four at `39b56f63` on 2026-12-22; the ruling is posted on PR #2339. The strict credit of these rows rests on the checkers listed under "C and checks", which run the original instructions. Each row stands or falls on its own.

GAME.OVR SHA-256 `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`; unit 0x38 code starts at file offset EC5Bh.

## Bodies

| Function | Span | File offset | Bytes | Instructions | SHA-256 |
|---|---|---|---|---|---|
| `OVL_0038_05EB` | [05EBh,0647h) | F246h | 92 | 35 | `bb3ec9bf7f2ef1f80d82faafc0273eabeb727253daf7de13a36337386856421c` |
| `OVL_0038_0775` | [0775h,07D2h) | F3D0h | 93 | 40 | `6173186b01c7030bf0becfca1ad439d5eba8da5bf5f6526dbef8200c3a1e817b` |
| `OVL_0038_0B1B` | [0B1Bh,0BACh) | F776h | 145 | 47 | `267792d56c52855703d8e35c99ca6ffb5a90f3a97fb3f3e0d14c5cbbc2e9195d` |
| `OVL_0038_0C4B` | [0C4Bh,0CA8h) | F8A6h | 93 | 37 | `0a0640175f1273dac34d180a437f9eae7d0957b21264332f6f3bc80e19f07575` |

## Factor 1: reached from game code

Credited `OVL_0038_31A2` ([U38_EFFECTS_INSTALL_31A2.md](U38_EFFECTS_INSTALL_31A2.md)) installs each handler in the effect table at `DS:6828h`. Slot = (cell - 6828h) / 4. Stub offset = 20h + 5 * entry.

| Function | `MOV AX` | `MOV DX` | Store offset | Store segment | Cell | Slot | Stub | Entry | Relocated segment word |
|---|---|---|---|---|---|---|---|---|---|
| `OVL_0038_05EB` | +325Bh | +325Eh | +3261h | +3264h | `DS:6864h` | 15 | `0041:0066` | 14 | +325Fh |
| `OVL_0038_0775` | +32B6h | +32B9h | +32BCh | +32BFh | `DS:6880h` | 22 | `0041:0084` | 20 | +32BAh |
| `OVL_0038_0B1B` | +3338h | +333Bh | +333Eh | +3341h | `DS:68A8h` | 32 | `0041:00A7` | 27 | +333Ch |
| `OVL_0038_0C4B` | +3393h | +3396h | +3399h | +339Ch | `DS:68C4h` | 39 | `0041:00C5` | 33 | +3397h |

Each cell address, and the address two bytes after it for the segment word, is written only here: in unit 0x38's code, each of these eight 16-bit addresses (`6864h`, `6866h`, `6880h`, `6882h`, `68A8h`, `68AAh`, `68C4h`, `68C6h`) occurs as a byte pair exactly once, in its store. The stub offsets are ordinary small numbers and do occur elsewhere.

## Factor 2: operates on documented game state

A handler gets two far pointers from the dispatcher. At [BP+8] is the effect node, called N here, and at [BP+0Ch] a character record, called C. Documents that fix what these handlers use:

- **N+3** is a payload byte of the 9-byte effect node. Credited `OVL_009E_0E52` writes it when it creates a node ([U9E_LIST_APPEND_0E52_CPU.md](U9E_LIST_APPEND_0E52_CPU.md)). The accepted identity of `OVL_0038_14EB` ([U38_HANDLER_14EB.md](U38_HANDLER_14EB.md)) rests on the same byte.
- **`DS:681F`** is the gate of credited `OVL_0038_001F`: when it is not 0, that helper creates no node ([U38_GATED_APPEND_001F_CPU.md](U38_GATED_APPEND_001F_CPU.md)).
- **C+10Eh** is the byte by which credited `RES_00BA_23DB` counts the party ([RESIDENT_PARTY_COUNT.md](RESIDENT_PARTY_COUNT.md)). The accepted identity of `OVL_0038_0400` rests on it ([OVL_0038_0400_CPU.md](OVL_0038_0400_CPU.md)).
- **`DS:49F3`** is the saved-game mode byte ([DOS_SAVGAM.md](../formats/DOS_SAVGAM.md)).

| Function | What the body itself does with that state | Where |
|---|---|---|
| `OVL_0038_05EB` | compares the mode byte `DS:49F3` with 5, and calls resident `00BA:0767` only when they differ. Also reads N+3 | +062Fh, +0634h; +05FAh |
| `OVL_0038_0775` | sets the gate `DS:681F` to 1 before its call to `00B0:002A` and back to 0 after it | +07AEh, +07C7h |
| `OVL_0038_0B1B` | sets C+10Eh to the high four bits of N+3. Tests the gate `DS:681F`, and skips a message and a call to +0058h when it is set | +0B4Fh..+0B5Ch; +0B29h, +0B2Eh |
| `OVL_0038_0C4B` | tests bit 4 of N+3 and branches on it. When the bit is clear it sets it, so its message and count happen once per node. Also doubles `DS:681A`, which effect-table entry 36 halves ([OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md)) | +0C54h..+0C6Dh; +0C98h..+0C9Fh |

**Weakest row: `OVL_0038_0775`.** The only documented state its body uses is the gate byte, and it writes that byte without testing it. Both record pointers are either forwarded or unused.

## C and checks

| Function | C | Author | Checker | Cases | Instructions reached |
|---|---|---|---|---|---|
| `OVL_0038_05EB` | `overlay_u38_handler_05eb.c` | flint-v1.1 (free, OpenRouter) | `check_overlay_u38_batch1.py 05eb` | 144 | 35 of 35 |
| `OVL_0038_0775` | `overlay_u38_handler_0775_dos16.c` | Qwen3.8-Flash-Next Coder, run locally | `check_dos16_handlers.py OVL_0038_0775` | 44 | 40 of 40 |
| `OVL_0038_0B1B` | `overlay_u38_handler_0b1b_dos16.c` | the same Qwen model | `check_dos16_handlers.py OVL_0038_0B1B` | 42 | 47 of 47 |
| `OVL_0038_0C4B` | `overlay_u38_handler_0c4b_dos16.c` | the same Qwen model | `check_dos16_handlers.py OVL_0038_0C4B` | 43 | 37 of 37 |

Both checkers run the original instructions and the C from the same state. They compare 1 MiB of RAM, all 14 CPU fields and the state at every outside call. Outside calls are stubs.

The authors had the disassembly of their routine. The coordinator wrote the checkers, the shared helpers in `src/recovered/dos16.h`, the public functions around Qwen's routines, the C test `test_dos16_handlers.c` and this document.

Each C file was also changed in one place at a time. For the three `dos16` routines the changes were every constant plus 1, every branch inverted, and every register load, push, compare and memory write removed; for `OVL_0038_05EB` they were 23 chosen ones. 17 removals did not compile and are not counted. The checkers rejected all others but these 11, which make no difference unless a write lands on the routine's own stack frame:

- `OVL_0038_0B1B`: any one of the eight later reloads of the character pointer removed.
- `OVL_0038_0C4B`: either of the two reloads of the node pointer removed.
- `OVL_0038_0C4B`: `OR AL,AL` removed. The `AND` before it leaves the same flags.

## Limits

- An outside routine returns with the caller's BP; otherwise the C stops with `PR_DOS16_TRANSFER` ([DOS16_OUTSIDE_CALLS.md](DOS16_OUTSIDE_CALLS.md)).
- The arguments are static. They do not show that the dispatcher ever reaches slot 15, 22, 32 or 39.
- The dispatcher `OVL_009E_0000` is not credited. The argument rests on its table's installer.
- The type of N varies by caller, as [OVERLAY_UNIT38_EFFECT_ENTRIES.md](OVERLAY_UNIT38_EFFECT_ENTRIES.md) records. N+3 is a node byte when the caller passes an effect node.
- Nothing is claimed about the called routines, or about what the handlers mean in play.
- AF after `SHL` or `SHR` is undefined. In `OVL_0038_0C4B` it is still visible at the return. The C sets it to 1, which is the project's rule; the checker builds the C with 0, as Unicorn leaves it. So this flag is not checked. No other flag is exempt.
- No case places a record over the routine's own stack frame on purpose.
