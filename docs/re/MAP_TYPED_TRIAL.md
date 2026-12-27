# Typed map trial: four existing C implementations

**Experiment only, not a replacement.** On the four original interfaces the
new code plus test bridges takes **12,348 vs 11,817** host instruction bytes
(+531). The direct typed core is **1,847** bytes, but does not implement
the machine interfaces. Keeping those bridges out of the game matters.
Both previously portable queries were slower in the direct timing sample.
There is no production build, ledger, naming or credit change.

## Boundary and provenance

Baseline: `e54538db143d554b5fb5fc09ec0208cf904f4984`, the actual rows of
[readable_c.csv](readable_c.csv). Paths below are under `src/recovered/`.
The earlier implementations, tests and case files remain in place.

| Address | Main file | Trial in `src/game/map/` |
|---|---|---|
| OVL_03BD_031F | overlay_u3bd_handler_031f_dos16.c | lookup.c: map_in_grid |
| OVL_03BD_047B | overlay_u3bd_nibble.c | lookup.c: map_nibble |
| OVL_03BD_0350 | overlay_u3bd_field.c | lookup.c: map_field |
| OVL_0068_0294 | overlay_u68_handler_0294_dos16.c | scan.c: map_scan |

The last row calls 03D5:002F at 0068:02D4, returning to 02D9:
[entry 3](U3BD_FIELD_ENTRY3.md) is **0350**, not 047B. It calls 047B at
03B4 after normalization. Both entries call [031F](U3BD_IN_GRID_031F.md)
(035F and 048A). The two portable files used private copies of the predicate;
the trial shares it through `locate`. The 0294 pair call (00B0:0048) and
both 0068:0109 calls remain explicit services. The list reader uses opaque
links: read the selected record after the query, follow the possibly
different current link after the pair call, even on success.

Only fixed DS:6AAD, 6AAE, 6AAF are named as party X, Y and facing
([coordinate watch](SLOT_A_ONE_UP_NATIVE_COORDINATE_WATCH.md),
[entry 2](U3BD_NIBBLE_ENTRY2.md)). The two coordinates are signed bytes;
facing need not be even. The 031F comparisons have structural names only.
**Unknowns** for 047B/0350: the meaning of the 84DC gate, packed pages
through 6A5C, selector values and default. For 0294: record identity and
fields, list at 5D96, the thresholds, 6DDE and the roles of the outside
calls. The two indexed windows at displacements 2736 and 273F are not
named globals. The second 0109 uses a fresh party position, the full
unsigned index, signed sums in words and only then a reduced facing.

No original image is needed or loaded. Historical DOS inputs identified
by the entry notes: GAME.OVR SHA-256
`872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`,
START.EXE SHA-256
`d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`.
These are provenance, not a fresh byte check.

## Reproduce

From the repository root on Linux with Python 3, GCC and GNU binutils:

```sh
python3 -B tests/game/map/run.py
python3 -B tests/game/map/measure.py
wc -l src/game/map/* tests/game/map/*_abi.c
```

The scripts build serially in temporary directories. Assertions must be
enabled. The first command includes the synthetic benchmark; timings are
observations, not pass criteria. The second prints object and rooted
section counts. No generated artifacts or new targets are required.

## C-to-C evidence

* **031F:** 22/22 cases from `OVL_03BD_031F.json`. Also five invalid
  entry checks (null RAM, CPU or callback, short RAM, wrong IP) per DOS16
  routine, 031F and 0294, with no changes to state.
* **047B and 0350 portable:** 2,631,047 and 5,312,538 calls respectively.
  Compile the existing `test_overlay_u3bd_nibble.c` and
  `test_overlay_u3bd_field.c` with their entry and main symbols redirected
  in those two test objects only. Compare main versus independent trial
  status, byte and requested reports, then run the existing assertions on
  the trial outputs. Includes exhaustive byte pairs for the suites' selected
  inputs, every selector at pinned cells, gate-before-read, residue, null
  state/output/buffer and optional reports. No DOS16 JSON cases exist for
  these two portable rows.
* **047B and 0350 raw:** an additional 315 cases each against the existing
  `overlay_u3bd_lookup_fullstate.c` and its own 031F model. Five coordinate
  pairs × three gate values × seven selectors × three residues, varying
  initial argument high bytes, packed pages and two stack layouts; the
  page window crosses both offset and A20 boundaries. These secondary
  oracles are not the two portable size baselines.
* **0294 injected:** all 143 cases from `OVL_0068_0294.json`, 128 returns
  and 15 refusals. 647 calls over 15 sites: 299 injected 03D5:002F,
  105 pair and 243 position calls. This is **not** joined query evidence.
  Three additional trials changed the query return CS, IP or BP; all
  stopped as transfers.
