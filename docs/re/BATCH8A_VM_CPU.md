# Batch 8a (`pr_vm` Factory): `RES_00BA_0442`, `OVL_0025_156D`

Evidence-only lift and live Unicorn 2.1.4 + EGA differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch8a_vm_cpu_audit.py`.
Zero credit or accounting changes.

Both rows are from the Batch 8 disjoint lane (pure-CPU / combat / map / data
table cluster). Each was filtered first: neither is in
`docs/re/credit_evidence_kind.csv`, and neither is returned by
`check_checker_builds.discover(Path('.'))`.

## Target functions (2)

| Original ID | Segment:Offset | Code bytes | Instructions | Directed cases | C source |
| --- | --- | ---: | ---: | ---: | --- |
| `RES_00BA_0442` | `0x00BA:0x0442` | 793 | 309 | 56 | `src/recovered/batch8a/vm_res_00ba_0442_cpu.c` |
| `OVL_0025_156D` | `0x0025:0x156D` | 247 | 98 | 9 | `src/recovered/batch8a/vm_ovl_0025_156d_cpu.c` |

## Transitive already-strict callees included (zero-credit deps)

`RES_00BA_2199`, `RES_00BA_1037`, `RES_0709_0626`, `RES_0709_01DF`.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch8a_manifest.json` -> `EMIT_CHECK OK (8 files)`.
- **Live differential:** `python3 -B tools/overlay/batch8a_vm_cpu_audit.py --unicorn` ->
  `ROW_EXECUTED RES_00BA_0442 PASS`, `ROW_EXECUTED OVL_0025_156D PASS`,
  `UNICORN_VM_FIXTURES_AGREE: 2 functions, 97 cases`, zero mismatches.
- `RES_00BA_0442`: 309/309 reachable instruction starts, 57/58 conditional
  branch outcomes observed, with the remaining outcome declared infeasible.
- `OVL_0025_156D`: 98/98 reachable instruction starts, 8/8 conditional branch
  outcomes.

## Directed cases

`RES_00BA_0442` walks a linked list (`DS:5D96/5D98`) of far records and a byte
field at `ES:[DI+0x2E]`; its branches depend on the byte at `[BP-1]` (loop
index), the bitmask accumulated at `[BP-2]`, and the `0x32/0x33/0x36` struct
fields. The 56 directed cases set the list node fields, the mask source byte at
`[ES:0x35]`, the struct bytes, and the stack argument at `[SS:7E06]`, so every
reachable start executes.

The single missing outcome is `0x069E` not-taken, and it is **proven
infeasible**:
- `0x068A CMP BYTE [BP-1],1 / 0x068E JNE 06A0`: reaching `0x0690` requires `[BP-1] == 1`.
- `0x0690 CMP BYTE [BP-2],4 / 0x0694 JBE 06A0`: `[BP-2]` is the bitmask built at
  `0x0575..0x05C7` from bits `[ES:0x2E+idx]`; when `[BP-1] == 1` exactly one bit
  was accumulated, so `[BP-2] <= 4` always holds and `0x0694` always jumps.
- Therefore control can never arrive at `0x069E` with `[BP-2] > 4`, so the
  `JNE` at `0x069E` is never not-taken. The checker declares this one outcome
  and asserts it is never observed.

`OVL_0025_156D` uppercases a Pascal string in place: its 9 directed cases pass
valid far pointers for the destination and source (`SS:7E04..7E0A`) and vary
the source buffer content and length (`ES:0200`), including `'~'` bytes that
take the `0x15D1` conversion path, closing all starts and all branch outcomes.

## Contract and limits

Every reached segment is resident behind an `EA` stub in the same 1 MiB RAM
image. EGA state is initialized per case and compared on the same trace. No
case asserts a claim about code that was never executed: `EMIT_CHECK` compares
every lifted byte against the original image, and both rows pass only when the
C body and the Unicorn 8086 agree instruction-for-instruction.
