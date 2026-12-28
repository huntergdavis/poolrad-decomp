# Readable C, batch 5

This batch adds 39 DOS16 readable implementations (25 A; 14 A-LIMITED) of
already credited routines. If merged, readable C goes from 694 to
733 of 771. The existing bodies, callable identities, strict credit and
denominator stay unchanged. This is Step 1, not a naming pass.

[Five-gate matrix for all 70 candidates](readable_batch_5_gates.csv). It records
why every other row stays out, exact vs. reference-only gaps, and the source,
fixture, writer parity, accepted reading and proof hashes when available.

## Original-byte evidence

- 956 exact fixture comparisons on the rows in the batch: instruction starts 6550/6573; distinct directions 1437/1474; refusal sites 180/180.
- The stock comparison covered return or refusal, CPU/FLAGS, memory and
  callback/port events; an ordered comparison checked the ordered reads and
  writes. The pinned checker was unchanged during those runs.
- The first 14 plus the separately sealed two resident reruns supplied
  203 comparisons. The additional serial proof did not revisit those rows
  or the stopped Sol3 scope. It processed 30 other rows; only rows clearing
  all five gates are included. Original-only search is not rewrite proof.
- `OVL_0038_133F`: five archived stock and ordered matches, 9/9 starts,
  1/1 refusal site. Both successors of 134F are 1351, so there is no
  distinct open direction. This archived result was rebound to the exact
  source and fixture; it was not rerun through the segment-boundary screen.
- The remaining promoted cases passed the accepted effective-address
  segment-crossing screen on these exact inputs; no global absence is claimed.
- The converter produced the initial bodies and Astra wrote the readable
  edits. Stored writer native/ordered comparisons and accepted independent
  readings bind these exact bodies. Capped writer samples are not counted
  as comparisons; the matrix states each writer receipt’s separate scope.
- All 39 implementations also passed the focused zero-RAM C smoke probe.
  That probe checks the synthetic return contract, not branch coverage.
- `GAME.OVR`: `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`
- `START.EXE`: `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`

