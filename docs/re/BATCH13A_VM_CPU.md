# Batch 13a (`pr_vm` Factory): `OVL_007D_03D5`

Evidence-only lift and live Unicorn 2.1.4 + EGA differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch13a_vm_cpu_audit.py`.
Zero credit or accounting changes.

`OVL_007D_03D5` was filtered first: it is not in
`docs/re/credit_evidence_kind.csv`, it is not returned by
`check_checker_builds.discover(Path('.'))`, and it is not one of Batch 8a's
rows. It is one of 149 uncredited, uncovered overlay functions surveyed
outside the units Batch 9 and Batch 12 own; the sweep found exactly one row
outside `0038/005E/0068/0077/0086/03xx/04xx` that closes at 100% coverage.

## Target function (1)

| Original ID | Segment:Offset | Code bytes | Instructions | Directed cases | C source |
| --- | --- | ---: | ---: | ---: | --- |
| `OVL_007D_03D5` | `0x007D:0x03D5` | 165 | 67 | 1 | `src/recovered/batch13a/vm_ovl_007d_03d5_cpu.c` |

## Callees lifted in the same batch (no coverage claim)

The batch manifest also carries two callees so the row executes through real C
instead of stubs: `OVL_007D_0000` and `OVL_007D_02F2`. Only
`OVL_007D_03D5` is declared in `CHECKER_ROWS`; neither callee is claimed as
verified here. `OVL_007D_0000` is uncredited and remains coverage-incomplete
(110/248 reachable starts under the generic fixtures), so it is a dependency,
not a new row.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch13a_manifest.json` -> `EMIT_CHECK OK (5 files)`.
- **Live differential:** `python3 -B tools/overlay/batch13a_vm_cpu_audit.py --unicorn` ->
  `ROW_EXECUTED OVL_007D_03D5 PASS`, `UNICORN_VM_FIXTURES_AGREE: 1 functions, 17 cases`, zero mismatches.
- `OVL_007D_03D5`: 67/67 reachable instruction starts and 8/8 conditional
  branch outcomes, 74 callee entries across 17 cases.

## Directed case

`OVL_007D_03D5` reads six table words through `ES:[DI+0x6E00]` into a stack
array, bumps one entry per loop pass, then writes the array back and calls two
callees. The `arg8_zero` case patches the stack argument word at `SS:7E08`
and the loop count at `SS:7E06` to zero, which takes the `0x0414 JA` fall-through
that the random trials never reach. Without it the row closes at 7/8 branch
outcomes; with it, 8/8.

## Contract and limits

Every reached segment is resident behind an `EA` stub in the same 1 MiB RAM
image. EGA state is initialized per case and compared on the same trace. No
case asserts a claim about code that was never executed: `EMIT_CHECK` compares
every lifted byte against the original image, and the row passes only when the
C body and the Unicorn 8086 agree instruction-for-instruction.
