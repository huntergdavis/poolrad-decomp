# Geometry loader and bash door: private typed comparisons

These companions do not replace either readable handler, its symbol,
registered cases or machine callers. The two new flat sources participate
in the aperture census but not production builds. No routing, identity,
credit, registration or prior hold changes. All frame code is test-only.

## Direct caller audit

The overlay stub mapping, fixup-backed far-call scan and local relative
call scan agree with the retained callers at these sites (CALL IPs):

| Entry | Caller → resume | What the caller does |
| --- | --- | --- |
| OVL_03BD_10C7 | 001C:0CE1 → 0CE6 | Push the byte at BP−3; after return clear window-1 word +0592. |
| OVL_03BD_10C7 | 006F:1BDE → 1BE3 | For mode below 2 push the low byte of window-0 +018A; reload mode after return. |
| OVL_0068_0294 | 0068:0ECA → 0ECD | B in the prior field-result-2 path; store returned AL in the movement result. |
| OVL_0068_0294 | 0068:1009 → 100C | B in the prior field-result-3 path; also store AL. |

The loader target is 03D5:0043. Both bash sites use PUSH CS and a near
CALL with far return. These are static candidates, not route recordings
or proof that all indirect entries are known. Consuming AL does not prove
AH, flags, discarded stack words or callback-visible state dead.

## 03BD:10C7

`geometry_loader.c` shares the size decision, four transfers, release and
ID commit between a host adapter and a live test frame. This is map data,
not a wall graphics loader. Keep two different service contracts:

* [Portable entry 7](U3BD_WALLSET_ENTRY7.md) groups name construction and
  block input into a read hook. A size other than 0402h requests a notice
  and a terminal exit. Missing callouts fail only when reached. Buffer
  and block checks follow the size test. The successful path requires a
  readable 0402h-byte block and disjoint writable 1 KiB buffer. Copy four
  0100h-byte quarters from offset 2. Missing release leaves the copies
  intact but does not store the ID.
* [DOS16 handler](U_MIXED_HELIUM_1_IDENTITIES.md) has a 0110h-byte frame.
  Pass the resource number through the formatting and string calls, then
  read the low argument byte for 0802:0716. Compare the returned size
  against zero and, only if nonzero, against 0402h. The error sequence
  includes a key read and local write. A **scripted** 0899:0000 can
  return and fall through to the moves. That is not a claim that actual
  termination returns. Move calls pass block + live position, then map
  pointer + quarter offset, then 0100h. Reload the position after each
  of the first three calls. Reload the block, size and final ID when
  used. Release precedes the zero-extended ID store to window-0 +018A.
  Normal exit restores SP from BP and uses RETF 2.

The original event comparison checks requests, not actual file loading,
string contents, copy implementation, deallocation, input or termination.
The portable sweep covers every reported size and all file/ID byte pairs
on the successful path. Its synthetic block is not an original resource.

## 0068:0294

`bash_scan.c` separates selection, field query, test, link advance and
marks. The query is 03D5:002F (0350), not the wall nibble itself. The
selected pointer at BP−10 and live cursor at BP−5 are different locals.
Read type +10h after the query; read +16h only on type 12h. Field result
3 and all other results have distinct rule sets. A one-only test rejects
a scripted zero; other rolled comparisons are unsigned inclusive. A
menu disable is not a hit. Advance through +0104/+0106 **even on a hit**.
Only success requests two near 0109 calls. Reload party bytes after the
first, index directions with the full facing, add signed coordinates and
steps as words, and reduce facing plus four modulo eight. The result
comes from the live success byte after both calls.

* [Portable roll gate](U68_ROLL_GATE_0294.md): segment views, visited
  capacity, repeated nodes, hook presence and direction bounds are host
  checks, not processor stops. A link word starting at FFFF is rejected.
  A short direction table can fail after the first mark. On failure AL
  output is not committed. Host mark arguments are low bytes.
* [Registered callback comparison](OVL_0068_0294_DISPOSITION.md): inject
  field, dice and marks. The original sees all 15 outside call sites;
  it does not run those callees. A directed reply changes the selected
  record, then redirects traversal after a failed roll. Another changes
  party/table inputs between marks and the result byte after mark two.
