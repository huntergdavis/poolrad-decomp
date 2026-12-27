# Readable C, batch 1b

This changes the form of 107 already credited routines, with **zero credit** added:
87 earlier routines and the remaining 20 borderline routines from [batch 1](READABLE_BATCH_1.md).
Against main at `deaad93`, the [readable count](readable_c.csv) moves from
404/771 (52.4%) to 511/771 (66.3%). Borderline goes from 107 to 0; machine stays
at 260. Credit and identity tables are unchanged. Two synthetic cases were added:
unequal segments at 32BA in OVL_006C_3291 and a shortfall with DS:49F3 unequal
to 5 at 22A7 in RES_00BA_2228.

The C now tests the values with the operand width and signedness of the original
branch. For a shift, the bit that becomes carry comes from the unshifted value.
The flag-setting operations stay in place. Where an outside call returns its
answer in ZF, the C still reads ZF and names the call immediately before the read.
The tables count static FLAGS reads, not branches or executions: 390 before,
56 after (36 membership, 20 equality). A shared helper counts once.

## Original-byte checks and coverage

For each ID below, `python3 tests/recovered/check_dos16_handlers.py ID` ran all
stored cases on the combined C: 6,144 passed, including 4,021 that returned.
The checker compares the original in Unicorn with the C at each outside event and at
return or refusal, including the registers and the full 1 MiB of RAM. Outside
calls use the same stubs on each side. The checker uses the Unicorn convention
for undefined AF after shifts. This does not test the actual callees or prove
equivalence on untested inputs.

The separate direction tally uses the next instruction address in returning
original runs of the same fixtures. It excludes the checker's proved never-run
instructions and does not count stopped runs. It saw 2,302 of 2,316 directions.
A dash in the last column means no unobserved direction by that measure.
Offsets are hexadecimal. The checker's instruction gate is distinct from
direction coverage: it reached all 19,262 required instructions, with 15 proved
exclusions in OVL_0019_00FD and one in OVL_006C_42ED.

- **OVL_006C_42ED has two directions without a case.** The first loop exits
  only when the high word is nonpositive. At 43BC the negative case branches
  away. That leaves zero, so 43BE must take the signed less-or-equal branch:
  fall-through to 43C0 is impossible. At 43C7 the low word was compared with
  zero as an unsigned word; it cannot be below zero, so the branch cannot be
  taken. Both comparisons are retained on their original paths.
- **OVL_0025_0F53:** the four taken edges at 0F9A, 1028, 1095 and 1101 are
  impossible. Each JA follows a comparison of AL = 0 against the unsigned
  byte at SS:[BP-0104h]. This low byte of length minus one wraps to FFh for
  length zero. A byte of zero sets ZF; any other byte sets CF. JA requires
  both clear. The C keeps the reads and comparisons. The loop tail rereads
  the bound after a store, so a store aliasing the frame can change the bound.
- Both outcomes at 10AA in OVL_0031_0FC1 go to 10AC. Both at 0E04 in
  OVL_0025_0C77 go to 0E06. A next-address trace cannot distinguish either
  pair. For the latter, cases 24 and 25 give opposite ZF values; this is why
  batch 1 records 50/50 while this next-address measure records 48/50.
- The other four gaps are at unchanged branch sites. No infeasibility claim
  is made for those gaps.

## Memory access order and limits

The three lane audits (REPAIR-1, REPAIR-2 and REPAIR-3) compared the prior C
with the repaired C, not a hardware bus trace. The first two covered 42 and
45 rows (5,935 cases). The third covered 20 rows (209 cases), including the
two new cases, against `975a18f7`. The integrated code and fixtures match
the audited versions apart from main's comments in OVL_0025_0482 and
OVL_0025_0F53. The audit scripts are not part of the repository.
For each stored input the audits traced the dos16 helpers with
the same initial RAM, registers, stub responses, memory updates and stops.
They compared ordered events including read/write kind, width, segment, offset,
value and outside-call targets. A word access counts once. Equal final RAM
alone would not detect a missing read.

All 6,144 cases were compared. In 105 rows the traces match the prior C exactly.
Two rows intentionally differ, in the order required by the original:

- **OVL_005E_26B0:** on the odd path the 2716 comparison rereads the byte
  after the shift. When that comparison fails, 271C reads it again.
  Main lacks the 271C read. This adds one byte read in each of nine cases.
- **OVL_006C_056C:** at 0AF3/0AF6 and 0E35/0E38 the index at BP-13h is read
  before the limit at BP-24h. Main leaves argument evaluation order to the
  compiler. This build of main read them in the opposite order in 22 cases,
  with identical read counts. The new C sequences the reads explicitly.

