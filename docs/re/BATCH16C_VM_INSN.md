# Batch 16c (`pr_vm` Factory): 73 overlay rows, per-instruction evidence

Evidence-only lift of 73 uncredited, uncovered GAME.OVR functions in units `0x006C`, `0x006F`, `0x0075`, `0x0077`, `0x007D`, `0x007F`, `0x0086`, made with
`tools/overlay/lift_unit_vm.py` and checked row by row with the per-instruction differential
`tools/overlay/verify_insn_vm.py` through the registered checker `tools/overlay/batch16c_vm_insn_audit.py`.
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

## Rows (73)

| Original ID | Segment:Offset | Code bytes | Instructions | Starts agreeing | Branch outcomes | Cases | C source |
| --- | --- | ---: | ---: | ---: | ---: | ---: | --- |
| `OVL_006C_209F` | `0x006C:0x209F` | 2127 | 801 | 801/801 | 116/116 | 6662 | `src/recovered/batch16c/vm_ovl_006c_209f_cpu.c` |
| `OVL_006C_29AE` | `0x006C:0x29AE` | 1697 | 623 | 623/623 | 162/162 | 6330 | `src/recovered/batch16c/vm_ovl_006c_29ae_cpu.c` |
| `OVL_006C_306D` | `0x006C:0x306D` | 548 | 205 | 205/205 | 38/38 | 1838 | `src/recovered/batch16c/vm_ovl_006c_306d_cpu.c` |
| `OVL_006C_33E7` | `0x006C:0x33E7` | 248 | 88 | 88/88 | 14/14 | 752 | `src/recovered/batch16c/vm_ovl_006c_33e7_cpu.c` |
| `OVL_006C_382D` | `0x006C:0x382D` | 1796 | 713 | 713/713 | 110/110 | 6038 | `src/recovered/batch16c/vm_ovl_006c_382d_cpu.c` |
| `OVL_006C_42ED` | `0x006C:0x42ED` | 359 | 127 | 127/127 | 20/20 | 1082 | `src/recovered/batch16c/vm_ovl_006c_42ed_cpu.c` |
| `OVL_006F_0010` | `0x006F:0x0010` | 391 | 147 | 147/147 | 12/12 | 1074 | `src/recovered/batch16c/vm_ovl_006f_0010_cpu.c` |
| `OVL_006F_01B8` | `0x006F:0x01B8` | 226 | 84 | 84/84 | 8/8 | 632 | `src/recovered/batch16c/vm_ovl_006f_01b8_cpu.c` |
| `OVL_006F_02AE` | `0x006F:0x02AE` | 129 | 51 | 51/51 | 8/8 | 434 | `src/recovered/batch16c/vm_ovl_006f_02ae_cpu.c` |
| `OVL_006F_0482` | `0x006F:0x0482` | 498 | 183 | 183/183 | 6/6 | 1194 | `src/recovered/batch16c/vm_ovl_006f_0482_cpu.c` |
| `OVL_006F_069E` | `0x006F:0x069E` | 1062 | 396 | 396/396 | 24/24 | 2760 | `src/recovered/batch16c/vm_ovl_006f_069e_cpu.c` |
| `OVL_006F_0AEC` | `0x006F:0x0AEC` | 940 | 347 | 347/347 | 16/16 | 2338 | `src/recovered/batch16c/vm_ovl_006f_0aec_cpu.c` |
| `OVL_006F_1262` | `0x006F:0x1262` | 452 | 174 | 174/174 | 14/14 | 1268 | `src/recovered/batch16c/vm_ovl_006f_1262_cpu.c` |
| `OVL_006F_1602` | `0x006F:0x1602` | 1731 | 658 | 658/658 | 40/40 | 4588 | `src/recovered/batch16c/vm_ovl_006f_1602_cpu.c` |
| `OVL_006F_1D58` | `0x006F:0x1D58` | 1375 | 539 | 539/539 | 22/22 | 3586 | `src/recovered/batch16c/vm_ovl_006f_1d58_cpu.c` |
| `OVL_006F_22D5` | `0x006F:0x22D5` | 267 | 107 | 107/107 | 14/14 | 866 | `src/recovered/batch16c/vm_ovl_006f_22d5_cpu.c` |
| `OVL_0075_0006` | `0x0075:0x0006` | 270 | 109 | 109/109 | 10/10 | 814 | `src/recovered/batch16c/vm_ovl_0075_0006_cpu.c` |
| `OVL_0075_02A4` | `0x0075:0x02A4` | 1039 | 468 | 468/468 | 6/6 | 2904 | `src/recovered/batch16c/vm_ovl_0075_02a4_cpu.c` |
| `OVL_0075_06B3` | `0x0075:0x06B3` | 579 | 227 | 227/227 | 22/22 | 1714 | `src/recovered/batch16c/vm_ovl_0075_06b3_cpu.c` |
| `OVL_0077_004A` | `0x0077:0x004A` | 1219 | 495 | 495/495 | 30/30 | 3450 | `src/recovered/batch16c/vm_ovl_0077_004a_cpu.c` |
| `OVL_0077_0AB3` | `0x0077:0x0AB3` | 621 | 243 | 243/243 | 44/44 | 2162 | `src/recovered/batch16c/vm_ovl_0077_0ab3_cpu.c` |
| `OVL_0077_0D70` | `0x0077:0x0D70` | 243 | 100 | 100/100 | 12/12 | 792 | `src/recovered/batch16c/vm_ovl_0077_0d70_cpu.c` |
| `OVL_0077_0EF8` | `0x0077:0x0EF8` | 1436 | 566 | 566/566 | 88/88 | 4804 | `src/recovered/batch16c/vm_ovl_0077_0ef8_cpu.c` |
| `OVL_0077_14D0` | `0x0077:0x14D0` | 584 | 208 | 208/208 | 44/44 | 1952 | `src/recovered/batch16c/vm_ovl_0077_14d0_cpu.c` |
| `OVL_0077_1734` | `0x0077:0x1734` | 168 | 61 | 61/61 | 4/4 | 430 | `src/recovered/batch16c/vm_ovl_0077_1734_cpu.c` |
| `OVL_0077_1A8A` | `0x0077:0x1A8A` | 513 | 180 | 180/180 | 32/32 | 1592 | `src/recovered/batch16c/vm_ovl_0077_1a8a_cpu.c` |
| `OVL_0077_1CEE` | `0x0077:0x1CEE` | 474 | 179 | 179/179 | 14/14 | 1298 | `src/recovered/batch16c/vm_ovl_0077_1cee_cpu.c` |
| `OVL_0077_1F52` | `0x0077:0x1F52` | 456 | 187 | 187/187 | 20/20 | 1442 | `src/recovered/batch16c/vm_ovl_0077_1f52_cpu.c` |
| `OVL_0077_2156` | `0x0077:0x2156` | 800 | 305 | 305/305 | 24/24 | 2214 | `src/recovered/batch16c/vm_ovl_0077_2156_cpu.c` |
| `OVL_0077_24A7` | `0x0077:0x24A7` | 692 | 267 | 267/267 | 20/20 | 1922 | `src/recovered/batch16c/vm_ovl_0077_24a7_cpu.c` |
| `OVL_0077_299C` | `0x0077:0x299C` | 369 | 164 | 164/164 | 18/18 | 1272 | `src/recovered/batch16c/vm_ovl_0077_299c_cpu.c` |
| `OVL_007D_0000` | `0x007D:0x0000` | 754 | 248 | 248/248 | 56/56 | 2384 | `src/recovered/batch16c/vm_ovl_007d_0000_cpu.c` |
| `OVL_007D_0721` | `0x007D:0x0721` | 310 | 131 | 131/131 | 34/34 | 1330 | `src/recovered/batch16c/vm_ovl_007d_0721_cpu.c` |
| `OVL_007D_0871` | `0x007D:0x0871` | 166 | 61 | 61/61 | 8/8 | 494 | `src/recovered/batch16c/vm_ovl_007d_0871_cpu.c` |
| `OVL_007D_0925` | `0x007D:0x0925` | 182 | 68 | 68/68 | 8/8 | 536 | `src/recovered/batch16c/vm_ovl_007d_0925_cpu.c` |
| `OVL_007D_09E7` | `0x007D:0x09E7` | 291 | 103 | 103/103 | 14/14 | 842 | `src/recovered/batch16c/vm_ovl_007d_09e7_cpu.c` |
| `OVL_007D_0B0A` | `0x007D:0x0B0A` | 168 | 63 | 63/63 | 8/8 | 506 | `src/recovered/batch16c/vm_ovl_007d_0b0a_cpu.c` |
| `OVL_007D_0BB2` | `0x007D:0x0BB2` | 184 | 66 | 66/66 | 10/10 | 556 | `src/recovered/batch16c/vm_ovl_007d_0bb2_cpu.c` |
| `OVL_007D_0C9A` | `0x007D:0x0C9A` | 454 | 181 | 181/181 | 28/28 | 1534 | `src/recovered/batch16c/vm_ovl_007d_0c9a_cpu.c` |
| `OVL_007F_0CEB` | `0x007F:0x0CEB` | 659 | 260 | 260/260 | 24/24 | 1944 | `src/recovered/batch16c/vm_ovl_007f_0ceb_cpu.c` |
| `OVL_007F_19B2` | `0x007F:0x19B2` | 2212 | 809 | 809/809 | 108/108 | 6582 | `src/recovered/batch16c/vm_ovl_007f_19b2_cpu.c` |
| `OVL_0086_008A` | `0x0086:0x008A` | 509 | 213 | 213/213 | 32/32 | 1790 | `src/recovered/batch16c/vm_ovl_0086_008a_cpu.c` |
| `OVL_0086_08C3` | `0x0086:0x08C3` | 443 | 168 | 168/168 | 22/22 | 1360 | `src/recovered/batch16c/vm_ovl_0086_08c3_cpu.c` |
| `OVL_0086_0A91` | `0x0086:0x0A91` | 285 | 101 | 101/101 | 12/12 | 798 | `src/recovered/batch16c/vm_ovl_0086_0a91_cpu.c` |
| `OVL_0086_0C20` | `0x0086:0x0C20` | 815 | 322 | 322/322 | 40/40 | 2572 | `src/recovered/batch16c/vm_ovl_0086_0c20_cpu.c` |
| `OVL_0086_0F4F` | `0x0086:0x0F4F` | 181 | 75 | 75/75 | 12/12 | 642 | `src/recovered/batch16c/vm_ovl_0086_0f4f_cpu.c` |
| `OVL_0086_100F` | `0x0086:0x100F` | 39 | 18 | 18/18 | 0/0 | 108 | `src/recovered/batch16c/vm_ovl_0086_100f_cpu.c` |
| `OVL_0086_1040` | `0x0086:0x1040` | 43 | 19 | 19/19 | 0/0 | 114 | `src/recovered/batch16c/vm_ovl_0086_1040_cpu.c` |
| `OVL_0086_106B` | `0x0086:0x106B` | 59 | 23 | 23/23 | 4/4 | 202 | `src/recovered/batch16c/vm_ovl_0086_106b_cpu.c` |
| `OVL_0086_10A7` | `0x0086:0x10A7` | 54 | 29 | 29/29 | 0/0 | 174 | `src/recovered/batch16c/vm_ovl_0086_10a7_cpu.c` |
| `OVL_0086_10E9` | `0x0086:0x10E9` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_10e9_cpu.c` |
| `OVL_0086_1123` | `0x0086:0x1123` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_1123_cpu.c` |
| `OVL_0086_1162` | `0x0086:0x1162` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_1162_cpu.c` |
| `OVL_0086_1190` | `0x0086:0x1190` | 52 | 27 | 27/27 | 0/0 | 162 | `src/recovered/batch16c/vm_ovl_0086_1190_cpu.c` |
| `OVL_0086_11DD` | `0x0086:0x11DD` | 188 | 79 | 79/79 | 6/6 | 570 | `src/recovered/batch16c/vm_ovl_0086_11dd_cpu.c` |
| `OVL_0086_12A5` | `0x0086:0x12A5` | 184 | 73 | 73/73 | 14/14 | 662 | `src/recovered/batch16c/vm_ovl_0086_12a5_cpu.c` |
| `OVL_0086_136E` | `0x0086:0x136E` | 94 | 38 | 38/38 | 6/6 | 324 | `src/recovered/batch16c/vm_ovl_0086_136e_cpu.c` |
| `OVL_0086_13D8` | `0x0086:0x13D8` | 96 | 40 | 40/40 | 2/2 | 272 | `src/recovered/batch16c/vm_ovl_0086_13d8_cpu.c` |
| `OVL_0086_1439` | `0x0086:0x1439` | 84 | 41 | 41/41 | 0/0 | 246 | `src/recovered/batch16c/vm_ovl_0086_1439_cpu.c` |
| `OVL_0086_1499` | `0x0086:0x1499` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_1499_cpu.c` |
| `OVL_0086_14C7` | `0x0086:0x14C7` | 71 | 37 | 37/37 | 0/0 | 222 | `src/recovered/batch16c/vm_ovl_0086_14c7_cpu.c` |
| `OVL_0086_151B` | `0x0086:0x151B` | 309 | 122 | 122/122 | 24/24 | 1116 | `src/recovered/batch16c/vm_ovl_0086_151b_cpu.c` |
| `OVL_0086_1658` | `0x0086:0x1658` | 383 | 144 | 144/144 | 22/22 | 1216 | `src/recovered/batch16c/vm_ovl_0086_1658_cpu.c` |
| `OVL_0086_17E9` | `0x0086:0x17E9` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_17e9_cpu.c` |
| `OVL_0086_1822` | `0x0086:0x1822` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_1822_cpu.c` |
| `OVL_0086_185B` | `0x0086:0x185B` | 169 | 73 | 73/73 | 6/6 | 534 | `src/recovered/batch16c/vm_ovl_0086_185b_cpu.c` |
| `OVL_0086_190F` | `0x0086:0x190F` | 179 | 67 | 67/67 | 6/6 | 498 | `src/recovered/batch16c/vm_ovl_0086_190f_cpu.c` |
| `OVL_0086_19C3` | `0x0086:0x19C3` | 70 | 36 | 36/36 | 0/0 | 216 | `src/recovered/batch16c/vm_ovl_0086_19c3_cpu.c` |
| `OVL_0086_1A16` | `0x0086:0x1A16` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_1a16_cpu.c` |
| `OVL_0086_1A4F` | `0x0086:0x1A4F` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_1a4f_cpu.c` |
| `OVL_0086_1A8A` | `0x0086:0x1A8A` | 54 | 29 | 29/29 | 0/0 | 174 | `src/recovered/batch16c/vm_ovl_0086_1a8a_cpu.c` |
| `OVL_0086_1ACC` | `0x0086:0x1ACC` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16c/vm_ovl_0086_1acc_cpu.c` |
| `OVL_0086_1B11` | `0x0086:0x1B11` | 1060 | 402 | 402/402 | 48/48 | 3180 | `src/recovered/batch16c/vm_ovl_0086_1b11_cpu.c` |

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch16c_manifest.json`.
- **Per-instruction differential:** `python3 -B tools/overlay/batch16c_vm_insn_audit.py --unicorn` prints one `ROW_EXECUTED <id> PASS` line
  per row and ends `INSN_PROBE_ROWS: 73 of 73 rows PASS; 13393/13393 instruction starts agree; 1566/1566 branch outcomes; 105414 cases`.
- Totals: 254 cases with OF masked after a multi-bit shift, 35 cases where both
  sides raised a divide error, 40 states redrawn for the 64 KiB offset wrap, 0 unprobed starts.
- Only `docs/re/vm_borland_rtl_manifest.json` and `docs/re/vm_batch16c_manifest.json` are loaded together.

## Contract and limits

`EMIT_CHECK` compares every lifted byte span against the original image. A row passes only when the original and
the C body agree on every probed step. A callee is compared at its entry only. No credit is claimed for any row
here, and no identity argument is made.
