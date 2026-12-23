# GAME.OVR unit `0x3C6` `+02D5` (`OVL_03C6_02D5`): lifted `pr_vm` body

Evidence only. Zero credit or accounting changes: no row is added to any credit, strict, identity or ledger table.
This document records the static facts of the original body, the lifted C body, its registered checker (static
facts, a per-instruction differential and a whole-function oracle), its callers and callees, and an identity argument
that was offered for review. The accepted identity argument (2026-12-23) is in
[MERGED_C_IDENTITIES_1.md](MERGED_C_IDENTITIES_1.md).

## Pinned original code

| Span | Location | Extent | Instructions | Return | SHA-256 |
| --- | --- | ---: | ---: | --- | --- |
| `GAME.OVR` | owner media | 206,105 B | - | - | `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614` |
| `OVL_03C6_02D5` | unit `0x3C6` `+[02D5,03A0)`, file offset 199,183 | 203 B | 87 | `RETF 4` at `+039D` | `8d55da12dd956adfe6c2e2eee7859597616bc35cd4959614dd456162e489ff40` |

The body is reached through overlay stub entry `03E0:0034` (entry slot 4 of the unit;
`docs/re/overlay_function_ledger.csv:646`).

## Static facts, asserted by the checker against the media

`tools/overlay/ovl03c6_02d5_cpu_audit.py` (`static_facts()`) stops before the differentials if any of these differs:

- unit, entry and bound: `0x3C6`, `+02D5`, 203 bytes, with the SHA-256 above;
- 87 decoded instructions that tile `[02D5,03A0)` exactly, and their mnemonic census;
- three near calls, each preceded by `PUSH CS`: `+030F -> +052B`, `+0325 -> +04BE`, `+0345 -> +071A`;
- one far call at `+0395` to overlay stub `03E9:0039`, which the stub table resolves to `0x3CE:04FC`;
- two conditional branches, both to `+039A`: `JBE` at `+032C` and `JE` at `+034A`;
- a single `RETF 4` at `+039D`, the last instruction;
- one relocation site in the span, at `+0398`, the segment word of the far call;
- no interrupt, port, string, multiply or divide instruction (by the census);
- the row's own entry stub `03E0:0034` resolves to `0x3C6:02D5` (it is the entry, not a callee);
- each of the four callee bodies in the media has the bound and SHA-256 that main already records for it, and every
  return in it is the `RETF n` listed under "Callees" below.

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
- **Registered checker:** `python3 -B tools/overlay/ovl03c6_02d5_cpu_audit.py --unicorn` runs three steps and prints

  ```
  STATIC_FACTS_OK: 203 bytes, 87 instructions, 3 near calls, 1 far call, 2 conditional branches, RETF 4, 1 relocation site; 4 callee bodies match main's records
  INSN_ROW OVL_03C6_02D5 PASS starts=87/87 branch_outcomes=4/4 unprobed=0 cases=5632
  WHOLE_FUNCTION_OK: 100 entry-to-return cases agree (27 return after +04BE, 32 return after +071A, 41 through the far call); 314 callee interceptions compared; 87/87 instruction starts and 4/4 branch outcomes reached from the entry
  ROW_EXECUTED OVL_03C6_02D5 PASS
  ```

### Step 2: per-instruction differential

The comparison of [INSN_PROBE.md](INSN_PROBE.md), here with 64 random states per instruction on top of the directed
branch states: every instruction start agrees with Unicorn 2.1.4 on registers, next `CS:IP`, `FLAGS`, all 1 MiB of RAM
and port events. Of the 5,632 cases, 64 followed the far call through its overlay stub, 2 states were redrawn for the
64 KiB offset wrap, none had OF masked, none faulted.

### Step 3: whole-function oracle, callees intercepted at their entries

The original bytes in Unicorn and the committed, unmodified C body in `pr_vm` each run from `+02D5` to the outer
`RETF 4`. Neither side executes a callee. When either side arrives at a callee entry, the same scripted stand-in
(`stand_in()` in the checker) takes over:

- on the original side the run stops at the callee's entry address (`0x3C6:052B`, `:04BE`, `:071A`, and `0x3CE:04FC`
  after the original has gone through stub `03E9:0039`);
- on the C side the stand-in is entered through `pr_vm`'s unmapped-call hook, for the same four entries;
- the stand-in records the callee, all 13 registers and `FLAGS` at its entry, and its stack argument words; writes the
  case's two output bytes through the far pointers `+04BE` was passed; sets `AL` for `+071A`; overwrites AX, BX, CX,
  DX, SI, DI, ES and the arithmetic flags with the case's values; and returns by popping the far return address and
  the callee's `RETF n` argument bytes.

A case passes only if the two interception lists are identical, the final registers, `FLAGS` and all 1 MiB of RAM are
identical, the C side returns OK, and the call sequence is the one the case's path requires. The 100 cases are 36
directed ones (12 per path, with edge bytes 00, 01, 7F, 80, FF for X, Y and the two origin bytes) and 64 seeded random
ones. The run fails unless the cases together reach all 87 instruction starts and both outcomes of both branches from
the entry.

