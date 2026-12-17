# Batch 16a (`pr_vm` Factory): 89 overlay rows, per-instruction evidence

Evidence-only lift of 89 uncredited, uncovered GAME.OVR functions in units `0x0017`, `0x0019`, `0x001C`, `0x001E`, `0x0020`, `0x0023`, `0x0025`, `0x002F`, `0x0031`, `0x0033`, `0x0036`, `0x0038`, made with
`tools/overlay/lift_unit_vm.py` and checked row by row with the per-instruction differential
`tools/overlay/verify_insn_vm.py` through the registered checker `tools/overlay/batch16a_vm_insn_audit.py`.
Zero credit or accounting changes.

## Scope and filtering

Every row was filtered before it was lifted: it is not in `docs/re/credit_evidence_kind.csv`, it is not returned
by `check_checker_builds.discover(Path('.'))`, it is a `callable` row of
`docs/re/function_backlog_reconciliation.csv`, and its bound is above 5 bytes. No callee is lifted in this
batch: the per-instruction check compares a call at the callee's entry, so the rows need no closure.

## Evidence standard

Each row is `PASS` under [INSN_PROBE.md](INSN_PROBE.md): every decoded instruction start agrees with the
original on every injected state (registers, next `CS:IP`, `FLAGS`, all 1 MiB of RAM, port events), and both
outcomes of every conditional branch are observed. The owner accepted this as the coverage evidence for Factory
rows on 2026-12-17; the limits listed in that document apply to every row here. No row was run from its entry
to its return in this batch.

## Rows (89)

