# Batch 4a (`pr_vm` Factory): 6 callee-closed functions

This evidence record documents six callee-closed DOS v1.3 functions lifted
via `tools/overlay/lift_unit_vm.py` (`--split-dir --include-strict-deps
--fail-on-unresolved --register-rows`) and verified through-return against
original 8086 machine code in Unicorn 2.1.4 via
`tools/overlay/batch4a_vm_cpu_audit.py`.

**Scope:** Evidence only; zero credit or accounting table changes in this commit.

## Target functions (6)

| Original ID | Segment:Offset | Code bytes | Expected starts | Body SHA-256 | C source |
| --- | --- | ---: | ---: | --- | --- |
| `OVL_03B9_0000` | `0x03B9:0x0000` | 80 | 0 | `` | `src/recovered/batch4a/vm_ovl_03b9_0000_cpu.c` |
| `OVL_03B9_0050` | `0x03B9:0x0050` | 32 | 0 | `` | `src/recovered/batch4a/vm_ovl_03b9_0050_cpu.c` |
| `OVL_03B9_0070` | `0x03B9:0x0070` | 35 | 0 | `` | `src/recovered/batch4a/vm_ovl_03b9_0070_cpu.c` |
| `OVL_03BD_05F3` | `0x03BD:0x05F3` | 10 | 0 | `` | `src/recovered/batch4a/vm_ovl_03bd_05f3_cpu.c` |
| `RES_00BA_1073` | `0x00BA:0x1073` | 58 | 0 | `` | `src/recovered/batch4a/vm_res_00ba_1073_cpu.c` |
| `RES_00BA_10AD` | `0x00BA:0x10AD` | 57 | 0 | `` | `src/recovered/batch4a/vm_res_00ba_10ad_cpu.c` |

## Transitive already-strict callees included (zero-credit deps)

`RES_0464_0D71`, `RES_0464_1B52`, `RES_0464_1951`.

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch4a_manifest.json` -> `EMIT_CHECK OK (11 files)`.
- **Compile-only check:** `python3 -B tools/overlay/batch4a_vm_cpu_audit.py --compile-only` -> `CHECKER_BUILD_OK`.
- **Live Unicorn 1 MiB + EGA differential replay:** `python3 -B tools/overlay/batch4a_vm_cpu_audit.py --unicorn --workers 4` -> `ROW_EXECUTED ... PASS` for all 6 rows (`UNICORN_VM_FIXTURES_AGREE: 6 functions, 98 cases`, 100% reachable instruction starts and 100% conditional branch outcomes, `9.69s` wall time with warm `.o` cache).
- **Directed seeds (`docs/re/vm_batch4a_manifest.json`):** `OVL_03B9_0000` includes two directed stack-frame seeds (`null_far_ptr` and `zero_flag_byte`) exercising its null-pointer early return and zero-flag branch.

## Limits

- Supplied-state Unicorn 2.1.4 differential experiments only; no native DOSBox gameplay claim.
- Evidence commit only; no identity promotion or strict credit grant in this commit.
