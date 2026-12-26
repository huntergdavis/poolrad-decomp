# Packet 15 — four DOS16 routines

Zero credit. Four pinned readable-C bodies, original-byte fixtures and registration. Eight approved never-run starts, proved with the indicated assumptions.

The checker pins `GAME.OVR` and `START.EXE` before checking the body hashes. Original game media and private listings are not included.

## Bodies

| Routine | Media span | File offset | Bytes / starts | SHA-256 | Readable C / source packet |
| --- | --- | --- | --- | --- | --- |
| `OVL_005E_0191` | GAME.OVR unit 005Eh: [0191h,0232h) | 01298Ch | 161 / 61 | `63a9dfb5b8718cf56f2f3d8ffe7be4fc6c08f05a73e772fcfa6b197d82aa3fc2` | [overlay_u5e_handler_0191_dos16.c](../../src/recovered/overlay_u5e_handler_0191_dos16.c) / `packet-7b` |
| `OVL_03B0_0D9A` | GAME.OVR unit 03B0h: [0D9Ah,10AAh) | 02D669h | 784 / 313 | `f7da30b1ef0378e05b7543019da9e3b51ef699f8bc88178364750ee6f1de2963` | [overlay_u3b0_handler_0d9a_dos16.c](../../src/recovered/overlay_u3b0_handler_0d9a_dos16.c) / `packet-7d` |
| `OVL_005E_20C3` | GAME.OVR unit 005Eh: [20C3h,23F5h) | 0148BEh | 818 / 307 | `f45f78a706de73d110977e4bcba64a17fcbb3c682ef3bdd06e88925644e3eb1a` | [overlay_u5e_handler_20c3_dos16.c](../../src/recovered/overlay_u5e_handler_20c3_dos16.c) / `packet-7b` |
| `OVL_0077_1CEE` | GAME.OVR unit 0077h: [1CEEh,1EC8h) | 022D28h | 474 / 179 | `f9f2a6d58f1a039cf2b41f0a13b3fbaba95d65ab5488aa2a2d5f8941e19addc8` | [overlay_u77_handler_1cee_dos16.c](../../src/recovered/overlay_u77_handler_1cee_dos16.c) / `packet-7b` |

## Who wrote and read the C

| Routine | Full static readings | C snapshot and finding |
| --- | --- | --- |
| `OVL_005E_0191` | `a-h4`, `b-g4`: +0191h–+022Fh, 61 starts each | Both PASS; each saved C input differs from the staged source only in the header comment. |
| `OVL_03B0_0D9A` | `a-7d2`, `b-7d2`: +0D9Ah–+10A7h, 313 starts each | Both caught their single plant. A: +0FF2h skips the block on `ext_flag == 0`; C L373 enters it on nonzero. B: +0F59h skips the block on signed `AX <= enabled`; C L329 enters it only on signed greater. |
| `OVL_005E_20C3` | `a-i13`, `b-i13`: +20C3h–+23F2h, 307 starts each | Both caught their single plant. A: +21E0h and +22A0h load the BX word from `DS:[DI+65BBh]`, not `65B9h` (C L102). B: +23E6h skips writing zero to the output byte for a nonzero count; C L242 writes only for count zero. |
| `OVL_0077_1CEE` | `a-i6`, `b-i6`: +1CEEh–+1EC5h, 179 starts each | Both caught their single plant. A: the AX store to the local price is a word, not a byte (C L96). B: the helper that pushes a memory word reads a word, not a byte (C L32), including the `DS:4716` push at +1D59h. |

All four C bodies were written by Gemini Helium. Each planted reader snapshot differs from the staged C only in the stated planted line and the author comment. These are full-body readings of the staged logic with the reported corrections, not repair-range readings or independent PR reviews.

## Identity or name

The applicable decisions are `RULING-7B-IDENTITIES.md` and `PACKET-7B-IDENTITIES-2-5.md`, and `RULING-IDENTITY-72.md` with `identity-72/PROPOSAL.md`. Factor (a) is dependence on documented game state; factor (c) is a change enacted by the body or through a call. The names here do not change the credit ledger.

