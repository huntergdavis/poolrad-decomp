# Batch 12a (`pr_vm` Factory): `OVL_0038_317A` and `OVL_0038_2901`

Evidence-only lift and live Unicorn differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch12a_vm_cpu_audit.py`.
Zero credit or accounting changes.

## Scope

Batch 12 surveyed the uncredited, uncovered overlay rows of units `OVL_0038`,
`OVL_005E`, `OVL_0068`, `OVL_0077` and `OVL_0086`, excluding every row already in
`docs/re/credit_evidence_kind.csv`, every row `check_checker_builds.discover()`
already registers, and Batch 8a's `RES_00BA_0442` / `OVL_0025_156D`. Each
candidate was lifted with `lift_unit_vm.py` and replayed with
`verify_unicorn_vm.py --require-full-coverage --workers 1`. Two rows reach 100%
reachable instruction starts and 100% conditional branch outcomes with the
generic fixtures; every other candidate stops short for a documented reason
below. Rows that did not verify are not registered.

## Target functions (2)

| Original ID | Segment:Offset | Code bytes | Reachable starts | Conditional sites | C source |
| --- | --- | ---: | ---: | ---: | --- |
| `OVL_0038_317A` | `0x0038:0x317A` | 33 | 15 | 1 (`0x3181`) | `src/recovered/batch12a/vm_ovl_0038_317a_cpu.c` |
| `OVL_0038_2901` | `0x0038:0x2901` | 84 | 10 | 0 | `src/recovered/batch12a/vm_ovl_0038_2901_cpu.c` |

Runtime dependencies lifted in the same unit, zero credit:

| Original ID | Segment:Offset | C source |
| --- | --- | --- |
| `OVL_009E_0026` | `0x009E:0x0026` | `src/recovered/batch12a/vm_ovl_009e_0026_cpu.c` |
| `OVL_0038_0FAC` | `0x0038:0x0FAC` | `src/recovered/batch12a/vm_ovl_0038_0fac_cpu.c` |

`OVL_0038_317A` branches at `0x3181` on the byte argument at `SS:BP+6`. The
directed case `arg6_zero` (`SS:0x7E04 = 0x0000`) closes the taken outcome next to
the 16 random trials' fall-through, giving 15/15 reachable starts and 2/2
conditional outcomes. `OVL_0038_2901` has no conditional sites: 10/10 starts.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch12a_manifest.json` -> `EMIT_CHECK OK (6 files)`.
- **Live Unicorn 2.1.4 1 MiB + EGA differential replay:** `python3 -B tools/overlay/batch12a_vm_cpu_audit.py --unicorn` -> `ROW_EXECUTED OVL_0038_317A PASS`, `ROW_EXECUTED OVL_0038_2901 PASS` (`UNICORN_VM_FIXTURES_AGREE: 2 functions, 33 cases`), 100% reachable instruction starts and 100% conditional branch outcomes, zero mismatches.
- Only `docs/re/vm_borland_rtl_manifest.json` and `docs/re/vm_batch12a_manifest.json` are loaded together; no two batch manifests are combined.

## Survey limits (candidates that did not reach 100%)

- **Unmapped callee (`pr_vm` status 3):** 39 rows, e.g. `OVL_0038_1545`
  (`0x009E:0x0D63`), `OVL_0086_1040` (`0x00BA:0x23B7`); the callee is outside the
  VM catalog.
- **Invalid instruction in Unicorn (`UC_ERR_INSN_INVALID`):** 39 rows, e.g.
  `OVL_0038_165D`, `OVL_0086_1162`; the original wanders into data.
- **Undeclared software interrupt:** 16 rows, e.g. `OVL_0038_23A4` (`INT 00h`),
  `OVL_009E_0026` on the INT 21h path; no declared INT stub covers them.
- **Incomplete reachable-start coverage:** 14 rows, e.g. `OVL_0038_2556`
  (12/35 starts); they need directed cases that were not built.
- **Per-function timeout:** 21 rows ran out of the sweep timeout.

## Limits

- Supplied-state Unicorn 2.1.4 differential experiments only; no native DOSBox gameplay claim.
- Evidence commit only; no identity promotion or strict credit grant in this commit.