| Original ID | Segment:Offset | Code bytes | Instructions | Starts agreeing | Branch outcomes | Cases | C source |
| --- | --- | ---: | ---: | ---: | ---: | ---: | --- |
| `OVL_0017_0000` | `0x0017:0x0000` | 74 | 26 | 26/26 | 8/8 | 284 | `src/recovered/batch16a/vm_ovl_0017_0000_cpu.c` |
| `OVL_0017_0206` | `0x0017:0x0206` | 1051 | 512 | 512/512 | 0/0 | 3072 | `src/recovered/batch16a/vm_ovl_0017_0206_cpu.c` |
| `OVL_0017_0627` | `0x0017:0x0627` | 482 | 197 | 197/197 | 22/22 | 1534 | `src/recovered/batch16a/vm_ovl_0017_0627_cpu.c` |
| `OVL_0019_00FD` | `0x0019:0x00FD` | 604 | 263 | 263/263 | 2/2 | 1610 | `src/recovered/batch16a/vm_ovl_0019_00fd_cpu.c` |
| `OVL_001C_0001` | `0x001C:0x0001` | 243 | 91 | 91/91 | 8/8 | 674 | `src/recovered/batch16a/vm_ovl_001c_0001_cpu.c` |
| `OVL_001C_03B4` | `0x001C:0x03B4` | 151 | 52 | 52/52 | 2/2 | 344 | `src/recovered/batch16a/vm_ovl_001c_03b4_cpu.c` |
| `OVL_001C_0450` | `0x001C:0x0450` | 967 | 306 | 306/306 | 18/18 | 2124 | `src/recovered/batch16a/vm_ovl_001c_0450_cpu.c` |
| `OVL_001C_0817` | `0x001C:0x0817` | 58 | 21 | 21/21 | 2/2 | 158 | `src/recovered/batch16a/vm_ovl_001c_0817_cpu.c` |
| `OVL_001C_0856` | `0x001C:0x0856` | 251 | 91 | 91/91 | 16/16 | 802 | `src/recovered/batch16a/vm_ovl_001c_0856_cpu.c` |
| `OVL_001C_0951` | `0x001C:0x0951` | 65 | 26 | 26/26 | 0/0 | 156 | `src/recovered/batch16a/vm_ovl_001c_0951_cpu.c` |
| `OVL_001C_0994` | `0x001C:0x0994` | 117 | 49 | 49/49 | 2/2 | 326 | `src/recovered/batch16a/vm_ovl_001c_0994_cpu.c` |
| `OVL_001C_0BD1` | `0x001C:0x0BD1` | 156 | 59 | 59/59 | 0/0 | 354 | `src/recovered/batch16a/vm_ovl_001c_0bd1_cpu.c` |
| `OVL_001C_0C74` | `0x001C:0x0C74` | 379 | 129 | 129/129 | 30/30 | 1254 | `src/recovered/batch16a/vm_ovl_001c_0c74_cpu.c` |
| `OVL_001C_0F08` | `0x001C:0x0F08` | 381 | 149 | 149/149 | 2/2 | 926 | `src/recovered/batch16a/vm_ovl_001c_0f08_cpu.c` |
| `OVL_001C_10D1` | `0x001C:0x10D1` | 396 | 161 | 161/161 | 12/12 | 1158 | `src/recovered/batch16a/vm_ovl_001c_10d1_cpu.c` |
| `OVL_001C_179B` | `0x001C:0x179B` | 349 | 121 | 121/121 | 16/16 | 982 | `src/recovered/batch16a/vm_ovl_001c_179b_cpu.c` |
| `OVL_001C_19B0` | `0x001C:0x19B0` | 1025 | 405 | 405/405 | 102/102 | 4062 | `src/recovered/batch16a/vm_ovl_001c_19b0_cpu.c` |
| `OVL_001C_1DB1` | `0x001C:0x1DB1` | 234 | 78 | 78/78 | 4/4 | 532 | `src/recovered/batch16a/vm_ovl_001c_1db1_cpu.c` |
| `OVL_001C_1EF8` | `0x001C:0x1EF8` | 1712 | 628 | 628/628 | 108/108 | 5496 | `src/recovered/batch16a/vm_ovl_001c_1ef8_cpu.c` |
| `OVL_001C_25CB` | `0x001C:0x25CB` | 159 | 66 | 66/66 | 2/2 | 428 | `src/recovered/batch16a/vm_ovl_001c_25cb_cpu.c` |
| `OVL_001C_2775` | `0x001C:0x2775` | 813 | 296 | 296/296 | 38/38 | 2384 | `src/recovered/batch16a/vm_ovl_001c_2775_cpu.c` |
| `OVL_001C_2AA2` | `0x001C:0x2AA2` | 31 | 10 | 10/10 | 2/2 | 92 | `src/recovered/batch16a/vm_ovl_001c_2aa2_cpu.c` |
| `OVL_001C_2AC1` | `0x001C:0x2AC1` | 42 | 18 | 18/18 | 0/0 | 108 | `src/recovered/batch16a/vm_ovl_001c_2ac1_cpu.c` |
| `OVL_001C_2B33` | `0x001C:0x2B33` | 75 | 36 | 36/36 | 0/0 | 216 | `src/recovered/batch16a/vm_ovl_001c_2b33_cpu.c` |
| `OVL_001C_2B7E` | `0x001C:0x2B7E` | 133 | 43 | 43/43 | 2/2 | 290 | `src/recovered/batch16a/vm_ovl_001c_2b7e_cpu.c` |
| `OVL_001C_2CCF` | `0x001C:0x2CCF` | 260 | 88 | 88/88 | 30/30 | 1008 | `src/recovered/batch16a/vm_ovl_001c_2ccf_cpu.c` |
| `OVL_001C_2DD3` | `0x001C:0x2DD3` | 61 | 22 | 22/22 | 2/2 | 164 | `src/recovered/batch16a/vm_ovl_001c_2dd3_cpu.c` |
| `OVL_001C_2E10` | `0x001C:0x2E10` | 109 | 40 | 40/40 | 8/8 | 368 | `src/recovered/batch16a/vm_ovl_001c_2e10_cpu.c` |
| `OVL_001C_2F2D` | `0x001C:0x2F2D` | 580 | 273 | 273/273 | 122/122 | 3590 | `src/recovered/batch16a/vm_ovl_001c_2f2d_cpu.c` |
| `OVL_001C_31B4` | `0x001C:0x31B4` | 324 | 107 | 107/107 | 30/30 | 1122 | `src/recovered/batch16a/vm_ovl_001c_31b4_cpu.c` |
| `OVL_001C_32F8` | `0x001C:0x32F8` | 528 | 164 | 164/164 | 44/44 | 1688 | `src/recovered/batch16a/vm_ovl_001c_32f8_cpu.c` |
| `OVL_001E_0013` | `0x001E:0x0013` | 99 | 42 | 42/42 | 0/0 | 252 | `src/recovered/batch16a/vm_ovl_001e_0013_cpu.c` |
| `OVL_001E_00BF` | `0x001E:0x00BF` | 365 | 137 | 137/137 | 12/12 | 1014 | `src/recovered/batch16a/vm_ovl_001e_00bf_cpu.c` |
| `OVL_001E_0249` | `0x001E:0x0249` | 134 | 53 | 53/53 | 6/6 | 414 | `src/recovered/batch16a/vm_ovl_001e_0249_cpu.c` |
| `OVL_001E_02ED` | `0x001E:0x02ED` | 217 | 75 | 75/75 | 12/12 | 642 | `src/recovered/batch16a/vm_ovl_001e_02ed_cpu.c` |
| `OVL_001E_0401` | `0x001E:0x0401` | 247 | 103 | 103/103 | 12/12 | 810 | `src/recovered/batch16a/vm_ovl_001e_0401_cpu.c` |
| `OVL_001E_0510` | `0x001E:0x0510` | 542 | 170 | 170/170 | 32/32 | 1532 | `src/recovered/batch16a/vm_ovl_001e_0510_cpu.c` |
| `OVL_001E_0751` | `0x001E:0x0751` | 205 | 77 | 77/77 | 8/8 | 590 | `src/recovered/batch16a/vm_ovl_001e_0751_cpu.c` |
| `OVL_001E_083A` | `0x001E:0x083A` | 208 | 72 | 72/72 | 14/14 | 656 | `src/recovered/batch16a/vm_ovl_001e_083a_cpu.c` |
| `OVL_001E_0928` | `0x001E:0x0928` | 141 | 46 | 46/46 | 8/8 | 404 | `src/recovered/batch16a/vm_ovl_001e_0928_cpu.c` |
| `OVL_001E_09D7` | `0x001E:0x09D7` | 616 | 278 | 278/278 | 30/30 | 2148 | `src/recovered/batch16a/vm_ovl_001e_09d7_cpu.c` |
| `OVL_001E_0D09` | `0x001E:0x0D09` | 553 | 239 | 239/239 | 38/38 | 2042 | `src/recovered/batch16a/vm_ovl_001e_0d09_cpu.c` |
| `OVL_0020_0000` | `0x0020:0x0000` | 853 | 289 | 289/289 | 32/32 | 2246 | `src/recovered/batch16a/vm_ovl_0020_0000_cpu.c` |
| `OVL_0020_04C9` | `0x0020:0x04C9` | 883 | 262 | 262/262 | 76/76 | 2788 | `src/recovered/batch16a/vm_ovl_0020_04c9_cpu.c` |
| `OVL_0020_0916` | `0x0020:0x0916` | 492 | 216 | 216/216 | 14/14 | 1520 | `src/recovered/batch16a/vm_ovl_0020_0916_cpu.c` |
| `OVL_0020_0B14` | `0x0020:0x0B14` | 242 | 109 | 109/109 | 2/2 | 686 | `src/recovered/batch16a/vm_ovl_0020_0b14_cpu.c` |
| `OVL_0020_0C06` | `0x0020:0x0C06` | 282 | 100 | 100/100 | 20/20 | 920 | `src/recovered/batch16a/vm_ovl_0020_0c06_cpu.c` |
| `OVL_0020_0D38` | `0x0020:0x0D38` | 246 | 98 | 98/98 | 22/22 | 940 | `src/recovered/batch16a/vm_ovl_0020_0d38_cpu.c` |
| `OVL_0020_0ECD` | `0x0020:0x0ECD` | 735 | 297 | 297/297 | 44/44 | 2486 | `src/recovered/batch16a/vm_ovl_0020_0ecd_cpu.c` |
| `OVL_0020_12E8` | `0x0020:0x12E8` | 486 | 188 | 188/188 | 26/26 | 1544 | `src/recovered/batch16a/vm_ovl_0020_12e8_cpu.c` |
| `OVL_0020_1527` | `0x0020:0x1527` | 330 | 123 | 123/123 | 6/6 | 834 | `src/recovered/batch16a/vm_ovl_0020_1527_cpu.c` |
| `OVL_0023_0030` | `0x0023:0x0030` | 510 | 212 | 212/212 | 14/14 | 1496 | `src/recovered/batch16a/vm_ovl_0023_0030_cpu.c` |
| `OVL_0023_0361` | `0x0023:0x0361` | 275 | 106 | 106/106 | 18/18 | 924 | `src/recovered/batch16a/vm_ovl_0023_0361_cpu.c` |
| `OVL_0023_053E` | `0x0023:0x053E` | 602 | 258 | 258/258 | 38/38 | 2156 | `src/recovered/batch16a/vm_ovl_0023_053e_cpu.c` |
| `OVL_0025_0511` | `0x0025:0x0511` | 51 | 21 | 21/21 | 0/0 | 126 | `src/recovered/batch16a/vm_ovl_0025_0511_cpu.c` |
| `OVL_0025_054E` | `0x0025:0x054E` | 353 | 124 | 124/124 | 26/26 | 1160 | `src/recovered/batch16a/vm_ovl_0025_054e_cpu.c` |
| `OVL_0025_1684` | `0x0025:0x1684` | 260 | 100 | 100/100 | 16/16 | 856 | `src/recovered/batch16a/vm_ovl_0025_1684_cpu.c` |
| `OVL_0025_1788` | `0x0025:0x1788` | 141 | 67 | 67/67 | 0/0 | 402 | `src/recovered/batch16a/vm_ovl_0025_1788_cpu.c` |
| `OVL_0025_1A6F` | `0x0025:0x1A6F` | 596 | 191 | 191/191 | 12/12 | 1338 | `src/recovered/batch16a/vm_ovl_0025_1a6f_cpu.c` |
| `OVL_0025_20CC` | `0x0025:0x20CC` | 329 | 130 | 130/130 | 6/6 | 876 | `src/recovered/batch16a/vm_ovl_0025_20cc_cpu.c` |
| `OVL_002F_0000` | `0x002F:0x0000` | 122 | 41 | 41/41 | 2/2 | 278 | `src/recovered/batch16a/vm_ovl_002f_0000_cpu.c` |
| `OVL_002F_007A` | `0x002F:0x007A` | 183 | 66 | 66/66 | 10/10 | 556 | `src/recovered/batch16a/vm_ovl_002f_007a_cpu.c` |
| `OVL_002F_01F6` | `0x002F:0x01F6` | 255 | 78 | 78/78 | 8/8 | 596 | `src/recovered/batch16a/vm_ovl_002f_01f6_cpu.c` |
| `OVL_002F_031A` | `0x002F:0x031A` | 735 | 265 | 265/265 | 48/48 | 2358 | `src/recovered/batch16a/vm_ovl_002f_031a_cpu.c` |
| `OVL_002F_0666` | `0x002F:0x0666` | 498 | 196 | 196/196 | 24/24 | 1560 | `src/recovered/batch16a/vm_ovl_002f_0666_cpu.c` |
| `OVL_002F_0880` | `0x002F:0x0880` | 308 | 108 | 108/108 | 20/20 | 968 | `src/recovered/batch16a/vm_ovl_002f_0880_cpu.c` |
| `OVL_002F_09DF` | `0x002F:0x09DF` | 849 | 310 | 310/310 | 46/46 | 2596 | `src/recovered/batch16a/vm_ovl_002f_09df_cpu.c` |
| `OVL_002F_0D45` | `0x002F:0x0D45` | 185 | 67 | 67/67 | 8/8 | 530 | `src/recovered/batch16a/vm_ovl_002f_0d45_cpu.c` |
| `OVL_002F_0E45` | `0x002F:0x0E45` | 430 | 175 | 175/175 | 20/20 | 1370 | `src/recovered/batch16a/vm_ovl_002f_0e45_cpu.c` |
| `OVL_002F_0FFF` | `0x002F:0x0FFF` | 176 | 57 | 57/57 | 10/10 | 502 | `src/recovered/batch16a/vm_ovl_002f_0fff_cpu.c` |
| `OVL_002F_10F6` | `0x002F:0x10F6` | 309 | 133 | 133/133 | 10/10 | 958 | `src/recovered/batch16a/vm_ovl_002f_10f6_cpu.c` |
| `OVL_0031_000F` | `0x0031:0x000F` | 500 | 183 | 183/183 | 32/32 | 1610 | `src/recovered/batch16a/vm_ovl_0031_000f_cpu.c` |
| `OVL_0031_0203` | `0x0031:0x0203` | 82 | 28 | 28/28 | 6/6 | 264 | `src/recovered/batch16a/vm_ovl_0031_0203_cpu.c` |
| `OVL_0031_03E4` | `0x0031:0x03E4` | 353 | 122 | 122/122 | 28/28 | 1180 | `src/recovered/batch16a/vm_ovl_0031_03e4_cpu.c` |
| `OVL_0031_0545` | `0x0031:0x0545` | 304 | 111 | 111/111 | 26/26 | 1082 | `src/recovered/batch16a/vm_ovl_0031_0545_cpu.c` |
| `OVL_0031_07F2` | `0x0031:0x07F2` | 842 | 296 | 296/296 | 44/44 | 2480 | `src/recovered/batch16a/vm_ovl_0031_07f2_cpu.c` |
| `OVL_0031_0B3C` | `0x0031:0x0B3C` | 1043 | 353 | 353/353 | 78/78 | 3366 | `src/recovered/batch16a/vm_ovl_0031_0b3c_cpu.c` |
| `OVL_0031_0FC1` | `0x0031:0x0FC1` | 249 | 83 | 83/83 | 24/24 | 882 | `src/recovered/batch16a/vm_ovl_0031_0fc1_cpu.c` |
| `OVL_0031_10D7` | `0x0031:0x10D7` | 438 | 154 | 154/154 | 20/20 | 1244 | `src/recovered/batch16a/vm_ovl_0031_10d7_cpu.c` |
| `OVL_0031_13CA` | `0x0031:0x13CA` | 1368 | 449 | 449/449 | 102/102 | 4326 | `src/recovered/batch16a/vm_ovl_0031_13ca_cpu.c` |
| `OVL_0033_1244` | `0x0033:0x1244` | 157 | 63 | 63/63 | 4/4 | 442 | `src/recovered/batch16a/vm_ovl_0033_1244_cpu.c` |
| `OVL_0033_19F5` | `0x0033:0x19F5` | 1065 | 392 | 392/392 | 30/30 | 2832 | `src/recovered/batch16a/vm_ovl_0033_19f5_cpu.c` |
| `OVL_0033_1E31` | `0x0033:0x1E31` | 348 | 118 | 118/118 | 4/4 | 772 | `src/recovered/batch16a/vm_ovl_0033_1e31_cpu.c` |
| `OVL_0036_002D` | `0x0036:0x002D` | 1512 | 585 | 585/585 | 18/18 | 3798 | `src/recovered/batch16a/vm_ovl_0036_002d_cpu.c` |
| `OVL_0038_0058` | `0x0038:0x0058` | 181 | 62 | 62/62 | 10/10 | 532 | `src/recovered/batch16a/vm_ovl_0038_0058_cpu.c` |
| `OVL_0038_017F` | `0x0038:0x017F` | 68 | 31 | 31/31 | 0/0 | 186 | `src/recovered/batch16a/vm_ovl_0038_017f_cpu.c` |
| `OVL_0038_0233` | `0x0038:0x0233` | 324 | 119 | 119/119 | 18/18 | 1002 | `src/recovered/batch16a/vm_ovl_0038_0233_cpu.c` |
| `OVL_0038_05EB` | `0x0038:0x05EB` | 92 | 35 | 35/35 | 6/6 | 306 | `src/recovered/batch16a/vm_ovl_0038_05eb_cpu.c` |
| `OVL_0038_070F` | `0x0038:0x070F` | 85 | 30 | 30/30 | 2/2 | 212 | `src/recovered/batch16a/vm_ovl_0038_070f_cpu.c` |

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch16a_manifest.json`.
- **Per-instruction differential:** `python3 -B tools/overlay/batch16a_vm_insn_audit.py --unicorn` prints one `ROW_EXECUTED <id> PASS` line
  per row and ends `INSN_PROBE_ROWS: 89 of 89 rows PASS; 13420/13420 instruction starts agree; 1836/1836 branch outcomes; 109896 cases`.
- Totals: 107 cases with OF masked after a multi-bit shift, 42 cases where both
  sides raised a divide error, 83 states redrawn for the 64 KiB offset wrap, 0 unprobed starts.
- Only `docs/re/vm_borland_rtl_manifest.json` and `docs/re/vm_batch16a_manifest.json` are loaded together.

## Contract and limits

`EMIT_CHECK` compares every lifted byte span against the original image. A row passes only when the original and
the C body agree on every probed step. A callee is compared at its entry only. No credit is claimed for any row
here, and no identity argument is made.
