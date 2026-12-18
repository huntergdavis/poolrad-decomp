# U38 routine: readable handler at +0x23C2

`pr_u38_handler_23c2` is a hand-written translation of all 30 reachable bytes /
12 instructions at U38 `[23C2,23E0)`, file `[1101D,1103B)`. SHA-256:
`6449872ce0317073774b9d9a78fbfa478ac43711f766c821a3881e6befb89085`.
No identity or credit is claimed.

The model loads the far pointer at `[bp+0C/bp+0E]`, follows `+108h`, pushes the
far pointer at `+0Ch/+0Ah` of that inner object, pushes `02h`, then calls the
same-segment helper `CS:2122h` before returning. The routine returns with
`RETF 0Ah`.

The same-segment target `2122h` remains a host boundary. The host supplies
callee effects and the complete near/far return; the model checks returned CS:IP
and reports abort or unexpected transfer without rollback.

## Conditional branches

This routine has no conditional branches.

| Offset | Condition | Taken outcome | Not-taken outcome | Harness mode |
|---|---|---|---|---|
| (none) | — | — | — | mode 0 (single path) |


## Values read after a callback

No register, flag, DS global, or memory value is read after the sole callback
returns.

- `CS:2122` (0x23D8, returns 0x23DC): next instructions are `pop bp; retf 0xA`.
  AX, DX, flags, and memory are not read. Stub still returns unpredictable
  AX/DX (hardened harness path); no memory mutation needed.
The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers one
route, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 23c2` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **24/24 cases** across one route, three stack layouts, and eight seed variants per (route, layout). No
callee body, native game capture, live gameplay integration, or end-to-end
native parity is claimed.

## Harness parity

The harness has a per-row bit-coverage assertion (`--bit-coverage`) over the entry values AX, BX, CX, DX, SI, DI, ES, BP, the five argument words, the return CS and IP, the record and node pointer halves, and the stub-returned AX, DX and FLAGS, with the exceptions listed in the harness. It does not cover entry FLAGS, SP, DS, SS or the entry CS:IP, and it computes coverage from a parallel copy of the case values rather than from the values the cases run on; these gaps are tracked in issue #2289.
