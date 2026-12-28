# Four non-replacing map comparisons

This change adds private typed operations and test bridges. It does not
redirect callers, register models, promote a portable view to a machine
implementation, or change credit. In particular, 0068:0294 and both
dispatchers are unchanged. The four added C sources are visible to the
static aperture census but not selected by the production build.

## Direct caller audit

These are CALL instruction offsets, not PUSH CS or return offsets. A
same-unit near-call candidate scan and overlay relocation scan agree with
the retained implementations below. This does not close indirect entry,
resident code, injected calls or loader/restoration paths. No inference
about dead registers or flags follows from a caller consuming AL.

| Target | Identified incoming edge | Visible use |
|---|---|---|
| 0025:19DB | [001C:2CCF](../../src/game/encounters/dispatch_ecl_address_selected_actions.c) at 2DA8 via 002B:007F | AX=401F dispatch, return at 2DAD, party/cache effects |
| 0068:068D | [0068:0989](../../src/game/map/dispatch_exploration_map_keys.c) at 0AB2 | Up preflight, then sets the caller's done byte |
| 0068:0648 | [0068:0D6D](../../src/game/map/dispatch_map_move_and_obstacle.c) at 0EE4 and 1021 | K paths store AL in the result local |
| 0068:04DF | same 0D6D caller at 0ED7 | P path stores AL in that local |

## What each comparison covers

* [19DB](OVL_0025_19DB_CPU.md): [party_step.c](../../src/game/map/party_step.c)
  selects one signed byte axis for 0/2/4/6. A missing page does not undo
  the step. Other facings still refresh the cell then the wall, including
  unwritten-slot residue. The portable path uses the previous typed
  queries. The CPU bridge shares the typed axis operation; it separately
  reconstructs instruction budgets, INC/DEC flags and both argument
  sequences. It calls retained 057A at 1A47 and 047B at 1A5B, publishing
  the cell before the second call. A stub stop can leave only the step
  or the step and cell. No pre-call page snapshot or substitution of
  the earlier [query adapter](MAP_TYPED_QUERIES.md). The 410-case audit
  checks the bus, EGA state, ordered VRAM operands, remaining budget and
  stop. The 3,000-case [portable audit](U25_MOVE_ENTRY19.md) checks DS
  and samples residue; each input is additionally replayed through the
  CPU comparison with the portable return frame. The 047B nonzero shift
  can leave AF set in retained C and clear in Unicorn: **93 and 701**
  declared shift differences respectively, not bit-identical raw FLAGS.
* [068D](OVL_0068_068D_CPU.md): [up_boundary.c](../../src/game/map/up_boundary.c)
  clears the window word at +05AA before the 0350 lookup. A field or
  direction-table guard can leave that clear committed; a zero lookup
  skips the table. In-range candidates are *not* written. The portable
  operation keeps the nested field report. The CPU bridge uses the
  retained 0350 at 06C0, reads live locals and reloads the window pointer
  on every clamp. A high clamp can affect the next low test through an
  alias. The 253 generated cases include an overwritten return and unloaded
  overlays; rejection at SP=002A is an additional host guard, not a DOS
  outcome. The standalone C suite also tests the bus.
* [0648](U68_RECORD_CLEAR_0648.md): [knock_slot.c](../../src/game/map/knock_slot.c)
  calls the existing list search (0652 to 05EE) and scans the found node
  again (066D to 05AB). Only 0:0 is nil. A second miss would still select
  index FF; record offsets wrap at 16 bits. The portable caller supplies
  separate mutable segments, reader and visit scratch. Guards preserve
  AX and record contents, not necessarily scratch. There is **no registered
  original suite** for this entry. The 12 stored host calls include six
  malformed/guard cases which cannot be treated as DOS returns. A new
  27-probe test exercises the six valid list shapes plus all 21 second-node
  hit indices against local original bytes. Its test frame reconstruction
  is shared by retained and typed C and limited to stable disjoint records,
  stack and globals. It does not model arbitrary cycles or changes between
  scans. No reachability assertion.
* [04DF](U68_MOVEMENT_FLAG_04DF_CPU.md): [pick_door.c](../../src/game/map/pick_door.c)
  drives live operations rather than pre-reading a party. Save the member,
  consume 1d100 at 0513 even if busy, compare unsigned AL inclusively
  against +78, and read +10C only on a passing roll. Advance via the
  current link at +104/+106 even on success. The CPU cap applies after
  the link update, before clearing DS:6DDF. An uncapped failing cycle
  need not terminate. Normal scan completion clears that byte even on
  an empty party. On success call 0109 at 055D, then reread coordinates,
  deltas and facing for 059B. A stop does not roll back earlier effects.
  The five [stored DOS16 cases](../../tests/recovered/dos16_cases/OVL_0068_04DF.json)
  check full state at calls and exits, including stops at calls 1, 51
  and 52. Those callbacks are not RNG executions. Separately the 159-case
  CPU audit uses the retained 0DE3 dice/SYSTEM RNG chain and 0109, checking
  seed writes in RAM and comparing callee status to C. It covers CODE and
  LIMIT but not CALLEE or TRANSFER. The callback bridge keeps ADD flags
  through IDIV like the callback oracle. The CPU comparison is at stops,
  not the pinned divide flags at entry to the second 0109.

## 04DF link-word boundary and outstanding limits