| Routine | Reading | Pinned grounds |
| --- | --- | --- |
| `OVL_005E_0191` | Computes and dispatches the attack effect value; identity factors (a, c). | The [attack-resolution caller](U_MIXED_7B7_IDENTITIES.md), `OVL_005E_1406` at +1714h, calls +0191h. The routine loads three indexed character bytes at +019Eh, +01AEh and +01C7h; the meanings of `C+114h`, `C+116h` and `C+118h` are **undocumented**. It passes the first two to the roller at +01B4h, adds the signed third byte to the zero-extended result and stores the low byte in `DS:6818` at +01CFh. When +2574h returns nonzero, +01F5h reads documented [level display slot 6](../formats/DOS_CHARACTER_EDITOR_LAYOUT.csv) `C+9Ch`, sign-extends it, shifts AX right twice, adds two, multiplies by the current effect byte and stores the low byte at +020Ah. +020Dh clears `DS:6819`. See the [effect-scale or clear routine](U38_EFFECT_SCALE_CLEAR_2D88.md) for an independent consumer of `DS:6818`. |
| `OVL_03B0_0D9A` | Interactive list picker; identity factors (a, c). | `OVL_001E_09D7` +0B70h, `OVL_0020_0B14` +0BE1h, and [`OVL_0077_0EF8`](U77_SPLIT_17ED_IDENTITY.md) +128Fh call the `03C5:0034` loader entry for this body. +0DEAh initializes byte `DS:6B2B` to one (highlight index; see [the gameplay path](GAMEPLAY_PATH.md)). +0E97h reads and +0EA8h updates the list movement word `DS:6B29`. The cancel path clears both words of the caller's far-pointer output at +106Dh and +1070h; another path fills both at +108Fh and +1092h. |
| `OVL_005E_20C3` | Chooses targets; identity. | `OVL_002F_007A` at +008Bh/+008Eh publishes hook `0068:0066` in `DS:6B84/6B86`. In 20C3, +2105h/+2109h read and mask the indexed mode byte at `DS:[DI+3200h]`; the zero mode copies the active-character pointer `DS:5D92/5D94` into `DS:6C95/6C97` at +2116h/+2119h and sets the [target count](U_MIXED_HELIUM_1_IDENTITIES.md) `DS:6C94` to one at +211Dh. The repeated-choice path compares both words of each stored target and only appends an unmatched pointer, at +2371h/+2375h. The hook store is a static linkage, not a live invocation. |
| `OVL_0077_1CEE` | Sells an item; identity. | `OVL_0077_0EF8` +1451h calls +1CEEh. +1D07h/+1D0Bh take half the item record's word at `+3Ah` when it is nonzero. The +1DDAh prompt is followed by the +1DDFh comparison with `59h` (`Y`); +1DE1h branches to the accepting path. That path passes both far pointers at +1E08h, takes quotient and remainder of the price by five at +1E15h/+1E22h, and updates the active character's [coin words](U_MIXED_7B5_IDENTITIES.md) `+90h` and `+8Eh`. One path adds the excess to `DS:6804/6806` at +1E83h/+1E87h. These instructions establish the sale and the stores, without assigning additional field names here. |

## Checks

| Routine | Fixture | Stored cases | Returning cases | Starts reached by returning cases | Refused call sites | Cross-compiler comparisons | Never-run starts proved | Conditional directions not observed |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `OVL_005E_0191` | [OVL_005E_0191.json](../../tests/recovered/dos16_cases/OVL_005E_0191.json) | 46 | 42 | 60 | 4 | GCC -O0 and Clang -O2 PASS | 1 | 01D7 not taken |
| `OVL_03B0_0D9A` | [OVL_03B0_0D9A.json](../../tests/recovered/dos16_cases/OVL_03B0_0D9A.json) | 58 | 30 | 312 | 25 | GCC -O0 and Clang -O2 PASS | 1 | None |
| `OVL_005E_20C3` | [OVL_005E_20C3.json](../../tests/recovered/dos16_cases/OVL_005E_20C3.json) | 70 | 57 | 306 | 12 | GCC -O0 and Clang -O2 PASS | 1 | 221F not taken |
| `OVL_0077_1CEE` | [OVL_0077_1CEE.json](../../tests/recovered/dos16_cases/OVL_0077_1CEE.json) | 71 | 55 | 174 | 16 | GCC -O0 and Clang -O2 PASS | 5 | 1D2C taken |

