# Batch 4b (`pr_vm` Factory): 36 callee-closed functions

This evidence record documents 36 callee-closed DOS v1.3 functions lifted
via `tools/overlay/lift_unit_vm.py` (`--split-dir --include-strict-deps
--fail-on-unresolved --register-rows`) on top of the expanded 47-procedure
Borland `0x0AF8` RTL library, and verified through-return against original
8086 machine code in Unicorn 2.1.4 via `tools/overlay/batch4b_vm_cpu_audit.py`.

**Scope:** Evidence only; zero credit or accounting table changes in this commit.

## Target functions (36)

| Original ID | Segment:Offset | Code bytes | Expected starts | Body SHA-256 | C source |
| --- | --- | ---: | ---: | --- | --- |
| `OVL_0017_0809` | `0x0017:0x0809` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0017_0809_cpu.c` |
| `OVL_0019_0359` | `0x0019:0x0359` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0019_0359_cpu.c` |
| `OVL_001C_3508` | `0x001C:0x3508` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_001c_3508_cpu.c` |
| `OVL_001E_0F32` | `0x001E:0x0F32` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_001e_0f32_cpu.c` |
| `OVL_0020_1671` | `0x0020:0x1671` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0020_1671_cpu.c` |
| `OVL_0023_0798` | `0x0023:0x0798` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0023_0798_cpu.c` |
| `OVL_0025_2215` | `0x0025:0x2215` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0025_2215_cpu.c` |
| `OVL_002F_127A` | `0x002F:0x127A` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_002f_127a_cpu.c` |
| `OVL_0031_1922` | `0x0031:0x1922` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0031_1922_cpu.c` |
| `OVL_0033_1F8D` | `0x0033:0x1F8D` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0033_1f8d_cpu.c` |
| `OVL_0036_0615` | `0x0036:0x0615` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0036_0615_cpu.c` |
| `OVL_0038_38A9` | `0x0038:0x38A9` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0038_38a9_cpu.c` |
| `OVL_005E_3C6D` | `0x005E:0x3C6D` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_005e_3c6d_cpu.c` |
| `OVL_0068_10A7` | `0x0068:0x10A7` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0068_10a7_cpu.c` |
| `OVL_006A_1FD9` | `0x006A:0x1FD9` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_006a_1fd9_cpu.c` |
| `OVL_006C_4454` | `0x006C:0x4454` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_006c_4454_cpu.c` |
| `OVL_006F_23E0` | `0x006F:0x23E0` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_006f_23e0_cpu.c` |
| `OVL_0075_08F6` | `0x0075:0x08F6` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0075_08f6_cpu.c` |
| `OVL_0077_2B0D` | `0x0077:0x2B0D` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0077_2b0d_cpu.c` |
| `OVL_007D_0E60` | `0x007D:0x0E60` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_007d_0e60_cpu.c` |
| `OVL_007F_2256` | `0x007F:0x2256` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_007f_2256_cpu.c` |
| `OVL_0086_3092` | `0x0086:0x3092` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0086_3092_cpu.c` |
| `OVL_0086_37B0` | `0x0086:0x37B0` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_0086_37b0_cpu.c` |
| `OVL_009B_045E` | `0x009B:0x045E` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_009b_045e_cpu.c` |
| `OVL_009E_1932` | `0x009E:0x1932` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_009e_1932_cpu.c` |
| `OVL_03B0_1245` | `0x03B0:0x1245` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03b0_1245_cpu.c` |
| `OVL_03B4_02A0` | `0x03B4:0x02A0` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03b4_02a0_cpu.c` |
| `OVL_03B6_0283` | `0x03B6:0x0283` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03b6_0283_cpu.c` |
| `OVL_03B9_07C0` | `0x03B9:0x07C0` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03b9_07c0_cpu.c` |
| `OVL_03BD_1206` | `0x03BD:0x1206` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03bd_1206_cpu.c` |
| `OVL_03C2_0BD9` | `0x03C2:0x0BD9` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03c2_0bd9_cpu.c` |
| `OVL_03C6_12FB` | `0x03C6:0x12FB` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03c6_12fb_cpu.c` |
| `OVL_03CE_0640` | `0x03CE:0x0640` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03ce_0640_cpu.c` |
| `OVL_03D2_00F7` | `0x03D2:0x00F7` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_03d2_00f7_cpu.c` |
| `OVL_040C_02AD` | `0x040C:0x02AD` | 5 | 0 | `` | `src/recovered/batch4b/vm_ovl_040c_02ad_cpu.c` |
| `RES_0802_0356` | `0x0802:0x0356` | 207 | 0 | `` | `src/recovered/batch4b/vm_res_0802_0356_cpu.c` |

## Transitive already-strict callees included (zero-credit deps)

None (pure leaves / Borland RTL only).

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch4b_manifest.json` -> `EMIT_CHECK OK`.
- **Compile-only check:** `python3 -B tools/overlay/batch4b_vm_cpu_audit.py --compile-only` -> `CHECKER_BUILD_OK`.
- **Live Unicorn 1 MiB + EGA differential replay:** `python3 -B tools/overlay/batch4b_vm_cpu_audit.py --unicorn --workers 4` -> `ROW_EXECUTED ... PASS` for all 36 rows (`UNICORN_VM_FIXTURES_AGREE: 36 functions, 576 cases`, 100% reachable instruction starts and 100% conditional branch outcomes).

## Limits

- Supplied-state Unicorn 2.1.4 differential experiments only; no native DOSBox gameplay claim.
- Evidence commit only; no identity promotion or strict credit grant in this commit.
