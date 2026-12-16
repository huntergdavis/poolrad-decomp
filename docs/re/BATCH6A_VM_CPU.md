# Batch 6a (`pr_vm` Factory): `OVL_03C6_052B`, `RES_00BA_255B`, `OVL_005E_1B1E`

Evidence-only lift and live Unicorn differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch6a_vm_cpu_audit.py`.
Zero credit or accounting changes.

Directed cases close the remaining outcomes: for `OVL_03C6_052B` a sweep over
the initial stack argument bytes (including zero-arg cases driving the
near-call callee return to zero) closes the not-taken outcome at `0x05F5`
and both outcomes at `0x069B`, reaching 200/200 reachable starts and
12/12 conditional branch outcomes. For `RES_00BA_255B`, directed patches
set the first loop iteration's table words and stack arguments so the
second comparison is reached both equal and not-equal, reaching 81/81
starts and 6/6 branch outcomes. `OVL_005E_1B1E` is complete at 77/77
starts and 6/6 branch outcomes once `RES_00BA_255B` is present as a callee.
All three pass with zero mismatches.