245 stored cases, 184 returning cases, 852 returning instruction starts and 57 decoded refusal sites, with 13 added refusal fixtures. The checker compares registers, FLAGS and RAM at the stated boundaries and the outside-call sequence. Refusal or another stopped outcome is not returning coverage.

## Never-run starts and missing directions

These are the only excluded starts. Every other decoded start was reached by a returning fixture.

- `OVL_005E_0191` +01D9h: **proved under assumption 1**. No code calculates the address of the two displacement bytes of a near jump or call and uses them as a code/data address; calculated targets are outside this proof. `CMP byte ptr [6818h],0` at +01D2h clears CF for every byte. Thus `JAE` at +01D7h always takes the branch to +01DEh, and the zero store on its fall-through cannot execute.
- `OVL_03B0_0D9A` +107Ah: **proved without assumptions**. No decoded edge enters this jump. +1078h is an unconditional jump to +10A1h, not a fall-through; the `JNE` at +1066h goes to +107Ch. Both directions of every decoded conditional were observed in returning cases.
- `OVL_005E_20C3` +2221h: **proved under assumption 2**. No code calculates a way into the exact bytes of a length-prefixed literal passed only once and directly to `0AF8:0B0B` or `0AF8:0B98`. This includes: after 0AF8:0B0B, no called routine hands SI back as a place to jump to. AL is in 8..14 at +221Dh, so the unsigned branch at +221Fh always jumps to +2224h.
- `OVL_0077_1CEE` +1D46h, +1D49h, +1D4Dh, +1D4Fh, +1D52h: **proved under assumptions 2 and 3**. Assumption 2 has the same literal-only scope: after 0AF8:0B0B, no called routine hands SI back as a place to jump to. Assumption 3 holds the record byte `ES:[DI+2Eh]` and the pointer argument `SS:[BP+6]` unchanged between +1D1Dh and +1D27h. The byte has to equal `49h` to reach the second read, so it cannot equal `1Ch` there. Thus +1D2Ch cannot branch to +1D46h.

### Calls after the string copy

In each row the bytes contain no jump or call through SI. These are the call sites reachable after each `0AF8:0B0B` return, stopping at a string helper that reloads SI or the row's return. These are possible sites, not a linear trace.

| Routine | String copy site | Call sites before next SI load or return | Boundary sites |
| --- | --- | --- | --- |
| `OVL_005E_20C3` | +238Eh | +230Bh `near 1E16`, +238Eh `0AF8:0B0B`, +2393h `00BA:1693`, +23B0h `03E0:005C`, +23C9h `03E0:0061`, +23CFh `03E0:0034` | +238Eh (string helper loads SI on entry), +23F2h (row returns) |
| `OVL_0077_1CEE` | +1D91h | +1D9Fh `00BA:1073`, +1DA4h `0AF8:0B98` | +1DA4h (string helper loads SI on entry) |
| `OVL_0077_1CEE` | +1DCCh | +1DDAh `03C5:0039`, +1DF0h `0AF8:0B0B`, +1EBDh `03F1:0137` | +1DF0h (string helper loads SI on entry), +1EC5h (row returns) |
| `OVL_0077_1CEE` | +1DF0h | +1DF5h `00BA:1693`, +1E08h `00BA:1509`, +1E3Ch `008F:0025`, +1E4Fh `0AF8:0B0B`, +1EBDh `03F1:0137` | +1E4Fh (string helper loads SI on entry), +1EC5h (row returns) |
| `OVL_0077_1CEE` | +1E4Fh | +1E54h `00BA:1693`, +1EBDh `03F1:0137` | +1EC5h (row returns) |

A byte scan of the 12 direct callee bodies found no call or jump through SI; neither row uses a returned SI as a target. This is not a proof for transitive callees.

The 1CEE interrupt reading identifies these program-installed vectors in the unpacked resident image:

