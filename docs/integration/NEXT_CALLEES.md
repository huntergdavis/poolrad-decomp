# Next callees: uncredited routines that would complete the most call trees

**Generated** by `tools/integration/next_callees.py --write`; do not edit by hand. A suggestion for the Poolrad
coordinator (VP decision 2026-12-24), not a credit claim. Definitions are in the script header and in
[CALLS.md](CALLS.md).

- Credited routines with shared-machine C (DOS16 or pr_vm): 234.
- Of these, 47 have a complete call tree today. This counts the 50 pr_vm runtime bodies as
  available: they are infrastructure, not verified, and get no credit.
- Uncredited routines (in the 771) called directly by those 234: 76.
- Credited routines that block trees because they have no shared-machine C (only a private-struct or semantic
  model): 77. They need conversion, not decompilation (CALLS.md, proposal for the 311).

**Columns:**

- "Completes": credited trees that would become complete if this routine alone were added.
- "In trees": credited routines whose tree is incomplete today and contains this routine.
- "Direct callers": credited routines that call it directly.
- "Size": bytes. Overlay sizes are the ledger bound. Resident sizes are the recorded body, or else the span to the
  next known start (an upper bound).
- "Own calls": the original's calls, as the ledger counts them. "none" makes "Completes" exact; otherwise it
  assumes those calls are complete too.
- "C exists": an uncredited DOS16 handler or pr_vm body is already in the tree.

## Greedy order

Each step adds the routine that completes the most further trees, given the earlier steps. The order stops
where no single further routine completes a tree; the trees left need two or more routines, or a conversion
from the last table.

| Step | Routine | Address | Size | Completes | Complete trees after |
| ---: | --- | --- | ---: | ---: | ---: |
| 1 | `OVL_0086_08C3` | unit 0086h +08C3h | 462 | 18 | 65 |
| 2 | `RES_IMAGE_0228C` | 00BA:16EC / image 0228Ch | 247 | 4 | 69 |
| 3 | `OVL_009E_02FA` | unit 009Eh +02FAh | 2029 | 4 | 73 |
| 4 | `RES_IMAGE_07090` | image 07090h | 113 | 3 | 76 |
| 5 | `OVL_009E_0026` | unit 009Eh +0026h | 314 | 3 | 79 |
| 6 | `OVL_03B0_03BD` | unit 03B0h +03BDh | 830 | 2 | 81 |
| 7 | `OVL_001E_00BF` | unit 001Eh +00BFh | 394 | 3 | 84 |
| 8 | `RES_IMAGE_02B8B` | 00BA:1FEB / image 02B8Bh | 430 | 3 | 87 |
| 9 | `OVL_009E_0000` | unit 009Eh +0000h | 38 | 3 | 90 |
| 10 | `RES_IMAGE_01307` | 00BA:0767 / image 01307h | 392 | 3 | 93 |
| 11 | `RES_IMAGE_03F10` | 03F1:0000 / image 03F10h | 311 | 2 | 95 |
| 12 | `RES_IMAGE_030FB` | 00BA:255B / image 030FBh | 220 | 2 | 97 |
| 13 | `OVL_0038_2122` | unit 0038h +2122h | 642 | 2 | 99 |
| 14 | `RES_IMAGE_0704D` | 0464:2A0D / image 0704Dh | 61 | 1 | 100 |
| 15 | `OVL_0025_054E` | unit 0025h +054Eh | 353 | 1 | 101 |
| 16 | `OVL_0086_2764` | unit 0086h +2764h | 302 | 1 | 102 |
| 17 | `RES_IMAGE_01583` | 00BA:09E3 / image 01583h | 400 | 1 | 103 |
| 18 | `OVL_0086_228A` | unit 0086h +228Ah | 165 | 1 | 104 |
| 19 | `OVL_009E_0FD2` | unit 009Eh +0FD2h | 56 | 1 | 105 |
| 20 | `RES_IMAGE_08376` | 0802:0356 / image 08376h | 207 | 1 | 106 |

## Ranked by trees completed alone (top 40)