The full-chain test bridge computes the two effective offsets separately:
member+0104 and member+0106 wrap at 16 bits. Each word then occupies
consecutive physical bytes, wrapping at 1 MiB. This is not one four-byte
load. At 5000:FEFB the offset word starts at FFFF and the segment word
starts at 0001; at 5000:FEF9 it is the segment word that starts at FFFF.
The high byte at physical 60000 is 00, while 50000 holds A5. Reading A5
invented a second member. With SP=8000 and cap 64 the old test bridge
rolled twice, returned AX=1, ended at seed 79FFB5BE and changed the marks
to 04/7F. The retained CPU, original and corrected bridge consume one roll,
return AX=0 and leave seed CB5B9059 and marks 00/FF. Cap zero instead
stops at 04F6 after updating the link. Four extra probes check both words
and both caps, including all CPU words and RAM, outside the 159-case count.

The retained DOS16 callback path deliberately wraps the byte offset.
Two separate C-to-C controls force the first roll to fail and abort on
the second call, checking that contract without claiming original RNG
execution. No production code or caller is redirected.

### 04DF stack operands (#2466)

The [test frame](../../tests/game/map/pair_frame.h) distinguishes a
16-bit starting offset from the bytes of a physical operand. In the
composed CPU build, bytes within a word, LES or RETF advance physically
with 20-bit wrap. The DOS16 callback contract wraps each byte offset.
Twenty helper controls check both modes at FFFC–FFFF and 0000, including
simultaneous 1 MiB crossings. These are synthetic C checks, not originals.

* Save BP, set BP to SP, then allocate ten bytes. Store the member at
  BP−5 with two MOVs. The nil check also uses two words. At 0504 a
  **single LES** reads that member. Save its offset then segment at
  BP−10, push 1 then 100 with AH intact and check the 0513 call site.
  After the roll, reload BP−10 at 0518 for skill and conditionally at
  0521 for busy. Reload the **cursor** at 0530 before the two distinct
  link MOVs, then store the new cursor before testing the loopback cap.
* Entry SP 0004/0009 puts a local at FFFD. Its second MOV starts at FFFF.
  The old bridge misplaced the high byte but could read the intended
  pointer back. At 0005/0006 and 000A/000B, the local starts at FFFE/FFFF.
  Separate MOVs start the segment at 0000/0001, but a physical LES reads
  it beyond FFFF. With SS=7000, 5000:1234 wins and 5200:1234 is busy.
  The old bridge returned AL=1 and marks 04/7F instead of AL=0 and
  00/FF. Matching the offset high-byte sentinels isolates LES from a
  crossing offset store. Equal-busy records with different links isolate
  the cursor reload; a skill-zero alternative skips the busy test.
* On return, restore SP from BP. POP BP and RETF have separate starting
  offsets. With an empty party, SP=0001 formerly misplaced the high byte
  of saved BP at 20000 instead of 30000; SP=FFFE returned CS=A5A5
  instead of 7001. The callback controls retain the DOS16 behavior.

Outside the 159-case count, seven empty and 42 member probes compare
status, all CPU words and 1 MiB at the bounded original stop, and compare
the last-callee status between the two C builds. These include adjacent
controls, a deliberately invalid call site (CODE), zero-loopback LIMIT
and normal returns. Seventeen separate C-only callback comparisons
check empty returns or a scripted roll followed by a refused first mark.
They do not execute the original RNG. No comparison of every transient
write, alias, possible SP, or live reachability is implied.

### Related bridge audit

The same LES helper handles the [loader and bash](MAP_LOADER_BASH.md).
FreeMem arguments are still separate MOVs. The [step pair](MAP_STEP_PAIR.md)
shares the stack and return helpers, not a stack-pointer LES. Its window
pointers, the Up window and the packed query pointer use fixed DS offsets.
The fixed-layout K comparison passes a host node and requires SP=8000;
its local stores are not a general stack LES model. No other current
map test adapter loads a far pointer from a variable stack slot.

The static incoming P site is 0068:0ED7 (PUSH CS, near CALL; resume
0EDA, store AL). The related sites are 0ECA/1009 to 0294, 102E to 073B,
1066 to 0818, and 001C:0CE1 / 006F:1BDE via 03D5:0043 to 03BD:10C7.
These sites do not rule out indirect entry or prove any other returned
register, flag or stack word dead.

## Focused reproduction

Use an empty absolute scratch directory outside the repository. The original
checks need the local hash-checked DOS files, Capstone and Unicorn. The
first three scripts also run media-free portable tests without the last
argument; the P script requires the originals.

```sh
sh tests/game/map/step.sh "$scratch" --original
sh tests/game/map/up.sh "$scratch" --original
sh tests/game/map/knock.sh "$scratch" --original
sh tests/game/map/pick.sh "$scratch"
sh tests/game/map/cpu_suites.sh "$scratch"
```

CPU comparisons check the stop, all 14 words including FLAGS and all
1 MiB RAM, using the stated 19DB AF rule. A portable host guard has no
synthetic CPU equivalent unless explicitly tested. Matching checkpoints
does not prove every transient write, arbitrary stack/record/code overlap,
device behavior outside the tested bus paths, caller-wide liveness or
gameplay parity. In particular this does not resolve the separate 047B
SP=0005 or 0350 SP=000B odd-stack test-adapter discrepancies.
