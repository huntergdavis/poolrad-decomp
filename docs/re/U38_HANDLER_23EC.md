# U38 routine: readable handler at +0x23EC

`pr_u38_handler_23ec` is a hand-written translation of all 164 reachable bytes /
66 instructions at U38 `[23EC,2490)`, file `[11047,110EB)`. SHA-256:
`009714765585a5b4a4dfeafb8b98082e7a4f3d706c9e2aeb77529926e33e6328`.
No identity or credit is claimed.

The model loads the far pointer at `[bp+0C/bp+0E]`, follows `+108h`, copies the
far pointer at `+0Ah/+0Ch` into `DS:6826h/6828h`, then calls `00BA:2199h`. If
that call returns a non-zero AL the routine returns immediately. Otherwise it
calls `00B0:0052h`, `00B0:0048h`, computes `(AL<<4)+0Fh` and calls
`00B0:0052h` again, loads a string via `0AF8:0B0Bh`, and displays it via
`00BA:16ECh` before returning. The routine uses a 10h-byte local frame and every
normal path returns with `RETF 0Ah`.

The far targets (`2199`, `0052`, `0048`, `0B0B`, `16EC`) remain host boundaries.
The host supplies callee effects and complete far returns; the model checks
returned CS:IP and reports abort or unexpected transfer without rollback.

## Conditional branches

| Offset | Condition | Taken outcome | Not-taken outcome | Harness mode (taken) | Harness mode (not taken) |
|---|---|---|---|---|---|
| 0x2420 | `jne 0x248A` (`or al,al`) | skip body to exit | continue into body | 0 | 1 |

Mutant test: the C condition for 0x2420 was temporarily replaced with `1` and
then `0` in a scratch copy; the parity harness failed for both mutants.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers two
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 23ec` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **6/6 cases** across two routes and three stack layouts. No
callee body, native game capture, live gameplay integration, or end-to-end
native parity is claimed.