| Row | Scope | Cases | Starts | Directions | Refusals | Accepted reading |
|---|---|---:|---:|---:|---:|---|
| [`OVL_001C_01A3`](../../src/game/encounters/ecl_arithmetic_ops.c) | A | 17 | 57/57 | 10/10 | 4/4 | V2-02 report lines 8,24 |
| [`OVL_001C_125D`](../../src/game/encounters/ecl_clear_monster_list_and_reset_state.c) | A | 4 | 36/36 | 2/2 | 2/2 | V2-02 report lines 14,30 |
| [`OVL_001C_2C03`](../../src/game/encounters/ecl_store_party_record_byte_search_result.c) | A | 10 | 74/74 | 10/10 | 6/6 | V2-02 report lines 18,34 |
| [`OVL_0023_0239`](../../src/game/party/append_item_copy_to_active_inventory.c) | A | 13 | 94/94 | 6/6 | 8/8 | V2-14 second report lines 9 |
| [`OVL_0025_1153`](../../src/game/encounters/rec_ecl_unpack_text.c) | A | 16 | 166/166 | 20/20 | 10/10 | V2-21 report lines 22 |
| [`OVL_0033_012B`](../../src/game/combat/lookup_facing_cell_code_with_edge_fallback.c) | A | 36 | 49/49 | 18/18 | 2/2 | V2-17 report lines 12 |
| [`OVL_0033_02BA`](../../src/game/combat/stamp_grid_block_with_selector_details.c) | A | 11 | 86/86 | 10/10 | 6/6 | V2-19 report lines 7,19 |
| [`OVL_0033_0BDE`](../../src/game/combat/roll_to_stamp_diagonal_grid_pairs.c) | A | 17 | 138/138 | 18/18 | 9/9 | V2-16 second report lines 8,19,48 |
| [`OVL_006A_019C`](../../src/game/spells/clear_high_bits_on_selected_record_nodes.c) | A | 2 | 42/42 | 6/6 | 1/1 | V2-27 report lines 19 |
| [`OVL_007D_02F2`](../../src/game/party/propagate_threshold_carries_and_increment_party_counters.c) | A | 5 | 69/69 | 8/8 | 0/0 | V2-14 second report lines 10 |
| [`OVL_0086_044E`](../../src/game/spells/list_eligible_spell_slots_for_current_object.c) | A | 7 | 71/71 | 18/18 | 2/2 | V2-07 report lines 11,40 |
| [`OVL_03B0_0000`](../../src/game/shared/get_list_node_by_zero_based_index.c) | A | 3 | 38/38 | 6/6 | 0/0 | V2-14 second report lines 13 |
| [`OVL_03B0_00CB`](../../src/game/display/split_menu_text_into_marker_index_pairs.c) | A | 9 | 93/93 | 8/8 | 3/3 | V2-14 second report lines 14 |
| [`OVL_03B9_0708`](../../src/game/display/check_sprite_slot_and_draw_record_bitmap.c) | A | 12 | 74/74 | 6/6 | 7/7 | V2-14 second report lines 20 |
| [`RES_00BA_0282`](../../src/game/party/apply_item_armor_and_save_modifiers.c) | A | 34 | 104/104 | 16/16 | 0/0 | V2-09 report lines 17 |
| [`RES_0802_0040`](../../src/game/platform/write_bios_character_run_on_selected_pages.c) | A | 7 | 72/72 | 4/4 | 4/4 | V2-12 report lines 14 |
| [`OVL_0031_128D`](../../src/game/combat/compute_record_table_value_with_rejection_tests.c) | A | 55 | 115/115 | 24/24 | 1/1 | V2-28 report lines 13,42 |
| [`OVL_005E_32E6`](../../src/game/combat/build_and_copy_aim_candidates_to_parent_frame.c) | A | 10 | 62/62 | 4/4 | 5/5 | V2-28 report lines 17,60 |
| [`OVL_0077_050D`](../../src/game/display/display_nonzero_active_character_wealth.c) | A | 10 | 75/75 | 4/4 | 5/5 | V2-24 report lines 3,7 |
| [`OVL_0020_0355`](../../src/game/party/add_adjusted_award_to_eligible_party_records.c) | A | 22 | 126/126 | 34/34 | 6/6 | V2-16 second report lines 7,13,47 |
| [`OVL_0025_07BC`](../../src/game/encounters/resolve_ecl_class1_load_hook.c) | A | 46 | 233/233 | 82/82 | 2/2 | V2-21 report lines 16 |
| [`OVL_0025_1DF0`](../../src/game/party/roll_inventory_loss_with_cumulative_chance_reductions.c) | A | 11 | 62/62 | 12/12 | 2/2 | V2-21 report lines 33 |
| [`OVL_0031_02EB`](../../src/game/combat/test_target_row_candidate_eligibility.c) | A-LIMITED | 14 | 97/97 | 19/20 | 4/4 | V2-28 report lines 10,26 |
| [`OVL_0033_040F`](../../src/game/combat/stamp_grid_pattern_at_column_offsets_1_2.c) | A-LIMITED | 39 | 209/209 | 71/72 | 6/6 | V2-19 report lines 9,29 |
| [`OVL_0033_0615`](../../src/game/combat/stamp_grid_pattern_at_column_offsets_5_6.c) | A-LIMITED | 31 | 196/196 | 61/62 | 6/6 | V2-19 report lines 10,35 |
| [`OVL_0033_08A4`](../../src/game/combat/classify_grid_class_byte_into_generation_flags.c) | A-LIMITED | 107 | 338/338 | 271/274 | 0/0 | V2-18 report lines 13 |
| [`OVL_0033_1577`](../../src/game/combat/search_rings_for_combat_slot_placement.c) | A-LIMITED | 23 | 468/470 | 65/70 | 5/5 | V2-17 report lines 24 |
| [`OVL_0038_04BA`](../../src/game/spells/decode_and_conditionally_exchange_record_byte_pair.c) | A-LIMITED | 14 | 96/99 | 16/20 | 3/3 | V2-04 report lines 7 |
| [`OVL_0038_2002`](../../src/game/spells/select_parent_cell_index_by_tier_and_score_checks.c) | A | 7 | 75/75 | 16/16 | 0/0 | V2-04 report lines 11,24,25 |
| [`OVL_006A_0824`](../../src/game/spells/sort_active_record_entries_by_low_seven_bits.c) | A-LIMITED | 2 | 57/57 | 7/8 | 0/0 | V2-27 report lines 31 |
| [`OVL_006A_14A9`](../../src/game/party/move_active_party_member_toward_head_with_wrap.c) | A-LIMITED | 5 | 97/104 | 18/22 | 0/0 | V2-27 report lines 42 |
| [`OVL_007F_063A`](../../src/game/party/distribute_pool_to_party.c) | A | 22 | 385/385 | 34/34 | 13/13 | V2-11 report lines 12,20 |
| [`OVL_007F_1010`](../../src/game/party/initialize_item_record_from_type_roll_and_optional_table.c) | A-LIMITED | 126 | 826/826 | 261/262 | 17/17 | V2-13 report lines 3,15 |
| [`OVL_03BD_0E08`](../../src/game/display/load_wall_set_into_slots.c) | A-LIMITED | 36 | 257/258 | 27/28 | 16/16 | V2-23 report lines 15,36 |
| [`RES_00BA_0BB8`](../../src/game/party/rebuild_equipment_slots_and_derived_character_fields.c) | A-LIMITED | 21 | 374/375 | 50/52 | 7/7 | V2-09 report lines 23 |
| [`RES_00BA_2F57`](../../src/game/spells/test_spell_level_rule_by_class_index_and_strength.c) | A-LIMITED | 83 | 106/110 | 67/70 | 0/0 | V2-10 report lines 18,72 |
| [`RES_0464_0D71`](../../src/game/display/composite_sprite_rows_with_optional_clipping.c) | A-LIMITED | 41 | 685/689 | 82/88 | 6/6 | V2-31 report lines 3,22 |
| [`OVL_0038_133F`](../../src/game/spells/shared_character_target_reset.c) | A | 5 | 9/9 | 0/0 | 1/1 | V2-04 report lines 9 |
| [`RES_0464_15C7`](../../src/game/display/mirror_bitmap_rows_and_supported_mask_planes.c) | A-LIMITED | 23 | 339/340 | 46/50 | 11/11 | V2-30 report lines 6,35 |

