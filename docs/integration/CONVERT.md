# Converting the credited routines that block trees: ranked list and recipe

**Generated** by `tools/integration/convert_list.py --write`; the recipe is `tools/integration/convert_recipe.md`. Do not edit by hand. Context: [CALLS.md](CALLS.md), [TREES.md](TREES.md), [NEXT_CALLEES.md](NEXT_CALLEES.md).

77 credited routines have no shared-machine form (DOS16 handler or pr_vm body) and are called by one that has. Today 47 credited trees are complete (with the runtime bodies available). A tree needs every routine it reaches to have a form, so one conversion rarely completes a tree alone: look at the two number columns together.

- **Trees alone**: other trees that become complete if only this routine were converted. Assumes its own calls are complete.
- **Greedy**: the order that adds the most complete trees at each step, and the credited trees with a form complete after that step (counting the converted routines themselves).
- **Callers**: routines that already have a form and call it directly.

| Rank | Routine | Address | Size | Trees alone | Callers | Greedy step (trees after) | Model today | Evidence | Own calls |
| ---: | --- | --- | ---: | ---: | ---: | ---: | --- | --- | --- |
| 1 | `OVL_03CE_04FC` | unit 03CEh +04FCh | 324 | 1 | 4 | 1 (48) | `src/recovered/overlay_u3ce_sprite_04fc_cpu.c` (private register struct `pr_u3ce_04fc_cpu`) | `ovl03ce_04fc_cpu_audit.py` | 7 (rtl 3, ovl 0, res 4, near 0) |
| 2 | `OVL_009E_0E52` | unit 009Eh +0E52h | 180 | 0 | 17 | 2 (48) | `src/recovered/overlay_u9e_list_append_0e52_cpu.c` (private register struct `pr_u9e_0e52_cpu`) | `tools/overlay/u9e_list_append_0e52_cpu_audit.py`; `test_overlay_u5e_half_0e52.c`, `test_overlay_u9e_list_append_0e52_cpu.c` | 1 (rtl 1, ovl 0, res 0, near 0) |
| 3 | `OVL_0025_0000` | unit 0025h +0000h | 310 | 0 | 12 | 3 (48) | `src/recovered/overlay_u25_loader_0000.c` (private register struct `pr_u25_0000_cpu`) | `tools/overlay/u25_loader_0000_audit.py`; `check_overlay_u3b0_entry1_0000.py`, `check_overlay_u3c2_sign_entry1_0000.py`, `check_overlay_u3c6_table_pair_0000.py` | 3 (rtl 0, ovl 0, res 0, near 3) |
| 4 | `OVL_0025_0136` | unit 0025h +0136h | 128 | 0 | 9 | 6 (48) | `src/recovered/overlay_u25_entry1_0136.c` (private register struct `pr_u25_0136_cpu`)<br>`src/recovered/overlay_u25_slot_value_0136.c` (private register struct `pr_u25_slot_value_cpu`) | `u25_slot_value_0136_audit.py`; `check_overlay_u25_entry1_0136_source.py`, `test_overlay_u25_entry1_0136.c`, `test_overlay_u25_slot_value_0136.c` | 2 (rtl 0, ovl 0, res 0, near 2) |
| 5 | `OVL_009E_0E2E` | unit 009Eh +0E2Eh | 36 | 0 | 9 | 5 (48) | `src/recovered/overlay_u9e_entry9_roll_latch_0e2e.c` (private register struct `pr_u9e_0e2e_cpu`) | `tests/recovered/check_overlay_u9e_entry9_roll_latch_0e2e.py`; `check_overlay_u9e_entry9_roll_latch_0e2e.py`, `native_overlay_u9e_entry9_roll_latch_0e2e.py`, `test_overlay_u9e_entry9_roll_latch_0e2e.c` | 1 (rtl 0, ovl 0, res 0, near 1) |
| 6 | `RES_00BA_26C2` | RES_00BA_26C2 | 104 | 0 | 9 | 4 (48) | `src/recovered/resident_00ba_class_value_26c2_cpu.c` (private register struct `pr_res_26c2_cpu`) | `tools/overlay/res26c2_u86_0729_audit.py`; `test_res26c2_u86_0729.c` | not in ledger |
| 7 | `OVL_0038_001F` | unit 0038h +001Fh | 57 | 0 | 8 | 9 (48) | `src/recovered/overlay_u38_gated_append_001f_cpu.c` (private register struct `pr_u38_001f_cpu`) | `u38_gated_append_001f_audit.py`; `test_overlay_u38_gated_append_001f_cpu.c`, `test_resident_time_caller_composed_08ae_001f.c`, `test_resident_time_caller_prefix_08ae_001f.c` | 1 (rtl 0, ovl 1, res 0, near 0) |
| 8 | `RES_00BA_1693` | RES_00BA_1693 | 89 | 0 | 8 | 8 (48) | `src/recovered/resident_00ba_display_1693_cpu.c` (private register struct `pr_r00ba_1693_cpu`) | `res00ba_display_1693_cpu_audit.py`; `test_resident_00ba_display_1693_cpu.c` | not in ledger |
| 9 | `RES_00BA_2637` | RES_00BA_2637 | 79 | 0 | 8 | 7 (48) | `src/recovered/resident_00ba_target_reset_2637_cpu.c` (private register struct `pr_res_2637_cpu`) | `res00ba_rec_models_audit.py` | not in ledger |
| 10 | `RES_00BA_23B7` | RES_00BA_23B7 | 36 | 0 | 5 | 11 (48) | `src/recovered/resident_00ba_zero_test_23b7_cpu.c` (private register struct `pr_res_23b7_cpu`) | `res00ba_rec_models_audit.py;res00ba_zero_test_23b7_cpu_audit.py`; `test_resident_00ba_zero_test_23b7_cpu.c` | not in ledger |
| 11 | `RES_0709_0768` | RES_0709_0768 | 635 | 0 | 5 | 10 (48) | `src/recovered/resident_0709_printer_0768_cpu.c` (typed C, no register state) | `res0709_printer_0768_cpu_audit.py`; `check_resident_0709_0768_copy_gate.py`, `test_res0768_pure_callees_cpu.c`, `test_resident_0709_printer_0768_cpu.c` | not in ledger |
| 12 | `OVL_0025_06AF` | unit 0025h +06AFh | 36 | 0 | 4 | 18 (49) | `src/recovered/ecl_helpers.c` (typed C, no register state) (named by its evidence document, not by the file name) | `ecl_helpers_original_audit.py` | none |
| 13 | `OVL_009E_115C` | unit 009Eh +115Ch | 299 | 0 | 4 | 17 (49) | `src/recovered/overlay_u9e_character_pair_115c_cpu.c` (private register struct `pr_u9e_10e4_cpu` + budget) | `u9e_character_pair_115c_audit.py`; `test_overlay_u9e_character_pair_115c_cpu.c` | 5 (rtl 0, ovl 0, res 1, near 4) |
| 14 | `RES_0464_2595` | RES_0464_2595 | 157 | 0 | 4 | 16 (49) | `src/recovered/resident_0464_bitmap_release_2595_cpu.c` (private register struct `pr_r0464_2595_cpu`) | `res0464_bitmap_release_2595_audit.py`; `test_resident_0464_bitmap_release_2595_cpu.c` | not in ledger |
| 15 | `RES_0709_0DD3` | RES_0709_0DD3 | 431 | 0 | 4 | 15 (49) | `src/recovered/resident_0709_clear_0dd3_cpu.c` (private register struct `pr_r0709_clear_cpu`) | `res0709_clear_0dd3_cpu_audit.py`; `test_resident_0709_clear_0dd3_cpu.c` | not in ledger |
| 16 | `RES_0899_0000` | RES_0899_0000 | 89 | 0 | 4 | 14 (49) | `src/recovered/resident_0899_quit_0000_cpu.c` (private register struct `pr_r0899_cpu`) | `res0899_quit_0000_cpu_audit.py`; `check_overlay_u3b0_entry1_0000.py`, `check_overlay_u3c2_sign_entry1_0000.py`, `check_overlay_u3c6_table_pair_0000.py` | not in ledger |
| 17 | `RES_0899_0059` | RES_0899_0059 | 171 | 0 | 4 | 12 (48) | `src/recovered/resident_0899_readkey_0059_cpu.c` (private register struct `pr_r0899_cpu`) | `res0899_readkey_0059_cpu_audit.py`; `test_resident_0899_readkey_0059_cpu.c` | not in ledger |
| 18 | `OVL_0025_0C77` | unit 0025h +0C77h | 405 | 0 | 3 | 26 (49) | `src/recovered/overlay_u25_store_word_0c77.c` (private register struct `pr_u25_store_word_cpu`)<br>`src/recovered/overlay_u25_store_word_0c77_cpu.c` (private register struct `pr_u25_0c77_cpu`) | `ovl0025_0c77_cpu_audit.py`; `test_overlay_u25_store_word_0c77.c` | 2 (rtl 0, ovl 0, res 0, near 2) |
| 19 | `OVL_007D_05F0` | unit 007Dh +05F0h | 232 | 0 | 3 | 25 (49) | `src/recovered/overlay_u7d_entry_05f0_cpu.c` (private register struct `pr_u7d_05f0_cpu`) | `u7d_entry_05f0_cpu_audit.py`; `test_overlay_u3c2_stack_load_05f0_fixture.c`, `test_overlay_u7d_entry_05f0_cpu.c`, `test_u3c2_stack_load_05f0_static_audit.py` | 8 (rtl 2, ovl 0, res 4, near 2) |
| 20 | `OVL_0086_07D6` | unit 0086h +07D6h | 237 | 0 | 3 | 24 (49) | `src/recovered/overlay_u86_roll_value_07d6.c` (private register struct `pr_u86_07d6_cpu`) | `u86_roll_value_07d6_audit.py`; `test_overlay_u86_roll_value_07d6.c` | 6 (rtl 0, ovl 5, res 1, near 0) |
| 21 | `OVL_03B0_06FB` | unit 03B0h +06FBh | 22 | 0 | 3 | 23 (49) | `src/recovered/overlay_u3b0_row_clear_06fb_cpu.c` (private register struct `pr_u3b0_06fb_cpu`) | `u3b0_row_clear_06fb_cpu_audit.py`; `test_overlay_u25_06d3_06fb_cpu.c`, `test_u3b0_row_clear_06fb_cpu.c` | 1 (rtl 0, ovl 0, res 1, near 0) |
| 22 | `OVL_03BD_057A` | unit 03BDh +057Ah | 121 | 0 | 3 | 22 (49) | `src/recovered/overlay_u3bd_cell_057a_cpu.c` (private register struct `pr_u3bd_057a_cpu`) | `ovl_03bd_057a_cpu_audit.py`; `test_overlay_u3bd_cell_057a_cpu.c` | 1 (rtl 0, ovl 0, res 0, near 1) |
| 23 | `OVL_03C6_071A` | unit 03C6h +071Ah | 186 | 0 | 3 | 21 (49) | `src/recovered/overlay_u3c6_step_071a.c` (private register struct `pr_u3c6_071a_cpu` + budget) | `u3c6_step_071a_audit.py`; `test_overlay_u3c6_step_071a.c` | 3 (rtl 0, ovl 0, res 0, near 3) |
| 24 | `RES_00BA_23DB` | RES_00BA_23DB | 88 | 0 | 3 | 20 (49) | `src/recovered/resident_00ba_party_count_23db_cpu.c` (private register struct `pr_res_23db_cpu` + budget) | `res00ba_party_count_23db_cpu_audit.py;res00ba_rec_models_audit.py`; `test_resident_00ba_party_count_23db_cpu.c` | not in ledger |
| 25 | `RES_0802_02EB` | RES_0802_02EB | 107 | 0 | 3 | 13 (49) | `src/recovered/resident_0802_02eb_cpu.c` (typed C, no register state) | `res0802_02eb_cpu_audit.py`; `test_resident_0802_02eb_cpu.c`, `test_resident_dax_selector_02eb.c` | not in ledger |
| 26 | `RES_0899_0104` | RES_0899_0104 | 30 | 0 | 3 | 19 (49) | `src/recovered/resident_0899_idle_0104_cpu.c` (private register struct `pr_r0899_idle_cpu`) | `tools/overlay/res0768_pure_callees_cpu_audit.py` | not in ledger |
| 27 | `OVL_0025_0482` | unit 0025h +0482h | 143 | 0 | 2 | 39 (51) | `src/recovered/overlay_u25_step_probe_0482.c` (private register struct `pr_u25_0482_cpu`) | `tools/overlay/u25_step_probe_0482_composed_audit.py`; `check_overlay_u25_step_probe_0482.py`, `test_overlay_u25_step_probe_0482.c`, `test_overlay_u6f_0482_picture_build.c` | 1 (rtl 0, ovl 1, res 0, near 0) |
| 28 | `OVL_0038_0000` | unit 0038h +0000h | 31 | 0 | 2 | 38 (51) | `src/recovered/overlay_u38_helper_cluster_cpu.c` (private register struct `pr_u38c_cpu`) (named by its evidence document, not by the file name) | `tools/overlay/u38_helper_cluster_audit.py`; `check_overlay_u3b0_entry1_0000.py`, `check_overlay_u3c2_sign_entry1_0000.py`, `check_overlay_u3c6_table_pair_0000.py` | none |
| 29 | `OVL_005E_2879` | unit 005Eh +2879h | 143 | 0 | 2 | 37 (51) | `src/recovered/overlay_u5e_party_value_2879.c` (private register struct `pr_u5e_2879_cpu`) | `tools/overlay/u5e_party_value_2879_audit.py`; `test_overlay_u5e_party_value_2879.c` | none |
| 30 | `OVL_006C_3291` | unit 006Ch +3291h | 326 | 0 | 2 | 36 (51) | `src/recovered/overlay_u6c_record_unlink_3291_cpu.c` (private register struct `pr_u6c_3291_cpu`) | `u6c_record_unlink_3291_audit.py`; `test_overlay_u6c_record_unlink_3291_cpu.c` | 4 (rtl 0, ovl 2, res 0, near 2) |
| 31 | `OVL_0086_323D` | unit 0086h +323Dh | 77 | 0 | 2 | 35 (51) | `src/recovered/overlay_u86_record_predicate_323d.c` (private register struct `pr_u86_323d_cpu`) | `u86_record_predicate_323d_audit.py`; `test_overlay_u86_record_predicate_323d.c` | none |
| 32 | `OVL_03B9_05D9` | unit 03B9h +05D9h | 190 | 0 | 2 | 34 (51) | `src/recovered/overlay_u3b9_entry6_05d9_cpu.c` (private register struct `pr_u3b9_05d9_cpu`) | `ovl03b9_05d9_cpu_audit.py` | 8 (rtl 5, ovl 0, res 3, near 0) |
| 33 | `OVL_03C6_10A7` | unit 03C6h +10A7h | 497 | 0 | 2 | 33 (51) | `src/recovered/overlay_u3c6_caller_10a7_cpu.c` (private register struct `pr_u3c6_10a7_cpu`) | `u3c6_caller_10a7_cpu_audit.py`; `test_overlay_u3c6_caller_10a7_cpu.c` | 4 (rtl 1, ovl 0, res 0, near 3) |
| 34 | `RES_00BA_1509` | RES_00BA_1509 | 238 | 0 | 2 | 32 (51) | `src/recovered/resident_00ba_sidecar_remove_1509_cpu.c` (private register struct `pr_res_1509_cpu` + budget) | `res00ba_rec_models_audit.py;res00ba_sidecar_remove_1509_cpu_audit.py`; `test_resident_00ba_sidecar_remove_1509_cpu.c` | not in ledger |
| 35 | `RES_00BA_2433` | RES_00BA_2433 | 296 | 0 | 2 | 31 (51) | `src/recovered/resident_00ba_target_filter_2433_cpu.c` (typed C, no register state) | `res00ba_target_filter_2433_cpu_audit.py` | not in ledger |
| 36 | `RES_0464_248E` | RES_0464_248E | 263 | 0 | 2 | 29 (49) | no file found by name or in the evidence document | `res0464_ctor_248e_cpu_audit.py` | not in ledger |
| 37 | `RES_0709_0BF5` | RES_0709_0BF5 | 74 | 0 | 2 | 28 (49) | `src/recovered/resident_0709_msgbox_0bf5_cpu.c` (typed C, no register state) | `res0709_msgbox_0bf5_cpu_audit.py`; `test_resident_0709_msgbox_0bf5_cpu.c` | not in ledger |
| 38 | `RES_0802_095D` | RES_0802_095D | 11 | 0 | 2 | 27 (49) | `src/recovered/resident_0802_selector_restore_095d_cpu.c` (private register struct `pr_system_leaf_cpu`) | `res0802_selector_restore_095d_cpu_audit.py` | not in ledger |
| 39 | `OVL_0020_11AC` | unit 0020h +11ACh | 316 | 0 | 1 | 77 (52) | `src/recovered/overlay_u20_list_walk_11ac_cpu.c` (private register struct `pr_u20_11ac_cpu`) | `u20_list_walk_11ac_cpu_audit.py` | 2 (rtl 1, ovl 1, res 0, near 0) |
| 40 | `OVL_0025_01B6` | unit 0025h +01B6h | 395 | 0 | 1 | 76 (52) | `src/recovered/overlay_u25_init_01b6.c` (private register struct `pr_u25_01b6_cpu`) | `u25_init_01b6_audit.py`; `test_overlay_u25_init_01b6.c` | 12 (rtl 2, ovl 0, res 0, near 10) |
| 41 | `OVL_0025_0341` | unit 0025h +0341h | 208 | 0 | 1 | 75 (52) | `src/recovered/overlay_u25_entry4_0341_cpu.c` (private register struct `pr_u25_0341_cpu`) | `ovl_0025_0341_cpu_audit.py`; `test_overlay_u25_entry4_0341_cpu.c` | 12 (rtl 8, ovl 2, res 2, near 0) |
| 42 | `OVL_0025_0F53` | unit 0025h +0F53h | 512 | 0 | 1 | 44 (52) | `src/recovered/overlay_u25_store_string_0f53.c` (private register struct `pr_u25_0f53_cpu`) | `u25_store_string_0f53_composed_audit.py`; `check_overlay_u25_store_string_0f53.py`, `test_overlay_u25_store_string_0f53.c`, `test_overlay_u25_store_string_0f53_composed.c` | 3 (rtl 2, ovl 0, res 0, near 1) |
| 43 | `OVL_0033_0810` | unit 0033h +0810h | 148 | 0 | 1 | 74 (52) | `src/recovered/overlay_u33_neighbourhood_0810.c` (private register struct `pr_u33_0810_cpu`) | `u33_neighbourhood_0810_audit.py`; `test_overlay_u33_neighbourhood_0810.c` | 8 (rtl 0, ovl 0, res 0, near 8) |
| 44 | `OVL_0033_11B4` | unit 0033h +11B4h | 144 | 0 | 1 | 73 (52) | `src/recovered/overlay_u33_grid_driver_11b4.c` (private register struct `pr_u33_11b4_cpu`) | `u33_grid_driver_11b4_audit.py`; `test_overlay_u33_grid_driver_11b4.c` | 5 (rtl 1, ovl 0, res 0, near 4) |
| 45 | `OVL_0033_12E1` | unit 0033h +12E1h | 290 | 0 | 1 | 72 (52) | `src/recovered/overlay_u33_party_attach_12e1_cpu.c` (private register struct `pr_u33_12e1_cpu` + budget) | `u33_party_attach_12e1_audit.py`; `test_overlay_u33_party_attach_12e1_cpu.c` | 3 (rtl 2, ovl 0, res 1, near 0) |
| 46 | `OVL_0038_101D` | unit 0038h +101Dh | 105 | 0 | 1 | 71 (52) | `src/recovered/overlay_u38_target_select_101d.c` (private register struct `pr_u38_101d_cpu`) | `u38_target_selector_cpu_audit.py`; `check_overlay_u38_target_select_101d.py`, `native_overlay_u38_target_select_101d.py`, `test_overlay_u38_target_select_101d.c` | 1 (rtl 0, ovl 0, res 1, near 0) |
| 47 | `OVL_005E_0E52` | unit 005Eh +0E52h | 48 | 0 | 1 | 70 (52) | `src/recovered/overlay_u5e_half_0e52.c` (private register struct `pr_u5e_0e52_cpu`) | `tools/overlay/u5e_half_0e52_audit.py`; `test_overlay_u5e_half_0e52.c`, `test_overlay_u9e_list_append_0e52_cpu.c` | none |
| 48 | `OVL_005E_1351` | unit 005Eh +1351h | 181 | 0 | 1 | 69 (52) | `src/recovered/overlay_u5e_slot_minimum_1351_cpu.c` (private register struct `pr_u5e_1351_cpu`) | `ovl005e_1351_cpu_audit.py` | 1 (rtl 0, ovl 0, res 1, near 0) |
| 49 | `OVL_005E_17F6` | unit 005Eh +17F6h | 142 | 0 | 1 | 68 (52) | `src/recovered/overlay_u5e_direction_gate_17f6.c` (private register struct `pr_u5e_263d_cpu`) | `u5e_direction_gate_17f6_audit.py`; `test_overlay_u5e_direction_gate_17f6.c` | 1 (rtl 0, ovl 0, res 0, near 1) |
| 50 | `OVL_006A_0214` | unit 006Ah +0214h | 72 | 0 | 1 | 67 (52) | `src/recovered/overlay_u6a_record_walk_0214.c` (private register struct `pr_u6a_0214_cpu`) | `u6a_record_walk_0214_audit.py`; `test_overlay_u6a_record_walk_0214.c` | 2 (rtl 0, ovl 0, res 0, near 2) |
| 51 | `OVL_006F_032F` | unit 006Fh +032Fh | 339 | 0 | 1 | 66 (52) | `src/recovered/overlay_u6f_032f_picture_merge.c` (typed C, no register state)<br>`src/recovered/overlay_u6f_vector_merge_032f.c` (private register struct `pr_u6f_032f_cpu`) | `tools/overlay/u6f_vector_merge_032f_audit.py;tools/overlay/u6f_vector_merge_032f_native.py`; `test_overlay_u6f_032f_picture_merge.c`, `test_overlay_u6f_vector_merge_032f.c` | none |
| 52 | `OVL_006F_0EC4` | unit 006Fh +0EC4h | 926 | 0 | 1 | 65 (52) | `src/recovered/overlay_u6f_entry6_0ec4.c` (typed C, no register state)<br>`src/recovered/overlay_u6f_entry6_0ec4_cpu.c` (private register struct `pr_u6f_0ec4_cpu`) | `ovl_006f_0ec4_cpu_audit.py`; `test_overlay_u6f_entry6_0ec4.c`, `test_overlay_u6f_entry6_0ec4_cpu.c` | 32 (rtl 24, ovl 2, res 6, near 0) |
| 53 | `OVL_006F_1446` | unit 006Fh +1446h | 444 | 0 | 1 | 64 (52) | `src/recovered/overlay_u6f_party_insert_1446.c` (typed C, no register state)<br>`src/recovered/overlay_u6f_party_insert_1446_cpu.c` (private register struct `pr_u6f_insert_cpu`)<br>`src/recovered/overlay_u6f_party_insert_1446_dos.c` (typed C, no register state) | `u6f_party_insert_1446_cpu_audit.py`; `test_overlay_u6f_party_insert_1446.c`, `test_overlay_u6f_party_insert_1446_cpu.c`, `test_overlay_u6f_party_insert_1446_dos.c` | 3 (rtl 2, ovl 1, res 0, near 0) |
| 54 | `OVL_0077_27DF` | unit 0077h +27DFh | 223 | 0 | 1 | 63 (52) | `src/recovered/overlay_u77_active_select_27df.c` (private register struct `pr_u77_27df_cpu`) | `tests/recovered/check_overlay_u77_active_select_27df.py;tools/overlay/u77_active_select_27df_native.py`; `check_overlay_u77_active_select_27df.py`, `test_overlay_u77_active_select_27df.c` | none |
| 55 | `OVL_007D_047A` | unit 007Dh +047Ah | 233 | 0 | 1 | 62 (52) | `src/recovered/overlay_u7d_update_047a_cpu.c` (private register struct `pr_u7d_047a_cpu`) | `u7d_update_047a_cpu_audit.py`; `test_overlay_u7d_update_047a_cpu.c` | 2 (rtl 1, ovl 0, res 0, near 1) |
| 56 | `OVL_0086_059C` | unit 0086h +059Ch | 397 | 0 | 1 | 61 (52) | `src/recovered/overlay_u86_list_build_059c_cpu.c` (private register struct `pr_u86_059c_cpu`) | `u86_list_build_059c_audit.py`; `test_overlay_u86_list_build_059c_cpu.c` | 7 (rtl 0, ovl 0, res 0, near 7) |
| 57 | `OVL_009E_110D` | unit 009Eh +110Dh | 79 | 0 | 1 | 60 (52) | `src/recovered/overlay_u9e_entry17_110d.c` (private register struct `pr_u9e_110d_cpu`) | `tests/recovered/check_overlay_u9e_entry17_110d.py;tools/overlay/u9e_entry17_110d_native.py`; `check_overlay_u9e_entry17_110d.py`, `test_overlay_u9e_entry17_110d.c` | none |
| 58 | `OVL_03B0_11F3` | unit 03B0h +11F3h | 82 | 0 | 1 | 59 (52) | `src/recovered/overlay_u3b0_dispose_11f3_cpu.c` (private register struct `pr_u3b0_11f3_cpu`) | `u3b0_dispose_11f3_cpu_audit.py`; `test_overlay_u3b0_dispose_11f3_cpu.c` | 1 (rtl 1, ovl 0, res 0, near 0) |
| 59 | `OVL_03B4_00C7` | unit 03B4h +00C7h | 52 | 0 | 1 | 58 (52) | `src/recovered/overlay_u3b4_case_maps.c` (private register struct `pr_u3b4_case_cpu`) (named by its evidence document, not by the file name) | `tools/overlay/u3b4_case_maps_audit.py` | none |
| 60 | `OVL_03B4_00FB` | unit 03B4h +00FBh | 52 | 0 | 1 | 57 (52) | `src/recovered/overlay_u3b4_case_maps.c` (private register struct `pr_u3b4_case_cpu`) (named by its evidence document, not by the file name) | `tools/overlay/u3b4_case_maps_audit.py` | none |
| 61 | `OVL_03B4_012F` | unit 03B4h +012Fh | 62 | 0 | 1 | 56 (52) | `src/recovered/overlay_u3b4_case_maps.c` (private register struct `pr_u3b4_case_cpu`) (named by its evidence document, not by the file name) | `tools/overlay/u3b4_case_maps_audit.py` | none |
| 62 | `OVL_03B6_0000` | unit 03B6h +0000h | 519 | 0 | 1 | 55 (52) | `src/recovered/overlay_u3b6_window_0000_cpu.c` (private register struct `pr_ovl03b6_0000_regs`) | `ovl03b6_0000_cpu_audit.py`; `check_overlay_u3b0_entry1_0000.py`, `check_overlay_u3c2_sign_entry1_0000.py`, `check_overlay_u3c6_table_pair_0000.py` | 1 (rtl 0, ovl 1, res 0, near 0) |
| 63 | `OVL_03B9_048F` | unit 03B9h +048Fh | 105 | 0 | 1 | 54 (52) | `src/recovered/overlay_u3b9_bitmap_set_release_048f_cpu.c` (private register struct `pr_u3b9_048f_cpu`) | `u3b9_bitmap_set_release_048f_audit.py`; `test_overlay_u3b9_bitmap_set_release_048f_cpu.c` | 2 (rtl 1, ovl 0, res 1, near 0) |
| 64 | `OVL_03BD_0155` | unit 03BDh +0155h | 31 | 0 | 1 | 53 (52) | `src/recovered/overlay_u3bd_entry1_0155_cpu.c` (private register struct `pr_u3bd_0155_cpu` + budget) | `ovl_03bd_0155_cpu_audit.py`; `test_overlay_u3bd_entry1_0155_cpu.c` | none |
| 65 | `OVL_03BD_047B` | unit 03BDh +047Bh | 255 | 0 | 1 | 52 (52) | `src/recovered/overlay_u3bd_nibble.c` (typed C, no register state) (named by its evidence document, not by the file name) | `u33_cell_lookup_012b_audit.py` | 1 (rtl 0, ovl 0, res 0, near 1) |
| 66 | `OVL_03C6_03A0` | unit 03C6h +03A0h | 286 | 0 | 1 | 51 (52) | `src/recovered/overlay_u3c6_rebuild_03a0.c` (private register struct `pr_u3c6_03a0_cpu`) | `u3c6_rebuild_03a0_audit.py`; `test_overlay_u3c6_rebuild_03a0.c` | 2 (rtl 1, ovl 0, res 0, near 1) |
| 67 | `OVL_03C6_0CB9` | unit 03C6h +0CB9h | 344 | 0 | 1 | 50 (52) | `src/recovered/overlay_u3c6_0cb9_cpu.c` (private register struct `pr_u3c6_0cb9_cpu`) | `u3c6_scan_0cb9_audit.py`; `test_overlay_u3c6_0cb9_cpu.c` | 3 (rtl 0, ovl 0, res 0, near 3) |
| 68 | `OVL_03CE_014E` | unit 03CEh +014Eh | 98 | 0 | 1 | 49 (52) | `src/recovered/overlay_u3ce_bitmap_pair_release_014e_cpu.c` (private register struct `pr_u3ce_014e_cpu`) | `u3ce_bitmap_pair_release_014e_audit.py`; `test_overlay_u3ce_bitmap_pair_release_014e_cpu.c` | 2 (rtl 0, ovl 0, res 2, near 0) |
| 69 | `RES_00BA_15F7` | RES_00BA_15F7 | 156 | 0 | 1 | 48 (52) | no file found by name or in the evidence document | `res00ba_rec_models_audit.py` | not in ledger |
| 70 | `RES_00BA_2228` | RES_00BA_2228 | 290 | 0 | 1 | 47 (52) | `src/recovered/resident_00ba_damage_2228_cpu.c` (private register struct `pr_system_leaf_cpu`) | `res00ba_damage_2228_cpu_audit.py` | not in ledger |
| 71 | `RES_00BA_2E46` | RES_00BA_2E46 | 69 | 0 | 1 | 46 (52) | `src/recovered/resident_00ba_link_flags_2e46_cpu.c` (private register struct `pr_res_2e46_cpu`) | `res00ba_link_flags_2e46_cpu_audit.py;res00ba_rec_models_audit.py`; `test_resident_00ba_link_flags_2e46_cpu.c` | not in ledger |
| 72 | `RES_0464_0111` | RES_0464_0111 | 404 | 0 | 1 | 45 (52) | no file found by name or in the evidence document | `res0464_load_0111_cpu_audit.py`; `check_overlay_u1c_gosub_0111.py`, `test_overlay_u1c_gosub_0111.c`, `test_overlay_u1c_gosub_0111_cpu.c` | not in ledger |
| 73 | `RES_0464_15C7` | RES_0464_15C7 | 906 | 0 | 1 | 30 (51) | `src/recovered/resident_0464_mirror_15c7_cpu.c` (private register struct `pr_r0464_mirror_cpu`) | `res0464_mirror_15c7_cpu_audit.py` | not in ledger |
| 74 | `RES_0709_09E3` | RES_0709_09E3 | 387 | 0 | 1 | 43 (51) | `src/recovered/resident_0709_line_editor_09e3_cpu.c` (typed C, no register state) | `res0709_line_editor_09e3_cpu_audit.py` | not in ledger |
| 75 | `RES_0709_0D68` | RES_0709_0D68 | 86 | 0 | 1 | 42 (51) | `src/recovered/resident_0709_timed_message_0d68_cpu.c` (typed C, no register state) | `res0709_timed_message_0d68_cpu_audit.py` | not in ledger |
| 76 | `RES_0802_0716` | RES_0802_0716 | 564 | 0 | 1 | 41 (51) | `src/recovered/resident_0802_0716_composed_cpu.c` (typed C, no register state)<br>`src/recovered/resident_0802_0716_cpu.c` (typed C, no register state) | `res0802_0716_composed_audit.py;res0802_0716_cpu_audit.py`; `test_resident_0802_0716_cpu.c` | not in ledger |
| 77 | `RES_0802_094A` | RES_0802_094A | 19 | 0 | 1 | 40 (51) | `src/recovered/overlay_u25_store_word_0c77.c` (private register struct `pr_u25_store_word_cpu`) (named by its evidence document, not by the file name) | `res0802_selector_094a_cpu_audit.py` | not in ledger |

