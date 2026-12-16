# Batch 4c (`pr_vm` Factory): 2 callee-closed functions

This evidence record documents `OVL_03B9_0697` and `RES_00BA_08EF` lifted
via `tools/overlay/lift_unit_vm.py` (`--split-dir --include-strict-deps
--fail-on-unresolved --register-rows`) and verified through-return against
original 8086 machine code in Unicorn 2.1.4 via
`tools/overlay/batch4c_vm_cpu_audit.py`.

**Scope:** Evidence only; zero credit or accounting table changes in this commit.

## Target functions (2)

| Original ID | Segment:Offset | Code bytes | Expected starts | Body SHA-256 | C source |
| --- | --- | ---: | ---: | --- | --- |
| `OVL_03B9_0697` | `0x03B9:0x0697` | 82 | 0 | `` | `src/recovered/batch4c/vm_ovl_03b9_0697_cpu.c` |
| `RES_00BA_08EF` | `0x00BA:0x08EF` | 132 | 0 | `` | `src/recovered/batch4c/vm_res_00ba_08ef_cpu.c` |

## Transitive callees included (zero-credit deps)

`RES_0464_0D71`, `RES_0464_1B52`, `RES_0464_1951`, `RES_00BA_1037`, `RES_0709_0626`, `RES_0709_01DF`, `OVL_03B9_0000`, `OVL_03B9_0050`, `OVL_03B9_0070`.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch4c_manifest.json` -> `EMIT_CHECK OK (13 files)`.
- **Compile-only check:** `python3 -B tools/overlay/batch4c_vm_cpu_audit.py --compile-only` -> `CHECKER_BUILD_OK`.
- **Live Unicorn 1 MiB + EGA differential replay:** `python3 -B tools/overlay/batch4c_vm_cpu_audit.py --unicorn --workers 2` -> `ROW_EXECUTED ... PASS` for both rows (`UNICORN_VM_FIXTURES_AGREE: 2 functions, 34 cases`, `5.86s` wall time, 100% reachable instruction starts and 100% conditional branch outcomes).
- **Directed seeds (`docs/re/vm_batch4c_manifest.json`):** `OVL_03B9_0697` (`arg_zero`: `[bp+6]=0`) and `RES_00BA_08EF` (`len_gt_3c`: `[bp+0x0A]=0x6000:0x0000`, `0x6000:0x0111=0x40`).

## Limits

- Supplied-state Unicorn 2.1.4 differential experiments only; no native DOSBox gameplay claim.
- Evidence commit only; no identity promotion or strict credit grant in this commit.
