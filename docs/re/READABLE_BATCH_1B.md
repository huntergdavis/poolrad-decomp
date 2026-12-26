# Readable C, batch 1b

This changes the form of 87 already credited routines, with **zero credit** added.
Against main at `7e5fb091`, the [readable count](readable_c.csv) moves from
357/771 (46.3%) to 444/771 (57.6%). Borderline goes from 87 to 0; machine stays
at 327. The credit, identity and case tables are unchanged.

The C now tests the values with the operand width and signedness of the original
branch. For a shift, the bit that becomes carry comes from the unshifted value.
The flag-setting operations stay in place. Where an outside call returns its
answer in ZF, the C still reads ZF and names the call immediately before the read.
The table counts static FLAGS reads, not branches or executions: 248 before,
53 after (34 membership, 19 equality). A shared helper counts once.

## Original-byte checks and coverage

For each ID below, `python3 tests/recovered/check_dos16_handlers.py ID` ran all
stored cases on the combined C: 5,935 passed, including 3,898 that returned.
The checker compares the original in Unicorn with the C at each outside event and at
return or refusal, including the registers and the full 1 MiB of RAM. Outside
calls use the same stubs on each side. The checker uses the Unicorn convention
for undefined AF after shifts. This does not test the actual callees or prove
equivalence on untested inputs. The separate CMake build passed all 786 CTest tests.

The separate direction tally uses the next instruction address in returning
original runs of the same fixtures. It excludes the checker's proved never-run
instructions and does not count stopped runs. It saw 2,010 of 2,018 directions.
A dash in the last column means no unobserved direction by that measure.
Offsets are hexadecimal. The checker's instruction gate is distinct from
direction coverage: it reached all 17,440 required instructions, with 15 proved
exclusions in OVL_0019_00FD and one in OVL_006C_42ED.

- **OVL_006C_42ED has two directions without a case.** The first loop exits
  only when the high word is nonpositive. At 43BC the negative case branches
  away. That leaves zero, so 43BE must take the signed less-or-equal branch:
  fall-through to 43C0 is impossible. At 43C7 the low word was compared with
  zero as an unsigned word; it cannot be below zero, so the branch cannot be
  taken. Both comparisons are retained on their original paths.
- At 10AA in OVL_0031_0FC1 both outcomes go to 10AC. The next address cannot
  distinguish them. The other four gaps in the table are unchanged branch
  sites; no infeasibility claim is made for those gaps.

## Memory access order and limits

The two lane audits (REPAIR-1 and REPAIR-2) compared the prior C with the
repaired C, not a hardware bus trace. The 42 and 45 source files and their
fixtures were checked against the integrated files; the corresponding old C
matched main. For each stored input the audits traced the dos16 helpers with
the same initial RAM, registers, stub responses, memory updates and stops.
They compared ordered events including read/write kind, width, segment, offset,
value and outside-call targets. A word access counts once. Equal final RAM
alone would not detect a missing read.

All 5,935 cases were compared. In 85 rows the traces match main exactly.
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
in the first three loops (0137, 02D1, 0365). Its fourth increment, at 0509,
was repaired to reread the byte on the continuing path after 052E/0533.

## Results by routine

| ID | FLAGS before | FLAGS after | Reason for each remaining read | Cases passed | Directions open |
|---|---:|---:|---|---:|---|
| OVL_0019_00FD | 1 | 0 | — | 29 | — |
| OVL_001C_0001 | 4 | 0 | — | 33 | — |
| OVL_001C_0994 | 1 | 0 | — | 46 | — |
| OVL_001C_10D1 | 1 | 1 | ZF from 0AF8:0C10 (equality) | 68 | — |
| OVL_001C_179B | 8 | 0 | — | 63 | — |
| OVL_001C_2AA2 | 1 | 0 | — | 41 | — |
| OVL_001C_2F2D | 1 | 0 | — | 121 | — |
| OVL_001E_0401 | 4 | 0 | — | 60 | — |
| OVL_0025_156D | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 30 | — |
| OVL_0025_1684 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 52 | — |
| OVL_0025_1A6F | 1 | 1 | ZF from 0AF8:0C10 (equality) | 30 | — |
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
| OVL_005E_3B93 | 3 | 1 | ZF from 0AF8:0C10 (equality) | 49 | — |
| OVL_0068_073B | 6 | 0 | — | 47 | — |
| OVL_0068_0D6D | 2 | 2 | 2 × ZF from 0AF8:0C10 (equality) | 136 | — |
| OVL_006A_13F1 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 66 | — |
| OVL_006A_1780 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 61 | — |
| OVL_006A_1A97 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 69 | — |
| OVL_006A_1C59 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 78 | — |
| OVL_006A_1E6F | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 74 | — |
| OVL_006C_0161 | 3 | 3 | 2 × ZF from 0AF8:0DC0 (membership); ZF from 0AF8:0C10 (equality) | 133 | — |
| OVL_006C_056C | 25 | 1 | ZF from 0AF8:0DC0 (membership) | 256 | — |
| OVL_006C_1F37 | 4 | 0 | — | 65 | — |
| OVL_006C_306D | 1 | 1 | ZF from 0AF8:0C10 (equality) | 94 | — |
| OVL_006C_34DF | 1 | 0 | — | 47 | — |
| OVL_006C_382D | 3 | 3 | 3 × ZF from 0AF8:0DC0 (membership) | 215 | — |
| OVL_006C_42ED | 1 | 0 | — | 59 | 43BE fall-through; 43C7 taken |
| OVL_006F_0010 | 1 | 1 | ZF from 0AF8:0C10 (equality) | 58 | — |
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
| OVL_03B9_00A2 | 4 | 4 | 4 × ZF from 0AF8:0C10 (equality) | 67 | — |
| OVL_03B9_0697 | 1 | 0 | — | 43 | — |
| OVL_03BD_10C7 | 2 | 0 | — | 57 | — |
| OVL_03C6_00E3 | 1 | 0 | — | 42 | — |
| OVL_03CE_0022 | 3 | 0 | — | 50 | — |
| OVL_03CE_01C8 | 6 | 5 | 5 × ZF from 0AF8:0C10 (equality) | 78 | — |
| OVL_03D2_0004 | 1 | 0 | — | 53 | — |
| RES_0000_00F6 | 1 | 1 | ZF from 0AF8:0C10 (equality) | 22 | — |
| RES_00BA_0442 | 1 | 0 | — | 97 | — |
| RES_00BA_2C48 | 1 | 1 | ZF from 0AF8:0DC0 (membership) | 69 | — |
| RES_0802_0356 | 1 | 1 | ZF from 0AF8:0C10 (equality) | 46 | — |
