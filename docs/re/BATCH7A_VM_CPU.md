# Batch 7a (`pr_vm` Factory): 9 callee-closed resident functions

This evidence record documents 9 DOS v1.3 resident functions lifted through
`tools/overlay/lift_unit_vm.py` (`--split-dir --include-strict-deps
--fail-on-unresolved --register-rows`) and verified through-return against the
original 8086 machine code in Unicorn 2.1.4 with the full 1 MiB RAM and EGA
device comparison of `tools/overlay/verify_unicorn_vm.py`, driven by
`tools/overlay/batch7a_vm_cpu_audit.py`.

**Scope:** Evidence only; zero credit or accounting table changes in this
commit.

## Where these came from

`docs/re/resident_callable_ledger.csv` has 145 resident entries; 70 of them
resolve callee-closed through `resolve_transitive_strict_deps` (every callee is
either a modelled Borland RTL `0x0AF8` address, an already-strict function, or
another target). Each of those 70 was lifted and probed one function at a time
with full-coverage enforcement:

- 29 rows pass every reachable instruction start and every conditional branch
  outcome with zero RAM/EGA/register mismatches;
- 41 do not reach full coverage from the generic directed cases (or raise), and
  are left unregistered rather than forced;
- 4 rows could not be replayed at all: `RES_0464_248E`, `RES_0464_2595` and
  `RPRO_08020` raise `UC_ERR_EXCEPTION`, and `RPRO_08040` never returns.

The 9 rows below are the passing ones added here as a single registered
`pr_vm` profile. Eight already have a dedicated standalone checker; 
`RES_0899_0104` had none, and `RES_0464_1B52` (778 bytes, 305 starts) gains its
first full-coverage `pr_vm` differential. The batch verifies the complete
1 MiB RAM image, all 4 EGA planes and latches, the EGA device transcript, all
13 register words, and the runtime callee entry/return sequence.

## Target functions (9)

| Original ID | Segment:Offset | Code bytes | Reachable starts | Conditional sites | C source |
| --- | --- | ---: | ---: | ---: | --- |
| `RES_00BA_0B73` | `0x00BA:0x0B73` | 69 | 28 | 2 | `src/recovered/batch7a/vm_res_00ba_0b73_cpu.c` |
| `RES_00BA_1037` | `0x00BA:0x1037` | 60 | 28 | 0 | `src/recovered/batch7a/vm_res_00ba_1037_cpu.c` |
| `RES_00BA_148B` | `0x00BA:0x148B` | 67 | 24 | 2 | `src/recovered/batch7a/vm_res_00ba_148b_cpu.c` |
| `RES_00BA_2433` | `0x00BA:0x2433` | 296 | 114 | 6 | `src/recovered/batch7a/vm_res_00ba_2433_cpu.c` |
| `RES_0464_1B52` | `0x0464:0x1B52` | 778 | 305 | 15 | `src/recovered/batch7a/vm_res_0464_1b52_cpu.c` |
| `RES_0802_094A` | `0x0802:0x094A` | 19 | 8 | 0 | `src/recovered/batch7a/vm_res_0802_094a_cpu.c` |
| `RES_0802_095D` | `0x0802:0x095D` | 11 | 6 | 0 | `src/recovered/batch7a/vm_res_0802_095d_cpu.c` |
| `RES_0899_0104` | `0x0899:0x0104` | 30 | 7 | 0 | `src/recovered/batch7a/vm_res_0899_0104_cpu.c` |
| `RES_0709_00A0` | `0x0709:0x00A0` | 23 | 10 | 0 | `src/recovered/batch7a/vm_res_0709_00a0_cpu.c` |

Totals: 1,353 code bytes, 530 reachable instruction starts, 25 conditional
branch sites.

## Transitive already-strict callees included (zero-credit deps)

`RES_00BA_2199`, `RES_00BA_23B7`, `OVL_03C2_0000`, `OVL_03C2_002E`,
`OVL_03C2_01A0`, `OVL_03C2_02CC`, `OVL_03C2_0422`, `OVL_03C2_057B`,
`OVL_03C2_0909`, `OVL_03C6_0000`, `OVL_03C6_0BE7`, `OVL_03C6_0C0F`,
`OVL_03C6_0C37`, `OVL_03C6_0C5F`.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch7a_manifest.json` -> `EMIT_CHECK OK (25 files)`.
- **Compile-only check:** `python3 -B tools/overlay/batch7a_vm_cpu_audit.py --compile-only` -> `CHECKER_BUILD_OK`.
- **Live Unicorn 1 MiB + EGA differential replay:** `python3 -B tools/overlay/batch7a_vm_cpu_audit.py --unicorn --workers 1` -> `ROW_EXECUTED ... PASS` for all 9 rows (`UNICORN_VM_FIXTURES_AGREE: 9 functions, 144 cases`), 100% reachable instruction starts and 100% conditional branch outcomes, zero mismatches.

## Limits

- Supplied-state Unicorn 2.1.4 differential experiments only; no native DOSBox gameplay claim.
- `RES_0464_1B52` is a large resident body verified through its 1 MiB RAM and EGA device effects, not a claim about every caller's stack frame.
- `RPRO_08020`, `RES_0464_248E` and `RES_0464_2595` raise `UC_ERR_EXCEPTION` under the generic fixtures and `RPRO_08040` does not return; they are left unregistered rather than forced.
- The remaining 21 callee-closed rows without a registered row still need directed seeds or deeper callee models.
- Evidence commit only; no identity promotion or strict credit grant in this commit.
