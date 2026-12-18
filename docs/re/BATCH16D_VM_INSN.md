# Batch 16d (`pr_vm` Factory): 63 overlay rows, per-instruction evidence

Evidence-only lift of 63 uncredited, uncovered GAME.OVR functions in units `0x0086`, `0x009E`, `0x03B0`, `0x03B4`, `0x03B6`, `0x03B9`, `0x03BD`, `0x03C6`, `0x03CE`, `0x03D2`, made with
`tools/overlay/lift_unit_vm.py` and checked row by row with the per-instruction differential
`tools/overlay/verify_insn_vm.py` through the registered checker `tools/overlay/batch16d_vm_insn_audit.py`.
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

## Rows (63)

| Original ID | Segment:Offset | Code bytes | Instructions | Starts agreeing | Branch outcomes | Cases | C source |
| --- | --- | ---: | ---: | ---: | ---: | ---: | --- |
| `OVL_0086_1F41` | `0x0086:0x1F41` | 290 | 111 | 111/111 | 16/16 | 922 | `src/recovered/batch16d/vm_ovl_0086_1f41_cpu.c` |
| `OVL_0086_206F` | `0x0086:0x206F` | 416 | 137 | 137/137 | 18/18 | 1110 | `src/recovered/batch16d/vm_ovl_0086_206f_cpu.c` |
| `OVL_0086_2217` | `0x0086:0x2217` | 61 | 25 | 25/25 | 2/2 | 182 | `src/recovered/batch16d/vm_ovl_0086_2217_cpu.c` |
| `OVL_0086_225D` | `0x0086:0x225D` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16d/vm_ovl_0086_225d_cpu.c` |
| `OVL_0086_228A` | `0x0086:0x228A` | 165 | 61 | 61/61 | 6/6 | 462 | `src/recovered/batch16d/vm_ovl_0086_228a_cpu.c` |
| `OVL_0086_232F` | `0x0086:0x232F` | 17 | 9 | 9/9 | 0/0 | 54 | `src/recovered/batch16d/vm_ovl_0086_232f_cpu.c` |
| `OVL_0086_234C` | `0x0086:0x234C` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16d/vm_ovl_0086_234c_cpu.c` |
| `OVL_0086_2385` | `0x0086:0x2385` | 326 | 118 | 118/118 | 16/16 | 964 | `src/recovered/batch16d/vm_ovl_0086_2385_cpu.c` |
| `OVL_0086_24D6` | `0x0086:0x24D6` | 72 | 35 | 35/35 | 0/0 | 210 | `src/recovered/batch16d/vm_ovl_0086_24d6_cpu.c` |
| `OVL_0086_2540` | `0x0086:0x2540` | 179 | 63 | 63/63 | 10/10 | 538 | `src/recovered/batch16d/vm_ovl_0086_2540_cpu.c` |
| `OVL_0086_2604` | `0x0086:0x2604` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16d/vm_ovl_0086_2604_cpu.c` |
| `OVL_0086_263D` | `0x0086:0x263D` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16d/vm_ovl_0086_263d_cpu.c` |
| `OVL_0086_266B` | `0x0086:0x266B` | 249 | 104 | 104/104 | 8/8 | 752 | `src/recovered/batch16d/vm_ovl_0086_266b_cpu.c` |
| `OVL_0086_2764` | `0x0086:0x2764` | 292 | 117 | 117/117 | 16/16 | 958 | `src/recovered/batch16d/vm_ovl_0086_2764_cpu.c` |
| `OVL_0086_2892` | `0x0086:0x2892` | 42 | 20 | 20/20 | 0/0 | 120 | `src/recovered/batch16d/vm_ovl_0086_2892_cpu.c` |
| `OVL_0086_28BC` | `0x0086:0x28BC` | 159 | 61 | 61/61 | 6/6 | 462 | `src/recovered/batch16d/vm_ovl_0086_28bc_cpu.c` |
| `OVL_0086_295B` | `0x0086:0x295B` | 604 | 242 | 242/242 | 38/38 | 2060 | `src/recovered/batch16d/vm_ovl_0086_295b_cpu.c` |
| `OVL_0086_2BB7` | `0x0086:0x2BB7` | 72 | 37 | 37/37 | 0/0 | 222 | `src/recovered/batch16d/vm_ovl_0086_2bb7_cpu.c` |
| `OVL_0086_2C09` | `0x0086:0x2C09` | 46 | 21 | 21/21 | 0/0 | 126 | `src/recovered/batch16d/vm_ovl_0086_2c09_cpu.c` |
| `OVL_0086_2C43` | `0x0086:0x2C43` | 437 | 158 | 158/158 | 28/28 | 1396 | `src/recovered/batch16d/vm_ovl_0086_2c43_cpu.c` |
| `OVL_0086_2E02` | `0x0086:0x2E02` | 65 | 32 | 32/32 | 2/2 | 224 | `src/recovered/batch16d/vm_ovl_0086_2e02_cpu.c` |
| `OVL_0086_2E4D` | `0x0086:0x2E4D` | 140 | 56 | 56/56 | 6/6 | 432 | `src/recovered/batch16d/vm_ovl_0086_2e4d_cpu.c` |
| `OVL_0086_2EE5` | `0x0086:0x2EE5` | 104 | 46 | 46/46 | 2/2 | 308 | `src/recovered/batch16d/vm_ovl_0086_2ee5_cpu.c` |
| `OVL_0086_2F4D` | `0x0086:0x2F4D` | 63 | 35 | 35/35 | 0/0 | 210 | `src/recovered/batch16d/vm_ovl_0086_2f4d_cpu.c` |
| `OVL_0086_2F99` | `0x0086:0x2F99` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16d/vm_ovl_0086_2f99_cpu.c` |
| `OVL_0086_2FD0` | `0x0086:0x2FD0` | 77 | 34 | 34/34 | 2/2 | 236 | `src/recovered/batch16d/vm_ovl_0086_2fd0_cpu.c` |
| `OVL_0086_302A` | `0x0086:0x302A` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16d/vm_ovl_0086_302a_cpu.c` |
| `OVL_0086_3058` | `0x0086:0x3058` | 58 | 32 | 32/32 | 0/0 | 192 | `src/recovered/batch16d/vm_ovl_0086_3058_cpu.c` |
| `OVL_0086_30A2` | `0x0086:0x30A2` | 45 | 25 | 25/25 | 0/0 | 150 | `src/recovered/batch16d/vm_ovl_0086_30a2_cpu.c` |
| `OVL_0086_30D9` | `0x0086:0x30D9` | 356 | 151 | 151/151 | 10/10 | 1066 | `src/recovered/batch16d/vm_ovl_0086_30d9_cpu.c` |
| `OVL_0086_328A` | `0x0086:0x328A` | 123 | 43 | 43/43 | 8/8 | 386 | `src/recovered/batch16d/vm_ovl_0086_328a_cpu.c` |
| `OVL_0086_331A` | `0x0086:0x331A` | 249 | 113 | 113/113 | 2/2 | 710 | `src/recovered/batch16d/vm_ovl_0086_331a_cpu.c` |
| `OVL_009E_0026` | `0x009E:0x0026` | 282 | 94 | 94/94 | 20/20 | 884 | `src/recovered/batch16d/vm_ovl_009e_0026_cpu.c` |
| `OVL_009E_0160` | `0x009E:0x0160` | 410 | 140 | 140/140 | 22/22 | 1192 | `src/recovered/batch16d/vm_ovl_009e_0160_cpu.c` |
| `OVL_009E_02FA` | `0x009E:0x02FA` | 1985 | 911 | 911/911 | all 40 | 6106 | `src/recovered/batch16d/vm_ovl_009e_02fa_cpu.c` |
| `OVL_009E_0AE7` | `0x009E:0x0AE7` | 360 | 164 | 164/164 | 16/16 | 1240 | `src/recovered/batch16d/vm_ovl_009e_0ae7_cpu.c` |
| `OVL_009E_0C4F` | `0x009E:0x0C4F` | 104 | 41 | 41/41 | 8/8 | 374 | `src/recovered/batch16d/vm_ovl_009e_0c4f_cpu.c` |
| `OVL_009E_0CB7` | `0x009E:0x0CB7` | 172 | 65 | 65/65 | 10/10 | 550 | `src/recovered/batch16d/vm_ovl_009e_0cb7_cpu.c` |
| `OVL_009E_0F06` | `0x009E:0x0F06` | 204 | 74 | 74/74 | 6/6 | 540 | `src/recovered/batch16d/vm_ovl_009e_0f06_cpu.c` |
| `OVL_009E_0FD2` | `0x009E:0x0FD2` | 56 | 25 | 25/25 | 2/2 | 182 | `src/recovered/batch16d/vm_ovl_009e_0fd2_cpu.c` |
| `OVL_009E_100A` | `0x009E:0x100A` | 55 | 24 | 24/24 | 2/2 | 176 | `src/recovered/batch16d/vm_ovl_009e_100a_cpu.c` |
| `OVL_009E_1041` | `0x009E:0x1041` | 55 | 24 | 24/24 | 2/2 | 176 | `src/recovered/batch16d/vm_ovl_009e_1041_cpu.c` |
| `OVL_009E_1081` | `0x009E:0x1081` | 99 | 41 | 41/41 | 2/2 | 278 | `src/recovered/batch16d/vm_ovl_009e_1081_cpu.c` |
| `OVL_009E_1344` | `0x009E:0x1344` | 772 | 297 | 297/297 | 34/34 | 2326 | `src/recovered/batch16d/vm_ovl_009e_1344_cpu.c` |
| `OVL_009E_1656` | `0x009E:0x1656` | 231 | 93 | 93/93 | 16/16 | 814 | `src/recovered/batch16d/vm_ovl_009e_1656_cpu.c` |
| `OVL_009E_175D` | `0x009E:0x175D` | 235 | 82 | 82/82 | 20/20 | 812 | `src/recovered/batch16d/vm_ovl_009e_175d_cpu.c` |
| `OVL_009E_1869` | `0x009E:0x1869` | 201 | 75 | 75/75 | 6/6 | 546 | `src/recovered/batch16d/vm_ovl_009e_1869_cpu.c` |
| `OVL_03B0_03BD` | `0x03B0:0x03BD` | 830 | 298 | 298/298 | 76/76 | 3004 | `src/recovered/batch16d/vm_ovl_03b0_03bd_cpu.c` |
| `OVL_03B0_0D9A` | `0x03B0:0x0D9A` | 784 | 312 | 312/312 | 44/44 | 2576 | `src/recovered/batch16d/vm_ovl_03b0_0d9a_cpu.c` |
| `OVL_03B0_10D1` | `0x03B0:0x10D1` | 111 | 52 | 52/52 | 2/2 | 344 | `src/recovered/batch16d/vm_ovl_03b0_10d1_cpu.c` |
| `OVL_03B4_016D` | `0x03B4:0x016D` | 307 | 114 | 114/114 | 22/22 | 1036 | `src/recovered/batch16d/vm_ovl_03b4_016d_cpu.c` |
| `OVL_03B6_0207` | `0x03B6:0x0207` | 124 | 66 | 66/66 | 0/0 | 396 | `src/recovered/batch16d/vm_ovl_03b6_0207_cpu.c` |
| `OVL_03B9_00A2` | `0x03B9:0x00A2` | 1005 | 404 | 404/404 | 44/44 | 3128 | `src/recovered/batch16d/vm_ovl_03b9_00a2_cpu.c` |
| `OVL_03B9_04F9` | `0x03B9:0x04F9` | 214 | 92 | 92/92 | 4/4 | 616 | `src/recovered/batch16d/vm_ovl_03b9_04f9_cpu.c` |
| `OVL_03BD_0000` | `0x03BD:0x0000` | 341 | 149 | 149/149 | 20/20 | 1214 | `src/recovered/batch16d/vm_ovl_03bd_0000_cpu.c` |
| `OVL_03BD_05FD` | `0x03BD:0x05FD` | 1975 | 827 | 827/827 | 74/74 | 6146 | `src/recovered/batch16d/vm_ovl_03bd_05fd_cpu.c` |
| `OVL_03BD_10C7` | `0x03BD:0x10C7` | 319 | 124 | 124/124 | 4/4 | 808 | `src/recovered/batch16d/vm_ovl_03bd_10c7_cpu.c` |
| `OVL_03C6_00E3` | `0x03C6:0x00E3` | 34 | 17 | 17/17 | 2/2 | 134 | `src/recovered/batch16d/vm_ovl_03c6_00e3_cpu.c` |
| `OVL_03C6_0105` | `0x03C6:0x0105` | 34 | 17 | 17/17 | 2/2 | 134 | `src/recovered/batch16d/vm_ovl_03c6_0105_cpu.c` |
| `OVL_03C6_0E11` | `0x03C6:0x0E11` | 662 | 257 | 257/257 | 20/20 | 1862 | `src/recovered/batch16d/vm_ovl_03c6_0e11_cpu.c` |
| `OVL_03CE_0022` | `0x03CE:0x0022` | 207 | 76 | 76/76 | 4/4 | 520 | `src/recovered/batch16d/vm_ovl_03ce_0022_cpu.c` |
| `OVL_03CE_01C8` | `0x03CE:0x01C8` | 820 | 353 | 353/353 | 12/12 | 2310 | `src/recovered/batch16d/vm_ovl_03ce_01c8_cpu.c` |
| `OVL_03D2_0004` | `0x03D2:0x0004` | 243 | 111 | 111/111 | 2/2 | 698 | `src/recovered/batch16d/vm_ovl_03d2_0004_cpu.c` |

## Verification

- **Byte-exact emitter check:** `python3 -B tools/overlay/lift_unit_vm.py --check --manifest docs/re/vm_batch16d_manifest.json`.
- **Per-instruction differential:** `python3 -B tools/overlay/batch16d_vm_insn_audit.py --unicorn` prints one `ROW_EXECUTED <id> PASS` line
  per row and ends `INSN_PROBE_ROWS: 63 of 63 rows PASS; 7455/7455 instruction starts agree; 734/734 branch outcomes; 56474 cases`.
- Totals: 96 cases with OF masked after a multi-bit shift, 15 cases where both
  sides raised a divide error, 18 states redrawn for the 64 KiB offset wrap, 0 unprobed starts.
- Only `docs/re/vm_borland_rtl_manifest.json` and `docs/re/vm_batch16d_manifest.json` are loaded together.

## Contract and limits

`EMIT_CHECK` compares every lifted byte span against the original image. A row passes only when the original and
the C body agree on every probed step. A callee is compared at its entry only. No credit is claimed for any row
here, and no identity argument is made.
