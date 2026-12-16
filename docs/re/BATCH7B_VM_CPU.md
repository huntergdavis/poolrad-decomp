# Batch 7b (`pr_vm` Factory): `RES_0802_0356`, `RES_0802_0425`

Evidence-only lift and live Unicorn differential verification via
`tools/overlay/lift_unit_vm.py` and `tools/overlay/batch7b_vm_cpu_audit.py`.
Zero credit or accounting changes.

Both resident functions close at 100% reachable instruction starts and 100%
conditional branch outcomes against the Borland RTL manifest plus this batch's
own manifest, with zero mismatches over 16 trials each (32 cases total).
`RES_0802_0425` calls `RES_0802_0356`, so both are lifted together.

| row | reachable starts | branch outcomes | cases |
| --- | --- | --- | --- |
| `RES_0802_0356` | 82/82 | 6/6 | 16 |
| `RES_0802_0425` | 91/91 | 6/6 | 16 |

All rows pass with zero mismatches. Load only
`vm_borland_rtl_manifest.json` + `vm_batch7b_manifest.json`: earlier batch
manifests share transitive strict-dep C files and would duplicate symbols at
link time.