**What all 77 conversions are worth alone:** the complete credited trees that already had a form go from 47 to 52 (the converted routines themselves not counted). The rest of the 234 wait on the 76 uncredited routines in [NEXT_CALLEES.md](NEXT_CALLEES.md). With both done (and the own calls of all of them complete, an assumption) 211 of the 234 would be complete. Convert and decompile in step.

## Recipe: old model to DOS16 form

The credit of these routines rests on an older model (a private register struct, or typed C). The task is **not** decompilation: the
behaviour is known and verified. The task is to write the same behaviour on the shared machine (`src/recovered/dos16.h`: 1 MiB flat RAM,
`pr_dos16_cpu`, a call callback), so a dispatcher can run it with the routines around it. The old model is the specification **and** the
first comparison; the original bytes stay the final one.

**Finished example, `OVL_03BD_0155`** (31 bytes, a leaf with one caller; rank 64 of 77 in the table above; it is not in a Helium queue as far as the
repository shows, which I cannot see; the queues are not in the tree):

| Part | File |
| --- | --- |
| old model (verified against the original) | `src/recovered/overlay_u3bd_entry1_0155_cpu.c`, `docs/re/OVL_03BD_0155_CPU.md`, `tools/overlay/ovl_03bd_0155_cpu_audit.py` |
| new DOS16 form (written for this sample) | `src/integration/convert/overlay_u3bd_handler_0155_dos16.c`, 42 lines with comments, 14 statements in the body |
| comparison pair | `tests/integration/compare/pairs.c`, block `OVL_03BD_0155` |

