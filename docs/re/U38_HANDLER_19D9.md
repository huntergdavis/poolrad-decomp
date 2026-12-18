# U38 routine: readable handler at +0x19D9

`pr_u38_handler_19d9` is a hand-written translation of all 64 reachable bytes /
26 instructions at U38 `[19D9,1A19)`, file `[10819,10859)`. SHA-256:
`e9e4b2dd61908e296217aa7d7e6fe79d427a67860495110e76b80c7bcc6cb938`.
No identity or credit is claimed.

The model loads the record far pointer at `[bp+0xC]/[bp+0xE]` and the other
argument far pointer at `[bp+0x8]/[bp+0xA]`. It reads byte `+0x11B` of the
record, pushes it, and calls the far probe at `00B0:008E` (segment fixup at
`+0x19F1`). The probe returns AL in `{0,1}`; a nonzero AL returns directly.
On zero, the wrapper pushes the record pointer again, pushes key `0x4E`,
pushes byte `+0x03` of the other argument, pushes word `1`, and near-calls
U38 `+0x001F` (gated append). It stores the returned AL at `[bp-1]` and returns
with `RETF 0Ah`.

The far probe `00B0:008E` and the near gated append `+001F` remain host
boundaries. The host supplies callee effects and complete returns; the model
checks returned CS:IP and reports abort or unexpected transfer without rollback.

The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers two
routes (probe nonzero / probe zero), abort, transfer, and argument checks,
including explicit verification of pushed argument bytes for both calls.
`tests/recovered/check_overlay_u38_batch1.py 19d9` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **48/48 cases** across two routes, three stack layouts, and eight seed variants per (route, layout). Loaded
far-call segment words are relocated in both models. No callee body, native game
capture, live gameplay integration, or end-to-end native parity is claimed. The harness has a per-row bit-coverage assertion (`--bit-coverage`) over the entry values AX, BX, CX, DX, SI, DI, ES, BP, the five argument words, the return CS and IP, the record and node pointer halves, and the stub-returned AX, DX and FLAGS, with the exceptions listed in the harness. It does not cover entry FLAGS, SP, DS, SS or the entry CS:IP, and it computes coverage from a parallel copy of the case values rather than from the values the cases run on; these gaps are tracked in issue #2289.

Mutant sensitivity (all mutants fail parity; M2, M7, M9, M10 also fail C test):
- M2: record byte offset `0x11B` -> `0x11A` — FAIL (parity, C test)
- M7: other byte offset `0x03` -> `0x02` — FAIL (parity, C test)
- M9: record read replaced by constant `0` — FAIL (parity, C test)
- M10: other read replaced by constant `0` — FAIL (parity, C test)

## Conditional branches

| Offset | Condition | Taken outcome | Not-taken outcome | Harness mode |
|---|---|---|---|---|
| `+0x19F5` | `OR AL,AL` / `JNE 0x1A13` | AL != 0: skip gated append, jump to epilogue | AL == 0: fall through to gated append setup | mode 0 (zero), mode 1 (nonzero) |

## Values read after a callback

- After `00B0:008E` returns (at `+0x19F3`): `AL` is read by `OR AL,AL`. The stub returns AL in `{0,1}` per mode.
- After `+001F` returns (at `+0x1A10`): `AL` is read and stored to `[bp-1]`. Stub returns unpredictable AL (hardened harness path); no memory mutation needed.
