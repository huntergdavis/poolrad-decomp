# U38 routine: readable handler at +0x23EC

`pr_u38_handler_23ec` is a hand-written translation of all 164 reachable bytes /
66 instructions at U38 `[23EC,2490)`, file `[11047,110EB)`. SHA-256:
`009714765585a5b4a4dfeafb8b98082e7a4f3d706c9e2aeb77529926e33e6328`.
Identity: accepted by the VP on PR #2333; see
[U38_EFFECT_SLOT_IDENTITIES.md](U38_EFFECT_SLOT_IDENTITIES.md).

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


## Values read after a callback

- `00BA:2199` (0x2419, returns 0x241E): reads **AL** (`or al,al` at 0x241E)
  and the flags from that OR via `jne 0x248A` (0x2420). DX not read. Stub
  returns unpredictable AX/DX with AH poisoned, then sets AL to 1 for mode 0 /
  0 for mode 1 (control-flow value).
- `00B0:0052` first (0x2437, returns 0x243C): reads **DS:6828** word
  (0x243C push) and **DS:6826** word (0x2440 push) from memory. No AX/DX/flags
  read. Stub mutates DS:6826/6828 to unpredictable values.
- `00B0:0048` (0x2451, returns 0x2456): reads **AL** (`xor ah,ah` at 0x2456
  preserves AL) then uses it in `shl ax,cl`/`add ax,0xF`. No DX/flags read.
  Stub returns unpredictable AX/DX (AH poisoned).
- `00B0:0052` second (0x2463, returns 0x2468): reads **DS:6828** word
  (0x2468 push) and **DS:6826** word (0x246C push) from memory. No AX/DX/flags
  read. Stub mutates DS:6826/6828 to unpredictable values.
- `0AF8:0B0B` (0x247A, returns 0x247F): no register/flag/global/memory read
  (next instruction overwrites AL). Stub still returns unpredictable AX/DX.
- `00BA:16EC` (0x2485, returns 0x248A): no read (epilogue follows). Stub still
  returns unpredictable AX/DX.
The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers two
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 23ec` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **48/48 cases** across two routes, three stack layouts, and eight seed variants per (route, layout). No
callee body, native game capture, live gameplay integration, or end-to-end
native parity is claimed.

## Harness parity

The harness has a per-row bit-coverage assertion (`--bit-coverage`). It covers all 14 entry CPU fields, the return CS and IP, the five argument words, both halves of the three record and node pointers, and the stub-returned AX, DX and FLAGS, all read back from the cases that actually run, with the exceptions listed in the harness. It does not measure the memory values that the branches test.

## Credit evidence

The strict credit for `OVL_0038_23EC` rests on `tests/recovered/check_overlay_u38_batch1.py 23ec`, which compares this hand-written C with the original instructions in 48 cases, over 1 MiB of RAM and all 14 CPU fields, with the called routines replaced by stubs. The generated label in `docs/re/credit_evidence_kind.csv` reads `batch16b_vm_insn_audit.py`, because that is what the checker registry finds for this id. That audit checks the generated lift, not this C, and is not the backing for this credit.