It is under `src/integration/convert/`, not in `src/recovered`, because this work does not touch `src/recovered`. Adopting it moves the
file (step 7).

### Steps

1. **Read the three things that already exist**: the old model's C (every statement carries its address and mnemonic in a comment,
   for example `/* 0158 MOV AL,[BP+0C] */`), its evidence document `docs/re/<ID>_CPU.md` (disassembly listing, frame layout,
   which calls it makes and what they pass) and the audit script (what inputs were covered). The listing is the source for the new file.
2. **Write the handler** as `src/recovered/overlay_u<unit>_handler_<off>_dos16.c` (resident: `resident_<seg>_<off>_dos16.c`):
   - `#include "dos16.h"`; one `DOS16_CALL_FAR(seg, off)` per far call target and `DOS16_CALL_NEAR(off)` per `PUSH CS; CALL near`;
   - one `static bool body(machine *m, cpu *c)` that follows the listing instruction by instruction, keeping the address as a comment;
   - end with `DOS16_HANDLER(pr_ovl_<unit>_<off>, 0x<off>, body)` (resident: `pr_res_<seg>_<off>`).
3. **Translate with this table** (old model → DOS16 form):

   | Old model | DOS16 form |
   | --- | --- |
   | `STEP(); ...` and the `budget` | dropped: the DOS16 form has no budget |
   | `push(ram, c, v)` / `pop(ram, c)` | `push16(m, c, v)` / `pop16(m, c)` |
   | `rd8/rd16/wr8/wr16(ram, seg, off)` | `rd8/rd16/wr8/wr16(m, seg, off)` |
   | `mov_al(c, v)`, `(uint8_t)c->ax` | `set_al(c, v)`, `get_al(c)` (also `ah`, `cl`, `dl`) |
   | hand-written flag code | `add16 sub16 cmp16 and16 or16 xor16 inc16 dec16 shl16 shr16 ...` (they set the flags like the instruction) |
   | `ret_ip`/`ret_cs` read at entry and compared after RETF (status TRANSFER) | `retf(m, c, n)`; no check in the handler: the dispatcher checks every return |
   | the old call callback, with its own target type | `if (!call_<seg>_<off>(m, c, 0x<return ip>)) return false;` after pushing the arguments |
   | status ARGUMENT (IP, SP or RAM-size check) | the `DOS16_HANDLER` wrapper checks IP and RAM size; the SP range check is not reproduced |
   | `LIMIT`, `CALLEE_STOP` | none: a refused call returns false and the wrapper reports `PR_DOS16_CALL_ABORT` |

   Rules the existing handlers follow: after a call keep going only if it returned with the caller's BP (`call_*` does the check); read
   every operand from RAM again where the original does (stores can overlap the frame); the loaded segment word of a far call is
   read from the code image at `CS:(return IP - 2)`, so a handler with far calls needs the code image in RAM when it runs in the dispatcher.
