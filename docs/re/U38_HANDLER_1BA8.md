# U38 routine: readable handler at +0x1BA8

`pr_u38_handler_1ba8` is a hand-written translation of all 229 reachable bytes /
86 instructions at U38 `[1BA8,1C8D)`, file `[10803,108E8)`. SHA-256:
`b9c8e02ab99754575487bd7a3231c91f6ea3f21e9c226beb9f157c972058ac64`.
Identity: accepted by the VP on PR #2333; see
[U38_EFFECT_SLOT_IDENTITIES.md](U38_EFFECT_SLOT_IDENTITIES.md).

The model loads the far pointer at `DS:5D96h/5D98h` into the local `[bp-4]/[bp-2]`
chain. While the pointer is non-null it calls `00B0:002Ah`, then checks byte
`+10Dh` of the current node: when zero it skips to the next node; otherwise it
calls `00BA:23B7h` and compares AL to byte `+10Eh`. On a match it computes a
bonus byte from `[DS:6814h + index]` and byte `+2Eh`, calls `00B0:0043h`,
`00B0:0048h`, `0AF8:0B0Bh`, and `00B0:0084h`, then advances through the `+104h`
next pointer. It returns with `RETF 0Ah` after restoring SP from BP.

All far targets (`002A`, `23B7`, `0043`, `0048`, `0B0B`, `0084`) remain host
boundaries. The host supplies callee effects and complete far returns; the model
checks returned CS:IP and reports abort or unexpected transfer without rollback.

## Conditional branches

| Offset | Condition | Taken outcome | Not-taken outcome | Harness mode (taken) | Harness mode (not taken) |
|---|---|---|---|---|---|
| 0x1BC1 | `jne 0x1BC6` (ptr OR != 0) | enter loop body | exit loop | 1 to 6 (first iteration) | 0; 1 to 6 (last iteration) |
| 0x1BE3 | `jne 0x1BE8` (byte es:[di+10Dh] != 0) | continue body | skip to next node | 2,3,4,6 | 1,5 |
| 0x1BFB | `jne 0x1C71` (AL != es:[di+10Eh]) | skip to next node | continue to bonus/calls | 2 | 3,4,6 |
| 0x1C11 | `jb 0x1C16` (byte [ds:di+6814h] < 6) | skip increment | increment [bp-5] | 3 | 4,6 |
| 0x1C1E | `jne 0x1C24` (byte es:[di+2Eh] != 7) | skip add | add 2 to [bp-5] | 3,6 | 4 |

Mutant test: each of the five conditionals above was forced true and then false in a
scratch copy of the C. Nine variants failed the 1ba8 parity harness. The tenth
removes the only loop exit (0x1BC1) and does not terminate, so it was stopped by a
time limit.

Further mutants, all rejected by the harness: testing `+10Eh` instead of `+10Dh`
at 0x1BE3 (mode 5), zero-extending the table index instead of sign-extending it
(mode 6), and moving the compared constants 6 and 7 by one or widening the
equality test (modes 3, 4 and 6 use values next to the constants), and reading
a word instead of a byte at 0x1C11 (mode 3) or 0x1C1E (mode 4).


## Values read after a callback

- `00B0:002A` (0x1BD5, returns 0x1BDA): reads node byte **es:[di+0x10D]** from
  memory through pointer [bp-4]/[bp-2] (`cmp byte ptr es:[di+0x10D],0` at
  0x1BDD). No AX/DX/flags read. Stub mutates +10D to a mode-consistent value
  (0 for modes 1 and 5, 0xA5 for modes 2-4 and 6) so a cached read diverges.
- `00BA:23B7` (0x1BEE, returns 0x1BF3): reads **AL** (`cmp al,es:[di+0x10E]`
  at 0x1BF6) and node byte **es:[di+0x10E]** (memory through pointer) at
  0x1BF6 and again at 0x1C04; reads **DS:[0x6814+index]** (DS global, index
  from +10E) at 0x1C0C; reads **es:[di+0x2E]** (memory through pointer) at
  0x1C19. No DX read. Stub returns unpredictable AX/DX with AH poisoned, then
  sets AL to 2 for modes 3-4, 80h for mode 6, 0 otherwise; stub mutates +10E, DS:6814+index,
  and +2E to mode-consistent non-init values.
- `00B0:0043` (0x1C31, returns 0x1C36): reads **AL** (`mov [bp-6],al` at
  0x1C36). No DX/flags/memory read. Stub returns unpredictable AX/DX (AH
  poisoned).
- `00B0:0048` (0x1C48, returns 0x1C4D): reads **AL** (`xor ah,ah` at 0x1C4D
  preserves AL). No DX/flags/memory read. Stub returns unpredictable AX/DX (AH
  poisoned).
- `0AF8:0B0B` (0x1C67, returns 0x1C6C): no register/flag/global/memory read
  (falls through to 0084). Stub returns unpredictable AX/DX.
- `00B0:0084` (0x1C6C, returns 0x1C71): no AX/DX/flags read; control reaches
  0x1C71 which reads node **es:[di+0x104]/+0x106** (memory through pointer) to
  advance the list. The stub leaves these link words at their initialized values
  (0 for the single-node/end-of-list case; node2 for the two-node modes 2-4), and
  in mode 4 mutates them to 0 after the callback so a cached link diverges.
- Modes 2, 3 and 4 use a two-node list: the first node's +0x104/+0x106 link
  points to node2, and node2's +0x10D is 0, +0x10E is 5 (init; the 23B7 stub
  then mutates the current node's +0x10E to a mode-consistent value).
- Frame-slot rewrite: after the `00B0:0043` callback in mode 3, the harness
  rewrites the caller's [bp-4]/[bp-2] node pointer slots to 0 identically on both
  sides, so a cached pointer diverges.
The focused C11 `-Wall -Wextra -Wpedantic -Werror` ASan/UBSan test covers five
routes, abort, transfer, and argument checks.
`tests/recovered/check_overlay_u38_batch1.py 1ba8` executes the original bytes
in Unicorn and compares full 1 MiB RAM, all 14 CPU fields, and ordered 12-word
call frames in **168/168 cases** across seven routes, three stack layouts, and eight seed variants per (route, layout). No
callee body, native game capture, live gameplay integration, or end-to-end
native parity is claimed.

## Harness parity

The harness has a per-row bit-coverage assertion (`--bit-coverage`). It covers all 14 entry CPU fields, the return CS and IP, the five argument words, both halves of the three record and node pointers, and the stub-returned AX, DX and FLAGS, all read back from the cases that actually run, with the exceptions listed in the harness. It does not measure the memory values that the branches test.

## Credit evidence

The strict credit for `OVL_0038_1BA8` rests on `tests/recovered/check_overlay_u38_batch1.py 1ba8`, which compares this hand-written C with the original instructions in 168 cases, over 1 MiB of RAM and all 14 CPU fields, with the called routines replaced by stubs. The generated label in `docs/re/credit_evidence_kind.csv` reads `batch16b_vm_insn_audit.py`, because that is what the checker registry finds for this id. That audit checks the generated lift, not this C, and is not the backing for this credit.
