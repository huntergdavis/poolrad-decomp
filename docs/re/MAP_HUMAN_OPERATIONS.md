# Map and shared area staging

The six candidate translation units are listed in the map and shared rows of
[the file plan](../model/files.csv). They are not enabled in production.
For a compile-only check use the include roots `include`, `src/game`, and
`src/game/map/human`. The map area uses the existing grid, wall, special,
open-door and direction helpers. The updated Bash operation is in `doors.c`;
do not also link the historical copy. The inactive typed predicate moved
byte-for-byte to `src/game/map/typed_geometry.c` with its existing tests.
The original readable C and the typed API remain separate.

The common text header declares roles, not asset bytes. The loader, other
areas and the service providers must be supplied before runtime activation.
A source-level check or a test fixture is not evidence of that integration.
The following record describes the earlier six-operation snapshot only.

## Six isolated map operations and shared movement helpers

`src/game/map/human/` is a candidate interface, not a runtime replacement.
No build list, production export, caller or credit record changes. The six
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

`operations.h` includes the canonical `poolrad/model/map.h`. The door reader
returns the shared `enum door_state`: `DOOR_OPEN` (1), `DOOR_LOCKED` (2, can
be picked) or `DOOR_HELD_FAST` (3: a pick does nothing here; Knock or great
strength opens it). Packed zero remains unnamed. The off-grid zero is a
lookup result, not a read of the stored field. These names describe the
model; the comparisons below verify numeric results, not pick or Knock rules.

The five map operations use the following portable C references in `src/game/map/`
at `5b05ffda424f2c674e2870f50a61fca9bade0d5c`:

| Identity | Candidate | Reference and result checked |
| --- | --- | --- |
| `OVL_03BD_031F` | `is_in_map_grid` | `pr_u3bd_entry4`'s pre-wrap `in_range` in `lookup_geo_quarter2_cell_byte.c`, not execution of the registered handler. Both coordinates must be 0 through 15. |
| `OVL_03BD_047B` | `map_wall` | `pr_u3bd_entry2` in `map_wall_nibble.c`: north/east and south/west use the high/low nibbles of their respective wall planes. |
| `OVL_03BD_0350` | `map_door_state` | `pr_u3bd_entry3` in `map_effective_door_state.c`: after the map gate, no wall means open (1); otherwise read the selected two bits. |
| `OVL_03BD_057A` | `map_special` | `pr_u3bd_entry4` in `lookup_geo_quarter2_cell_byte.c`: return the entire special byte. Its meaning is unknown. |
| `OVL_0068_0109` | `open_door` | `pr_u68_map_update` in `set_door_state_to_one.c`: set only the selected field to 1, regardless of wall or ID. No wrapping, reciprocal update or neighbor write. Invalid byte selectors and off-grid coordinates do nothing. |

## Linked Bash and map checks

`OVL_0068_0294` is staged as `bool bash_door(struct game_state *game)`.
It tries the linked party members in order. A member with no chance against
a held-fast door clears the raw Bash menu byte, even if a later member wins.
A successful attempt requests the current side first, then uses the live
party position and facing to request the opposite side if a step exists.
Success does not imply that either request wrote a byte. A single die must
return 1 through its side count. See [the shared model](../model/README.md)
and [the earlier Bash work](MAP_LOADER_BASH.md).

Facing bytes 0 through 7 step clockwise from north. Facing 8 is a
stationary step, not a valid door side; its opposite is south. Higher byte
values leave both step outputs untouched and skip the second request. This
is the model's policy, not proof of original behavior for those inputs.
Coordinates wrap at signed-byte limits, not at grid edges. The setter still
checks each square and side independently.

Local synthetic checks used GCC C11 at `-O2` and `-O2 -DNDEBUG`. Per mode:

- One executable linked all six operations against the canonical model and
  actual `square_beyond` and `opposite_direction`. Only `roll_dice` was a
  deterministic test service. The fixture checked 1,281 Bash calls, including
  an empty list, a clear before later success, held-fast and locked doors,
  both die sizes, an edge, all input menu bytes and all facing bytes (not a
  Cartesian product). Checks covered return value, roll count, raw menu,
  position, facing, ID and all four map planes. Non-cardinal cases exercise
  integration behavior only, not a wider wall-reader parity claim.
- `tools/model/test_directions.c` checked all 16,777,216 facing and coordinate
  byte triples. The five operations passed 65,536 correlated word inputs
  converted at the boundary, 4,096 forced segment-end and start cases, and
  5,184 wider-integer extension checks. The setter sweep described below
  also passed against the shared header, including the rolling bases.

The field checker accounts for 17,108 bytes across 229 fields in 31 record
kinds. It checks the field map, not the host layout as a serialized image.
These focused tests do not compare Bash with a legacy adapter, verify a
production random service, replay game media or establish runtime parity.

## Earlier five-operation evidence and limits

