# Wrapped and tile steps: typed comparisons only

The retained entries are still the readable DOS16 handlers in
`commit_wrapped_party_step.c` and `try_tile_map_step.c`. Their symbols,
callers, fixtures and registrations do not change. The private companions
in `src/game/map/wrapped_step.c` and `src/game/map/tile_step.c` are scanned
as flat models, not linked into the production build. Neither a host
state nor a test frame is a replacement ABI.

## Caller and effect audit

Scanning unit 0068 for direct relative calls to these offsets gives one
candidate each. Both have PUSH CS immediately before CALL. The resident
overlay stub table has no direct entry for either target. These sites
agree with `dispatch_map_move_and_obstacle.c` (0068:0D6D):

| Entry | CALL → resume | Condition and continuation |
| --- | --- | --- |
| OVL_0068_073B | 102E → 1031 | Mode 1, nonzero local movement result. The zero path calls 08AE:00DC with a different word instead. |
| OVL_0068_0818 | 1066 → 1069 | Modes 2–4, unsigned window-1 word +0592 below 00FF. Otherwise the handler clears the word. |

After normal returns the dispatcher calls 00BA:290B; a failed near call
returns from the handler without that continuation. This scan does not
exclude indirect entries or establish that particular states are reachable.
No assumption that AH, flags, or stack effects are dead is needed.

### 073B: commit, then refresh

`map_commit_wrapped_party_step` supplies the portable operations for
`map_commit_sequence`. The resident hook sees the word at 2628 before
either position is sampled. Add X and then Y as bytes, using the unsigned
facing at 2736 and 273F respectively. A short Y table leaves the raw X
sum. Only after both adds, wrap negative signed bytes to 15 and values
16–127 to zero. This is not modulo 16 and is not the Up preflight.

1. Pass X, Y and facing to 03D5:002A. Write returned AL at 6AB0.
   The portable entry-2 report retains the unmatched-selector residue.
2. Request 0AF8:16A8 with DS:6DDE, count 3, value 1. Only the portable
   model assumes a three-byte fill. The machine call is an outside event.
3. Reload X and Y for 03D5:0034. Write AL at 6AB1 before sampling the
   window-1 pointer at 49D6 and the word at +0594.
4. Call 008C:0025 with (1,2) for bit zero set, else (1,1). Pop BP from
   the current SP and return far, without restoring SP from BP.

The portable path retains the staged argument, hook and lookup failures,
stop offsets and nested reports of [the coordinate writer](U68_COORDINATE_WRITER_073B.md).
There is no rollback. At machine calls, a refused event or changed return
CS:IP or BP stops the adapter immediately. The final comparison for Y above
15 sees the unwrapped sum even though the subsequent push sees zero.

### 0818: clamp, classify, and conditionally store

`map_try_tile_map_step` supplies the portable operations for
`map_tile_sequence`. In the test frame, allocate 28h bytes after saving BP.
Read each signed direction byte before the corresponding window-0 word
(+0186, +0188 via 49D2). Store the low sums at BP−2 and BP−3, then clamp
signed bytes to 0–15 and 0–35. The first local can alias the second
direction's inputs. Add X to the byte at 3C76 + selector, store the low
byte at BP−1 and sign-extend it for DS:3648 + 44 × Y + column.

* Blocked intervals return without a clock or coordinate store.
* On 66–6C or 72, test the **whole** +0344 word. Zero requests a copy
  from CS:07F4 to SS:BP−27h, then a message with color 0E. The 36-byte
  gap before 0818 is data, not part of either code body. The portable
  model validates a supplied Pascal string only on this path.
* Otherwise store X, reload the Y local and window pointer, store Y and
  call 008C:0025 with (12,3). The two clock sites have distinct return
  addresses. Restore SP from BP only on normal exit.

[The bounded tile model](U68_TILE_STEP_0818.md) rejects a missing clock
hook **before** storing. A stopped machine clock call instead retains
both stores. Message-copy and display calls are separate machine stops,
not two portable hooks. No external callee is inferred from its arguments.

## Reproduction and limits

From the repository root with an empty external scratch directory and
the registered checker's local, hash-checked inputs:

```sh
sh tests/game/map/wrapped.sh "$scratch" --original
sh tests/game/map/tile.sh "$scratch" --original
```

Omit `--original` for portable comparisons only. These run the retained
C test fixtures through both implementations, comparing status, state,
reports and hook observations, plus directed inputs. The original mode
runs all 47 and 76 stored DOS16 cases respectively through the retained
handler and both typed test adapters against the original runner. Compare
ordered call targets, all 14 CPU words (including unmasked FLAGS and AH)
and the full 1 MiB at every outside event and exit, plus final status.
Outside calls take scripted replies, not the actual callees. The retained
batch-16b VM's per-instruction evidence is separate, not typed execution.

`pair_original.py` also separates two contracts on directed inputs:

* The callback build uses the retained DOS16 per-byte offset wrap.
  Compare it with the retained handler, including bad BP, CS and IP
  replies. Bad replies are C-only transfer checks.
* The physical build uses a 16-bit starting offset and successive physical
  bytes within each word. Against the pinned original runner, RETF takes
  four consecutive physical bytes, not two separately addressed pops.
  Distinct sentinels at SP FFFD, FFFE and FFFF expose that split. SP FFFC
  is the noncrossing control. Crossing far-call pushes stop before the
  scripted callback would have to read a crossing return address.

Other probes include argument pushes over live coordinates, late cache
and pointer reads, saved BP at FFFF, X overwriting the Y local or window
pointer, and X, Y or flag words at 5000:FFFF. A crossing 073B window high
byte cannot affect the tested bit. Do not infer identical word semantics
from that agreement. This work does not change other routines' stack limits.

This is checkpoint evidence in ordinary RAM. It does not compare every
intermediate write, device or port access, arbitrary alias layout, callback
behavior, or dynamic call path. No production substitution, credit change
or gameplay conclusion follows.
