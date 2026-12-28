# Readable C, batch 3

On 2026-12-26, 100 previously credited routines were integrated as
separate readable DOS16 implementations. The old implementations, strict-credit
records, identities and denominator are unchanged. The readable count rises from
562 to 662 of 771; strict credit added: zero.

## Authorship and reading

The converter script produced the starting C; `gpt-6.3-astra` wrote the readable
bodies. Independent `gpt-6.2-sol` sessions read each included body against the
original instruction listing. The valid readings found the planted errors;
readings that missed one were repeated by a different reader, and only the
valid readings count. `gpt-6.2-sol` integrated the bodies and checked the final
sources and cases against the bytes. Remaining unproved names are recorded in
[the generated unknown-name index](unknown_names.csv).

The PR reviews are separate: two Codex sessions, `gpt-6.3-astra` and
`gpt-6.2-sol`, will review the draft. Neither session wrote or previously read
these rows.

## Original-byte checks

- 1311 synthetic cases passed the stock DOS16 full-state checker. Complete
  runs covered 5805 instruction starts and 644 conditional directions;
  refusal runs stopped at all 286 outside call sites. The 98 additional
  search cases were retained only when they added an instruction, direction,
  call site, or refusal on the original.
- The ordered-access audit matched those cases for address, operand width,
  direction and order for reads and writes, including stack traffic. It
  decoded executed original operands (and checked decoded writes against
  Unicorn), instrumented the C RAM helpers and excluded instruction fetch,
  encoded call/fixup operand reads and callback bookkeeping.
- The zero-RAM C smoke fixture registered 100 of these routines.
  Its artificial input and callee ABI are not a branch-coverage proof.

The checker verifies the body SHA-256 in each [case file](../../tests/recovered/dos16_cases/)
and the source media hashes:

- `GAME.OVR`: `872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614`
- `START.EXE`: `d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd`