4. **Compare with the old model**, on the same inputs. Add a block to `tests/integration/compare/pairs.c`: an entry builder (RAM,
   registers, return address; add directed layouts, such as DS = SS so a store lands on the frame), an old-side adapter (copy the 14 registers
   into the old struct, run, map the status), a new-side adapter, the callee table (outside targets and their RETF argument bytes) and
   one line in `cmp_all_pairs`. Then:
   ```
   cmake --build <build> --target poolrad_integration_compare_models -j1
   <build>/poolrad_integration_compare_models --pair <ID> --cases 500
   ```
   It compares all 14 registers, all of RAM, every outside call (order, target, registers and SP at the call), and says which side refused an
   input. **Pass: 0 differences.** Known interface differences are not differences: the old model refuses an SP outside `[2, FFF4]`
   (the input is then skipped and counted); `LIMIT` does not exist in the new form.
   **Control:** `compare_models --selftest` plants six errors in the new side's result; each must be found. A converted routine has
   not passed unless the selftest finds all of them too (it runs for the registered pairs in `ctest`).
5. **What the comparison proves and what not.** It shows that the new form behaves like the old model on thousands of seeded inputs
   including the directed ones. The old model is verified against the original, so a pass is strong evidence, not a proof: inputs are
   sampled, and any old-model gap carries over. Cases that matter are the ones the old audit named (for the sample: DS = SS aliasing).
