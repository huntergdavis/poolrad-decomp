# Game models and original records

`include/poolrad/model/` is ordinary C, not a file layout. `fields.csv` is for
tests and save/load only. Never cast a file to a model, copy an entire model
to disk, or use the compiler's member positions to walk an original record.

## Extents

The checker's independent sizes come from these transfers and accesses,
not the largest field encountered. All offsets and sizes in the CSV are decimal.

| Original record | Bytes | Authority |
| --- | ---: | --- |
| MAP_ID | 1 | [Map gate byte](../../include/poolrad/recovered/overlay_u3bd_nibble.h#L41), separate from the grid |
| MAP_GRID | 1024 | [Live match](../re/SLOT_A_U3BD_FIRST_WALL_TILE.md#L78) to the decoded body; [four planes](../re/MAP_CUTOVER.md#L259) of 16 by 16 cells |
| CHARACTER | 285 | [Read and write lengths](../formats/DOS_CHARACTER.md#L22), [loader](../../src/game/save/load_character_items_and_effects.c#L215) |
| ITEM | 63 | [Loader](../../src/game/save/load_character_items_and_effects.c#L230) and [allocation](../../src/game/party/append_item_copy_to_active_inventory.c#L25) per inventory node |
| EFFECT_NODE | 9 | [Loader](../../src/game/save/load_character_items_and_effects.c#L234) and [allocation and release](../re/EFFECT_LIST_NODE.md) per active effect, not the spell definition |
| COMBAT_STATE | 22 | [Allocation and clearing](../../src/game/combat/allocate_and_initialize_combat_attachment_for_party_records.c#L39); [release](../../src/game/party/free_record_sidecar_lists_and_record.c#L24) |
| BATTLE_GRID | 1257 | [Allocation](../../src/game/combat/allocate_battle_grid_and_dispatch_builder.c#L63) and [cell fill](../../src/game/combat/fill_battle_grid_and_run_dice_passes.c#L19): seven prefix bytes then 25 rows of 50 |
| OCCUPANCY | 1250 | [Separate clear and footprint writes](../../src/game/combat/rebuild_combat_occupancy_and_relative_coordinates.c#L30), [paired read](../../src/game/combat/read_bounded_combat_map_and_slot_cell_bytes.c#L8) |
| COMBAT_SLOT, SLOT_ACTOR | 4 each | [Placement](../../src/game/combat/populate_combatant_slots_for_battle_placement.c#L264): one position/number/shape entry and a separate same-index character link |
| SLOT_MISS_X, SLOT_MISS_Y | 1 each | [Independent coordinates on a miss](../../src/game/combat/combat_slot_accessors.c#L18), [signed use](../../src/game/combat/initialize_battle_grid_and_party_state.c#L128) |
| SLOT_COUNT | 1 | [Inclusive scan bound](../../src/game/combat/rebuild_combat_occupancy_and_relative_coordinates.c#L41), not the number of occupied cells |
| PARTY_HEAD, ACTIVE_CHARACTER | 4 each | [Distinct member links](../../src/game/party/unlink_and_release_active_party_record.c#L19) |
| SCRIPT_CALL, SCRIPT_CALLS | 6, 4 | [Allocated frame and head link](../../src/game/encounters/rec_ecl_push_call_frame.c#L10); [pop](../../src/game/encounters/ecl_return.c#L30) |
| SCRIPT_ENTRIES, SCRIPT_POSITION, SCRIPT_COMPARISON | 10, 2, 6 | [Five entry words, script position and six comparison flags](../../src/game/encounters/initialize_ecl_script_state.c#L42) |
| PREVIOUS_COMMAND, CURRENT_COMMAND, SCRIPT_EXIT, SCRIPT_INTERRUPT | 1 each | [Fetch and stop tests](../re/U1C_ECL_RUN_3171.md#L32) |
| BATTLEFIELD | 4 | [Grid link](../../src/game/combat/allocate_battle_grid_and_dispatch_builder.c#L63), not the allocation |
| BASH_MENU_ENABLED | 1 | [Live Bash menu option](../re/DOOR_MAP_CALL_NAMES.md#L52), not part of SAVGAM |
| CURRENT_SPELL, PENDING_EFFECT, PENDING_DAMAGE, DAMAGE_FLAGS | 1 each | [Cast](../re/DS_681B_SPELL_ID.md), [effect](../../src/game/spells/attach_effect_node_with_conditional_replacement.c#L42), [damage and mask](../../src/game/combat/roll_scale_and_dispatch_pending_attack_damage.c#L47) |
| SAVGAM | 13137 | [Ten transfers](../formats/DOS_SAVGAM.md#L19), [reader](../../src/game/save/restore_selected_saved_game.c#L253) and [writer](../../src/game/save/save_game_to_selected_slot.c#L261) |

The map is **two inputs**, not a contiguous 1025-byte file. The decoded
[GEO format](../../include/poolrad/formats/geo.h) has two opaque bytes before
its planes. Those belong to the container, not to `map.id` or the live grid.
Map direction values are the game selectors, not `pr_geo_direction` ordinals.

### Doors and directions

[Door handling](../../src/game/map/dispatch_map_move_and_obstacle.c#L235)
lets the party proceed for 1 (open). For 2 (locked), [P tries a pick](../../src/game/map/dispatch_map_move_and_obstacle.c#L148).
For 3 (held fast), [P only disables picking](../../src/game/map/dispatch_map_move_and_obstacle.c#L213);
both paths use the [Knock action](../../src/game/map/consume_knock_slot_for_door_k_action.c).
[Forcing a held door](../../src/game/map/bash_door.c#L34) requires at least
18/91 strength. The names describe the actions, not a claim about what
holds a particular door shut. Zero is a possible result with no assigned name.

[Direction helpers](../../src/game/map/human/directions.c) compute results,
not stored records.
[Bashing a door](../../src/game/map/bash_door.c#L156) uses the full facing
byte for both signed components after the first open. Only the opposite
side is reduced modulo eight.

The [neighbor scan](../../src/game/combat/select_neighbor_occupant_or_fallback_record.c#L267)
reads both components at indices 0 through 8 inclusive. In the five
[hash-pinned slot A run003 captures](../../tests/replay/check_slot_a_dos35_composition_run003.sh#L7)
(1386, 1388, 139E, 13A0, 13A3), the signed pairs at DS 14A0, offsets
2736h + i and 273Fh + i, agree: clockwise from north through northwest
at 0–7 and stationary at 8. Check the [party context](../../tests/replay/test_slot_a_dos35_composition_run003.c#L876)
(15, 4, facing 6); SHA-256 over the two consecutive nine-byte planes is
`7e6b5f6af63ea3717548e9cb22c1ab23a4221e200361d64570037699b26dba34`.
These are [stops in one run](../re/SLOT_A_DOS35_COMPOSITION_RUN003.md),
not proof of an invariant across game states or a party-facing bound.

`square_beyond` returns signed byte sums as integers, including the wrap
from 127 to −128 and vice versa. It does not wrap at the map edge. Facing
8 succeeds with the current coordinates. A known step is not necessarily
a door side or an in-grid destination. For 9–255 it returns false without
changing either output. Skip the destination write: using zero as a step
could open the opposite side of the same cell. This is a safety rule,
not a claim of original behavior for those inputs. `opposite_direction`
still computes the half-turn for the entire facing byte.

### Separate instances and views

- [Monsters](../../src/game/encounters/load_monster_record_and_linked_data.c#L142)
  use CHARACTER, not a second layout. A character may have a separate
  `combat_state` (in `combatant.h`). Its target is another character.
  PARTY_HEAD and ACTIVE_CHARACTER can designate the same instance.
- Pair each actual `combat_slot` placement with its actor by **nonzero**
  index. The [actor search](../../src/game/combat/combat_slot_accessors.c#L5)
  starts at one and tests its inclusive bound after each comparison.
  With count zero and no earlier match it wraps from 255 to zero. This is
  not an empty search. Index zero in the [pointer table](../../include/poolrad/recovered/overlay_u3c6_slot.h#L8)
  aliases the last four OCCUPANCY bytes; there is no actor zero.
- A miss returns index zero. X and Y then come from `grid.miss_x` and
  `grid.miss_y`, not constants or the first actor. The shape at zero is
  SLOT_COUNT. In mode 5 [placement](../../src/game/combat/try_combat_slot_placement_and_rebuild_occupancy.c#L55)
  writes the shape and both coordinates before validation, even on a miss.
  [Refusal](../../src/game/combat/try_combat_slot_placement_and_rebuild_occupancy.c#L120)
  clears only the shape, so on a miss the count becomes zero and the new
  coordinates remain. No slot number at zero is inferred.
- Raw table accesses do not imply independent placements at every index.
  For example, the [shape clear](../../src/game/combat/populate_combatant_slots_for_battle_placement.c#L136)
  covers 1 through 255; shape 109 at 5F2Ah + 4 × 109 is also byte 3 of
  [OCCUPANCY](../../src/game/combat/rebuild_combat_occupancy_and_relative_coordinates.c#L30)
  at 60DBh. Do not assign a second owner. The occupancy rebuild skips
  empty shapes and derives view-relative coordinates separately. Neither
  table spacing nor byte indexing establishes an actor capacity.
- `game_state.bash_menu_enabled` is a live menu byte, not the outcome of
  bashing a door. Both [menu paths](../../src/game/map/dispatch_map_move_and_obstacle.c#L54)
  include Bash for any nonzero value. [One member can clear it](../../src/game/map/bash_door.c#L50)
  before another succeeds. Keep the original byte until a write; the
  [three-option reset](../../src/game/map/commit_wrapped_party_step.c#L91)
  and [startup fill](../../src/game/platform/initialize_startup_windows_and_assets.c#L184)
  write one. These and the clears do not prove every incoming live byte
  is zero or one. Keep this option separate from the adjacent two.
- SAVGAM is one frame shared by `game_state`, `party` and `encounter`.
  Its offsets are absolute within the frame. The first three saved areas
  are [script words](../re/ECL_CONTRACTS.md), not three live pointers.
  The party size inside the second area belongs to `party.size` alone.
  It is reset during restore and is **not** the separately saved roster
  count. Keep all eight file names, their lengths and unused tails.
  The saved file number is later replaced by the low byte of the script
  file word. The direct party position and the script's copies can differ.
  Keep both, just as the map number word and live MAP_ID are distinct.
- Retain the full script buffer, not just executed commands. Entry words
  and the return positions in `script_call` are numbers in the script's
  own coordinate system. [Decoded entries](../re/ECL_BLOCK_LOAD.md) and
  the live call stack are not extra bytes in SAVGAM. A temporary link
  while pushing or popping is not a second stack. The partial command
  constants follow the [dispatcher](../re/ECL_CONTRACTS.md#L47) and the
  [conditional branches](../../src/game/encounters/ecl_conditional_skip.c#L24).
  Command 31 has no case; do not assume a continuous valid interval.
  [GOSUB](../../src/game/encounters/ecl_gosub.c#L1) is command 2, which
  saves the following position and jumps. [CALL](../re/ECL_CONTRACTS.md#L99)
  is a different command (45).
- The [picture operand](../../src/game/encounters/ecl_handle_picture_request_or_clear.c#L57)
  selects clear at 255. Only a picture request tests the **whole**
  `picture_slot` word against 255. An exact match bypasses slot selection.
  For example, 511 does not match; the other path passes its low byte, 255.

### Combat attachment boundaries

- `attack_selector` starts at 2 (secondary); 1 means primary. The
  [ordinary loop](../../src/game/combat/resolve_attack_hits_and_report_outcome.c#L264)
  counts down locally and records the selector when spending an attack.
  The [special-target scan](../../src/game/combat/resolve_attack_hits_and_report_outcome.c#L65)
  decrements the stored byte for each zero count, with no stop at one.
  If both counts are zero, selector zero probes CHARACTER byte 274
  (`alternate_armor_rating`). If that too is zero, the selector wraps to
  255. Only selectors 1 and 2 map to the two C attack lanes; never use an
  unchecked selector as a subscript or infer an extra lane.
- The [direction update](../../src/game/combat/accumulate_folded_linked_direction_delta.c#L19)
  increments `direction_updates` before computing the difference from the
  heading. An equal direction still counts and contributes zero. This path
  adds the folded difference to `folded_direction_total` modulo eight;
  it does not change the heading or imply all input totals are normalized.
  [Movement](../../src/game/combat/step_combatant_and_redraw_position.c#L164)
  clears both bytes.
- The [party check](../../src/game/combat/process_party_and_check_battle_continuation.c#L66)
  increments `condition_progress` in condition 5. If the incremented byte
  exceeds 9, the condition becomes 6. [Bandaging](../../src/game/combat/combat_bandage_action.c#L27)
  changes an eligible target from 5 to 4 and clears the count; checking
  eligibility alone does neither.

## Field contract

One CSV row identifies one leaf by root `struct` tag and relative C `field`
designator. Dots select embedded members. A subscript selects a single
element of an embedded struct array: e.g. `attacks[1].dice` is one byte.
The embedded `game_state.map`, `.party` and `.encounter` are canonical
roots with their own tags; do not repeat their rows under `game_state`.
Each such leaf has its own explicit position; adjacent C fields need not
be adjacent in the original. No host stride is involved.
`original_record` selects the input above. `offset` is zero-based, `width`
includes all array elements and `record_size` repeats the authoritative size.
`shape` is empty for scalars or the terminal array dimensions joined with `x` in row-major order.

- `u8`, `s8`, `u16le`, `s16le`, `u32le`, `s32le` describe integer width and
  a witnessed unsigned or signed interpretation. Wider values are little-endian.
  This does not guarantee every use has the same sign, or impose value ranges.
- `raw8`, `raw16le`, `raw32le` preserve bits in unsigned storage. A width or
  nonzero test alone is not proof of signedness. In particular, a flag is not
  converted to `_Bool`. `unknown_*` marks unresolved meaning, not a coverage
  hole. Consecutive unknown bytes need not be a single original field.
- `link` is four original bytes per element (little-endian offset word then
  segment word; both zero means nil). `target` is the C pointee tag and is
  empty for non-links. Live links are real pointers. Saved pointer bits are
  neither IDs nor live references. The [loader](../../src/game/save/load_character_items_and_effects.c#L55)
  clears and rebuilds links, including sidecar successors. Readied pointers
  refer to inventory items, not copies. A byte-preserving exporter would
  need to keep the original stale bits separately. No resolver is provided.

`evidence` refers to repository filenames, functions, catalogue keys and
source lines at `d81606f1`. `P` numbers index [the 218 local decisions](../re/STEP2_LOCAL_NAMES_218.md).
[Catalogue](../readable/names.csv) aliases share one storage owner; a local
name alone is not a record binding ([evidence rules](../readable/record_fields.md)).
No catalogue or credit change is implied. In particular:

- Character HP uses the display, cap and damage paths. The older party-score
  labels describe additional consumers, not a second byte or an alternative
  allocation. The 56 spell marks start **after** maximum HP. Spell number
  n (1 through 56) uses `known_spells[n - 1]`, not `known_spells[n]`.
  The first capacity row starts after the HP seed; the earlier three
  counters belong to that row. Class levels are signed for class checks but the party score
  also consumes their bit patterns as unsigned terms.
- The seven indexed resource words are five coins, gems and jewelry. The
  readied array covers nine direct choices, two alternatives for slot code 9,
  and two type-specific links. Only known uses of these slots are named.
- `base_attacks[i].count` is in half-attacks. The [primary update](../../src/game/combat/update_combat_attack_count.c#L146)
  first copies that value to `attacks[0].count`. The halved and clamped
  candidate replaces it only if [the final store is allowed](../../src/game/combat/update_combat_attack_count.c#L100).
  Rejection leaves the **base half-rate**, not the previous turn's count.
  The [secondary initializer](../../src/game/combat/initialize_character_combat_runtime_fields.c#L52)
  stores the halved result in `attacks[1].count` on return.
  [Consumers](../../src/game/combat/probe_combat_step_candidates.c#L305)
  use both working counts as stored, without another division. The
  one-based damage dice, sides and signed modifiers are separate fields.
- The item display string uses a length and up to 40 bytes. Byte 41 is not
  assumed to be a terminator. The first name part follows the type. The
  three raw selectors in `item.effects` follow both bytes of the value word.
  [Scoring](../../src/game/spells/weigh_tagged_record_entries_and_store_tier.c#L61)
  considers tagged entries on selected items. [Ready and unready](../../src/game/party/toggle_item_readied_state.c#L248)
  dispatch only when the last selector has its high bit set, passing
  [the entire byte](../../src/game/party/toggle_item_readied_state.c#L43).
  Do not strip the tag or treat all three bytes as node keys or cast IDs.
- The active effect's parameter is specific to the handler; Charm's packed
  side state is not a universal interpretation. The countdown skips zero;
  no unit or permanence is inferred. The removal gate uses the caller's key,
  which need not match the number on a supplied node.

**Unresolved:** character bytes 118, 131, 133–135, 171, 184–186, 189–190
and 192–198, item byte 41, battle grid bytes 0–1,
the saved selector at 12806 and unnamed runs of script words. See the
`unknown_*` rows for exact spans. Their meanings, complete code domains,
text encoding and saved link reconstruction are outside this proof.
Coverage is per listed input, not a claim that the entire running game,
its transient work areas or an enclosing file container have known sizes.
Records without independent extents must stay out of the table; unknown
record names fail validation rather than acquiring a size from their rows.

## Named codes and limits

The constants label known choices, not closed C storage domains. Reading an
unrecognized code never loses bits. The loader accepts whole byte records,
so an observed zero/nonzero branch or a write of one does not justify a
conversion to bool. Byte gates retain all eight bits. See their CSV rows.

- [Character creation](../../src/game/party/create_character.c#L574) maps
  single classes to the corresponding level index and explicitly sets each
  multiclass combination. Only combinations of identified slots are named:
  cleric and fighter (catalogue `CHARACTER_CLERIC_LEVEL` and
  `CHARACTER_FIGHTER_LEVEL`), magic-user (P253), thief (catalogue
  `THIEF_SKILL_BASES`, signed level test in the class update). No labels
  inferred from the class order in a rulebook. Race, gender and alignment
  selectors have known uses but the numeric-to-label tables are not established
  by those uses. In particular an alignment column is not an individual label.
- [Condition zero](../re/U_MIXED_HELIUM_1_IDENTITIES.md#L130) is up;
  [Stone to Flesh](../re/U_MIXED_HELIUM_3_IDENTITIES.md#L93) identifies seven.
  Raise Dead accepting multiple values does not identify each one.
- The weapon occupies slot zero. Slot two's movement role is explicit in
  [the movement calculation](../../src/game/party/set_movement_rate_from_slot_two_item.c)
  and [the readied pointer](../../src/game/combat/test_gated_linked_direction_match.c#L41).
  The paired and type-specific links do not prove additional equipment names.
  [Spiritual Hammer](../../src/game/spells/spiritual_hammer_item_list_callback.c#L139)
  creates an item of type 20 but checks a name part too: the type is not
  sufficient to recognize that particular item.
- `short_text` and `item_text` keep the entire original capacity and length,
  even for embedded zeroes or an invalid length. They are not C strings.

### Casting, configuration, lists and dispatch

1. `spell_number` labels selected [cast IDs 1–67](../re/DS_681B_SPELL_ID.md).
2. A spell's **configured key** is a separate byte. In the [spell worker](../../src/game/spells/apply_spell_to_target_list.c#L127)
   zero skips this request and a nonzero request [can be vetoed](../../src/game/spells/attach_effect_node_with_conditional_replacement.c#L94).
3. `effect.number` is the open **list key** stored on an active effect.
   [Lookup](../../src/game/spells/effect_list_find.c#L71) compares it by value.
   A key does not identify a unique spell or prove that a spell created the node.
   The [effects list](../../src/game/display/build_and_show_party_effects_list.c#L53)
   can display the first matching spell.
4. `effect_number` labels selected [installed dispatch slots](../re/OVL_009E_0000_HANDLERS.md)
   **only**. Dispatch can occur without a node. During [removal](../re/EFFECT_LIST_NODE.md#L23)
   a nonzero gate dispatches the caller's key. A node found by search has
   that key; a node supplied directly need not.

For example, [gaze slot 84](../../src/game/spells/gaze_driven_charm_effect_application.c#L115)
sets cast ID 10, requests and searches for key 11, then dispatches slot 11
on a match. [Slot 137](../../src/game/spells/conditional_spiritual_hammer_key_removal.c#L13)
can request removal of key 23; that is not evidence of a node with key 137.

These are decimal associations from the DOS name and configuration
receipts (evidence.csv SHA-256 `f8ee9458a9b05fb468cdd2375c4c5926babf5da648f0cb59ae13b5a264a21259`).
Join the name and parameter **by cast ID**, not by routine. The original
name row is at 28E9h + 41 × ID and the key at 3204h + 16 × ID. No game
data files are needed to use the models. Detect Magic has independent
[cast evidence](../re/DS_681B_SPELL_ID.md#L20), not a key claim.

| Cast | Spell | Configured key |
| ---: | --- | ---: |
| 1 | Bless | 1 |
| 2 | Curse | 2 |
| 5 | Detect Magic | not asserted |
| 6, 16 | Protection from Evil | 8 |
| 7, 17 | Protection from Good | 9 |
| 8 | Resist Cold | 10 |
| 10 | Charm Person | 11 |
| 14 | Friends | 14 |
| 19 | Shield | 17 |
| 20 | Shocking Grasp | 0 |
| 21 | Sleep | 53 |
| 23, 49 | Hold Person | 52 |
| 24 | Resist Fire | 20 |
| 25 | Silence, 15-foot radius | 21 |
| 26 | Slow Poison | 22 |
| 27 | Snake Charm | 51 |
| 28 | Spiritual Hammer | 23 |
| 32 | Mirror Image | 28 |
| 33 | Ray of Enfeeblement | 29 |
| 34 | Stinking Cloud | 30 |
| 35 | Strength | 38 |
| 36 | Animate Dead | 32 |
| 38 | Cause Blindness | 33 |
| 39 | Cure Disease | 0 |
| 40 | Cause Disease | 34 |
| 42 | Prayer | 49 |
| 43 | Remove Curse | 0 |
| 44 | Bestow Curse | 36 |
| 45 | Blink | 37 |
| 48 | Haste | 39 |
| 52 | Protection from Evil, 10-foot radius | 45 |
| 53 | Protection from Good, 10-foot radius | 46 |
| 55 | Slow | 42 |

### Effect associations and installed handlers

A routine ID is a binding, not by itself a name for every key that uses
that routine. Read the table with the cast associations above, the
[routine catalogue](../readable/names.csv) and direct effect evidence:
[Charm](../../src/game/spells/gaze_driven_charm_effect_application.c#L118),
[Cough and Nausea](../../src/game/spells/apply_cough_or_nausea_effect_after_save.c#L67),
[Blindness](../re/NINE_MORE_ROUTINES_IDENTITIES.md#L52),
[Paralysis](../../src/game/spells/announce_paralysis_and_request_effect_34h.c#L74)
and [Poison](../../src/game/spells/apply_poison_save_failure_effect.c#L81).
For example, Stinking Cloud configures 30, also requested for cough.
Hold Person configures 52, also used for paralysis. The poisoning path
appends key 55 even though slot 55 does nothing.

The [catalogue](../readable/names.csv) and installed slot table also
establish the following bindings, but their associated keys are not
names for distinct handler actions. They are not enum entries:

- 31, 51, 52 and 53 share `OVL_0038_133F` (combat state reset).
- 38 binds `OVL_0038_04BA` (conditional exchange of a pair of values);
  49 binds `OVL_0038_12B2` (conditional effect update or counter changes).
- 55 binds `OVL_0038_135C` (no operation).

The named slots below omit `EFFECT_SLOT_`. Slots 85 and 86 request one
and two passes of the [drain worker](../../src/game/spells/dispatch_level_drain_result.c#L94).
An early return or a skipped drain body means the number of levels lost
is not guaranteed. All slot numbers are decimal.

| Slot | Dispatch association or action | Catalogue routine ID |
| ---: | --- | --- |
| 1 | `BLESS` | `OVL_0038_010D` |
| 2 | `CURSE` | `OVL_0038_011D` |
| 7 | `CONSTITUTION_BOOST` | `OVL_0038_0233` |
| 8 | `PROTECTION_FROM_EVIL` | `OVL_0038_0377` |
| 9 | `PROTECTION_FROM_GOOD` | `OVL_0038_03AC` |
| 10 | `RESIST_COLD` | `OVL_0038_03E1` |
| 11 | `CHARM_PERSON` | `OVL_0038_0400` |
| 14 | `FRIENDS` | `OVL_0038_05D6` |
| 17 | `SHIELD` | `OVL_0038_064E` |
| 20 | `RESIST_FIRE` | `OVL_0038_06E4` |
| 21 | `SILENCE` | `OVL_0038_070F` |
| 22 | `SLOW_POISON` | `OVL_0038_0775` |
| 23 | `SPIRITUAL_HAMMER` | `OVL_0038_07E0` |
| 28 | `MIRROR_IMAGE` | `OVL_0038_09C0` |
| 29 | `RAY_OF_ENFEEBLEMENT` | `OVL_0038_0A3D` |
| 30 | `STINKING_CLOUD` | `OVL_0038_0A65` |
| 32 | `ANIMATE_DEAD` | `OVL_0038_0B1B` |
| 33 | `BLINDNESS_PENALTY` | `OVL_0038_0BAC` |
| 34 | `CAUSE_DISEASE` | `OVL_0038_0BCF` |
| 36 | `BESTOW_CURSE` | `OVL_0038_0C15` |
| 37 | `BLINK` | `OVL_0038_0C26` |
| 39 | `HASTE` | `OVL_0038_0C4B` |
| 42 | `SLOW` | `OVL_0038_10C1` |
| 43 | `DISEASE_STRENGTH_LOSS` | `OVL_0038_10DE` |
| 44 | `DISEASE_DAMAGE` | `OVL_0038_1168` |
| 45 | `ALTERNATE_PROTECTION_FROM_EVIL` | `OVL_0038_0377` |
| 46 | `ALTERNATE_PROTECTION_FROM_GOOD` | `OVL_0038_03AC` |
| 57 | `ROT` | `OVL_0038_1399` |
| 73 | `RAKE` | `OVL_005E_39D2` |
| 75 | `BLOOD_DRINKING` | `OVL_0038_176F` |
| 83 | `PETRIFYING_GAZE` | `OVL_0038_1CAD` |
| 84 | `CHARM_GAZE` | `OVL_0038_1E77` |
| 85 | `REQUEST_ONE_DRAIN_PASS` | `OVL_0038_23A4` |
| 86 | `REQUEST_TWO_DRAIN_PASSES` | `OVL_0038_23C2` |
| 121 | `ACID_SPIT` | `OVL_0038_2C1C` |
| 137 | `REMOVE_SPIRITUAL_HAMMER` | `OVL_0038_317A` |

## Checks

```sh
python3 -B tools/model/check_fields.py
python3 -B tools/model/test_fields.py -v
```

The checker also accepts an alternative CSV path. It accounts for each byte,
compares declared names, types, dimensions and link targets to the nine
simple headers, and rejects unsupported member declarations. The controls
include one-based boundaries, malformed tables, missing records, header
drift, distinct spell and effect numbers, standalone C11 compilation and
an optimized check of all 256 facings × 256 X values × 256 Y values. The checker is not a complete C
parser. These tests do not verify the source evidence, run the game or
exercise a save/load round trip.
