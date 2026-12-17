# Batch 16b (`pr_vm` Factory): 87 overlay rows, per-instruction evidence

Evidence-only lift of 87 uncredited, uncovered GAME.OVR functions in units `0x0038`, `0x005E`, `0x0068`, `0x006A`, `0x006C`, made with
`tools/overlay/lift_unit_vm.py` and checked row by row with the per-instruction differential
`tools/overlay/verify_insn_vm.py` through the registered checker `tools/overlay/batch16b_vm_insn_audit.py`.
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

## Rows (87)

| Original ID | Segment:Offset | Code bytes | Instructions | Starts agreeing | Branch outcomes | Cases | C source |
| --- | --- | ---: | ---: | ---: | ---: | ---: | --- |
| `OVL_0038_07E0` | `0x0038:0x07E0` | 312 | 103 | 103/103 | 18/18 | 906 | `src/recovered/batch16b/vm_ovl_0038_07e0_cpu.c` |
| `OVL_0038_0A65` | `0x0038:0x0A65` | 172 | 54 | 54/54 | 8/8 | 452 | `src/recovered/batch16b/vm_ovl_0038_0a65_cpu.c` |
| `OVL_0038_0B1B` | `0x0038:0x0B1B` | 145 | 47 | 47/47 | 4/4 | 346 | `src/recovered/batch16b/vm_ovl_0038_0b1b_cpu.c` |
| `OVL_0038_0BCF` | `0x0038:0x0BCF` | 55 | 22 | 22/22 | 0/0 | 132 | `src/recovered/batch16b/vm_ovl_0038_0bcf_cpu.c` |
| `OVL_0038_0FAC` | `0x0038:0x0FAC` | 113 | 41 | 41/41 | 6/6 | 342 | `src/recovered/batch16b/vm_ovl_0038_0fac_cpu.c` |
| `OVL_0038_1086` | `0x0038:0x1086` | 59 | 24 | 24/24 | 4/4 | 208 | `src/recovered/batch16b/vm_ovl_0038_1086_cpu.c` |
| `OVL_0038_1168` | `0x0038:0x1168` | 145 | 59 | 59/59 | 8/8 | 482 | `src/recovered/batch16b/vm_ovl_0038_1168_cpu.c` |
| `OVL_0038_12FB` | `0x0038:0x12FB` | 68 | 29 | 29/29 | 4/4 | 238 | `src/recovered/batch16b/vm_ovl_0038_12fb_cpu.c` |
| `OVL_0038_1399` | `0x0038:0x1399` | 185 | 72 | 72/72 | 10/10 | 592 | `src/recovered/batch16b/vm_ovl_0038_1399_cpu.c` |
| `OVL_0038_14EB` | `0x0038:0x14EB` | 68 | 29 | 29/29 | 4/4 | 238 | `src/recovered/batch16b/vm_ovl_0038_14eb_cpu.c` |
| `OVL_0038_1545` | `0x0038:0x1545` | 153 | 60 | 60/60 | 2/2 | 392 | `src/recovered/batch16b/vm_ovl_0038_1545_cpu.c` |
| `OVL_0038_15EB` | `0x0038:0x15EB` | 114 | 43 | 43/43 | 2/2 | 290 | `src/recovered/batch16b/vm_ovl_0038_15eb_cpu.c` |
| `OVL_0038_1699` | `0x0038:0x1699` | 34 | 17 | 17/17 | 0/0 | 102 | `src/recovered/batch16b/vm_ovl_0038_1699_cpu.c` |
| `OVL_0038_16BB` | `0x0038:0x16BB` | 43 | 17 | 17/17 | 2/2 | 134 | `src/recovered/batch16b/vm_ovl_0038_16bb_cpu.c` |
| `OVL_0038_176F` | `0x0038:0x176F` | 326 | 114 | 114/114 | 16/16 | 940 | `src/recovered/batch16b/vm_ovl_0038_176f_cpu.c` |
| `OVL_0038_18B5` | `0x0038:0x18B5` | 115 | 45 | 45/45 | 0/0 | 270 | `src/recovered/batch16b/vm_ovl_0038_18b5_cpu.c` |
| `OVL_0038_1935` | `0x0038:0x1935` | 164 | 64 | 64/64 | 2/2 | 416 | `src/recovered/batch16b/vm_ovl_0038_1935_cpu.c` |
| `OVL_0038_19D9` | `0x0038:0x19D9` | 64 | 26 | 26/26 | 2/2 | 188 | `src/recovered/batch16b/vm_ovl_0038_19d9_cpu.c` |
| `OVL_0038_1A19` | `0x0038:0x1A19` | 51 | 20 | 20/20 | 0/0 | 120 | `src/recovered/batch16b/vm_ovl_0038_1a19_cpu.c` |
| `OVL_0038_1A4C` | `0x0038:0x1A4C` | 51 | 20 | 20/20 | 0/0 | 120 | `src/recovered/batch16b/vm_ovl_0038_1a4c_cpu.c` |
| `OVL_0038_1AAA` | `0x0038:0x1AAA` | 231 | 94 | 94/94 | 14/14 | 788 | `src/recovered/batch16b/vm_ovl_0038_1aaa_cpu.c` |
| `OVL_0038_1BA8` | `0x0038:0x1BA8` | 229 | 86 | 86/86 | 10/10 | 676 | `src/recovered/batch16b/vm_ovl_0038_1ba8_cpu.c` |
| `OVL_0038_1CAD` | `0x0038:0x1CAD` | 438 | 155 | 155/155 | 16/16 | 1186 | `src/recovered/batch16b/vm_ovl_0038_1cad_cpu.c` |
| `OVL_0038_1E77` | `0x0038:0x1E77` | 395 | 144 | 144/144 | 6/6 | 960 | `src/recovered/batch16b/vm_ovl_0038_1e77_cpu.c` |
| `OVL_0038_2122` | `0x0038:0x2122` | 642 | 238 | 238/238 | 32/32 | 1940 | `src/recovered/batch16b/vm_ovl_0038_2122_cpu.c` |
| `OVL_0038_23A4` | `0x0038:0x23A4` | 30 | 12 | 12/12 | 0/0 | 72 | `src/recovered/batch16b/vm_ovl_0038_23a4_cpu.c` |
| `OVL_0038_23C2` | `0x0038:0x23C2` | 30 | 12 | 12/12 | 0/0 | 72 | `src/recovered/batch16b/vm_ovl_0038_23c2_cpu.c` |
| `OVL_0038_23EC` | `0x0038:0x23EC` | 164 | 66 | 66/66 | 2/2 | 428 | `src/recovered/batch16b/vm_ovl_0038_23ec_cpu.c` |
| `OVL_0038_2556` | `0x0038:0x2556` | 76 | 35 | 35/35 | 4/4 | 274 | `src/recovered/batch16b/vm_ovl_0038_2556_cpu.c` |
| `OVL_0038_2610` | `0x0038:0x2610` | 59 | 24 | 24/24 | 2/2 | 176 | `src/recovered/batch16b/vm_ovl_0038_2610_cpu.c` |
| `OVL_0038_2730` | `0x0038:0x2730` | 169 | 61 | 61/61 | 10/10 | 526 | `src/recovered/batch16b/vm_ovl_0038_2730_cpu.c` |
| `OVL_0038_2866` | `0x0038:0x2866` | 63 | 26 | 26/26 | 2/2 | 188 | `src/recovered/batch16b/vm_ovl_0038_2866_cpu.c` |
| `OVL_0038_28BF` | `0x0038:0x28BF` | 66 | 27 | 27/27 | 0/0 | 162 | `src/recovered/batch16b/vm_ovl_0038_28bf_cpu.c` |
| `OVL_0038_2BC8` | `0x0038:0x2BC8` | 73 | 26 | 26/26 | 6/6 | 252 | `src/recovered/batch16b/vm_ovl_0038_2bc8_cpu.c` |
| `OVL_0038_2C1C` | `0x0038:0x2C1C` | 284 | 105 | 105/105 | 4/4 | 694 | `src/recovered/batch16b/vm_ovl_0038_2c1c_cpu.c` |
| `OVL_0038_2EDA` | `0x0038:0x2EDA` | 113 | 47 | 47/47 | 2/2 | 314 | `src/recovered/batch16b/vm_ovl_0038_2eda_cpu.c` |
| `OVL_0038_2F57` | `0x0038:0x2F57` | 334 | 124 | 124/124 | 26/26 | 1160 | `src/recovered/batch16b/vm_ovl_0038_2f57_cpu.c` |
| `OVL_0038_30A5` | `0x0038:0x30A5` | 118 | 41 | 41/41 | 6/6 | 342 | `src/recovered/batch16b/vm_ovl_0038_30a5_cpu.c` |
| `OVL_005E_0000` | `0x005E:0x0000` | 291 | 94 | 94/94 | 10/10 | 724 | `src/recovered/batch16b/vm_ovl_005e_0000_cpu.c` |
| `OVL_005E_0123` | `0x005E:0x0123` | 110 | 36 | 36/36 | 6/6 | 312 | `src/recovered/batch16b/vm_ovl_005e_0123_cpu.c` |
| `OVL_005E_0191` | `0x005E:0x0191` | 161 | 61 | 61/61 | 4/4 | 430 | `src/recovered/batch16b/vm_ovl_005e_0191_cpu.c` |
| `OVL_005E_02F9` | `0x005E:0x02F9` | 814 | 324 | 324/324 | 24/24 | 2328 | `src/recovered/batch16b/vm_ovl_005e_02f9_cpu.c` |
| `OVL_005E_0627` | `0x005E:0x0627` | 235 | 87 | 87/87 | 10/10 | 682 | `src/recovered/batch16b/vm_ovl_005e_0627_cpu.c` |
| `OVL_005E_0712` | `0x005E:0x0712` | 416 | 150 | 150/150 | 12/12 | 1092 | `src/recovered/batch16b/vm_ovl_005e_0712_cpu.c` |
| `OVL_005E_08B2` | `0x005E:0x08B2` | 925 | 331 | 331/331 | 56/56 | 2882 | `src/recovered/batch16b/vm_ovl_005e_08b2_cpu.c` |
| `OVL_005E_0C6A` | `0x005E:0x0C6A` | 185 | 72 | 72/72 | 10/10 | 592 | `src/recovered/batch16b/vm_ovl_005e_0c6a_cpu.c` |
| `OVL_005E_0D23` | `0x005E:0x0D23` | 303 | 102 | 102/102 | 26/26 | 1028 | `src/recovered/batch16b/vm_ovl_005e_0d23_cpu.c` |
| `OVL_005E_0E82` | `0x005E:0x0E82` | 515 | 184 | 184/184 | 32/32 | 1616 | `src/recovered/batch16b/vm_ovl_005e_0e82_cpu.c` |
| `OVL_005E_1085` | `0x005E:0x1085` | 171 | 56 | 56/56 | 10/10 | 496 | `src/recovered/batch16b/vm_ovl_005e_1085_cpu.c` |
| `OVL_005E_116A` | `0x005E:0x116A` | 487 | 177 | 177/177 | 28/28 | 1510 | `src/recovered/batch16b/vm_ovl_005e_116a_cpu.c` |
| `OVL_005E_1406` | `0x005E:0x1406` | 1008 | 340 | 340/340 | 50/50 | 2840 | `src/recovered/batch16b/vm_ovl_005e_1406_cpu.c` |
| `OVL_005E_1884` | `0x005E:0x1884` | 666 | 226 | 226/226 | 28/28 | 1804 | `src/recovered/batch16b/vm_ovl_005e_1884_cpu.c` |
| `OVL_005E_1E16` | `0x005E:0x1E16` | 663 | 230 | 230/230 | 32/32 | 1892 | `src/recovered/batch16b/vm_ovl_005e_1e16_cpu.c` |
| `OVL_005E_20C3` | `0x005E:0x20C3` | 818 | 307 | 307/307 | 40/40 | 2482 | `src/recovered/batch16b/vm_ovl_005e_20c3_cpu.c` |
| `OVL_005E_2414` | `0x005E:0x2414` | 352 | 130 | 130/130 | 14/14 | 1004 | `src/recovered/batch16b/vm_ovl_005e_2414_cpu.c` |
| `OVL_005E_26B0` | `0x005E:0x26B0` | 457 | 182 | 182/182 | 34/34 | 1636 | `src/recovered/batch16b/vm_ovl_005e_26b0_cpu.c` |
| `OVL_005E_2908` | `0x005E:0x2908` | 130 | 44 | 44/44 | 8/8 | 392 | `src/recovered/batch16b/vm_ovl_005e_2908_cpu.c` |
| `OVL_005E_2998` | `0x005E:0x2998` | 209 | 67 | 67/67 | 12/12 | 594 | `src/recovered/batch16b/vm_ovl_005e_2998_cpu.c` |
| `OVL_005E_2AA0` | `0x005E:0x2AA0` | 413 | 170 | 170/170 | 18/18 | 1308 | `src/recovered/batch16b/vm_ovl_005e_2aa0_cpu.c` |
| `OVL_005E_2C3D` | `0x005E:0x2C3D` | 362 | 132 | 132/132 | 18/18 | 1080 | `src/recovered/batch16b/vm_ovl_005e_2c3d_cpu.c` |
| `OVL_005E_2DFA` | `0x005E:0x2DFA` | 1260 | 484 | 484/484 | 98/98 | 4472 | `src/recovered/batch16b/vm_ovl_005e_2dfa_cpu.c` |
| `OVL_005E_3389` | `0x005E:0x3389` | 431 | 143 | 143/143 | 8/8 | 986 | `src/recovered/batch16b/vm_ovl_005e_3389_cpu.c` |
| `OVL_005E_3558` | `0x005E:0x3558` | 652 | 249 | 249/249 | 30/30 | 1974 | `src/recovered/batch16b/vm_ovl_005e_3558_cpu.c` |
| `OVL_005E_37E4` | `0x005E:0x37E4` | 485 | 159 | 159/159 | 44/44 | 1658 | `src/recovered/batch16b/vm_ovl_005e_37e4_cpu.c` |
| `OVL_005E_39D2` | `0x005E:0x39D2` | 180 | 61 | 61/61 | 4/4 | 430 | `src/recovered/batch16b/vm_ovl_005e_39d2_cpu.c` |
| `OVL_005E_3A86` | `0x005E:0x3A86` | 243 | 82 | 82/82 | 10/10 | 652 | `src/recovered/batch16b/vm_ovl_005e_3a86_cpu.c` |
| `OVL_005E_3B93` | `0x005E:0x3B93` | 218 | 76 | 76/76 | 6/6 | 552 | `src/recovered/batch16b/vm_ovl_005e_3b93_cpu.c` |
| `OVL_0068_073B` | `0x0068:0x073B` | 185 | 66 | 66/66 | 10/10 | 556 | `src/recovered/batch16b/vm_ovl_0068_073b_cpu.c` |
| `OVL_0068_0818` | `0x0068:0x0818` | 354 | 144 | 144/144 | 46/46 | 1600 | `src/recovered/batch16b/vm_ovl_0068_0818_cpu.c` |
| `OVL_0068_0989` | `0x0068:0x0989` | 963 | 374 | 374/374 | 62/62 | 3236 | `src/recovered/batch16b/vm_ovl_0068_0989_cpu.c` |
| `OVL_0068_0D6D` | `0x0068:0x0D6D` | 826 | 350 | 350/350 | 54/54 | 2964 | `src/recovered/batch16b/vm_ovl_0068_0d6d_cpu.c` |
| `OVL_006A_036C` | `0x006A:0x036C` | 285 | 114 | 114/114 | 16/16 | 940 | `src/recovered/batch16b/vm_ovl_006a_036c_cpu.c` |
| `OVL_006A_04A1` | `0x006A:0x04A1` | 205 | 89 | 89/89 | 10/10 | 694 | `src/recovered/batch16b/vm_ovl_006a_04a1_cpu.c` |
| `OVL_006A_05A4` | `0x006A:0x05A4` | 470 | 201 | 201/201 | 18/18 | 1494 | `src/recovered/batch16b/vm_ovl_006a_05a4_cpu.c` |
| `OVL_006A_077A` | `0x006A:0x077A` | 170 | 63 | 63/63 | 4/4 | 442 | `src/recovered/batch16b/vm_ovl_006a_077a_cpu.c` |
| `OVL_006A_090A` | `0x006A:0x090A` | 431 | 178 | 178/178 | 26/26 | 1484 | `src/recovered/batch16b/vm_ovl_006a_090a_cpu.c` |
| `OVL_006A_0B5B` | `0x006A:0x0B5B` | 732 | 277 | 277/277 | 48/48 | 2430 | `src/recovered/batch16b/vm_ovl_006a_0b5b_cpu.c` |
| `OVL_006A_0FBC` | `0x006A:0x0FBC` | 1045 | 459 | 459/459 | 88/88 | 4162 | `src/recovered/batch16b/vm_ovl_006a_0fbc_cpu.c` |
| `OVL_006A_13F1` | `0x006A:0x13F1` | 184 | 82 | 82/82 | 16/16 | 748 | `src/recovered/batch16b/vm_ovl_006a_13f1_cpu.c` |
| `OVL_006A_1780` | `0x006A:0x1780` | 247 | 102 | 102/102 | 16/16 | 868 | `src/recovered/batch16b/vm_ovl_006a_1780_cpu.c` |
| `OVL_006A_18E5` | `0x006A:0x18E5` | 331 | 136 | 136/136 | 12/12 | 1008 | `src/recovered/batch16b/vm_ovl_006a_18e5_cpu.c` |
| `OVL_006A_1A97` | `0x006A:0x1A97` | 345 | 144 | 144/144 | 20/20 | 1184 | `src/recovered/batch16b/vm_ovl_006a_1a97_cpu.c` |
| `OVL_006A_1C59` | `0x006A:0x1C59` | 458 | 198 | 198/198 | 28/28 | 1636 | `src/recovered/batch16b/vm_ovl_006a_1c59_cpu.c` |
| `OVL_006A_1E6F` | `0x006A:0x1E6F` | 362 | 154 | 154/154 | 18/18 | 1212 | `src/recovered/batch16b/vm_ovl_006a_1e6f_cpu.c` |
| `OVL_006C_0161` | `0x006C:0x0161` | 912 | 334 | 334/334 | 80/80 | 3284 | `src/recovered/batch16b/vm_ovl_006c_0161_cpu.c` |
| `OVL_006C_056C` | `0x006C:0x056C` | 6502 | 2498 | 2498/2498 | 250/250 | 18988 | `src/recovered/batch16b/vm_ovl_006c_056c_cpu.c` |
| `OVL_006C_1F37` | `0x006C:0x1F37` | 252 | 105 | 105/105 | 8/8 | 758 | `src/recovered/batch16b/vm_ovl_006c_1f37_cpu.c` |

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch16b_manifest.json`.
- **Per-instruction differential:** `python3 -B tools/overlay/batch16b_vm_insn_audit.py --unicorn` prints one `ROW_EXECUTED <id> PASS` line
  per row and ends `INSN_PROBE_ROWS: 87 of 87 rows PASS; 13053/13053 instruction starts agree; 1746/1746 branch outcomes; 106254 cases`.
- Totals: 241 cases with OF masked after a multi-bit shift, 58 cases where both
  sides raised a divide error, 49 states redrawn for the 64 KiB offset wrap, 0 unprobed starts.
- Only `docs/re/vm_borland_rtl_manifest.json` and `docs/re/vm_batch16b_manifest.json` are loaded together.

## Contract and limits

`EMIT_CHECK` compares every lifted byte span against the original image. A row passes only when the original and
the C body agree on every probed step. A callee is compared at its entry only. No credit is claimed for any row
here, and no identity argument is made.