6. **Verify against the original bytes** (needs the game files under `resources/`, which this repository does not hold):
   add `tests/recovered/dos16_cases/<ID>.json` (`id`, `source`, `symbol`, `unit` or `segment`, `start`, `end`, `sha256`, `calls` with
   `seg off far load args`, `fixups`, `cases`) and the ID to `CHECKER_ROWS` in `tests/recovered/check_dos16_handlers.py`; run
   `python3 tests/recovered/check_dos16_handlers.py <ID>`. Reuse the old audit's directed cases as `cases`.
7. **Adopt** (changes `src/recovered`; the lane that owns the routine does this): move the file; add `pr_dos16_handler pr_ovl_..;` to
   `include/poolrad/recovered/dos16_handlers.h`; add the source to `CMakeLists.txt`; a row `<file>,flat,no,no` to
   `docs/re/aperture_observability.csv`; a row in `tests/recovered/test_dos16_handlers.c` (ID, handler, entry, ..); the workflow file
   list in `.github/workflows/repository-hygiene.yml`; one line about the new form in `docs/re/<ID>_CPU.md`. Credit is unchanged: the
   routine is already credited; the new form is for the shared machine.
8. **Connect** (generated, no hand work): `python3 tools/integration/gen_entry_table.py` adds it to the dispatcher table;
   `python3 tools/integration/refresh.py` rebuilds and rewrites TREES.md and graph.json.

### Effort measured on the sample

`OVL_03BD_0155`: 12 instructions, no calls. Writing the handler from the old model's commented statements took one pass; the 14 lines of
code are a line-by-line translation (table above). Most of the time went into the comparison tool, which is written once. A
routine with calls needs the callee table and the code-image words; `OVL_001C_2DD3` (4 calls, in `src/recovered` already, old model and
DOS16 form) is compared by the same tool as a worked pair with calls: 2,996 outside calls, 0 differences.
The measured effort for the other 76 is **not** known; one sample of 12 instructions says nothing about a 900-byte routine
(`RES_0464_15C7`, `OVL_006F_0EC4`). Expect work to scale with instructions and calls.

### What I did not do

No conversion of the ranked routines; no run against the original bytes (no game files here); the sample is not in
`src/recovered`; the Helium queues are not visible from the repository, so the choice of the sample could overlap one.