## Exact remaining scope

### A-LIMITED — directions only

| Row | Exact open directions |
|---|---|
| `OVL_0031_02EB` | `0386:taken` |
| `OVL_0033_040F` | `0565:taken` |
| `OVL_0033_0615` | `0763:taken` |
| `OVL_0033_08A4` | `0933:taken 0937:taken 0ABF:taken` |
| `OVL_006A_0824` | `0838:taken` |
| `OVL_007F_1010` | `1480:taken` |

### A-LIMITED — unrun instructions

| Row | Exact open directions | Exact unrun instruction starts |
|---|---|---|
| `OVL_0033_1577` | `1712:taken 17B4:fallthrough 17F8:taken 1821:fallthrough 18A9:taken` | `17B6 1823` |
| `OVL_0038_04BA` | `0540:taken 0563:fallthrough 056B:fallthrough 056B:taken` | `0565 0568 056B` |
| `OVL_006A_14A9` | `15C9:fallthrough 15CF:fallthrough 15CF:taken 15D7:fallthrough` | `15CB 15CF 15D9 15DC 15E0 15E3 15E7` |
| `OVL_03BD_0E08` | `0F3F:fallthrough` | `0F41` |
| `RES_00BA_0BB8` | `0C8E:taken 0F3D:fallthrough` | `0F3F` |
| `RES_00BA_2F57` | `3021:fallthrough 3027:fallthrough 3027:taken` | `3023 3027 3029 302D` |
| `RES_0464_0D71` | `0E29:taken 0E62:fallthrough 0EA6:fallthrough 0FAA:taken 111F:fallthrough 1313:fallthrough` | `0E64 0EA8 1121 1315` |
| `RES_0464_15C7` | `1659:fallthrough 177B:taken 181F:taken 18C8:taken` | `165B` |

None of these directions or instruction starts is classified as unreachable.

A rows have no open directions or unrun starts. Each A-LIMITED reading was
mapped to both successors of every open condition in the matrix, not treated
as observed execution. The stock command names and checks the exact set of
starts not exercised by a matching returning or terminal case, separately
from its existing proved-unreachable mechanism.

## Limits

Fixtures are synthetic. Outside calls and port events use stubs; results do
not establish real callee behavior, gameplay, or EGA aperture/bus, timing or
latch parity. Existing DOS16 divide-exception and segment-end word limits
still apply. Two separate PR reviews are required.
