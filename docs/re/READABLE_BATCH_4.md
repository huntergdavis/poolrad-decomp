# Readable C, batch 4

On 2026-12-26, 32 previously credited routines were added as separate readable
DOS16 implementations. The old implementations, strict-credit decisions, identities
and denominator stay fixed. Readable: 662 to 694 of 771.

The converter script produced the initial generated bodies and `gpt-6.3-astra` wrote
the readable versions. Only converted candidates with valid independent readings
and complete original-byte tests are included. Hand rows, additional probes and
open-coverage rows are not included. Separate PR review is still required.

## Original-byte proof

- 514 full-state cases, 2762 instruction starts and 360 conditional directions.
  Refusal cases stopped at every one of 94 static calls and 0 port-event sites.
  68 supplemental cases were retained for new coverage.
- The same cases matched ordered data and stack accesses in direction, physical
  address and operand width. The stock checker also compared callback/port
  events and CPU, FLAGS and RAM at each observation point.
- The zero-RAM C smoke fixture includes 32 of these rows. It is not a coverage proof.

- `GAME.OVR`: `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`
- `START.EXE`: `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`

| Row | Group | Cases | Instructions | Directions | Calls refused | Port events refused |
|---|---|---:|---:|---:|---:|---:|
| [`OVL_0025_0756`](../../src/recovered/overlay_u25_handler_0756_dos16.c) | V2-22 | 2 | 35 | 8 | 0 | 0 |
| [`OVL_0031_0255`](../../src/recovered/overlay_u31_handler_0255_dos16.c) | V2-28 | 8 | 58 | 6 | 2 | 0 |
| [`OVL_0031_0675`](../../src/game/combat/test_combat_step_against_scan_and_scaled_threshold.c) | V2-28 | 29 | 137 | 20 | 5 | 0 |
| [`OVL_0031_0F4F`](../../src/recovered/overlay_u31_handler_0f4f_dos16.c) | V2-28 | 14 | 31 | 6 | 5 | 0 |
| [`OVL_0033_01AD`](../../src/game/combat/or_facing_cell_code_with_neighbour.c) | V2-18 | 6 | 54 | 0 | 2 | 0 |
| [`OVL_0033_0377`](../../src/game/combat/stamp_grid_square_at_column_offsets_3_4.c) | V2-19 | 18 | 82 | 2 | 8 | 0 |
| [`OVL_0033_1403`](../../src/game/combat/test_both_signed_axes_outside_11_by_6.c) | V2-16 | 21 | 18 | 8 | 0 | 0 |
| [`OVL_0033_1434`](../../src/game/combat/claim_available_combat_placement_cell.c) | V2-18 | 44 | 138 | 16 | 1 | 0 |
| [`OVL_005E_263D`](../../src/recovered/overlay_u5e_handler_263d_dos16.c) | V2-28 | 9 | 41 | 2 | 5 | 0 |
| [`OVL_0068_04DF`](../../src/game/map/try_door_p_action.c) | V2-19 | 5 | 81 | 10 | 3 | 0 |
| [`OVL_006A_0159`](../../src/game/spells/zero_tagged_record_entries_and_tier.c) | V2-27 | 9 | 24 | 4 | 0 | 0 |
| [`OVL_006A_025C`](../../src/game/spells/subtract_matching_spell_slots_from_capacity.c) | V2-27 | 12 | 64 | 8 | 0 | 0 |
| [`OVL_006A_0E37`](../../src/recovered/overlay_u6a_handler_0e37_dos16.c) | V2-27 | 7 | 48 | 0 | 3 | 0 |
| [`OVL_006C_2033`](../../src/recovered/overlay_u6c_handler_2033_dos16.c) | V2-23 | 13 | 23 | 2 | 2 | 0 |
| [`OVL_006C_3F31`](../../src/recovered/overlay_u6c_handler_3f31_dos16.c) | V2-23 | 16 | 44 | 12 | 0 | 0 |
| [`OVL_006C_3FB3`](../../src/recovered/overlay_u6c_handler_3fb3_dos16.c) | V2-23 | 5 | 88 | 12 | 1 | 0 |
| [`OVL_006C_4235`](../../src/recovered/overlay_u6c_handler_4235_dos16.c) | V2-23 | 12 | 73 | 10 | 1 | 0 |
| [`OVL_0077_0901`](../../src/recovered/overlay_u77_handler_0901_dos16.c) | V2-24 | 52 | 129 | 14 | 13 | 0 |
| [`OVL_0077_17ED`](../../src/recovered/overlay_u77_handler_17ed_dos16.c) | V2-24 | 10 | 63 | 2 | 4 | 0 |
| [`OVL_0077_28BE`](../../src/recovered/overlay_u77_handler_28be_dos16.c) | V2-24 | 7 | 44 | 2 | 2 | 0 |
| [`OVL_007F_044C`](../../src/recovered/overlay_u7f_handler_044c_dos16.c) | V2-13 | 7 | 71 | 2 | 5 | 0 |
| [`OVL_007F_0508`](../../src/recovered/overlay_u7f_handler_0508_dos16.c) | V2-11 | 6 | 79 | 8 | 2 | 0 |
| [`OVL_007F_05E0`](../../src/recovered/overlay_u7f_handler_05e0_dos16.c) | V2-11 | 1 | 30 | 6 | 0 | 0 |
| [`OVL_03BD_0211`](../../src/recovered/overlay_u3bd_handler_0211_dos16.c) | V2-23 | 7 | 108 | 18 | 1 | 0 |
| [`OVL_03BD_031F`](../../src/game/map/is_in_map_grid.c) | V2-23 | 22 | 18 | 8 | 0 | 0 |
| [`OVL_03C2_0000`](../../src/recovered/overlay_u3c2_handler_0000_dos16.c) | V2-25 | 12 | 17 | 4 | 0 | 0 |
| [`OVL_03C2_01A0`](../../src/recovered/overlay_u3c2_handler_01a0_dos16.c) | V2-26 | 6 | 99 | 2 | 2 | 0 |
| [`OVL_03C2_02CC`](../../src/recovered/overlay_u3c2_handler_02cc_dos16.c) | V2-25 | 23 | 111 | 10 | 0 | 0 |
| [`OVL_03C2_0422`](../../src/recovered/overlay_u3c2_handler_0422_dos16.c) | V2-26 | 12 | 141 | 12 | 4 | 0 |
| [`OVL_03C2_057B`](../../src/game/combat/test_grid_target_against_directional_region.c) | V2-26 | 78 | 410 | 108 | 0 | 0 |
| [`OVL_03C2_0909`](../../src/game/combat/build_and_sort_combat_slot_candidates.c) | V2-25 | 18 | 297 | 34 | 6 | 0 |
| [`OVL_040C_003B`](../../src/recovered/overlay_u40c_handler_003b_dos16.c) | V2-19 | 23 | 106 | 4 | 17 | 0 |

## Boundaries

- Outside calls and port events use stubs. These tests do not execute
  the real callees or measure gameplay. The display tests use flat RAM,
  not actual EGA planes, latches, timing or aperture-bus behavior.
- The DOS16 divide-exception and segment-end word limits from
  [batch 3](READABLE_BATCH_3.md) are unchanged.