Controls changing only those loads or their order in main matched all traces
of the two rows. Two known differences from the original **already exist on
main and are not changed here**: OVL_006C_056C reuses the byte from 0661 at
066C, and OVL_0036_002D reuses the compared DS:465Ch byte for the increments
in the first three loops (0137, 02D1, 0365). Pre-batch main [deaad93c](https://github.com/huntergdavis/poolrad-decomp/blob/deaad93cdfb328a6ebc0938d9ae6097b6701c10c/src/recovered/overlay_u36_handler_002d_dos16.c#L309-L313)
already reread DS:465C separately for INC 0509 on the continuing path after 052E/0533.
Batch 1b did not repair that read.

## Earlier routines (87)

| ID | FLAGS before | FLAGS after | Reason for each remaining read | Cases passed | Directions open |
|---|---:|---:|---|---:|---|
| OVL_0019_00FD | 1 | 0 | — | 29 | — |
| OVL_001C_0001 | 4 | 0 | — | 33 | — |
| OVL_001C_0994 | 1 | 0 | — | 46 | — |
| OVL_001C_10D1 | 1 | 1 | ZF returned by 0AF8:0C10 (equality) | 68 | — |
| OVL_001C_179B | 8 | 0 | — | 63 | — |
| OVL_001C_2AA2 | 1 | 0 | — | 41 | — |
| OVL_001C_2F2D | 1 | 0 | — | 121 | — |
| OVL_001E_0401 | 4 | 0 | — | 60 | — |
| OVL_0025_156D | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 30 | — |
| OVL_0025_1684 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 52 | — |
| OVL_0025_1A6F | 1 | 1 | ZF returned by 0AF8:0C10 (equality) | 30 | — |
| OVL_002F_0666 | 2 | 2 | 2 × ZF from 0AF8:0DC0 (membership) | 80 | — |
| OVL_002F_0E45 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 73 | — |
| OVL_002F_10F6 | 3 | 1 | ZF from 0AF8:0DC0 (membership) | 57 | — |
| OVL_0031_0203 | 5 | 0 | — | 42 | — |
| OVL_0031_0FC1 | 11 | 0 | — | 59 | 10AA fall-through; 10AA taken |
| OVL_0033_1E31 | 3 | 0 | — | 31 | — |
| OVL_0036_002D | 4 | 0 | — | 60 | 0223 taken |
| OVL_0038_070F | 1 | 0 | — | 42 | — |
| OVL_0038_0775 | 1 | 0 | — | 44 | — |
| OVL_0038_0B1B | 2 | 0 | — | 42 | — |
| OVL_0038_0C4B | 1 | 0 | — | 43 | — |
| OVL_0038_12FB | 2 | 0 | — | 43 | — |
| OVL_0038_15EB | 1 | 0 | — | 44 | — |
| OVL_0038_1AAA | 10 | 0 | — | 45 | — |
| OVL_0038_2EDA | 1 | 0 | — | 43 | — |
| OVL_005E_02F9 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 93 | — |
| OVL_005E_0627 | 3 | 0 | — | 19 | — |
| OVL_005E_0712 | 1 | 0 | — | 50 | — |
| OVL_005E_2414 | 11 | 0 | — | 54 | — |
| OVL_005E_26B0 | 3 | 0 | — | 78 | — |
| OVL_005E_2998 | 7 | 0 | — | 50 | — |
| OVL_005E_2DFA | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 153 | — |
| OVL_005E_3558 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 79 | — |
| OVL_005E_39D2 | 2 | 0 | — | 44 | — |
| OVL_005E_3B93 | 3 | 1 | ZF returned by 0AF8:0C10 (equality) | 49 | — |
| OVL_0068_073B | 6 | 0 | — | 47 | — |
| OVL_0068_0D6D | 2 | 2 | 2 × ZF returned by 0AF8:0C10 (equality) | 136 | — |
| OVL_006A_13F1 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 66 | — |
| OVL_006A_1780 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 61 | — |
| OVL_006A_1A97 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 69 | — |
| OVL_006A_1C59 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 78 | — |
| OVL_006A_1E6F | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 74 | — |
| OVL_006C_0161 | 3 | 3 | 2 × ZF from 0AF8:0DC0 (membership); ZF returned by 0AF8:0C10 (equality) | 133 | — |
| OVL_006C_056C | 25 | 1 | ZF from 0AF8:0DC0 (membership) | 256 | — |
| OVL_006C_1F37 | 4 | 0 | — | 65 | — |
| OVL_006C_306D | 1 | 1 | ZF returned by 0AF8:0C10 (equality) | 94 | — |
| OVL_006C_34DF | 1 | 0 | — | 47 | — |
| OVL_006C_382D | 3 | 3 | 3 × ZF from 0AF8:0DC0 (membership) | 215 | — |
| OVL_006C_42ED | 1 | 0 | — | 59 | 43BE fall-through; 43C7 taken |
| OVL_006F_0010 | 1 | 1 | ZF returned by 0AF8:0C10 (equality) | 58 | — |
| OVL_006F_0482 | 3 | 0 | — | 56 | — |
| OVL_006F_1262 | 1 | 0 | — | 54 | — |
| OVL_006F_1602 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 154 | 1737 fall-through; 19AF taken |
| OVL_006F_1D58 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 130 | — |
| OVL_0075_0006 | 1 | 0 | — | 54 | — |
| OVL_0077_0AB3 | 2 | 2 | 2 × ZF from 0AF8:0DC0 (membership) | 98 | — |
| OVL_0077_0EF8 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 169 | — |
| OVL_007D_0721 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 77 | — |
| OVL_007D_0871 | 1 | 0 | — | 22 | — |
| OVL_007D_0BB2 | 7 | 0 | — | 42 | — |
| OVL_007D_0C9A | 1 | 0 | — | 55 | — |
| OVL_0086_008A | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 58 | — |
| OVL_0086_0A91 | 6 | 0 | — | 47 | — |
| OVL_0086_2540 | 4 | 0 | — | 46 | — |
| OVL_0086_266B | 5 | 0 | — | 49 | — |
| OVL_0086_331A | 1 | 0 | — | 53 | — |
| OVL_009E_0160 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 60 | 0262 taken |
| OVL_009E_02FA | 20 | 0 | — | 181 | — |
| OVL_009E_0D63 | 2 | 0 | — | 42 | — |
| OVL_009E_1081 | 1 | 0 | — | 44 | — |
| OVL_009E_1344 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 100 | — |
| OVL_009E_175D | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 53 | — |
| OVL_009E_1869 | 3 | 0 | — | 49 | — |
| OVL_03B0_03BD | 2 | 2 | 2 × ZF from 0AF8:0DC0 (membership) | 126 | — |
| OVL_03B0_10D1 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 44 | — |
| OVL_03B9_00A2 | 4 | 4 | 4 × ZF returned by 0AF8:0C10 (equality) | 67 | — |
| OVL_03B9_0697 | 1 | 0 | — | 43 | — |
| OVL_03BD_10C7 | 2 | 0 | — | 57 | — |
| OVL_03C6_00E3 | 1 | 0 | — | 42 | — |
| OVL_03CE_0022 | 3 | 0 | — | 50 | — |
| OVL_03CE_01C8 | 6 | 5 | 5 × ZF returned by 0AF8:0C10 (equality) | 78 | — |
| OVL_03D2_0004 | 1 | 0 | — | 53 | — |
| RES_0000_00F6 | 1 | 1 | ZF returned by 0AF8:0C10 (equality) | 22 | — |
| RES_00BA_0442 | 1 | 0 | — | 97 | — |
| RES_00BA_2C48 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 69 | — |
| RES_0802_0356 | 1 | 1 | ZF returned by 0AF8:0C10 (equality) | 46 | — |

## Remaining borderline routines from batch 1 (20)

| ID | FLAGS before | FLAGS after | Reason for each remaining read | Cases passed | Directions open |
|---|---:|---:|---|---:|---|
| OVL_0020_11AC | 6 | 0 | — | 7 | — |
| OVL_0025_0000 | 1 | 0 | — | 12 | — |
| OVL_0025_01B6 | 3 | 0 | — | 14 | — |
| OVL_0025_0341 | 1 | 0 | — | 14 | — |
| OVL_0025_0482 | 8 | 0 | — | 8 | — |
| OVL_0025_0C77 | 25 | 0 | — | 27 | 0E04 fall-through; 0E04 taken |
| OVL_0025_0F53 | 11 | 0 | — | 13 | 0F9A taken; 1028 taken; 1095 taken; 1101 taken |
| OVL_0033_0810 | 2 | 0 | — | 9 | — |
| OVL_0038_0000 | 2 | 0 | — | 3 | — |
| OVL_005E_2879 | 4 | 0 | — | 2 | — |
| OVL_006C_3291 | 11 | 0 | — | 11 | — |
| OVL_0086_07D6 | 7 | 0 | — | 14 | — |
| OVL_009E_115C | 9 | 0 | — | 10 | — |
| OVL_03B4_00FB | 3 | 0 | — | 4 | — |
| OVL_03B4_012F | 4 | 0 | — | 5 | — |
| OVL_03B6_0000 | 22 | 0 | — | 9 | — |
| OVL_03B9_048F | 4 | 0 | — | 5 | — |
| RES_00BA_2228 | 9 | 1 | ZF from 0AF8:0DC0 (membership) | 8 | — |
| RES_0464_0111 | 1 | 0 | — | 17 | — |
| RES_0899_0059 | 9 | 2 | ZF from 0AF8:0DC0 (membership); ZF returned by 0AF8:0C10 (equality) | 17 | — |