* [Bounded CPU composition](U68_ROLL_GATE_0294_CPU.md): guard reached
  calls and loaded stubs. Execute retained 0350/047B/031F, dice including
  SYSTEM RNG, and 0109 models against the original chain. Entry SP is
  0040–FFFC. A list limit stops at 02AB after advancing. The SYSTEM limit
  is per dice invocation. Only that limit uses the retained emulator
  convention of clearing undefined XOR AF. Compare all FLAGS without a
  comparator mask. Guard, callee and limit stops do not unwind. This
  audit checks the outer stop and last callee diagnostic, not paired
  snapshots at every internal instruction. Defensive transfer handling
  is not a measured composed transfer. The two caller edges at 0419 and
  0436 remain unobserved; nested coverage is also incomplete.

### Overlap evidence

The #2439 C-to-C trial and [saved-BP counterexample](MAP_TYPED_QUERIES.md)
are prior evidence, not a replacement or an oracle for these runs. In
particular a joined trial's inner executions were not paired comparisons.
A fresh 0294 composed probe uses (0,0,2), type 19h and field page bits 3.
At entry SS:SP 2000:8000 the nested 047B saves 0350's BP 7FE8 at 7FDA.
Pointing map byte zero there turns 00 into E8 before the nibble read.
The zero-loopback stop sees success 1. With that byte instead at
6000:0100 it stays 00 and success stays 0. No early page snapshot can
stand in for those reads. Neither layout proves gameplay reachability.

## Focused reproduction and limits

From the repository root, use an empty absolute external scratch directory.
Original mode requires the existing checkers' local hash-verified inputs
under `resources/DOS/POOLRAD` (or set `POOLRAD_DOS_DIR` to that directory).

```sh
sh tests/game/map/loader.sh "$scratch" --original
sh tests/game/map/bash.sh "$scratch" --original
```

Omit `--original` for C-only tests. The stored event runs compare the
retained handler and both frame builds to the same original trace:
ordered targets, all 14 CPU words including AH and FLAGS, 1 MiB of RAM
at every event and exit, and status. Bad entry, wrong RAM size, null
callback and malformed BP/CS/IP replies are separate C-only checks.

On directed inputs the callback frame follows DOS16's per-byte offset
wrap; the physical frame follows the pinned runner. The latter advances
physically within a word and reads four consecutive physical bytes for
RETF. The two link MOVs start at independently wrapped offsets. SP 0001
and FFFD–FFFF distinguish the frames for both entries; FFFC is a control.
The loader's window store at FFFF and bash links at FEFB/FEF9 add one
and two splits respectively.

At 03BD:1168 the loader reads the local block pointer with **one LES**.
Its four physical bytes are contiguous, unlike the separate MOVs used
for release. Four additional probes refuse the first Move (call 6) and
check both source segment bytes at call SP+12. For entry SP 0005–0008
the pointer starts at FFFD, FFFE, FFFF and 0000. Physical and original
segments are all 4200h. With directed wrapped bytes, callback and
retained DOS16 segments are 8800h, 9988h, AA99h and 4200h respectively.
At FFFD only the high byte crosses; at FFFE and FFFF even the segment
word's start must not wrap back to the bottom of SS.

The [shared test frame](../../tests/game/map/pair_frame.h) also loads the
bash cursor and selection with one LES each. Ten extra **scripted** bash
probes at entry SP 0003–000C stop at the field request or first roll.
The locals at BP−5 and BP−10 cross at 0004–0006 and 0009–000B respectively.
The word stores and LES reads have distinct boundaries. These checks do
not extend the composed CPU's 0040–FFFC stack range.

In total, eight of 20 directed loader traces and 12 of 24 bash traces
split intentionally. No differences are filtered. See also the separate
[04DF stack tests](MAP_BOUNDED_FOUR.md).

The evidence does not establish equivalence for every memory access,
alias, device, port, callback mutation, stack layout, or live route.
Neither dispatcher is changed. Whole-area substitution remains on hold.
