# Typed door writes and grid predicate: non-replacing comparisons

These are companions to the existing C entries, not machine entry points.
Keep the references, callers, aliases, cases and accounting unchanged. Names
follow [the catalogue](../readable/names.csv). The public value types live in
`include/poolrad/game/map.h`; these map-local operations are private in
`src/game/map/internal.h`. No production target uses them.

| Key | Reference under src/game/map | Typed file under src/game/map |
|---|---|---|
| 0068:0000 | clear_door_direction_field.c: pr_u68_0000 | door_effects.c: map_clear_door_direction_field |
| 0068:0109 | set_door_state_to_one.c: pr_u68_map_update | door_effects.c: map_set_door_state_to_one |
| 03BD:031F | is_in_map_grid.c: pr_ovl_03bd_031f | geometry.c: map_is_in_map_grid |

[0000](U68_FIELD_CLEAR_0000.md) is called at 0068:0E8D and 0FCC from
0D6D. It accepts signed off-grid coordinates, so a view of only four pages
would lose possible writes. The displacement sum wraps at 16 bits. Field
zero is not necessarily open. [0109](U68_MAP_UPDATE_0109.md) is called
at 0068:0491, 04CF, 055D and 059B. It rejects off-grid coordinates before
checking the view. A pair of requests need not cause two writes.

## All five identified direct calls to 03BD:031F

Each site is PUSH CS; CALL rel16, with a far return popping four argument
bytes. IPs name the CALL, not PUSH CS. The evidence is a direct-site
inventory, not a proof against indirect entry.

| 03BD caller | CALL → continuation | Use and remaining exposure |
|---|---|---|
| [0350](U3BD_FIELD_ENTRY3.md) | 035F → 0362 | OR AL,AL before gate; nested nibble then possible page 3 read |
| [047B](U3BD_NIBBLE_ENTRY2.md) | 048A → 048D | OR AL,AL before gate; pages 0/1 or unwritten residue |
| [057A](OVL_03BD_057A_CPU.md) | 0589 → 058C | OR AL,AL before gate; page 2 can overlap the frame |
| [05FD](../../src/game/display/draw_directional_wall_view_or_map_fallback.c) | 06E4 → 06E7 | first sweep fallback; OR AL,AL before another possible nibble call |
| [05FD](SLOT_A_U3BD_LEAF_CALL_07F9.md) | 0805 → 0808 | opposite fallback, same test; one observed (13,4) input |

OR replaces the tested arithmetic flags but does not establish all FLAGS
dead, and does not write AH. The gate exits in particular cannot be treated
as AH kills. No all-path deadness proof is claimed for any site. Compare
**all 14 words**, including AH and unmasked FLAGS, and all 1 MiB at the
stored returns. The [test adapter](../../tests/game/map/leaf_abi.c) retains
AH, reconstructs the last signed CMP (X failure skips Y), result local,
saved BP and far return. Only the predicate supplies the boolean. The
[leaf](U3BD_IN_GRID_031F.md) reads no map bytes; its pushes may still
alter data read by its caller. One observed disjoint frame is not a general
physical separation proof. Distinct segment values alone are insufficient.

The earlier typed map trial (#2439) gives a counterexample for a **caller**,
not a grid failure. At 047B with (0,0,2), incoming BP=A505 and
SS:SP=E000:8000, the page-0 pointee E000:7FFE starts at zero and overlaps
047B's own saved BP. Its prologue writes 05 before the page read. The
full-state C query sees AL=5; an early snapshot sees 0. This historical
C-to-C result is not a new original run or a claim of live reachability.
Neither that query nor the other callers are replaced here.

## Local reproduction

Set `scratch` to an existing, empty scratch directory outside the checkout.
Run from the project root with a C11 compiler and Python 3 (assertions on):

```sh
sh tests/game/map/leaves.sh "$scratch"
sh tests/game/map/leaves.sh "$scratch" --original
```

The first invocation needs no media. It reuses the existing portable C
tests, compares status, clear reports and accessible bytes, and checks
error paths and deliberate comparator failures. For the grid it uses a
synthetic code region on the 22 JSON inputs and compares all 65,536 byte
pairs on CPU words and a 32-byte frame window. The second invocation also
needs Unicorn, Capstone and the checker-pinned local files in
`resources/DOS/POOLRAD`. The original-facing library links only typed
code and test adapters. No DOS inputs or captures are distributed.

* 031F: [DOS16 checker](../../tests/recovered/check_dos16_handlers.py)
  with the existing JSON, plus the [directed checker](../../tests/recovered/check_overlay_u3bd_in_grid_031f.py).
  Mutating AH, AF, a discarded stack byte or status must fail comparison.
* 0109: the [existing audit](../../tools/overlay/u68_map_update_0109_cpu_audit.py)
  generates its fixed-seed Unicorn cases. This is not the native DOSBox-X run.
* 0000: **no stored original-case row**. The registered C test is not
  original execution. Use the DOS16 checker on the documented span and
  new cases adapted from that test's wrap, selector and field inputs.
  Null pointers, short views and oversized host views are host-only tests.

Focused comparison counts: 0000 14 new original probes
(112 starts); 0109 247 generated originals (125 starts, 16 conditional
outcomes); 031F 22 stored + 8 directed originals (18 starts). All compare
the adapter directly with original execution, including all CPU words and
full RAM. Separate C-to-C totals: 2,883,599 / 1,763 / 65,558 respectively.
For the 0000 test's oversized view, the declared length exceeds the allocation:
the test uses canaries, never a copy of that claimed length. The two new
sources are visible to `model_files` but deliberately absent from CMake and
`build_files`. The existing references stay in both lists.

The adapters assume ordinary RAM. Door fixtures provide contiguous complete
segments, with no adverse stack alias; the adapter reads pointer words early.
A successful final-state comparison is not evidence about read order, ports,
devices, corrupt returns, callback behavior, real-game reachability or safe
substitution. No change to credit or claim of gameplay parity.