| Vector | Handler | Resident image install offset |
| --- | --- | --- |
| 08h timer | `08AE:13EA` sound driver | `9E7E` |
| 1Bh Ctrl-Break | `0A40:012D` Turbo CRT | `A493` |
| 00h divide | `0AF8:00DF` Turbo System | `AFE5` |
| 23h Ctrl-C | `0AF8:00E6` | `AFED` |
| 24h critical error | `0AF8:00AE` | `AFF5` |
| 3Fh | `0AF8:00D7` | `AFFD` |
| 3Fh overlay manager | `0AA2:02E6` | `AAFB` |

Only 08h and 1Bh can run between the reads. The CRT writes its own state; the sound driver writes its variables and voice records and can chain to the prior BIOS handler. **It has not been shown that none of the interrupt handlers writes to the record.** Driver bounds, aliasing and other resident code were not ruled out.

### Returning coverage for the duplicate-target message

The nine `OVL_005E_20C3` starts previously seen only in stopped cases are +2384h, +2387h, +2388h, +2389h, +238Ch, +238Dh, +238Eh, +2393h and +2398h. Appended case 70 continues stopped case 66: synthetic message reply 13 sets `SS:[BP-1]` to one; targeting reply 17 returns `AL=0`, so +23D6h decrements the remaining count to zero. This case returned with original-byte full-state parity and reached all nine starts. It does not claim these exact replies occur during gameplay.

## Access observations (returning cases only)

| Routine | Returning cases observed | Whole-case access-set differences | Cases with differing intervals | Differing intervals | Kinds of interval difference |
| --- | --- | --- | --- | --- | --- |
| `OVL_005E_0191` | 42 | 0 | 0 | 0 | None |
| `OVL_03B0_0D9A` | 30 | 0 | 0 | 0 | None |
| `OVL_005E_20C3` | 57 | 0 | 0 | 0 | None |
| `OVL_0077_1CEE` | 55 | 0 | 0 | 0 | None |

An interval ends at an outside call or routine return. Access-set means address membership, not access sequence or hardware timing. A case with equal aggregate sets can differ in one or more intervals. All four rows in [the aperture census](aperture_observability.csv) are flat and not aperture-observable. The comparisons do not establish EGA aperture parity.

## Mutation settlement

Each sweep is counted once per mutation number, excluding the baseline. A `case` ground means unchanged C passed and the exact mutation failed the same stored case under the checker. `endless` means a separate instrumented probe reported repeated state before an outside call; a CPU limit by itself is not a detection. `flags-safe` means changed arithmetic FLAGS are replaced before use. `claim-read` and `read` are checked static reasons, separate from the full C readings.

The `same-code` grounds use the recorded `equiv.py` model: force-inlined helpers, opaque RAM operations that do not alias the CPU struct, and comparison of normalized GCC optimized output and data directives with `-std=gnu11 -w -O2 -fno-ivopts -fno-tree-vectorize -fno-tree-slp-vectorize -S -DDOS16_SHIFT_AF=0 -fdump-tree-optimized=<dump>`. CPU state, including FLAGS, is exposed at comparison boundaries. This is not plain production assembly equality.

## Sweep totals

| Routine | Mutations | Detected by original sweep | Did not compile | Survived | Reached CPU limit | Required grounds |
| --- | --- | --- | --- | --- | --- | --- |
| `OVL_005E_0191` | 73 | 69 | 2 | 2 | 0 | 2 |
| `OVL_03B0_0D9A` | 301 | 260 | 10 | 13 | 18 | 31 |
| `OVL_005E_20C3` | 332 | 306 | 5 | 19 | 2 | 21 |
| `OVL_0077_1CEE` | 235 | 202 | 6 | 27 | 0 | 27 |

941 mutations; 81 grounds: 16 case, 34 claim-read, 14 endless, 8 flags-safe, 1 read, 8 same-code. No open mutation in these sweeps and no layout-only ground. The eight instruction exclusions are a separate proof obligation.

## Not verified

No live gameplay, hardware timing, unbounded callees or full CI. These are bounded fixture comparisons with synthetic outside replies. The original sweeps were not rerun wholesale; the case-backed grounds were replayed exactly.
