# Five isolated map operations

`src/game/map/human/` is a candidate interface, not a runtime replacement.
No build list, production export, caller or credit record changes. The four
C files are flat in the aperture census; their comparisons cannot observe
device accesses. The integration limits in [MAP_CUTOVER.md](MAP_CUTOVER.md),
[MAP_TYPED_QUERIES.md](MAP_TYPED_QUERIES.md) and
[MAP_TYPED_LEAVES.md](MAP_TYPED_LEAVES.md) still apply.

## Contracts and reference functions

The map is a complete object in ordinary memory: a byte ID and four 16-by-16
byte planes indexed by row, then column. Source coordinates are signed bytes
widened to `int` **before** the call. The wall and door readers take north,
east, south or west (0, 2, 4 or 6). For those readers and `map_special`, an
off-grid position on map 0 or 10 returns zero. On other maps, each negative
coordinate goes to 15 and each coordinate above 15 goes to 0, not modulo 16.

The comparison used the following portable C references in `src/game/map/`
at `5b05ffda424f2c674e2870f50a61fca9bade0d5c`:

| Identity | Candidate | Reference and result checked |
| --- | --- | --- |
| `OVL_03BD_031F` | `is_in_map_grid` | `pr_u3bd_entry4`'s pre-wrap `in_range` in `lookup_geo_quarter2_cell_byte.c`, not execution of the registered handler. Both coordinates must be 0 through 15. |
| `OVL_03BD_047B` | `map_wall` | `pr_u3bd_entry2` in `map_wall_nibble.c`: north/east and south/west use the high/low nibbles of their respective wall planes. |
| `OVL_03BD_0350` | `map_door_state` | `pr_u3bd_entry3` in `map_effective_door_state.c`: after the map gate, no wall means open (1); otherwise read the selected two bits. Packed 0, 2 and 3 have unknown meanings. The off-grid zero is not a stored state. |
| `OVL_03BD_057A` | `map_special` | `pr_u3bd_entry4` in `lookup_geo_quarter2_cell_byte.c`: return the entire special byte. Its meaning is unknown. |
| `OVL_0068_0109` | `open_door` | `pr_u68_map_update` in `set_door_state_to_one.c`: set only the selected field to 1, regardless of wall or ID. No wrapping, reciprocal update or neighbor write. Invalid byte selectors and off-grid coordinates do nothing. |

## Evidence and limits

The integration run used synthetic bytes, GCC C11 at `-O2` and `-O2 -DNDEBUG`,
and explicit comparisons in both modes. The references read bytes directly;
only the candidates used the copy into named map fields. The counts below
are **per build** for the initial implementation `a9c375d40`.

- Every signed-byte coordinate pair on a patterned board for each byte ID,
  with all four sides for wall and door. At one square a second sweep crossed
  all 256 wall bytes with all 256 door bytes per side. Total: 67,371,008
  checks each for wall and door, 16,842,752 each for grid and special.
  Queries preserved the ID and all four planes. This does not exhaust board
  contents. A separate 26,912,124-pair sample against `geometry.c` and
  `queries.c` repeats positions and covers only 1,201,728 distinct
  ID/coordinate/side tuples; it is not the exhaustive position sweep.
- The setter covered every coordinate-byte and selector-byte triple on ID 10
  with carried state, then every cell, original byte and valid side. All
  17,039,360 checks compared the ID, all 1,024 map bytes and both guards.
  Separate checks compared full synthetic segments for 65,536 rolling bases
  and 4,096 forced end/start targets. These are copied views, not live aliases
  or a full product of bases and inputs.
- Six corruptions were detected in each mode: wrong wall nibble, missing-wall
  default, grid boundary, map gate, stored field and neighbor write.

These are recorded local results, not public CI or a fresh DOS execution.
The private evidence manifest has SHA-256
`8718f3edeb468d6449704501b9da5d253664c5d9edf19bbfd394d42ae6abcc97`.
It binds retained sources, inputs and logs, not historical invocation details
or compiler identity. The runner changed during testing; the original normal
sweep preceded partitioning. An interrupted `NDEBUG` run has no verdict;
four disjoint successful 64-ID ranges cover that mode. The linked boundary
checks used staged sources, not a post-commit checkout of the initial pin.

No equivalence is claimed for missing or short backing storage, arbitrary
machine callers, raw word arguments, wider integers, stack or device effects,
caller-visible machine state or invalid reader selectors. In particular, the
old wall lookup can return an unwritten byte for an unmatched selector.
The setter drops host storage diagnostics for a complete object. Field clear,
wrapped party step and door bashing are outside this evidence.

## Authorship

The supplied `gpt-6.3-astra` pair implements wall and door. The
`opencode-go/iceman-contributor-free` drafts implement grid and special
(first drafts) and open (second draft after a compile error). The original
submissions and supplied `map.h` were preserved. The integration author
(GPT-6.3 Astra) added the helper-purpose and unknown-meaning comments in
`special.c` and `walls_and_doors.c` separately, without changing C tokens.
