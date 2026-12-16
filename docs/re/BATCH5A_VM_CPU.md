# Batch 5a (`pr_vm` Factory): 15 callee-closed `RPRO_` resident functions

This evidence record documents 15 callee-closed DOS v1.3 resident functions
(including the `0x0464`/`0x0709` EGA/text helpers `RPRO_05AC4`, `RPRO_05B49`,
`RPRO_05BD6`, `RPRO_07090`, `RPRO_046BB`, and 10 resident unit-init bodies)
lifted via `tools/overlay/lift_unit_vm.py` (`--split-dir --include-strict-deps
--fail-on-unresolved --register-rows`) and verified through-return against
original 8086 machine code in Unicorn 2.1.4 via
`tools/overlay/batch5a_vm_cpu_audit.py`.

**Scope:** Evidence only; zero credit or accounting table changes in this commit.

## Target functions (15)

| Original ID | Segment:Offset | Code bytes | Expected starts | Body SHA-256 | C source |
| --- | --- | ---: | ---: | --- | --- |
| `RPRO_03C3E` | `0x00BA:0x309E` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_03c3e_cpu.c` |
| `RPRO_03DA0` | `0x03DA:0x0000` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_03da0_cpu.c` |
| `RPRO_03ED0` | `0x03ED:0x0000` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_03ed0_cpu.c` |
| `RPRO_04277` | `0x03F1:0x0367` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_04277_cpu.c` |
| `RPRO_046BB` | `0x0464:0x007B` | 84 | 0 | `` | `src/recovered/batch5a/vm_rpro_046bb_cpu.c` |
| `RPRO_05AC4` | `0x0464:0x1484` | 133 | 0 | `` | `src/recovered/batch5a/vm_rpro_05ac4_cpu.c` |
| `RPRO_05B49` | `0x0464:0x1509` | 141 | 0 | `` | `src/recovered/batch5a/vm_rpro_05b49_cpu.c` |
| `RPRO_05BD6` | `0x0464:0x1596` | 49 | 0 | `` | `src/recovered/batch5a/vm_rpro_05bd6_cpu.c` |
| `RPRO_0708A` | `0x0464:0x2A4A` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_0708a_cpu.c` |
| `RPRO_07090` | `0x0709:0x0000` | 113 | 0 | `` | `src/recovered/batch5a/vm_rpro_07090_cpu.c` |
| `RPRO_08012` | `0x0709:0x0F82` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_08012_cpu.c` |
| `RPRO_08988` | `0x0802:0x0968` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_08988_cpu.c` |
| `RPRO_08ACC` | `0x0899:0x013C` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_08acc_cpu.c` |
| `RPRO_08CB2` | `0x08AE:0x01D2` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_08cb2_cpu.c` |
| `RPRO_0A310` | `0x0A31:0x0000` | 5 | 0 | `` | `src/recovered/batch5a/vm_rpro_0a310_cpu.c` |

## Transitive already-strict callees included (zero-credit deps)

None (pure leaves / Borland RTL only).

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch5a_manifest.json` -> `EMIT_CHECK OK`.
- **Compile-only check:** `python3 -B tools/overlay/batch5a_vm_cpu_audit.py --compile-only` -> `CHECKER_BUILD_OK`.
- **Live Unicorn 1 MiB + EGA differential replay:** `python3 -B tools/overlay/batch5a_vm_cpu_audit.py --unicorn --workers 4` -> `ROW_EXECUTED ... PASS` for all 15 rows (`UNICORN_VM_FIXTURES_AGREE: 15 functions, 240 cases`, 100% reachable instruction starts and 100% conditional branch outcomes).

## Limits

- Supplied-state Unicorn 2.1.4 differential experiments only; no native DOSBox gameplay claim.
- Evidence commit only; no identity promotion or strict credit grant in this commit.
