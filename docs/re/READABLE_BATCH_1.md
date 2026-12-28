# Readable batch 1

This batch adds 67 translations in the shared DOS16 form, from the Helium drafts and Astra trials. The old C stays. The strict-credit inputs (evidence documents, identities, and callable count) are unchanged. The derived `credit_evidence_kind.csv` reflects the 67 registrations in `CHECKER_ROWS`: 18 existing rows move from `audit` to `checker`, and 49 existing `checker` rows gain the registration. This does not replace the old C or its credit. No new strict credit or independent approval is claimed.

**Review A:** These seven rows were written by Astra (`gpt-6.3-astra`) and first read by Claude (`claude-opus-5-5`) at `b610d1f5`. For `975a18f7` the same reviewer read reviewer copies of the seven bodies, not the exact files in the commit. Those copies included planted errors; the reviewer found all of them. `OVL_009E_0E2E`, `OVL_009E_110D`, and `OVL_03B4_00C7` replace the Helium bodies in the first reading. `OVL_0025_1EA6`, `OVL_0033_0221`, `OVL_0038_0679`, and `OVL_007F_0A01` were not in the first reading.

**Reading record:** The 30 rows of the first delta reading were read at `975a18f7` by `claude-opus-5-6`. Two of them, `OVL_0033_0810` and `OVL_006F_032F`, had not changed. A further 24 changed rows were read by `gpt-6.3-astra`. The six rows unchanged since the first reading were read then by `gpt-6.3-astra`.

The normal DOS16 checker compares CPU registers, FLAGS, full RAM, and outside-call boundaries with the original instructions under Unicorn. Outside callees are stubbed; the normal DOS16 flag and coverage conventions apply. Directions are measured on cases that run to the end; call refusals are checked separately as stored cases. The counts below are for batch 1 as merged. The [batch 1b results](READABLE_BATCH_1B.md) include one additional case each for `OVL_006C_3291` and `RES_00BA_2228`.

**Four impossible directions:** In `OVL_0025_0F53`, the taken edges at `+0F9A`, `+1028`, `+1095` and `+1101` require AL to be strictly greater, unsigned, than the byte at SS:[BP-0104h]. Each comparison starts with AL zero. The low byte of length minus one is in 0..255, even for zero length (it wraps to FFh). Zero sets ZF; a nonzero byte sets CF. JA requires both clear, so none of the four branches can be taken. This does not classify the other coverage gaps.

