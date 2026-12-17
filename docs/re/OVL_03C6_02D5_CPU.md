# GAME.OVR unit `0x3C6` `+02D5` (`OVL_03C6_02D5`): lifted `pr_vm` body

Evidence only. Zero credit or accounting changes: no row is added to any credit, strict, identity or ledger table.
This document records the static facts of the original body, the lifted C body, its registered checker, its callers
and callees, and an identity argument that is offered for review and not yet accepted.

## Pinned original code

| Span | Location | Extent | Instructions | Return | SHA-256 |
| --- | --- | ---: | ---: | --- | --- |
| `GAME.OVR` | owner media | 206,105 B | - | - | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| `OVL_03C6_02D5` | unit `0x3C6` `+[02D5,03A0)`, file offset 199,183 | 203 B | 87 | `RETF 4` at `+039D` | `8d55da12dd956adfe6c2e2eee7859597616bc35cd4959614dd456162e489ff40` |

The body is reached through overlay stub entry `03E0:0034` (entry slot 4 of the unit;
`docs/re/overlay_function_ledger.csv:646`).

## Static facts, asserted by the checker against the media

`tools/overlay/ovl03c6_02d5_cpu_audit.py` (`static_facts()`) stops before the differential if any of these differs:

- unit, entry and bound: `0x3C6`, `+02D5`, 203 bytes, with the SHA-256 above;
- 87 decoded instructions that tile `[02D5,03A0)` exactly, and their mnemonic census;
- three near calls, each preceded by `PUSH CS`: `+030F -> +052B`, `+0325 -> +04BE`, `+0345 -> +071A`;
- one far call at `+0395` to overlay stub `03E9:0039`, which the stub table resolves to `0x3CE:04FC`;
- two conditional branches, both to `+039A`: `JBE` at `+032C` and `JE` at `+034A`;
- a single `RETF 4` at `+039D`, the last instruction;
- one relocation site in the span, at `+0398`, the segment word of the far call;
- no interrupt, port, string, multiply or divide instruction (by the census).

## What the body does

It takes two byte arguments, X at `[BP+8]` and Y at `[BP+6]`, and returns with `RETF 4`.

1. It loads the far pointer G at `DS:[6716]` twice and forms two signed byte differences: X minus `G[+2]` and Y minus
   `G[+3]`, each as the low byte of a 16-bit subtraction of sign-extended bytes. They go to `[BP-1]` and `[BP-2]`.
2. It calls `+052B` with those two bytes and a zero byte.
3. It calls `+04BE` with X, Y and the far addresses of the two local bytes `[BP-3]` and `[BP-4]`.
4. If `[BP-3]` is zero it returns. Otherwise `[BP-3]` is a slot number s.
5. It calls `+071A` with the far pointer stored at `DS:[65B9+4s]` and a zero byte. If the call returns `AL` zero it
   returns.
6. Otherwise it pushes five bytes and calls the stub for `0x3CE:04FC`: `DS:[604A+s]`, `DS:[6092+s]`, the byte at
   `+9` of the far record that the slot record points to at `+108h`, a zero, and the byte at `+BFh` of the slot record.

The callee names and meanings are not claimed here; the steps above are read from the instructions only.

## Lifted body

`src/recovered/overlay_u3c6_02d5_cpu.c` is emitted by `tools/overlay/lift_unit_vm.py` (manifest
`docs/re/vm_ovl03c6_02d5_manifest.json`). It is a `switch (pc)` body with one case per original instruction on the
bus-aware `pr_vm` layer. It is machine-level C: it models registers, flags, the stack and RAM, and does not name the
game's data.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_ovl03c6_02d5_manifest.json`
  -> `EMIT_CHECK OK (2 files)`.