### Registered mutation check

`python3 -B tools/overlay/ovl03c6_02d5_mutations.py` builds mutated copies of the committed body and fails on any
surprise. It prints one `caught` line per value mutant and ends

```
VALUE_MUTANTS: 20/20 caught by the whole-function oracle
SINGLE_SKIPS: 79/87 caught by the whole-function oracle; not seen by it: +02E3, +02E9, +02EF, +035B, +035D, +0367, +0369, +0383
ALL_SKIPPED: 87/87 starts reported by the per-instruction differential
MUTATION_CHECK_OK: 20 value mutants and 87 single skips behaved as declared
```

- **Value mutants (20).** One substring changed inside one generated `case`: the address of G, both origin offsets,
  both argument offsets, the zero argument, two near-call targets, both local-byte offsets, both branch conditions,
  the slot shift, the slot pointer's segment word, both per-slot byte tables, the inner pointer offset, both record
  byte offsets, the stub slot of the far call and the `RETF` size. The whole-function oracle reports all 20.
- **Single skips (87).** Each instruction case, one at a time, replaced by a no-op that only advances `pc`. The
  oracle reports 79. The script requires the other eight to pass it, by name, so a change in either direction fails
  the run. Reading the listing, none of the eight has an effect that any path can observe:
  - `+02E3` and `+02E9`, the two sign extensions of the first difference: only the low byte of that difference is
    stored, and AX, DX and the flags are all rewritten by the second difference before the first call;
  - `+02EF`, the second load of G: ES:DI already hold G from `+02DB`;
  - `+035B`, `+035D`, `+0367`, `+0369` and `+0383`: AH is already zero and, for the two `MOV DI,AX`, DI already holds
    the slot; the flags they set are rewritten by `SHL DI,1` before the far call.
- **All skips at once, against step 2.** The per-instruction differential reports 87 of 87 starts, which is what
  covers those eight: it compares the state directly after each instruction.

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

No callee is lifted in this change and no callee body runs in the checker. Step 1 checks each callee body in the media
against the record main already holds; steps 2 and 3 intercept each callee at its entry.

| Callee | Reached from | Entry intercepted | Returns | Body | Main's record of that body | Status on main `371825bd` |
| --- | --- | --- | --- | ---: | --- | --- |
| `OVL_03C6_052B` | near call `+030F` | `0x3C6:052B` | `RETF 6` | 446 B | `docs/re/vm_batch6a_manifest.json:573` (`code_sha256`) | registered checker `tools/overlay/batch6a_vm_cpu_audit.py`; not credited |
| `OVL_03C6_04BE` | near call `+0325` | `0x3C6:04BE` | `RETF 0Ch` | 109 B | `docs/re/reviewed_function_identities.csv:180` | strict credit, `docs/re/U3C6_04BE_PARITY.md` |
| `OVL_03C6_071A` | near call `+0345` | `0x3C6:071A` | `RETF 6` | 186 B | `docs/re/reviewed_function_identities.csv:182` | strict credit, `docs/re/U3C6_STEP_071A.md` |
| `OVL_03CE_04FC` | far call `+0395` via stub `03E9:0039` | `0x3CE:04FC` | `RETF 0Ah` | 324 B | `docs/re/reviewed_function_identities.csv:195` | strict credit, `docs/re/OVL_03CE_04FC_CPU.md` (its line 51 names this call site) |

The pinned hashes and return sizes are in the checker's `CALLEES` table (`tools/overlay/ovl03c6_02d5_cpu_audit.py:69`).

`STUB_03E0_0034`, the alias in `function_backlog_reconciliation.csv:646`, is not a callee. It is slot 4 of unit
`0x3C6`'s own stub segment: the 5-byte overlay-manager entry through which the six far callers reach this body.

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

- The callees are stand-ins. Step 3 shows that this body passes each callee the same arguments in the same machine
  state as the original, and continues identically from whatever the callee returns. It says nothing about what the
  four callees themselves do.
- The stand-in follows the Turbo Pascal far-procedure convention: it may overwrite AX, BX, CX, DX, SI, DI, ES and the
  arithmetic flags, and it preserves BP, SP (apart from the return), DS and SS. A callee that broke that convention is
  not modelled.
- The cases are synthetic worlds built by the checker. No native capture of the running game was made.
- The limits of [INSN_PROBE.md](INSN_PROBE.md) apply to step 2: the VRAM path of `pr_bus` is not exercised and the
  injected states are random plus edge values, not a proof over all states.
- The steps under "What the body does" are a reading of the instructions. No test here checks that prose.
- The mutation check is a registered script that reviewers can run; CI does not run it (it needs the owner media).
  The eight skips it declares invisible to the whole-function oracle are justified by reading, not by a proof.
- No readable (non-machine-level) translation is included.