The original tests used the supplied local map header and an `int` door
result. The comments-only revision `c55e6d73b` produced identical preprocessed
C and object files and passed the linked boundary checks in both modes.
That earlier comparison does not prove ABI compatibility with the shared
enum. The full patterned query sweep and mutations below were not repeated
for the combined build.

The initial run used synthetic bytes, GCC C11 at `-O2` and `-O2 -DNDEBUG`,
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
The setter drops host storage diagnostics for a complete object. Field clear
and wrapped party step remain outside this work.

## Authorship

The supplied `gpt-6.3-astra` pair implements wall and door. The
`opencode-go/iceman-contributor-free` drafts implement grid and special
(first drafts) and open (second draft after a compile error). The original
submissions remain unchanged. The integration author (GPT-6.3 Astra) added
helper and unknown-meaning comments in `c55e6d73b`. A separate integration
change replaces the local header copy with the shared model, updates the
return type and terminology, and shares the two-bit mask between the reader
and setter. It does not change the lookup or update algorithms.

The shared model, field tools and movement helpers are file-scoped imports
from `5d8aa01920df23c5b5c0c51c4452a6ff7452a912`. The Bash implementation
from `e396b2f1df462b5ac31817944de35f7a56777828` is byte-identical
(SHA-256 `e6cccda981d8adbd25bd8765dd69302c294133c32565b20937c0d6b6387c5ab8`).
`src/game/map/human/bash.c` retains the original `bash_door.c` Git blob
`62f8d3cb0ed024210c29c3bf2b8d05e1793bedcf`. Its integration filename keeps
it distinct from production `src/game/map/bash_door.c` in censuses keyed by
basename. The imports retain the source authors without bringing in unrelated
history.

## Successor cleanup: `OVL_03BD_10C7` effective-type fix (2026-12-29 PST)

This dated successor section preserves all earlier evidence above verbatim and
documents the single-file C11 effective-type correction in
`src/game/map/geometry.c` (commit `2382f0bc4d6c330a72c8f60f68cc72df641ed77d`
on base `2ef32a739e0385a1ee016a3c4e21cffd376941f8`; `#2542` is separate).

- Change (`src/game/map/geometry.c:141-142`, `load_3d_map_geometry`,
  `OVL_03BD_10C7`): replaced `free_aligned_block((void **)&buffer, size);` with
  a genuine local `void *to_free = buffer; free_aligned_block(&to_free, size);`
  (matching the existing idiom at lines 263-264). This removes the C11 `uint8_t *`
  through `void **` aliasing cast while keeping `buffer` as `uint8_t *` for
  `load_numbered_dax_block`, the same logical `size`, allocation, copy, and
  call/effect order. File SHA-256 changed from
  `9a36c58707e03bf97f6c96d0bb7146e1f61cc1180420cb637b5fa8e6e9e53a2b` (blob
  `31a91c837d292b36b983c8d8d891bc85c289c368`) to
  `d948c7464e7193da3b2b38959ab97344c41e7955d753b5c94199e4bd8ac2b0be` (blob
  `cd441330597a9a525aaf9f0207a38fac34eebcd6`).
- Independent review (`6f05dc23`): seal
  `6f05dc237fdd1b34fe43f0bbf1ba984db4257d11ae2797cb1ee1c746ed3b620c`
  (`REPORT.md`
  `4d250e7c4c5890ed744880c2b33e4e1c37373446bc430829bf9b5d1522115cfd`,
  `findings.tsv`
  `681bf37893c6294c03246b6e6a1a9dbf0c89378173627cc09841eef8ea7dc565`): 7/7
  geometry rows `SUPPORTED`, 0 `HOLD`, no `BLOCKER` for this narrow cleanup.
- Independent whole-file bench (`aa2d68c0`): seal
  `aa2d68c09d6c8623c14933b675bf5ad11c074f7d645322e13bca50108baad2d7` (`REPORT.md`
  `40c16c76c0327dc5afb86b4ee819b916d75a81b81844d1d5b6b1e7e23d5bced0`) against
  readable reference `dab5bba905ccd3109101f89109940c80b8040d99`, using the
  retained `O2` run and the single `O0` recovery run (excluding the lost first
  `O0` collection failure). Each mode (not pooled) matched 7/7 IDs,
  `16388/16388` cases: `OVL_03BD_10C7` `256/256` (valid 1026-byte blocks,
  resource digits `1`-`9`), `OVL_03BD_031F` `324/324`, `OVL_03BD_0350`
  `3888/3888`, `OVL_03BD_047B` `3888/3888`, `OVL_03BD_057A` `3888/3888`,
  `OVL_0025_0482` `3888/3888`, `OVL_0038_0CC3` `256/256`.
- Limits and scope: synthetic services only; no malformed-size/returning-quit
  coverage, real allocator, integrated caller (`encounters/script.c:130`,
  `save/save.c:414`), dependent build rerun, or original executable claim. No
  roster, path, or credit change is included.
