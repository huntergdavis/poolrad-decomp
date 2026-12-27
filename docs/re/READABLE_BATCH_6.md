# Readable C, batch 6

Adds 8 readable C implementations of existing credited routines: 4 A, 4 A-LIMITED (0 direction-only, 4 named-unrun).
Readable C would move from 733 to 741 of 771. No strict-credit, identity or denominator change.
No Step 2 naming pass, checker behavior or workflow change. Independent PR review is pending.

Exact base `09e626ce484c58943bd3f6fcdf758e1b78ec014a`. `docs/re/readable_batch_6_gates.csv` records five-gate outcomes for all 38 candidates.

167 exact stock full-state and ordered original-byte comparisons on the selected fixtures; returning-path starts 1619/1627; distinct directions 205/214; refusal sites 33/33.
For hand routines the converter is not applicable. The exact packaged hand C was
compared to the original guest instructions, not to the old native C. Original
C remains the second oracle by its pinned source; old cases were carried over.
The 160B handler retains the 160Bh unsupported-target stop IP, and the
existing registered regression test and fixture are unchanged.

### A — all starts and directions exercised

`RES_0464_1951`, `RES_0464_1B52`, `RES_0802_050F`, `RES_08AE_160B`.

### A-LIMITED — directions only

None.

### A-LIMITED — named unrun instruction starts

| Row | Open directions | Unrun instruction starts | Both-outcome reading |
|---|---|---|---|
| `OVL_0077_189D` | `19AF:fallthrough 19CF:fallthrough 19E2:taken` | `19B1 19D1` | V2-24 line 26 |
| `OVL_03B0_01DA` | `01FC:fallthrough` | `01FE` | V2-14-second plus accepted 01FC supplement lines 15–20 |
| `OVL_03C2_002E` | `004C:fallthrough` | `004E` | V2-25 lines 12–13 |
| `RES_0464_08D4` | `09F4:fallthrough 0AD0:fallthrough 0BDE:fallthrough 0CCA:fallthrough` | `09F6 0AD2 0BE0 0CCC` | V2-30 lines 10, 14–20 |

Open directions and exact unrun instruction starts stay open. The readability
ledger records both address lists and the corresponding reading citation for
each named-unrun row. No unreachable proof was used for those allowances.

## Held and verification limits

`OVL_005E_2574` is not included. Case 13 (also search case 8) was separately
preserved and not replayed or credited: **synthetic exhausted stack, outside
the comparison domain** ([#2431 decision](https://github.com/huntergdavis/poolrad-decomp/pull/2431#issuecomment-8112101786)).
All 15 remaining cases matched in state and access order, but `25D1:fallthrough`
remains open, so the full remaining coverage gate was not met.

Synthetic checked inputs only. Ordered comparisons capture modeled memory
accesses and port sites in order; callbacks/callees are stubbed. No live gameplay,
real EGA bus/latch behavior, or global absence of boundary crossings is claimed.
Every executed proof input passed the adopted segment-boundary screen. In
particular any 1951 claim is limited to noncrossing inputs; no helper changed.

## Local validation

The pinned synthetic checker suites ran 163 tests (three expected media skips), 140 forms tests, and three adjacent checker tests, with no failures. All 24 readable-count tests passed. CMake resolved each of the eight candidate sources once in `poolrad_recovered`; the unchanged registered 160B test passed at `-O0` and `-O2`. No full CMake build, hosted CI or original-proof rerun was performed.