- **Registered checker:** `python3 -B tools/overlay/ovl03c6_02d5_cpu_audit.py --unicorn` prints

  ```
  STATIC_FACTS_OK: 203 bytes, 87 instructions, 3 near calls, 1 far call, 2 conditional branches, RETF 4, 1 relocation site
  INSN_ROW OVL_03C6_02D5 PASS starts=87/87 branch_outcomes=4/4 unprobed=0 cases=5632
  ROW_EXECUTED OVL_03C6_02D5 PASS
  ```

  The differential is the per-instruction comparison of [INSN_PROBE.md](INSN_PROBE.md), here with 64 random states
  per instruction on top of the directed branch states: every instruction start agrees with Unicorn 2.1.4 on
  registers, next `CS:IP`, `FLAGS`, all 1 MiB of RAM and port events. Of the 5,632 cases, 64 followed the far call
  through its overlay stub, 2 states were redrawn for the 64 KiB offset wrap, none had OF masked, none faulted.
- **Skip-instruction control (run once in scratch, not part of the checker):** a copy of the body with every one of
  the 87 cases replaced by a no-op that only advances `pc` was probed the same way. The checker reported all 87
  starts as disagreeing; no skipped instruction survived.

## Callers

The census records `far_called=6`, `near_called=1` (`docs/re/overlay_function_ledger.csv:646`). A decode of every
catalogued function finds exactly those seven sites:

| Caller | Site | Kind | Reconciliation row |
| --- | --- | --- | --- |
| `OVL_002F_01F6` | `+02EA` | far, stub `03E0:0034` | `function_backlog_reconciliation.csv:129`, `game_evidenced` |
| `OVL_005E_20C3` | `+23CF` | far, stub `03E0:0034` | `:327`, `game_evidenced` |
| `OVL_005E_2DFA` | `+321A`, `+329D` | far, stub `03E0:0034` | `:337`, `game_evidenced` |
| `OVL_005E_3389` | `+3405` | far, stub `03E0:0034` | `:339`, `game_or_other_library_unresolved` |
| `OVL_005E_3558` | `+378C` | far, stub `03E0:0034` | `:340`, `game_evidenced` |
| `OVL_03C6_0996` | `+0A8A` | near | `:653`, `game_evidenced` |

## Callees (closure)

No callee is lifted in this change. The checker compares each call at the callee's entry: the target `CS:IP` and the
pushed return address.

| Callee | Reached from | Status on main `371825bd` |
| --- | --- | --- |
| `OVL_03C6_052B` | near call `+030F` | registered checker `tools/overlay/batch6a_vm_cpu_audit.py`; not credited |
| `OVL_03C6_04BE` | near call `+0325` | strict credit, `docs/re/U3C6_04BE_PARITY.md` |
| `OVL_03C6_071A` | near call `+0345` | strict credit, `docs/re/U3C6_STEP_071A.md` |
| `OVL_03CE_04FC` | far call `+0395` via stub `03E9:0039` | strict credit, `docs/re/OVL_03CE_04FC_CPU.md` (its line 51 names this call site) |

## Identity argument (offered; not accepted; no identity row is added)

**Factor 1: game callers.** The row is a `game_evidenced` census row (`function_backlog_reconciliation.csv:646`) with
an overlay entry slot. Five of its six far call sites and its one near call site are in `game_evidenced` rows (table
above).

**Factor 2: game-global state.** The body reads state it is not given as an argument:

- the far pointer G at `DS:[6716]`, whose `+2` and `+3` bytes are the origin that
  `docs/re/U3C6_SLOT_OFFSETS_0068.md:39-42` subtracts from slot positions;
- the slot far-pointer table `DS:[65B9+4s]` (`docs/re/U33_CELL_CLAIM_1434.md:30`);
- the per-slot offset bytes `DS:[604A+s]` and `DS:[6092+s]` that `docs/re/U3C6_REBUILD_03A0.md:47` writes.

Whether this argument is accepted is for the two independent reviewers of a later credit change.

## Limits

- The limits of [INSN_PROBE.md](INSN_PROBE.md) apply: the VRAM path of `pr_bus` is not exercised; a callee is compared
  at its entry only; injected states are random plus edge values, not a proof over all states.
- The body was **not** run from its entry to its return, and no native capture was made. The behaviour of the four
  callees is outside this check.
- The steps under "What the body does" are a reading of the instructions. No test here checks that prose.
- The skip-instruction control was a single scratch run and is not reproduced by CI.
- No readable (non-machine-level) translation is included.