**Known open point:** `OVL_009E_110D` uses a different convention from `OVL_03B4_00C7` and `OVL_0033_0221` for the RETF word at the end of a stack segment. See [#2431](https://github.com/huntergdavis/poolrad-decomp/issues/2431).

| Row | Old C file | New C file | Bytes | Compared cases | Instructions reached | Directions hit | Open directions |
|---|---|---|---:|---:|---:|---:|---|
| `OVL_0020_11AC` | `src/recovered/overlay_u20_list_walk_11ac_cpu.c` | `src/recovered/overlay_u20_handler_11ac_dos16.c` | 252 | 7 | 77/77 | 12/12 | — |
| `OVL_0025_0000` | `src/recovered/overlay_u25_loader_0000.c` | `src/recovered/overlay_u25_handler_0000_dos16.c` | 310 | 12 | 119/119 | 16/16 | — |
| `OVL_0025_01B6` | `src/recovered/overlay_u25_init_01b6.c` | `src/recovered/overlay_u25_handler_01b6_dos16.c` | 364 | 14 | 135/135 | 6/6 | — |
| `OVL_0025_0341` | `src/recovered/overlay_u25_entry4_0341_cpu.c` | `src/recovered/overlay_u25_handler_0341_dos16.c` | 208 | 14 | 89/89 | 2/2 | — |
| `OVL_0025_0482` | `src/recovered/overlay_u25_step_probe_0482.c` | `src/recovered/overlay_u25_handler_0482_dos16.c` | 143 | 8 | 52/52 | 16/16 | — |
| `OVL_0025_0C77` | `src/recovered/overlay_u25_store_word_0c77_cpu.c` | `src/recovered/overlay_u25_handler_0c77_dos16.c` | 405 | 27 | 141/141 | 50/50 | — |
| `OVL_0025_0F53` | `src/recovered/overlay_u25_store_string_0f53.c` | `src/recovered/overlay_u25_handler_0f53_dos16.c` | 512 | 13 | 181/181 | 22/26 | Impossible: `+0F9A` taken, `+1028` taken, `+1095` taken, `+1101` taken |
| `OVL_0025_1EA6` | `src/recovered/overlay_u25_skip_1ea6.c` | `src/recovered/overlay_u25_handler_1ea6_dos16.c` | 267 | 96 | 133/133 | 82/82 | — |
| `OVL_0033_0221` | `src/recovered/overlay_u33_clipped_writer_0221.c` | `src/recovered/overlay_u33_handler_0221_dos16.c` | 153 | 39 | 64/64 | 8/8 | — |
| `OVL_0033_0810` | `src/recovered/overlay_u33_neighbourhood_0810.c` | `src/recovered/overlay_u33_handler_0810_dos16.c` | 148 | 9 | 71/71 | 4/4 | — |
| `OVL_0033_11B4` | `src/recovered/overlay_u33_grid_driver_11b4.c` | `src/recovered/overlay_u33_handler_11b4_dos16.c` | 120 | 8 | 46/46 | 4/4 | — |
| `OVL_0033_12E1` | `src/recovered/overlay_u33_party_attach_12e1_cpu.c` | `src/recovered/overlay_u33_handler_12e1_dos16.c` | 290 | 9 | 91/91 | 14/14 | — |
| `OVL_0038_0000` | `src/recovered/overlay_u38_helper_cluster_cpu.c` | `src/game/spells/clear_pending_damage_and_effect_for_zero_or_matching_key.c` | 31 | 3 | 11/11 | 4/4 | — |
| `OVL_0038_001F` | `src/recovered/overlay_u38_gated_append_001f_cpu.c` | `src/game/spells/append_effect_payload_if_681fh_clear.c` | 57 | 3 | 22/22 | 2/2 | — |
| `OVL_0038_0679` | `src/recovered/overlay_u38_string_match_cpu.c` | `src/game/spells/increment_check_byte_for_matches_in_four_linked_string_rows.c` | 107 | 10 | 37/37 | 8/8 | — |
| `OVL_0038_101D` | `src/recovered/overlay_u38_target_select_101d.c` | `src/recovered/overlay_u38_handler_101d_dos16.c` | 105 | 5 | 36/36 | 6/6 | — |
| `OVL_005E_0E52` | `src/recovered/overlay_u5e_half_0e52.c` | `src/recovered/overlay_u5e_handler_0e52_dos16.c` | 41 | 3 | 17/17 | 2/2 | — |
| `OVL_005E_1351` | `src/recovered/overlay_u5e_slot_minimum_1351_cpu.c` | `src/recovered/overlay_u5e_handler_1351_dos16.c` | 181 | 3 | 62/62 | 10/10 | — |
| `OVL_005E_17F6` | `src/recovered/overlay_u5e_direction_gate_17f6.c` | `src/recovered/overlay_u5e_handler_17f6_dos16.c` | 142 | 4 | 53/53 | 2/2 | — |
| `OVL_005E_2879` | `src/recovered/overlay_u5e_party_value_2879.c` | `src/recovered/overlay_u5e_handler_2879_dos16.c` | 143 | 2 | 50/50 | 8/8 | — |
| `OVL_006A_0214` | `src/recovered/overlay_u6a_record_walk_0214.c` | `src/game/spells/clear_tagged_entry_state_for_party.c` | 72 | 4 | 27/27 | 2/2 | — |
| `OVL_006C_3291` | `src/recovered/overlay_u6c_record_unlink_3291_cpu.c` | `src/recovered/overlay_u6c_handler_3291_dos16.c` | 326 | 10 | 95/95 | 21/22 | `+32BA` taken |
| `OVL_006F_032F` | `src/recovered/overlay_u6f_vector_merge_032f.c` | `src/recovered/overlay_u6f_handler_032f_dos16.c` | 327 | 5 | 121/121 | 15/18 | `+0353` taken, `+03D8` taken, `+042D` taken |
| `OVL_006F_0EC4` | `src/recovered/overlay_u6f_entry6_0ec4_cpu.c` | `src/recovered/overlay_u6f_handler_0ec4_dos16.c` | 926 | 36 | 341/341 | 28/32 | `+0FB2` taken, `+0FB6` fallthrough, `+0FC9` taken, `+0FCD` taken |
| `OVL_006F_1446` | `src/recovered/overlay_u6f_party_insert_1446_cpu.c` | `src/recovered/overlay_u6f_handler_1446_dos16.c` | 313 | 6 | 99/99 | 12/12 | — |
| `OVL_0077_27DF` | `src/recovered/overlay_u77_active_select_27df.c` | `src/recovered/overlay_u77_handler_27df_dos16.c` | 223 | 8 | 71/71 | 20/20 | — |
| `OVL_007D_047A` | `src/recovered/overlay_u7d_update_047a_cpu.c` | `src/recovered/overlay_u7d_handler_047a_dos16.c` | 233 | 9 | 92/92 | 19/20 | `+0509` taken |
| `OVL_007D_05F0` | `src/recovered/overlay_u7d_entry_05f0_cpu.c` | `src/recovered/overlay_u7d_handler_05f0_dos16.c` | 232 | 9 | 102/102 | 4/4 | — |
| `OVL_007F_0A01` | `src/recovered/overlay_u7f_resource_subtract_0a01.c` | `src/recovered/overlay_u7f_handler_0a01_dos16.c` | 124 | 56 | 49/49 | 4/4 | — |
| `OVL_0086_059C` | `src/recovered/overlay_u86_list_build_059c_cpu.c` | `src/game/spells/build_spell_choice_list_for_mode.c` | 397 | 16 | 154/154 | 38/38 | — |
| `OVL_0086_07D6` | `src/recovered/overlay_u86_roll_value_07d6.c` | `src/game/spells/compute_selector_roll_or_scaled_table_value.c` | 237 | 14 | 99/99 | 14/14 | — |
| `OVL_0086_323D` | `src/recovered/overlay_u86_record_predicate_323d.c` | `src/recovered/overlay_u86_handler_323d_dos16.c` | 77 | 4 | 29/29 | 6/6 | — |
| `OVL_009E_0E2E` | `src/recovered/overlay_u9e_entry9_roll_latch_0e2e.c` | `src/game/spells/latch_dice_count_and_roll.c` | 36 | 10 | 16/16 | 0/0 | — |
| `OVL_009E_0E52` | `src/recovered/overlay_u9e_list_append_0e52_cpu.c` | `src/game/spells/effect_list_append.c` | 180 | 4 | 57/57 | 4/4 | — |
| `OVL_009E_110D` | `src/recovered/overlay_u9e_entry17_110d.c` | `src/game/spells/decode_node_byte_into_two_output_bytes.c` | 79 | 10 | 29/29 | 2/2 | — |
| `OVL_009E_115C` | `src/recovered/overlay_u9e_character_pair_115c_cpu.c` | `src/game/spells/update_character_byte_pair_and_encode_displaced_value.c` | 299 | 10 | 109/109 | 18/18 | — |
| `OVL_03B0_06FB` | `src/recovered/overlay_u3b0_row_clear_06fb_cpu.c` | `src/recovered/overlay_u3b0_handler_06fb_dos16.c` | 22 | 2 | 13/13 | 0/0 | — |
| `OVL_03B0_11F3` | `src/recovered/overlay_u3b0_dispose_11f3_cpu.c` | `src/recovered/overlay_u3b0_handler_11f3_dos16.c` | 82 | 3 | 29/29 | 2/2 | — |
| `OVL_03B4_00C7` | `src/recovered/overlay_u3b4_case_maps.c` | `src/recovered/overlay_u3b4_handler_00c7_dos16.c` | 52 | 18 | 21/21 | 6/6 | — |
| `OVL_03B4_00FB` | `src/recovered/overlay_u3b4_case_maps.c` | `src/recovered/overlay_u3b4_handler_00fb_dos16.c` | 52 | 4 | 21/21 | 6/6 | — |
| `OVL_03B4_012F` | `src/recovered/overlay_u3b4_case_maps.c` | `src/recovered/overlay_u3b4_handler_012f_dos16.c` | 62 | 5 | 25/25 | 8/8 | — |
| `OVL_03B6_0000` | `src/recovered/overlay_u3b6_window_0000_cpu.c` | `src/recovered/overlay_u3b6_handler_0000_dos16.c` | 518 | 9 | 211/211 | 42/42 | — |
| `OVL_03B9_048F` | `src/recovered/overlay_u3b9_bitmap_set_release_048f_cpu.c` | `src/recovered/overlay_u3b9_handler_048f_dos16.c` | 105 | 5 | 41/41 | 4/4 | — |
| `OVL_03B9_05D9` | `src/recovered/overlay_u3b9_entry6_05d9_cpu.c` | `src/recovered/overlay_u3b9_handler_05d9_dos16.c` | 190 | 12 | 80/80 | 12/12 | — |
| `OVL_03C6_03A0` | `src/recovered/overlay_u3c6_rebuild_03a0.c` | `src/recovered/overlay_u3c6_handler_03a0_dos16.c` | 286 | 4 | 122/122 | 10/10 | — |
| `OVL_03C6_071A` | `src/recovered/overlay_u3c6_step_071a.c` | `src/recovered/overlay_u3c6_handler_071a_dos16.c` | 186 | 9 | 79/79 | 12/12 | — |
| `OVL_03C6_0CB9` | `src/recovered/overlay_u3c6_0cb9_cpu.c` | `src/recovered/overlay_u3c6_handler_0cb9_dos16.c` | 344 | 7 | 139/139 | 18/18 | — |
| `OVL_03C6_10A7` | `src/recovered/overlay_u3c6_caller_10a7_cpu.c` | `src/recovered/overlay_u3c6_handler_10a7_dos16.c` | 497 | 15 | 191/191 | 34/34 | — |
| `OVL_03CE_014E` | `src/recovered/overlay_u3ce_bitmap_pair_release_014e_cpu.c` | `src/recovered/overlay_u3ce_handler_014e_dos16.c` | 98 | 6 | 40/40 | 4/4 | — |
| `OVL_03CE_04FC` | `src/recovered/overlay_u3ce_sprite_04fc_cpu.c` | `src/recovered/overlay_u3ce_handler_04fc_dos16.c` | 324 | 11 | 130/130 | 6/6 | — |
| `RES_00BA_1693` | `src/recovered/resident_00ba_display_1693_cpu.c` | `src/recovered/resident_00ba_1693_dos16.c` | 89 | 6 | 44/44 | 0/0 | — |
| `RES_00BA_2228` | `src/recovered/resident_00ba_damage_2228_cpu.c` | `src/recovered/resident_00ba_2228_dos16.c` | 254 | 7 | 80/80 | 17/18 | `+22A7` taken |
| `RES_00BA_2433` | `src/recovered/resident_00ba_target_filter_2433_cpu.c` | `src/recovered/resident_00ba_2433_dos16.c` | 296 | 10 | 114/114 | 11/12 | `+2491` taken |
| `RES_00BA_26C2` | `src/recovered/resident_00ba_class_value_26c2_cpu.c` | `src/recovered/resident_00ba_26c2_dos16.c` | 103 | 6 | 38/38 | 10/10 | — |
| `RES_0464_0111` | `src/recovered/overlay_u40c_symbols_003b_cpu.c` | `src/recovered/resident_0464_0111_dos16.c` | 404 | 17 | 154/154 | 4/4 | — |
| `RES_0464_248E` | `src/recovered/overlay_u40c_symbols_003b_cpu.c` | `src/recovered/resident_0464_248e_dos16.c` | 263 | 11 | 95/95 | 6/6 | — |
| `RES_0464_2595` | `src/recovered/resident_0464_bitmap_release_2595_cpu.c` | `src/recovered/resident_0464_2595_dos16.c` | 157 | 8 | 52/52 | 6/6 | — |
| `RES_0709_09E3` | `src/recovered/resident_0709_line_editor_09e3_cpu.c` | `src/recovered/resident_0709_09e3_dos16.c` | 387 | 26 | 165/165 | 18/18 | — |
| `RES_0709_0BF5` | `src/recovered/resident_0709_msgbox_0bf5_cpu.c` | `src/recovered/resident_0709_0bf5_dos16.c` | 74 | 6 | 38/38 | 0/0 | — |
| `RES_0709_0D68` | `src/recovered/resident_0709_timed_message_0d68_cpu.c` | `src/recovered/resident_0709_0d68_dos16.c` | 86 | 6 | 48/48 | 0/0 | — |
| `RES_0709_0DD3` | `src/recovered/resident_0709_clear_0dd3_cpu.c` | `src/recovered/resident_0709_0dd3_dos16.c` | 431 | 14 | 190/190 | 14/14 | — |
| `RES_0802_02EB` | `src/recovered/resident_0802_02eb_cpu.c` | `src/recovered/resident_0802_02eb_dos16.c` | 107 | 8 | 43/43 | 4/4 | — |
| `RES_0802_0716` | `src/recovered/resident_0802_0716_cpu.c` | `src/recovered/resident_0802_0716_dos16.c` | 564 | 37 | 242/242 | 14/14 | — |
| `RES_0802_094A` | `src/recovered/overlay_u25_store_word_0c77.c` | `src/recovered/resident_0802_094a_dos16.c` | 19 | 2 | 8/8 | 0/0 | — |
| `RES_0802_095D` | `src/recovered/resident_0802_selector_restore_095d_cpu.c` | `src/recovered/resident_0802_095d_dos16.c` | 11 | 2 | 6/6 | 0/0 | — |
| `RES_0899_0000` | `src/recovered/resident_0899_quit_0000_cpu.c` | `src/recovered/resident_0899_0000_dos16.c` | 51 | 4 | 19/19 | 0/0 | — |
| `RES_0899_0059` | `src/recovered/resident_0899_readkey_0059_cpu.c` | `src/recovered/resident_0899_0059_dos16.c` | 171 | 17 | 61/61 | 18/18 | — |

- Normal original-byte parity: 67 rows, 797 cases; 5516/5516 instruction starts; all 286 distinct outside-call sites have a refusal case (289 stored cases set `stop`, including repeats).
- At the batch 1 merge, the #2429 rule counted 47 readable, 20 borderline, 0 machine in this batch. The repository total rose from 357/771 to 404/771.
- Access order: all 67 rows and 797 stored cases matched the original ordered data-read addresses and operand widths. The scratch harness decodes memory operands at executed Unicorn instructions using live registers, cross-checks decoded writes with a Unicorn write hook, and traces the C RAM helpers and direct-memory paths. It excludes instruction fetch, synthetic immediate/fixup reads, and fixture and stub accesses. No rows were skipped; this is not a claim about unstored edge cases or callees. The access-order harness is not in the repository, so that comparison cannot be repeated from the PR alone.
- `RES_0899_0104` is excluded: the normal skipped-block gate did not pass. `RES_08AE_160B` is deferred: the new body did not model an unexpected indirect-jump target, and the readability classifier did not count it. Existing C and evidence for both are unchanged.
- Astra: eight sets reduced from 7426 to 247 cases before replay, retaining instruction coverage, observed branch directions, call refusals, and recorded edge values. A stored-case cap of 150 was applied per row. The full trial corpora are not included.
- Borderline after [batch 1b](READABLE_BATCH_1B.md): none. All 67 are now readable.
- Existing synthetic C smoke fixture: 65 added rows. Checker only (the zero-RAM/fixed-call smoke fixture does not cover this ABI or path): `OVL_0025_0341`, `RES_0709_09E3`.