| Rank | Routine | Address | Size (how) | Completes | In trees | Direct callers | Own calls | C exists |
| ---: | --- | --- | --- | ---: | ---: | ---: | --- | --- |
| 1 | `OVL_0086_08C3` | unit 0086h +08C3h | 462 (ledger bound) | 18 | 32 | 30 | 9 (runtime 1, overlay 5, resident 2, near 1) | pr_vm |
| 2 | `RES_IMAGE_0228C` | 00BA:16EC / image 0228Ch | 247 (span to next start, upper bound) | 4 | 67 | 37 | not in ledger | - |
| 3 | `OVL_009E_02FA` | unit 009Eh +02FAh | 2029 (ledger bound) | 4 | 28 | 10 | 140 (runtime 0, overlay 0, resident 0, near 140) | pr_vm |
| 4 | `RES_IMAGE_07090` | image 07090h | 113 (span to next start, upper bound) | 3 | 49 | 1 | not in ledger | - |
| 5 | `OVL_0038_2122` | unit 0038h +2122h | 642 (ledger bound) | 2 | 2 | 2 | 21 (runtime 9, overlay 2, resident 3, near 7) | pr_vm |
| 6 | `OVL_03B0_03BD` | unit 03B0h +03BDh | 830 (ledger bound) | 1 | 23 | 5 | 21 (runtime 6, overlay 1, resident 9, near 5) | pr_vm |
| 7 | `OVL_009E_0000` | unit 009Eh +0000h | 38 (ledger bound) | 1 | 17 | 9 | 1 (runtime 0, overlay 0, resident 0, near 0, indirect 1) | - |
| 8 | `RES_IMAGE_0704D` | 0464:2A0D / image 0704Dh | 61 (span to next start, upper bound) | 1 | 6 | 1 | not in ledger | - |
| 9 | `OVL_0025_054E` | unit 0025h +054Eh | 353 (ledger bound) | 1 | 2 | 2 | 10 (runtime 2, overlay 7, resident 0, near 1) | pr_vm |
| 10 | `OVL_0086_2764` | unit 0086h +2764h | 302 (ledger bound) | 1 | 2 | 2 | 5 (runtime 1, overlay 2, resident 1, near 1) | pr_vm |
| 11 | `RES_IMAGE_08376` | 0802:0356 / image 08376h | 207 (span to next start, upper bound) | 1 | 1 | 1 | not in ledger | - |
| 12 | `RES_IMAGE_01307` | 00BA:0767 / image 01307h | 392 (span to next start, upper bound) | 0 | 27 | 12 | not in ledger | - |
| 13 | `OVL_009E_0026` | unit 009Eh +0026h | 314 (ledger bound) | 0 | 23 | 13 | 2 (runtime 1, overlay 0, resident 0, near 1) | pr_vm |
| 14 | `RES_IMAGE_03F10` | 03F1:0000 / image 03F10h | 311 (span to next start, upper bound) | 0 | 20 | 1 | not in ledger | - |
| 15 | `RES_IMAGE_02B8B` | 00BA:1FEB / image 02B8Bh | 430 (span to next start, upper bound) | 0 | 16 | 6 | not in ledger | - |
| 16 | `OVL_03C6_052B` | unit 03C6h +052Bh | 446 (ledger bound) | 0 | 15 | 3 | 6 (runtime 0, overlay 2, resident 0, near 4) | pr_vm |
| 17 | `OVL_03C6_0127` | unit 03C6h +0127h | 430 (ledger bound) | 0 | 11 | 1 | 7 (runtime 0, overlay 3, resident 0, near 4) | - |
| 18 | `OVL_03C6_07D4` | unit 03C6h +07D4h | 450 (ledger bound) | 0 | 11 | 1 | 2 (runtime 0, overlay 1, resident 0, near 1) | pr_vm |
| 19 | `OVL_009E_100A` | unit 009Eh +100Ah | 55 (ledger bound) | 0 | 10 | 2 | 1 (runtime 0, overlay 0, resident 0, near 1) | pr_vm |
| 20 | `OVL_03BD_05FD` | unit 03BDh +05FDh | 2059 (ledger bound) | 0 | 10 | 1 | 39 (runtime 0, overlay 0, resident 0, near 39) | pr_vm |
| 21 | `OVL_03C6_1298` | unit 03C6h +1298h | 99 (ledger bound) | 0 | 9 | 4 | 4 (runtime 0, overlay 0, resident 0, near 4) | DOS16 |
| 22 | `OVL_009E_1344` | unit 009Eh +1344h | 786 (ledger bound) | 0 | 7 | 7 | 40 (runtime 27, overlay 1, resident 9, near 3) | pr_vm |
| 23 | `OVL_03B9_00A2` | unit 03B9h +00A2h | 1005 (ledger bound) | 0 | 7 | 2 | 27 (runtime 21, overlay 0, resident 5, near 1) | pr_vm |
| 24 | `OVL_03B9_0697` | unit 03B9h +0697h | 113 (ledger bound) | 0 | 7 | 2 | 3 (runtime 0, overlay 0, resident 0, near 3) | pr_vm |
| 25 | `OVL_03C6_0E11` | unit 03C6h +0E11h | 662 (ledger bound) | 0 | 7 | 1 | 19 (runtime 0, overlay 0, resident 8, near 11) | pr_vm |
| 26 | `RES_IMAGE_034AB` | 00BA:290B / image 034ABh | 595 (span to next start, upper bound) | 0 | 6 | 2 | not in ledger | - |
| 27 | `RES_IMAGE_032CA` | image 032CAh | 175 (span to next start, upper bound) | 0 | 6 | 1 | not in ledger | - |
| 28 | `OVL_007D_03D5` | unit 007Dh +03D5h | 165 (ledger bound) | 0 | 5 | 5 | 2 (runtime 0, overlay 0, resident 0, near 2) | pr_vm |
| 29 | `OVL_006F_1D58` | unit 006Fh +1D58h | 1405 (ledger bound) | 0 | 5 | 2 | 72 (runtime 60, overlay 3, resident 7, near 2) | pr_vm |
| 30 | `RES_IMAGE_0473F` | 0464:00FF / image 0473Fh | 18 (span to next start, upper bound) | 0 | 5 | 2 | not in ledger | - |
| 31 | `OVL_001E_00BF` | unit 001Eh +00BFh | 394 (ledger bound) | 0 | 4 | 4 | 19 (runtime 9, overlay 5, resident 5, near 0) | pr_vm |
| 32 | `OVL_03CE_01C8` | unit 03CEh +01C8h | 820 (ledger bound) | 0 | 4 | 2 | 35 (runtime 24, overlay 0, resident 11, near 0) | pr_vm |
| 33 | `RES_IMAGE_030FB` | 00BA:255B / image 030FBh | 220 (span to next start, upper bound) | 0 | 4 | 2 | not in ledger | - |
| 34 | `RES_IMAGE_025C9` | 00BA:1A29 / image 025C9h | 1474 (span to next start, upper bound) | 0 | 3 | 3 | not in ledger | - |
| 35 | `OVL_001C_3171` | unit 001Ch +3171h | 67 (ledger bound) | 0 | 3 | 2 | 1 (runtime 0, overlay 0, resident 0, near 1) | - |
| 36 | `OVL_007D_09E7` | unit 007Dh +09E7h | 291 (ledger bound) | 0 | 3 | 2 | 5 (runtime 1, overlay 3, resident 0, near 1) | pr_vm |
| 37 | `OVL_006A_077A` | unit 006Ah +077Ah | 170 (ledger bound) | 0 | 3 | 1 | 4 (runtime 1, overlay 1, resident 1, near 1) | pr_vm |
| 38 | `OVL_006A_13F1` | unit 006Ah +13F1h | 184 (ledger bound) | 0 | 3 | 1 | 10 (runtime 2, overlay 2, resident 1, near 5) | pr_vm+DOS16 |
| 39 | `OVL_006A_1C59` | unit 006Ah +1C59h | 534 (ledger bound) | 0 | 3 | 1 | 24 (runtime 15, overlay 4, resident 2, near 3) | pr_vm |
| 40 | `OVL_0077_0AB3` | unit 0077h +0AB3h | 701 (ledger bound) | 0 | 3 | 1 | 29 (runtime 18, overlay 3, resident 1, near 7) | pr_vm |