| Row | Group | Bytes | Cases | Instruction starts | Conditional directions | Call sites refused | Ordered accesses |
|---|---|---:|---:|---:|---:|---:|---|
| [`OVL_001C_0126`](../../src/game/encounters/ecl_compare.c) | V2-02 | 125 | 21 | 50/50 | 4/4 | 7/7 | match |
| [`OVL_001C_0234`](../../src/game/encounters/ecl_random.c) | V2-02 | 94 | 16 | 35/35 | 2/2 | 7/7 | match |
| [`OVL_001C_0A09`](../../src/game/encounters/ecl_print_operand_with_optional_window_clear.c) | V2-02 | 150 | 22 | 65/65 | 4/4 | 6/6 | match |
| [`OVL_001C_0A9F`](../../src/game/encounters/ecl_return.c) | V2-02 | 78 | 6 | 25/25 | 2/2 | 1/1 | match |
| [`OVL_001C_0B52`](../../src/game/encounters/ecl_conditional_skip.c) | V2-02 | 118 | 51 | 41/41 | 24/24 | 6/6 | match |
| [`OVL_001C_0EBC`](../../src/game/encounters/ecl_store_value_at_base_plus_offset.c) | V2-02 | 76 | 9 | 29/29 | 0/0 | 5/5 | match |
| [`OVL_001C_271F`](../../src/game/encounters/advance_ecl_pc_and_request_delay.c) | V2-02 | 14 | 5 | 6/6 | 0/0 | 1/1 | match |
| [`OVL_001C_2B14`](../../src/game/encounters/clear_ecl_text_box_and_mark_cleared.c) | V2-02 | 31 | 5 | 15/15 | 0/0 | 1/1 | match |
| [`OVL_001C_2E7D`](../../src/game/encounters/draw_ecl_addressed_glyph_run.c) | V2-02 | 176 | 9 | 64/64 | 8/8 | 5/5 | match |
| [`OVL_0025_0136`](../../src/game/encounters/read_tagged_ecl_operand_value.c) | V2-21 | 128 | 9 | 57/57 | 12/12 | 2/2 | match |
| [`OVL_0025_0411`](../../src/game/encounters/allocate_monster_record_and_export_chain_pointers.c) | V2-21 | 113 | 6 | 36/36 | 0/0 | 2/2 | match |
| [`OVL_0025_0A74`](../../src/game/encounters/apply_ecl_class1_special_store_hook.c) | V2-22 | 515 | 36 | 163/163 | 56/56 | 4/4 | match |
| [`OVL_0025_0E0C`](../../src/game/encounters/load_ecl_word_by_address_class.c) | V2-22 | 327 | 44 | 125/125 | 32/32 | 2/2 | match |
| [`OVL_0025_12FB`](../../src/game/encounters/rec_ecl_string_by_address.c) | V2-22 | 594 | 32 | 229/229 | 18/18 | 18/18 | match |
| [`OVL_0025_1951`](../../src/game/encounters/rec_ecl_push_call_frame.c) | V2-22 | 138 | 8 | 47/47 | 2/2 | 3/3 | match |
| [`OVL_0025_1CC3`](../../src/game/economy/scale_record_resource_words_by_real_factor.c) | V2-21 | 301 | 25 | 81/81 | 0/0 | 21/21 | match |
| [`OVL_002F_0000`](../../src/game/combat/release_battle_resources_and_rebind_procvar.c) | V2-07 | 122 | 8 | 41/41 | 2/2 | 4/4 | match |
| [`OVL_002F_122B`](../../src/game/combat/mark_record_and_clear_link_on_matching_record_byte.c) | V2-07 | 79 | 6 | 23/23 | 4/4 | 0/0 | match |
| [`OVL_0033_0B97`](../../src/game/combat/store_horizontal_grid_pair_and_increment_counter.c) | V2-17 | 71 | 4 | 29/29 | 0/0 | 0/0 | match |
| [`OVL_0038_0647`](../../src/game/spells/effect_slot_16_noop.c) | V2-05 | 7 | 4 | 4/4 | 0/0 | 0/0 | match |
| [`OVL_0038_1086`](../../src/game/spells/gate_threshold_100_avoidance_by_selected_target.c) | V2-05 | 59 | 13 | 24/24 | 4/4 | 3/3 | match |
| [`OVL_0038_1355`](../../src/game/spells/effect_slot_54_noop.c) | V2-05 | 7 | 4 | 4/4 | 0/0 | 0/0 | match |
| [`OVL_0038_135C`](../../src/game/spells/effect_slot_55_noop.c) | V2-05 | 7 | 4 | 4/4 | 0/0 | 0/0 | match |
| [`OVL_0038_16BB`](../../src/game/spells/linked_category_gated_paralysis_worker.c) | V2-04 | 43 | 12 | 17/17 | 2/2 | 1/1 | match |
| [`OVL_0038_1BA8`](../../src/game/spells/party_walk_request_key_52_removal_and_stage_key_34.c) | V2-06 | 229 | 11 | 86/86 | 10/10 | 6/6 | match |
| [`OVL_0038_23EC`](../../src/game/spells/conditional_paired_effect_list_attach_with_payload_roll.c) | V2-04 | 164 | 11 | 66/66 | 2/2 | 6/6 | match |
| [`OVL_0038_2556`](../../src/game/spells/magic_missile_or_damage_flag_pending_clear.c) | V2-05 | 76 | 22 | 35/35 | 4/4 | 4/4 | match |
| [`OVL_0038_2814`](../../src/game/spells/append_effect_3bh_if_two_keys_absent.c) | V2-04 | 82 | 8 | 37/37 | 4/4 | 3/3 | match |
| [`OVL_0038_2915`](../../src/game/spells/roll_against_adjusted_threshold_to_clear_pending_effect.c) | V2-04 | 97 | 20 | 42/42 | 6/6 | 3/3 | match |
| [`OVL_0038_2976`](../../src/game/spells/class_adjusted_pending_clear_base_50.c) | V2-04 | 14 | 5 | 8/8 | 0/0 | 1/1 | match |
| [`OVL_0038_2984`](../../src/game/spells/class_adjusted_pending_clear_base_15.c) | V2-04 | 14 | 5 | 8/8 | 0/0 | 1/1 | match |
| [`OVL_0038_2992`](../../src/game/spells/roll_90_or_less_roll_clears_matching_pending_keys.c) | V2-05 | 36 | 12 | 19/19 | 2/2 | 3/3 | match |
| [`OVL_0038_29CB`](../../src/game/spells/clear_pending_on_key_34h.c) | V2-04 | 14 | 5 | 8/8 | 0/0 | 1/1 | match |
| [`OVL_0038_29F0`](../../src/game/spells/two_key_pending_clear_and_category_zero_saving_roll_override.c) | V2-04 | 33 | 11 | 15/15 | 2/2 | 2/2 | match |
| [`OVL_0038_2A87`](../../src/game/spells/halve_pending_damage_on_zero_or_bit0_target_entry.c) | V2-04 | 95 | 13 | 37/37 | 6/6 | 1/1 | match |
| [`OVL_0038_2B20`](../../src/game/spells/set_pending_damage_to_roll_plus_one_on_link_match.c) | V2-04 | 67 | 13 | 25/25 | 4/4 | 1/1 | match |
| [`OVL_0038_2BC8`](../../src/game/spells/gate_avoidance_threshold_50_by_link_byte.c) | V2-05 | 73 | 14 | 26/26 | 6/6 | 1/1 | match |
| [`OVL_0038_2DE4`](../../src/game/spells/roll_30_or_less_roll_clears_matching_pending_keys.c) | V2-05 | 36 | 12 | 19/19 | 2/2 | 3/3 | match |
| [`OVL_0038_2E08`](../../src/game/spells/four_key_pending_clear_and_category_zero_roll_override.c) | V2-05 | 47 | 13 | 23/23 | 2/2 | 4/4 | match |
| [`OVL_0038_319B`](../../src/game/spells/shared_effect_dispatch_noop.c) | V2-05 | 7 | 4 | 4/4 | 0/0 | 0/0 | match |
| [`OVL_0038_31A2`](../../src/game/spells/install_effect_dispatch_pointers_skipping_slot_88.c) | V2-05 | 1799 | 4 | 556/556 | 0/0 | 0/0 | match |
| [`OVL_007D_03A3`](../../src/game/party/normalize_6dc2_words_and_cap_folded_word_four.c) | V2-14 | 50 | 16 | 19/19 | 4/4 | 1/1 | match |
| [`OVL_007D_0565`](../../src/game/display/format_byte_as_first_two_decimal_digits.c) | V2-14 | 126 | 18 | 54/54 | 2/2 | 7/7 | match |
| [`OVL_007F_0000`](../../src/game/party/compute_strength_based_encumbrance_limit.c) | V2-11 | 32 | 5 | 12/12 | 0/0 | 1/1 | match |
| [`OVL_007F_0020`](../../src/game/party/subtract_from_character_encumbrance.c) | V2-12 | 26 | 4 | 9/9 | 0/0 | 0/0 | match |
| [`OVL_007F_003A`](../../src/game/party/add_to_character_encumbrance.c) | V2-11 | 26 | 4 | 9/9 | 0/0 | 0/0 | match |
| [`OVL_007F_0054`](../../src/game/party/check_encumbrance_limit_and_output_remainder.c) | V2-12 | 84 | 6 | 31/31 | 2/2 | 2/2 | match |
| [`OVL_007F_00A8`](../../src/game/economy/divide_adjusted_weighted_resource_sum.c) | V2-11 | 136 | 8 | 51/51 | 2/2 | 3/3 | match |
| [`OVL_007F_0203`](../../src/game/economy/credit_active_record_and_pool_excess.c) | V2-12 | 145 | 9 | 53/53 | 2/2 | 5/5 | match |
| [`OVL_007F_0A88`](../../src/game/economy/transfer_pooled_resource_to_record.c) | V2-12 | 210 | 11 | 87/87 | 8/8 | 4/4 | match |
| [`OVL_007F_0B93`](../../src/game/economy/parse_pooled_resource_prefix_and_store_label.c) | V2-12 | 295 | 37 | 125/125 | 16/16 | 9/9 | match |
| [`OVL_007F_0F7E`](../../src/game/party/write_pool_and_item_list_presence_flags.c) | V2-11 | 84 | 6 | 30/30 | 6/6 | 0/0 | match |
| [`OVL_007F_0FD2`](../../src/game/economy/roll_d20_and_return_three_band_selector.c) | V2-12 | 62 | 16 | 27/27 | 8/8 | 1/1 | match |
| [`OVL_0086_051C`](../../src/game/spells/scan_character_sidecar_objects_for_spell_choices.c) | V2-07 | 128 | 5 | 44/44 | 6/6 | 2/2 | match |
| [`OVL_0086_0729`](../../src/game/spells/compute_scaled_target_row_byte.c) | V2-07 | 173 | 14 | 69/69 | 8/8 | 1/1 | match |
| [`OVL_0086_3413`](../../src/game/spells/install_spell_procedure_pointers_and_initialize_shared_state.c) | V2-07 | 925 | 4 | 286/286 | 0/0 | 0/0 | match |
| [`OVL_009B_0000`](../../src/game/party/update_character_fields_from_class_tables.c) | V2-15 | 431 | 17 | 159/159 | 30/30 | 3/3 | match |
| [`OVL_009B_0255`](../../src/game/party/seed_and_lower_five_record_bytes_from_class_tables.c) | V2-15 | 212 | 1 | 86/86 | 8/8 | 0/0 | match |
| [`OVL_009B_0329`](../../src/game/party/write_indexed_record_bytes_from_base_and_adjustment_tables.c) | V2-15 | 309 | 7 | 125/125 | 8/8 | 0/0 | match |
| [`OVL_009E_10E4`](../../src/game/spells/encode_byte_pair_with_12h_selector.c) | V2-07 | 41 | 11 | 17/17 | 2/2 | 0/0 | match |
| [`OVL_03B0_0067`](../../src/game/display/count_nodes_in_far_linked_list.c) | V2-15 | 68 | 4 | 25/25 | 2/2 | 0/0 | match |
| [`OVL_03B0_0711`](../../src/game/display/get_last_flagged_list_node_before_bound.c) | V2-14 | 147 | 11 | 52/52 | 10/10 | 0/0 | match |
| [`OVL_03B0_07A4`](../../src/game/display/redraw_list_viewport_with_row_padding.c) | V2-15 | 307 | 13 | 115/115 | 8/8 | 6/6 | match |
| [`OVL_03B0_08D7`](../../src/game/display/find_leading_space_scan_bound_in_short_string.c) | V2-15 | 76 | 13 | 31/31 | 4/4 | 1/1 | match |
| [`OVL_03B0_0923`](../../src/game/display/find_trailing_space_scan_bound_in_short_string.c) | V2-14 | 70 | 17 | 29/29 | 4/4 | 1/1 | match |
| [`OVL_03B0_0969`](../../src/game/display/draw_trimmed_selected_list_row_with_parent_color.c) | V2-15 | 159 | 9 | 69/69 | 0/0 | 5/5 | match |
| [`OVL_03B0_0A08`](../../src/game/display/draw_trimmed_selected_list_row_with_flagged_color.c) | V2-15 | 251 | 11 | 107/107 | 2/2 | 7/7 | match |
| [`OVL_03B0_0B03`](../../src/game/display/scan_list_cursor_to_unflagged_node_or_page_limit.c) | V2-15 | 304 | 15 | 103/103 | 18/18 | 2/2 | match |
| [`OVL_03B0_0C33`](../../src/game/display/move_list_page_preserving_cursor_offset_and_redraw.c) | V2-15 | 146 | 11 | 49/49 | 6/6 | 2/2 | match |
| [`OVL_03B0_0CC5`](../../src/game/display/step_list_cursor_with_wrap_then_scan.c) | V2-14 | 195 | 12 | 68/68 | 10/10 | 1/1 | match |
| [`OVL_03B9_04F9`](../../src/game/display/prepare_indexed_member_bitmaps_and_dispatch_draw.c) | V2-14 | 214 | 16 | 92/92 | 4/4 | 6/6 | match |
| [`OVL_03C6_0000`](../../src/game/combat/read_shape_cell_offset_pair.c) | V2-11 | 104 | 13 | 41/41 | 4/4 | 0/0 | match |
| [`OVL_03C6_0068`](../../src/game/display/refresh_combat_slot_offsets_from_live_map_origin.c) | V2-11 | 123 | 4 | 51/51 | 4/4 | 0/0 | match |
| [`OVL_03C6_04BE`](../../src/game/combat/read_bounded_combat_map_and_slot_cell_bytes.c) | V2-11 | 109 | 20 | 42/42 | 8/8 | 0/0 | match |
| [`OVL_03C6_06E9`](../../src/game/combat/test_signed_byte_pair_in_0_to_6.c) | V2-11 | 49 | 21 | 18/18 | 8/8 | 0/0 | match |
| [`OVL_03CE_00F1`](../../src/game/display/dispatch_offscreen_tile_from_high_bit_selected_set.c) | V2-11 | 93 | 12 | 38/38 | 2/2 | 2/2 | match |
| [`RES_00BA_0000`](../../src/game/combat/update_attack_and_damage_from_weapon_slot.c) | V2-09 | 507 | 21 | 179/179 | 24/24 | 3/3 | match |
| [`RES_00BA_0973`](../../src/game/display/display_record_11bh_byte_with_conditional_style.c) | V2-10 | 86 | 11 | 32/32 | 4/4 | 2/2 | match |
| [`RES_00BA_0B73`](../../src/game/spells/test_helplessness_effect_keys.c) | V2-10 | 69 | 7 | 28/28 | 4/4 | 1/1 | match |
| [`RES_00BA_1037`](../../src/game/display/format_unsigned_byte_as_decimal_string.c) | V2-10 | 60 | 6 | 28/28 | 0/0 | 2/2 | match |
| [`RES_00BA_10E6`](../../src/game/combat/map_dexterity_to_first_armor_term.c) | V2-10 | 130 | 28 | 54/54 | 24/24 | 0/0 | match |
| [`RES_00BA_1282`](../../src/game/combat/map_strength_to_attack_adjustment.c) | V2-10 | 163 | 33 | 67/67 | 34/34 | 1/1 | match |
| [`RES_00BA_1325`](../../src/game/combat/map_strength_to_primary_damage_adjustment.c) | V2-09 | 134 | 29 | 54/54 | 22/22 | 1/1 | match |
| [`RES_00BA_13AB`](../../src/game/party/compute_strength_encumbrance_adjustment.c) | V2-09 | 224 | 33 | 89/89 | 36/36 | 1/1 | match |
| [`RES_00BA_148B`](../../src/game/spells/clear_first_matching_active_character_spell_slot.c) | V2-10 | 67 | 4 | 24/24 | 4/4 | 0/0 | match |
| [`RES_00BA_17E3`](../../src/game/display/clear_mode_selected_text_rectangle.c) | V2-07 | 48 | 13 | 25/25 | 2/2 | 2/2 | match |
| [`RES_00BA_1816`](../../src/game/display/print_node_text_with_optional_suffix.c) | V2-10 | 124 | 23 | 49/49 | 6/6 | 3/3 | match |
| [`RES_00BA_2686`](../../src/game/combat/set_combatant_guarding.c) | V2-10 | 60 | 7 | 24/24 | 0/0 | 3/3 | match |
| [`RES_03F1_0137`](../../src/game/display/clear_display_rectangle_03f1.c) | V2-17 | 433 | 21 | 188/188 | 14/14 | 8/8 | match |
| [`RES_0709_00A0`](../../src/game/display/set_ega_draw_page_segment_from_byte.c) | V2-20 | 23 | 4 | 10/10 | 0/0 | 0/0 | match |
| [`RES_0709_0626`](../../src/game/display/print_pascal_string_at.c) | V2-20 | 129 | 22 | 51/51 | 8/8 | 2/2 | match |
| [`RES_0709_06A7`](../../src/game/display/draw_current_text_span_with_optional_glyph_delay.c) | V2-20 | 109 | 10 | 41/41 | 4/4 | 2/2 | match |
| [`RES_0709_0714`](../../src/game/party/skip_printer_spaces_before_final_character.c) | V2-20 | 58 | 11 | 19/19 | 4/4 | 0/0 | match |
| [`RES_0709_0CAB`](../../src/game/platform/clear_video_screen_storage_by_mode.c) | V2-20 | 189 | 15 | 95/95 | 6/6 | 8/8 | match |
| [`RES_0709_0DBE`](../../src/game/platform/delay_by_225_times_calibration_byte.c) | V2-20 | 21 | 5 | 10/10 | 0/0 | 1/1 | match |
| [`RES_0802_0105`](../../src/game/platform/write_pascal_message_across_bios_columns.c) | V2-12 | 112 | 7 | 44/44 | 4/4 | 2/2 | match |
| [`RES_0802_0193`](../../src/game/display/show_status_prompt_wait_and_clear.c) | V2-12 | 90 | 9 | 48/48 | 0/0 | 5/5 | match |
| [`RES_0802_025D`](../../src/game/platform/open_data_file_with_optional_disk_retry.c) | V2-12 | 142 | 18 | 63/63 | 10/10 | 6/6 | match |
| [`RES_0802_05CD`](../../src/game/platform/open_ecl_archive_pair_and_seek_past_header_index.c) | V2-12 | 282 | 23 | 118/118 | 2/2 | 18/18 | match |
| [`RES_0802_06E7`](../../src/game/platform/close_archive_data_then_directory_with_io_checks.c) | V2-12 | 37 | 8 | 14/14 | 0/0 | 4/4 | match |

## Follow-ups from batch 2

- `0038:30A5` now records `DS:49F3` as unknown; the original compares
  that byte with 5. The C change is a rename and comment correction.
- Added `0038:1490` with the decremented byte equal to its live floor:
  the original skips the floor rewrite. Confirmed the existing `0038:3134`
  cases really load `12h` and `13h` from the far record at `+10h`: only
  `12h` reaches the clear and both call sites.
- The original-byte probes for `0025:1153` (one byte in phase 1) and
  `0025:1DF0` (roll equals chance) reached one append sequence without
  another input byte, and the removal call, respectively. Neither
  readable body is in this batch. `03B0:00CB` also remains out; its
  ordinary count on an empty scan assumes outputs do not alias locals.

## Limits

- Outside calls are stubs, not executions of the callees or of live gameplay.
  Call binding and return frames follow the DOS16 fixture contract.
- The generic DOS16 model does not model guest divide exceptions (see
  `001C:1435` with an empty party), and segment-end words retain the
  limitation in [#2431](https://github.com/huntergdavis/poolrad-decomp/issues/2431).
- Flat RAM comparisons do not establish equivalence through a video-aperture
  bus. In particular, `0038:3134` still has the limit documented in
  [batch 2](READABLE_BATCH_2.md).