* **0294 joined:** 135 separate synthetic cases, 123 returns, three
  refusals and nine transfers. Main's 03D5:002F boundary ran the existing
  full-state 0350 **138 times**; the trial ran the typed query, not a
  response table. Outside that edge, 122 pair and 152 position calls
  across 14 sites. Includes both threshold families, zero versus one,
  adjacent bounds, list continuation, byte clears, selectors outside the
  four cases, gate and residue paths, and mutation of party and indexed
  data between position calls. The pair and position services are still
  stubbed on both sides. Nine more scenarios in `direct.c` exercise
  the uninstrumented chain, including missing pages, early stops and
  signed sums of -256 and 254.
* **Negative controls:** the same trace comparator rejected 10/10
  corruptions: status, AL, AH, AF, final RAM, event order, dropped call,
  argument, call-time DI and a stack byte at a call.

The DOS16 runner reuses the existing loader for JSON, seeded RAM, entry
state, pokes and deterministic stub effects. The code region is synthetic
(zeroes with the case's relocation words), not a copy of the DOS body.
Both executions start from independent RAM copies; the trial shared
library links no oracle. For every raw case compare status, the entire
1 MiB RAM and **all 14 words** at exit/stop and at each outside call,
plus ordered targets and argument words in push order. No masks, sampled
hashes or oracle state fed back into the trial. The separate portable
test compares only what that API provides.

The test runner builds a second scan object with its field call renamed
to `boundary_field`. In injection mode this reproduces the original
outside call, including arbitrary AX, callback refusal and pokes into
live locals. In joined mode it calls through to the unchanged typed
`map_field`; the bridge writes back the result and discarded frames.
The normal scan object directly calls `map_field`. Frame writes, register
bookkeeping and the call-site table are test code only.

## What the result does not prove

The raw comparison covers AX BX CX DX SI DI BP SP CS IP DS ES SS FLAGS
(including AH and all flag bits). **No word or flag was dropped** for
031F, 047B, 0350 or 0294 at the stated raw boundaries. The following
effects are **not** outputs of the typed functions alone:

| Row | Effects kept in the bridge; why a value-only check is insufficient |
|---|---|
| 031F | AL, retained AH, last signed CMP flags (X failure skips Y), frame byte and far return. Known near sites 035F, 048A, 0589, 06E4, 0805; an OR on AL in the caller is not permission to discard other state. |
| 047B | AX including retained AH on no-read paths, CX vs CL, DX, DI, ES, comparison/logic/shift flags, wrapped argument bytes and unwritten BP−1. Eight far sites in the entry-2 note are **not** the whole graph: see also 0350 and the 0000 and 05FD local callers, including alternate sweeps and pair loops. |
| 0350 | Same address and shift effects, nested 047B residue at outer BP−15, defaults and distinct final flags even when AL is always 1. Far sites 0033:0155 and 0068:02D4, 06C0, 0D9E. |
| 0294 | AX including high argument bytes, CX, DX, DI, ES, flags, callback changes to scratch state, list, locals, 6DDE, stack and return state. Both callers at 0068:0ECA and 1009 store AL; neither proves other values dead on subsequent paths. |

All rows also require preservation of untouched words and return effects.
Neither this caller inventory nor passing tests prove non-use across all
external users, branches or reads before definition. **Liveness remains
unresolved** for dropping any part of the machine contract. In particular
there is no raw comparison at every nested instruction or an independent
trace of every internal edge. Do not substitute the typed API for arbitrary
machine callers. FLAGS follow the existing C conventions (including shift
AF and retained division flags), not a measurement of undefined hardware
behavior.

A typed view cannot express arbitrary aliasing between a changing stack,
map pages, code and data, device reads, reordered side effects, a corrupt
nested return frame, or a live change of stack segment. The bridge snapshots
ordinary data, assumes valid list access and the supplied stack layouts,
and compares states rather than read/write order. Zero far pointers in raw
RAM are addresses; missing host pages are a separate portable error. No
claim about cyclic lists terminating, all possible callbacks, real DOS
execution, input reachability, rendering or game integration.

## Lines and compiled bytes

Physical lines, comments and blanks included in whole-file totals. Entry
spans include signature through closing brace, plus the DOS16 wrapper
invocation where present; for 0294 include its separate `body`. Private
helper spans counted once; common helpers not apportioned to both queries.

| Row | Main entry + private helpers | Main file | Typed entry + private helpers | Main → typed local .text |
|---|---:|---:|---:|---:|
| 031F | 10 + 11 | 30 | 4 + 0 | 896 → 14 |
| 047B | 56 + 9 | 79 | 16 + 0 | 678 → 453 |
| 0350 | 72 + 9 | 96 | 17 + 0 | 814 → 463 |
| 0294 | 106 + 80 | 210 | 30 + 47 | 9,429 → 917 |
| Total | 244 + 109 | 415 | 67 + 47 | 11,817 → 1,847 |

Add 62 other main lines. Typed: add 18 common helper lines
(`edge`, `locate`, `cell`) and 17 other lines = **149 .c lines**,
plus 70 in `map.h`. Local optimized text includes inlined helpers; the
remaining out-of-line main helpers are 272 bytes for 031F and 695 for
0294, already included. Trial adapters are separate: query ABI 122 lines
/ 4,422 bytes, scan ABI 206 / 5,645, portable ABI 69 / 1,228, plus
28 header lines. These are complete objects including extra test entries.
The instrumented scan is an alternate build, not another 85 source lines.
Test drivers, benchmark and oracles are not game code.

**Matched boundaries.** GCC 15.2.0, x86_64-linux-gnu, binutils 2.46,
`-std=c11 -O2 -fPIC -Wall -Wextra -Wpedantic -Werror`, no LTO. For sizes
add `-ffunction-sections -fdata-sections` on both sides. Root each symbol
with GNU `ld -r --gc-sections -u` and sum `.text*` and `.rodata*` using
`size -A -d`. Include reachable helpers and callees, not external library
implementations, relocation records, unwind info or the final executable.
The middle column changes the interface. **Compare first to last** to
retain the original DOS16/portable boundaries.

| Root | Main text / rodata | Direct core | Typed + original ABI |
|---|---:|---:|---:|
| 031F | 896 / 0 | 14 / 0 | 858 / 0 |
| 047B | 678 / 0 | 467 / 0 | 1,156 / 0 |
| 0350 | 1,492 / 0 | 930 / 0 | 1,469 / 0 |
| 0294 | 9,429 / 0 | 1,847 / 32 | 10,988 / 192 |
| Four roots together | **11,817 / 0** | **1,847 / 32** | **12,348 / 192** |

Roots overlap; do not add the rows. Main 0294 stops at a query callback,
the core includes both queries, and the injected adapter retains the
shared joined-mode machinery even when it is not executed. As a sensitivity
check, disabling inlining, IPA constant propagation, IPA SRA and IPA ICF
on both sides gives union text **6,812 / 1,572 / 8,970** in the same
column order. Do not extrapolate these host sizes to another target.

## Time and effort

One focused run including builds took 5.52 s wall (5.02 user, 0.49 system).
Portable comparison CPU times were 0.133 s for 047B and 0.340 s for 0350.
Raw suite wall times: 031F 0.036 s, 047B 0.195 s, 0350 0.204 s, 0294
injected 0.505 s and joined 0.247 s. These include setup and comparisons.

Separate diagnostic in `bench.c`: median process CPU ns/call, five
rotating-order rounds of 200,000 calls per mode, identical compiler
flags, equal return checksums. Includes loop, argument setup and
assertions, no subtraction or isolation from host noise.

| Row | Main | Direct typed | Original API via adapter | Core drafting effort (s, allocated) |
|---|---:|---:|---:|---:|
| 031F | 28.89 | 2.84 | 24.61 | 3.9 |
| 047B | 10.16 | 18.82 | 24.16 | 15.6 |
| 0350 | 19.81 | 31.21 | 36.70 | 16.5 |
| 0294 | 189.00 | 43.37 | 876.19 | 27 |

Inputs cycle X from −8 to 23, Y 0..15, selector 0..7, gate byte 1,
all packed bits set and residue 0xA5. Portable reports are omitted.
0294 uses even selectors **only for this timing sample**, one matching
record and two no-op position calls; both DOS16 runners invoke the same
portable field callback. The core calls its own field directly. Its
different ABI and the adapter's snapshots make these **not** speedups
for a complete game. Failure and odd-selector coverage is in the tests.

Effort is elapsed authoring time, not CPU time or a per-function stopwatch.
The interface and three lookup functions were written together in one
36 s window; the table allocates those seconds in the ratio 4:16:17
(entry lines). The scan had its own 27 s window. Shared work dominates:
155 s initial inspection/design, 425 s for bridges, tests and checks to
the first full pass, and a later 168 s measurement/refinement window.
These windows exclude the capacity pause, reporting, publication and
independent reviews. No measured independent per-query labor times exist.

## Sequencing across 771

1. Start with a caller graph, not a count of translated files. Group by
   area, identify cycles and list service boundaries. Mark aliases,
   unknown fields, implicit inputs and live outputs before setting types.
2. Within an area, consolidate proven identical leaves first; share a
   small view only after checking width, signedness, wrap and mutation.
   A nominally portable callee can still have hidden residue.
3. Join one caller at a time. Keep both the adversarial stub suite and
   an independent composed suite. Exercise refusals, transfers, alternate
   callers and writes between calls; require negative comparator tests.
4. Move the boundary outward only after resolving live machine effects.
   Keep adapters in tests. Measure the retained boundary as well as
   the direct core; don't budget the remaining functions by scaling this
   unusually small, mixed-ABI sample.