## Credited routines that block trees for lack of shared-machine C

| Routine | Direct callers among the 234 |
| --- | ---: |
| `OVL_009E_0E52` | 17 |
| `OVL_0025_0000` | 12 |
| `OVL_0025_0136` | 9 |
| `OVL_009E_0E2E` | 9 |
| `RES_00BA_26C2` | 9 |
| `OVL_0038_001F` | 8 |
| `RES_00BA_1693` | 8 |
| `RES_00BA_2637` | 8 |
| `RES_00BA_23B7` | 5 |
| `RES_0709_0768` | 5 |
| `OVL_0025_06AF` | 4 |
| `OVL_009E_115C` | 4 |
| `OVL_03CE_04FC` | 4 |
| `RES_0464_2595` | 4 |
| `RES_0709_0DD3` | 4 |
| `RES_0899_0000` | 4 |
| `RES_0899_0059` | 4 |
| `OVL_0025_0C77` | 3 |
| `OVL_007D_05F0` | 3 |
| `OVL_0086_07D6` | 3 |
| `OVL_03B0_06FB` | 3 |
| `OVL_03BD_057A` | 3 |
| `OVL_03C6_071A` | 3 |
| `RES_00BA_23DB` | 3 |
| `RES_0802_02EB` | 3 |
| `RES_0899_0104` | 3 |
| `OVL_0025_0482` | 2 |
| `OVL_0038_0000` | 2 |
| `OVL_005E_2879` | 2 |
| `OVL_006C_3291` | 2 |
| `OVL_0086_323D` | 2 |
| `OVL_03B9_05D9` | 2 |
| `OVL_03C6_10A7` | 2 |
| `RES_00BA_1509` | 2 |
| `RES_00BA_2433` | 2 |
| `RES_0464_248E` | 2 |
| `RES_0709_0BF5` | 2 |
| `RES_0802_095D` | 2 |
| `OVL_0020_11AC` | 1 |
| `OVL_0025_01B6` | 1 |
| `OVL_0025_0341` | 1 |
| `OVL_0025_0F53` | 1 |
| `OVL_0033_0810` | 1 |
| `OVL_0033_11B4` | 1 |
| `OVL_0033_12E1` | 1 |
| `OVL_0038_101D` | 1 |
| `OVL_005E_0E52` | 1 |
| `OVL_005E_1351` | 1 |
| `OVL_005E_17F6` | 1 |
| `OVL_006A_0214` | 1 |
| `OVL_006F_032F` | 1 |
| `OVL_006F_0EC4` | 1 |
| `OVL_006F_1446` | 1 |
| `OVL_0077_27DF` | 1 |
| `OVL_007D_047A` | 1 |
| `OVL_0086_059C` | 1 |
| `OVL_009E_110D` | 1 |
| `OVL_03B0_11F3` | 1 |
| `OVL_03B4_00C7` | 1 |
| `OVL_03B4_00FB` | 1 |
| `OVL_03B4_012F` | 1 |
| `OVL_03B6_0000` | 1 |
| `OVL_03B9_048F` | 1 |
| `OVL_03BD_0155` | 1 |
| `OVL_03BD_047B` | 1 |
| `OVL_03C6_03A0` | 1 |
| `OVL_03C6_0CB9` | 1 |
| `OVL_03CE_014E` | 1 |
| `RES_00BA_15F7` | 1 |
| `RES_00BA_2228` | 1 |
| `RES_00BA_2E46` | 1 |
| `RES_0464_0111` | 1 |
| `RES_0464_15C7` | 1 |
| `RES_0709_09E3` | 1 |
| `RES_0709_0D68` | 1 |
| `RES_0802_0716` | 1 |
| `RES_0802_094A` | 1 |
