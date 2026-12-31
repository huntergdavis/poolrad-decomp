cmake_minimum_required(VERSION 3.16)
project(poolrad_formats C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(poolrad_slot_a_synthetic_dispatch_return STATIC src/replay/slot_a_synthetic_dispatch_return.c)
target_include_directories(poolrad_slot_a_synthetic_dispatch_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_synthetic_and_return STATIC src/replay/slot_a_synthetic_and_return.c)
target_include_directories(poolrad_slot_a_synthetic_and_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_store_classifier_call STATIC src/replay/slot_a_store_classifier_call.c)
target_include_directories(poolrad_slot_a_store_classifier_call PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_store_stub STATIC src/replay/slot_a_and_store_stub.c)
target_include_directories(poolrad_slot_a_and_store_stub PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_store_call STATIC src/replay/slot_a_and_store_call.c)
target_include_directories(poolrad_slot_a_and_store_call PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_store_args STATIC src/replay/slot_a_and_store_args.c)
target_include_directories(poolrad_slot_a_and_store_args PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_compare_helper STATIC src/replay/slot_a_and_compare_helper.c)
target_include_directories(poolrad_slot_a_and_compare_helper PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_and_compare_helper PUBLIC poolrad_slot_a_compare_word_effects)
add_library(poolrad_slot_a_and_compare_args STATIC src/replay/slot_a_and_compare_args.c)
target_include_directories(poolrad_slot_a_and_compare_args PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_synthetic_and_arithmetic STATIC src/replay/slot_a_synthetic_and_arithmetic.c)
target_include_directories(poolrad_slot_a_synthetic_and_arithmetic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_word_helper STATIC src/replay/slot_a_and_word_helper.c)
target_include_directories(poolrad_slot_a_and_word_helper PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_and_word_helper PUBLIC poolrad_slot_a_save_word_helper)
add_library(poolrad_slot_a_and_return_args STATIC src/replay/slot_a_and_return_args.c)
target_include_directories(poolrad_slot_a_and_return_args PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_synthetic_reader_return STATIC src/replay/slot_a_synthetic_reader_return.c)
target_include_directories(poolrad_slot_a_synthetic_reader_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_synthetic_loadword_return STATIC src/replay/slot_a_synthetic_loadword_return.c)
target_include_directories(poolrad_slot_a_synthetic_loadword_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_synthetic_cell_read STATIC src/replay/slot_a_synthetic_cell_read.c)
target_include_directories(poolrad_slot_a_synthetic_cell_read PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_loadword_index STATIC src/replay/slot_a_loadword_index.c)
target_include_directories(poolrad_slot_a_loadword_index PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_loadword_class4 STATIC src/replay/slot_a_loadword_class4.c)
target_include_directories(poolrad_slot_a_loadword_class4 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_loadword_classifier STATIC src/replay/slot_a_loadword_classifier.c)
target_include_directories(poolrad_slot_a_loadword_classifier PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_loadword_classifier PUBLIC poolrad_slot_a_save_loader_compose)
add_library(poolrad_slot_a_loadword_classifier_call STATIC src/replay/slot_a_loadword_classifier_call.c)
target_include_directories(poolrad_slot_a_loadword_classifier_call PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_loadword_call STATIC src/replay/slot_a_and_loadword_call.c)
target_include_directories(poolrad_slot_a_and_loadword_call PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_reader_address STATIC src/replay/slot_a_and_reader_address.c)
target_include_directories(poolrad_slot_a_and_reader_address PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_reader_tag STATIC src/replay/slot_a_and_reader_tag.c)
target_include_directories(poolrad_slot_a_and_reader_tag PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_reader_bytes STATIC src/replay/slot_a_and_reader_bytes.c)
target_include_directories(poolrad_slot_a_and_reader_bytes PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_reader_prefix STATIC src/replay/slot_a_and_reader_prefix.c)
target_include_directories(poolrad_slot_a_and_reader_prefix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_second_stub STATIC src/replay/slot_a_and_second_stub.c)
target_include_directories(poolrad_slot_a_and_second_stub PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_second_call STATIC src/replay/slot_a_and_second_call.c)
target_include_directories(poolrad_slot_a_and_second_call PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_first_value STATIC src/replay/slot_a_and_first_value.c)
target_include_directories(poolrad_slot_a_and_first_value PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_and_first_value PUBLIC poolrad_slot_a_save_slot_value)
add_library(poolrad_slot_a_and_loader_call STATIC src/replay/slot_a_and_loader_call.c)
target_include_directories(poolrad_slot_a_and_loader_call PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_handler_prefix STATIC src/replay/slot_a_and_handler_prefix.c)
target_include_directories(poolrad_slot_a_and_handler_prefix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_and_dispatch STATIC src/replay/slot_a_and_dispatch.c)
target_include_directories(poolrad_slot_a_and_dispatch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_goto_dispatch_return STATIC src/replay/slot_a_goto_dispatch_return.c)
target_include_directories(poolrad_slot_a_goto_dispatch_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_goto_body STATIC src/replay/slot_a_goto_body.c src/recovered/overlay_u1c_goto_00f4_cpu.c)
target_include_directories(poolrad_slot_a_goto_body PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_goto_body PUBLIC poolrad_slot_a_save_loader_compose)
add_library(poolrad_slot_a_goto_dispatch STATIC src/replay/slot_a_goto_dispatch.c)
target_include_directories(poolrad_slot_a_goto_dispatch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_if_equal_path STATIC src/replay/slot_a_if_equal_dispatch_prefix.c src/replay/slot_a_if_equal_later_dispatch.c src/replay/slot_a_if_equal_handler_prefix.c)
target_include_directories(poolrad_slot_a_if_equal_path PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_if_equal_path PUBLIC poolrad_slot_a_compare_dispatch)
add_library(poolrad_slot_a_compare_6dd5_slot STATIC src/replay/slot_a_compare_6dd5_slot.c)
target_include_directories(poolrad_slot_a_compare_6dd5_slot PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_compare_6dd5_slot PUBLIC poolrad_slot_a_save_slot_value)
add_library(poolrad_slot_a_save_6e7d_slot STATIC src/replay/slot_a_save_6e7d_slot.c)
target_include_directories(poolrad_slot_a_save_6e7d_slot PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_save_6e7d_slot PUBLIC poolrad_slot_a_save_slot_value)
add_library(poolrad_slot_a_save_49fe_store STATIC src/replay/slot_a_save_49fe_store.c)
target_include_directories(poolrad_slot_a_save_49fe_store PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_save_49fe_store PUBLIC poolrad_slot_a_first_save_store)
add_library(poolrad_slot_a_save_49fd_store STATIC src/replay/slot_a_save_49fd_store.c)
target_include_directories(poolrad_slot_a_save_49fd_store PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_save_49fd_store PUBLIC poolrad_slot_a_first_save_store)
add_library(poolrad_slot_a_first_save_store STATIC src/replay/slot_a_first_save_store.c src/recovered/overlay_u25_store_word_0c77.c)
target_include_directories(poolrad_slot_a_first_save_store PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_if_dispatch_return STATIC src/replay/slot_a_if_dispatch_return.c)
target_include_directories(poolrad_slot_a_if_dispatch_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_if_return STATIC src/replay/slot_a_if_return.c)
target_include_directories(poolrad_slot_a_if_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_skip_return STATIC src/replay/slot_a_skip_return.c)
target_include_directories(poolrad_slot_a_skip_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_skip_loader_body STATIC src/replay/slot_a_skip_loader_body.c)
target_include_directories(poolrad_slot_a_skip_loader_body PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_skip_loader_body PUBLIC poolrad_slot_a_save_loader_compose)
add_library(poolrad_slot_a_skip_loader_entry STATIC src/replay/slot_a_skip_loader_entry.c)
target_include_directories(poolrad_slot_a_skip_loader_entry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_skip_selection STATIC src/replay/slot_a_skip_selection.c)
target_include_directories(poolrad_slot_a_skip_selection PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_skip_fetch STATIC src/replay/slot_a_skip_fetch.c)
target_include_directories(poolrad_slot_a_skip_fetch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_if_skip_entry STATIC src/replay/slot_a_if_skip_entry.c)
target_include_directories(poolrad_slot_a_if_skip_entry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_if_handler_prefix STATIC src/replay/slot_a_if_handler_prefix.c)
target_include_directories(poolrad_slot_a_if_handler_prefix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_if_call STATIC src/replay/slot_a_if_call.c)
target_include_directories(poolrad_slot_a_if_call PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_if_later_dispatch STATIC src/replay/slot_a_if_later_dispatch.c)
target_include_directories(poolrad_slot_a_if_later_dispatch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_if_dispatch_prefix STATIC src/replay/slot_a_if_dispatch_prefix.c)
target_include_directories(poolrad_slot_a_if_dispatch_prefix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_if_dispatch_prefix PUBLIC poolrad_slot_a_compare_dispatch)
add_library(poolrad_slot_a_compare_runner_next STATIC src/replay/slot_a_compare_runner_next.c)
target_include_directories(poolrad_slot_a_compare_runner_next PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_compare_runner_next PUBLIC poolrad_slot_a_save_runner_jump poolrad_slot_a_save_runner_loop poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_runner_opcode_fetch)
add_library(poolrad_slot_a_compare_dispatch_return STATIC src/replay/slot_a_compare_dispatch_return.c)
target_include_directories(poolrad_slot_a_compare_dispatch_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_compare_return STATIC src/replay/slot_a_compare_return.c)
target_include_directories(poolrad_slot_a_compare_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_compare_word_effects STATIC src/replay/slot_a_compare_word_effects.c src/recovered/overlay_u25_compare_words_18eb_cpu.c src/recovered/system_runtime_leaves_cpu.c)
target_include_directories(poolrad_slot_a_compare_word_effects PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_compare_second_slot STATIC src/replay/slot_a_compare_second_slot.c)
target_include_directories(poolrad_slot_a_compare_second_slot PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_compare_second_slot PUBLIC poolrad_slot_a_save_slot_value)
add_library(poolrad_slot_a_compare_first_slot STATIC src/replay/slot_a_compare_first_slot.c)
target_include_directories(poolrad_slot_a_compare_first_slot PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_compare_first_slot PUBLIC poolrad_slot_a_save_slot_value)
add_library(poolrad_slot_a_compare_tag_tests STATIC src/replay/slot_a_compare_tag_tests.c)
target_include_directories(poolrad_slot_a_compare_tag_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_compare_loader STATIC src/replay/slot_a_compare_loader.c)
target_include_directories(poolrad_slot_a_compare_loader PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_compare_loader PUBLIC poolrad_slot_a_save_loader_compose)
add_library(poolrad_slot_a_compare_handler_prefix STATIC src/replay/slot_a_compare_handler_prefix.c)
target_include_directories(poolrad_slot_a_compare_handler_prefix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_compare_dispatch STATIC src/replay/slot_a_compare_dispatch.c)
target_include_directories(poolrad_slot_a_compare_dispatch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_compare_dispatch PUBLIC poolrad_slot_a_dispatch_prologue poolrad_slot_a_dispatch_first_branch)
add_library(poolrad_slot_a_runner_opcode_fetch STATIC src/replay/slot_a_runner_opcode_fetch.c)
target_include_directories(poolrad_slot_a_runner_opcode_fetch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_runner_opcode_prefix STATIC src/replay/slot_a_runner_opcode_prefix.c src/recovered/overlay_u1c_script_load_al_318d.c src/recovered/overlay_u1c_script_store_al_3190.c src/recovered/overlay_u1c_script_load_ax_3193.c src/recovered/overlay_u1c_script_les_di_3196.c)
target_include_directories(poolrad_slot_a_runner_opcode_prefix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_runner_loop STATIC src/replay/slot_a_save_runner_loop.c)
target_include_directories(poolrad_slot_a_save_runner_loop PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_runner_jump STATIC src/replay/slot_a_save_runner_jump.c src/recovered/overlay_u1c_script_jmp_31a8.c)
target_include_directories(poolrad_slot_a_save_runner_jump PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_dispatch_return STATIC src/replay/slot_a_save_dispatch_return.c)
target_include_directories(poolrad_slot_a_save_dispatch_return PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_epilogue STATIC src/replay/slot_a_save_epilogue.c)
target_include_directories(poolrad_slot_a_save_epilogue PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_first_save_compose STATIC src/replay/slot_a_first_save_compose.c)
target_include_directories(poolrad_slot_a_first_save_compose PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(poolrad_slot_a_first_save_compose PUBLIC poolrad_slot_a_save_slot_value poolrad_slot_a_save_store_args poolrad_slot_a_first_save_store)
add_library(poolrad_slot_a_save_store_args STATIC src/replay/slot_a_save_store_args.c)
target_include_directories(poolrad_slot_a_save_store_args PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_slot_value STATIC src/replay/slot_a_save_slot_value.c src/recovered/overlay_u25_slot_value_0136.c src/recovered/overlay_u25_entry1_0136.c src/recovered/overlay_u25_load_word_0e0c.c src/recovered/overlay_u25_party_index_0756.c)
target_include_directories(poolrad_slot_a_save_slot_value PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_tag_branch STATIC src/replay/slot_a_save_tag_branch.c)
target_include_directories(poolrad_slot_a_save_tag_branch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_word_helper STATIC src/replay/slot_a_save_word_helper.c src/recovered/overlay_u25_loader_0000.c src/recovered/overlay_u25_string_cores.c)
target_include_directories(poolrad_slot_a_save_word_helper PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_word_args STATIC src/replay/slot_a_save_word_args.c)
target_include_directories(poolrad_slot_a_save_word_args PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_loader_compose STATIC src/replay/slot_a_save_loader_compose.c src/replay/slot_a_save_loader_stub.c src/recovered/overlay_u25_loader_0000.c src/recovered/overlay_u25_string_cores.c)
target_include_directories(poolrad_slot_a_save_loader_compose PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_loader_stub STATIC src/replay/slot_a_save_loader_stub.c)
target_include_directories(poolrad_slot_a_save_loader_stub PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_loader_call STATIC src/replay/slot_a_save_loader_call.c)
target_include_directories(poolrad_slot_a_save_loader_call PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_handler_prefix STATIC src/replay/slot_a_save_handler_prefix.c)
target_include_directories(poolrad_slot_a_save_handler_prefix PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_save_call_frame STATIC src/replay/slot_a_save_call_frame.c)
target_include_directories(poolrad_slot_a_save_call_frame PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_dispatch_save_select STATIC src/replay/slot_a_dispatch_save_select.c)
target_include_directories(poolrad_slot_a_dispatch_save_select PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_dispatch_first_branch STATIC src/replay/slot_a_dispatch_first_branch.c)
target_include_directories(poolrad_slot_a_dispatch_first_branch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_dispatch_prologue STATIC src/replay/slot_a_dispatch_prologue.c)
target_include_directories(poolrad_slot_a_dispatch_prologue PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_runner_first_dispatch STATIC src/replay/slot_a_runner_first_dispatch.c src/recovered/overlay_u1c_run_3171_cpu.c)
target_include_directories(poolrad_slot_a_runner_first_dispatch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_movement STATIC src/replay/slot_a_movement_0747.c)
target_include_directories(poolrad_slot_a_movement PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_slot_a_key_exit_handoff STATIC
            src/replay/slot_a_key_dispatch_bridge.c
            src/replay/slot_a_key_script_join.c
            src/replay/slot_a_key_exit_handoff.c
            src/replay/slot_a_first_exit.c
            src/replay/slot_a_ecl_live.c
            src/game/shared/ecl_helpers.c
            src/recovered/overlay_u1c_and_or_0def.c
            src/recovered/overlay_u1c_exit_0001.c)
target_include_directories(poolrad_slot_a_key_exit_handoff PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_crt_input STATIC src/replay/crt_input_fifo.c)
target_include_directories(poolrad_crt_input PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(poolrad_formats STATIC src/formats/dax.c src/formats/geo.c
                                   src/formats/ecl.c src/formats/ega.c
                                   src/formats/walldef.c
                                   src/formats/dos_character.c
                                   src/formats/dos_savgam.c)
target_include_directories(poolrad_formats PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_executable(poolrad_cold_start_title_rgb
               tools/replay/cold_start_title_rgb.c
               src/replay/cold_start_title_rgb.c)
target_link_libraries(poolrad_cold_start_title_rgb PRIVATE poolrad_formats)
add_executable(poolrad_cold_start_credits_rgb
               tools/replay/cold_start_credits_rgb.c
               src/replay/cold_start_credits_rgb.c
               src/recovered/font_8x8d_201.c)
target_link_libraries(poolrad_cold_start_credits_rgb PRIVATE poolrad_formats)
add_executable(poolrad_cold_start_title_credits_fixture
               tools/replay/cold_start_title_credits_fixture.c
               src/replay/cold_start_title_credits_fixture.c
               src/replay/cold_start_title_rgb.c
               src/replay/cold_start_credits_rgb.c
               src/recovered/font_8x8d_201.c)
target_link_libraries(poolrad_cold_start_title_credits_fixture PRIVATE
                      poolrad_formats)
add_executable(poolrad_cold_start_publisher_rgb
               tools/replay/cold_start_publisher_rgb.c
               src/replay/cold_start_publisher_rgb.c)
target_link_libraries(poolrad_cold_start_publisher_rgb PRIVATE poolrad_formats)
add_library(poolrad_recovered STATIC src/recovered/overlay_u25_slot_value_0136.c
                                    src/recovered/overlay_u1c_if_0b52.c
                                    src/recovered/overlay_u25_skip_1ea6.c
                                    src/recovered/overlay_u25_loader_0000.c
                                    src/recovered/overlay_u25_init_01b6.c
                                    src/recovered/overlay_u25_string_cores.c
                                    src/recovered/overlay_u5e_caller_32e6.c
                                    src/recovered/overlay_u3c6_slot_getters_cpu.c
                                    src/recovered/overlay_u9e_sidecar_0160_cpu.c
                                    src/recovered/overlay_u9e_sidecar_groups_02fa_cpu.c
                                    src/recovered/overlay_u3c2_caller_0909.c
                                    src/recovered/overlay_u31_candidate_check_0255_cpu.c
                                    src/recovered/overlay_u31_decision_0f4f_cpu.c
                                    src/recovered/resident_00ba_zero_test_23b7_cpu.c
                                    src/recovered/resident_00ba_target_filter_2433_cpu.c
                                    src/recovered/overlay_u25_compare_words_18eb_cpu.c
                                    src/recovered/overlay_u3c2_entry5_0422.c
                                    src/recovered/overlay_u3c2_entry3_02cc.c
                                    src/recovered/resident_font_loader_017c.c
                                    src/recovered/overlay_u3c2_sign_entry1_0000.c
                                    src/recovered/overlay_u3c2_line_init_01a0.c
                                    src/recovered/overlay_u3c2_cmp_al_stack_0621_fixture.c
                                    src/recovered/overlay_u3c2_cmp_al_one_0676_fixture.c
                                    src/recovered/overlay_u3c2_stack_load_061e_fixture.c
                                    src/recovered/overlay_u3c2_jne_decision_061c_fixture.c
                                    src/recovered/overlay_u3c2_jne_decision_060e_fixture.c
                                    src/recovered/overlay_u3c2_cmp_al_zero_061a_fixture.c
                                    src/recovered/overlay_u3c2_cmp_al_stack_060b_fixture.c
                                    src/recovered/overlay_u3c2_stack_load_0617_fixture.c
                                    src/recovered/overlay_u3c2_stack_load_0608_fixture.c
                                    src/recovered/overlay_u3c2_jne_decision_0606_fixture.c
                                    src/recovered/overlay_u3c2_one_store_0610_fixture.c
                                    src/recovered/overlay_u3c2_cmp_al_stack_0603_fixture.c
                                    src/recovered/overlay_u3c2_je_decision_05fe_fixture.c
                                    src/recovered/overlay_u3c2_stack_load_0600_fixture.c
                                    src/recovered/overlay_u3c2_cmp_al_stack_05fb_fixture.c
                                    src/recovered/overlay_u3c2_stack_load_05f8_fixture.c
                                    src/recovered/overlay_u3c2_jne_decision_05f6_fixture.c
                                    src/recovered/overlay_u3c2_cmp_al_stack_05f3_fixture.c
                                    src/recovered/overlay_u3c2_stack_load_05f0_fixture.c
                                    src/recovered/overlay_u3c2_byte_store_05ed_fixture.c
                                    src/recovered/overlay_u3c2_add_ax_dx_05eb_fixture.c
                                    src/recovered/overlay_u3c2_cbw_05ea_fixture.c
                                    src/recovered/overlay_u3c2_mov_sp_0903_fixture.c
                                    src/recovered/overlay_u3c2_stack_load_05e7_fixture.c
                                    src/recovered/overlay_u3c2_stack_load_0900_fixture.c
                                    src/recovered/overlay_u3c2_cbw_05e4_fixture.c
                                    src/recovered/overlay_u3c2_zero_store_05b1_fixture.c
                                    src/recovered/overlay_u3c2_mov_dx_05e5_fixture.c
                                    src/recovered/overlay_u3c2_jump_only_05b5_fixture.c
                                    src/recovered/overlay_u3c2_jle_decision_05af_fixture.c
                                    src/game/shared/ecl_helpers.c
                                    src/recovered/overlay_u1c_run_3171_cpu.c
                                    src/recovered/overlay_u1c_search_2dd3_cpu.c
                                    src/recovered/overlay_u1e_cure_confirm_0013_cpu.c
                                    src/recovered/overlay_u1e_cure_payment_00bf_cpu.c
                                    src/recovered/overlay_u1e_stone_to_flesh_0928_cpu.c
                                    src/recovered/candidate_ecl_doubles.c
                                    src/recovered/overlay_u1c_save_0292_cpu.c
                                    src/recovered/overlay_u1c_save_table_0ebc_cpu.c
                                    src/game/party/unlink_and_release_character_sidecar_node.c
                                    src/game/party/append_copied_character_sidecar_node.c
                                    src/game/spells/effect_list_find.c
                                    src/recovered/resident_00ba_sidecar_lookup_2199_cpu.c
                                    src/recovered/resident_00ba_helpless_0b73_cpu.c
                                    src/recovered/resident_00ba_class_value_26c2_cpu.c
                                    src/recovered/overlay_u86_entry3_0729.c
                                    src/recovered/overlay_u86_roll_value_07d6.c
                                    src/game/party/count_flagged_party_records.c
                                    src/game/party/test_character_byte_10e_is_zero.c
                                    src/game/party/test_character_link_table_byte_gt_one.c
                                    src/recovered/resident_00ba_link_check_2e03_cpu.c
                                    src/recovered/resident_00ba_link_flags_2e46_cpu.c
                                    src/recovered/resident_00ba_party_count_23db_cpu.c
                                    src/game/party/test_character_link_table_mask_14.c
                                    src/recovered/overlay_0077_275b_cpu.c
                                    src/recovered/overlay_u3b9_bitmap_set_release_048f_cpu.c
                                    src/recovered/resident_0464_bitmap_release_2595_cpu.c
                                    src/recovered/overlay_u3ce_bitmap_pair_release_014e_cpu.c
                                    src/recovered/resident_464_bitmap_release.c
                                    src/recovered/resident_464_block_wrapper.c
                                    src/recovered/resident_464_bitmap_constructor.c
                                    src/recovered/resident_464_bitmask.c
                                    src/recovered/resident_464_bitmask_frame.c
                                    src/recovered/resident_464_masked_byte_0c3d.c
                                    src/recovered/resident_464_loop_c6e.c
                                    src/recovered/resident_464_reverse_1484.c
                                    src/recovered/resident_464_row56_transfer.c
                                    src/recovered/resident_464_dirty_transfer.c
                                    src/recovered/resident_464_2632_run014.c
                                    src/recovered/resident_464_second_postreturn_29cb.c
                                    src/recovered/resident_464_29d7_extent_branch.c
                                    src/recovered/resident_464_third_return_29cb.c
                                    src/recovered/resident_464_29e6_extent_store.c
                                    src/recovered/resident_464_nibble_007b.c
                                    src/recovered/resident_464_mode2.c
                                    src/recovered/resident_464_mode1.c
                                    src/recovered/resident_464_mode0_prefix.c
                                    src/recovered/resident_464_mode0_primary.c
                                    src/recovered/resident_464_mode0_second.c
                                    src/recovered/resident_464_mode0_loops.c
                                    src/recovered/resident_464_mode0_single.c
                                    src/recovered/resident_464_mode0_two_y.c
                                    src/recovered/resident_464_mode0_iterator.c
                                    src/game/spells/unit38_effect_callbacks.c
                                    src/game/party/clear_four_character_runtime_target_bytes.c
                                    src/game/spells/unit38_late_effect_callbacks.c
                                    src/game/party/select_character_target_by_link_table_flags.c
                                    src/recovered/overlay_unit38_helper.c
                                    src/recovered/overlay_u38_clear_cycle_2e08_cpu.c
                                    src/recovered/overlay_u38_helper_cluster_cpu.c
                                    src/recovered/overlay_u38_dispatch_nop_cpu.c
                                    src/recovered/overlay_u9e_dispatch_0000_cpu.c
                                    src/recovered/overlay_u38_target_reset_133f_cpu.c
                                    src/recovered/resident_00ba_target_reset_2637_cpu.c
                                    src/recovered/overlay_u38_roll_gate_2915_cpu.c
                                    src/recovered/overlay_u38_roll_clear_2de4_cpu.c
                                    src/recovered/overlay_u38_roll_append_1730_cpu.c
                                    src/recovered/overlay_u38_roll_effect_27d9_cpu.c
                                    src/recovered/overlay_u38_sidecar_1472_cpu.c
                                    src/recovered/overlay_u38_gated_append_001f_cpu.c
                                    src/recovered/overlay_u38_lookup_append_2814_cpu.c
                                    src/recovered/overlay_u38_append_1363_cpu.c
                                    src/recovered/overlay_u9e_list_release_0026_cpu.c
                                    src/recovered/overlay_u9e_effect_pair_release_1041_cpu.c
                                    src/recovered/overlay_u6c_2033_cpu.c
                                     src/recovered/overlay_u6c_record_release_0000_cpu.c
                                     src/recovered/overlay_u6c_record_unlink_3291_cpu.c
                                    src/recovered/resident_ecl_dax_block.c
                                    src/recovered/resident_dax_rle.c
                                    src/game/spells/overlay_unit38_walk.c
                                    src/recovered/resident_dax_file_open.c
                                    src/recovered/resident_dax_nested_open.c
                                    src/recovered/overlay_ecl_store_hook.c
                                    src/recovered/resident_dax_retry_display.c
                                    src/recovered/resident_dax_selector_02eb.c
                                    src/recovered/resident_dax_selector_push.c
                                    src/recovered/resident_0802_selector_restore_095d_cpu.c
                                    src/recovered/overlay_u3bd_pieces.c
                                    src/recovered/overlay_u3bd_wallset_0e08_cpu.c
                                    src/recovered/overlay_u25_store_hook_0a74_cpu.c
                                    src/recovered/overlay_u25_store_word_0c77_cpu.c
                                    src/recovered/overlay_u3ce_sprite_04fc_cpu.c
                                    src/recovered/overlay_u1c_add_store_0ebc_cpu.c
                                    src/recovered/overlay_u1c_save_word_0292_cpu.c
                                    src/recovered/resident_load_route_27d9.c
                                    src/recovered/resident_load_pieces_0767.c
                                    src/recovered/resident_unequal_display_1816.c
                                    src/recovered/overlay_u3bd_wallset.c
                                    src/recovered/font_8x8d_201.c
                                    src/recovered/slot_a_printer_page.c
                                    src/recovered/slot_a_u3b0_prompt_row.c
                                    src/recovered/slot_a_second_cycle_zero_row.c
                                    src/recovered/resident_0709_rect_fill_00b7.c
                                    src/recovered/resident_0709_clear_0dd3_cpu.c
                                    src/recovered/resident_0709_rect_fill_00b7_cpu.c
                                    src/recovered/resident_0709_glyph_01df_cpu.c
                                    src/recovered/resident_0709_screen_0cab_cpu.c
                                    src/recovered/resident_0709_space_05eb_cpu.c
                                    src/recovered/overlay_u3b0_row_clear_06fb_cpu.c
                                    src/recovered/overlay_u38_message_3134_cpu.c
                                    src/recovered/overlay_u23_append_0239_cpu.c
                                    src/recovered/resident_0709_text_06a7_cpu.c
                                    src/recovered/dos_gettime_00a2_cpu.c
                                    src/recovered/system_paramstr_16bc_cpu.c
                                    src/recovered/system_val_13b1_cpu.c
                                    src/recovered/system_reset_1410_cpu.c
                                    src/recovered/system_seek_1563_cpu.c
                                    src/recovered/system_blockread_14fb_cpu.c
                                    src/recovered/system_filepos_1593_cpu.c
                                    src/recovered/resident_0802_0716_cpu.c
                                    src/recovered/resident_0802_06e7_cpu.c
                                    src/recovered/resident_0802_02eb_cpu.c
                                    src/recovered/resident_0802_025d_cpu.c
                                    src/recovered/resident_0802_05cd_cpu.c
                                    src/recovered/resident_0802_050f_cpu.c
                                    src/recovered/resident_0802_0020_cpu.c
                                    src/recovered/resident_0802_0000_cpu.c
                                    src/recovered/resident_0802_0716_composed_cpu.c
                                    src/recovered/overlay_u7f_number_0294_cpu.c
                                    src/replay/resident_1037_guarded.c
                                    src/replay/u3b0_draw_wait_047a.c
                                    src/replay/u3b0_clock_draw_0432.c
                                    src/replay/u3b0_entry_03bd.c
                                    src/replay/u3b0_prompt_session.c
                                    src/replay/u68_prompt_098f.c
                                    src/replay/u68_290b_first_field.c
                                    src/replay/u3b0_wait_048e.c
                                    src/replay/u3b0_prompt_pass.c
                                    src/replay/u3b0_text_0634.c
                                    src/replay/u3b0_mapped_060c.c
                                    src/replay/u3b0_selection_05c4.c
                                    src/replay/u3b0_character_059c.c
                                    src/replay/u3b0_return_06cf.c
                                    src/replay/u3b0_poll_0566.c
                                    src/recovered/crt_keypressed_02fd_cpu.c
                                    src/recovered/crt_readkey_030f_cpu.c
                                    src/recovered/dos_intr_000b_cpu.c
                                    src/recovered/resident_0802_0040_cpu.c
                                    src/recovered/resident_0802_0105_cpu.c
                                    src/recovered/resident_0802_0175_cpu.c
                                    src/recovered/resident_0802_0193_cpu.c
                                    src/recovered/resident_08ae_time_0000_cpu.c
                                    src/recovered/resident_0709_time_0c3f_cpu.c
                                    src/recovered/resident_08ae_driver_cpu.c
                                    src/recovered/resident_0899_quit_0000_cpu.c
                                    src/recovered/resident_0899_readkey_0059_cpu.c
                                    src/recovered/resident_0464_blit_1951_cpu.c
                                    src/recovered/resident_0464_compose_08d4_cpu.c
                                    src/recovered/resident_0464_postprocess_02a5_cpu.c
                                    src/recovered/resident_0464_flush_1b52_cpu.c
                                    src/recovered/resident_0464_mirror_15c7_cpu.c
                                    src/recovered/resident_0464_sprite_0d71_cpu.c
                                    src/vm/pr_vm.c
                                    src/vm/pr_vm_harness.c
                                    src/vm/pr_borland_rtl.c
                                    src/recovered/resident_0464_video_mode_cpu.c
                                    src/recovered/resident_0709_printer_0626_cpu.c
                                    src/recovered/resident_0709_timed_message_0d68_cpu.c
                                    src/recovered/resident_0709_msgbox_0bf5_cpu.c
                                    src/recovered/resident_0709_line_editor_09e3_cpu.c
                                    src/recovered/resident_00ba_sidecar_remove_1509_cpu.c
                                    src/recovered/resident_00ba_spell_slot_clear_148b_cpu.c
                                    src/recovered/resident_00ba_guard_2686_cpu.c
                                    src/recovered/resident_00ba_guard_2686_composed.c
                                    src/recovered/resident_00ba_level_2f57_cpu.c
                                    src/recovered/overlay_u6f_entry6_0ec4_cpu.c
                                    src/recovered/overlay_u25_entry5_0411_cpu.c
                                    src/recovered/overlay_u25_entry4_0341_cpu.c
                                    src/recovered/overlay_u7f_entry0_0000_cpu.c
                                    src/recovered/overlay_u7f_0054_cpu.c
                                    src/recovered/overlay_u7f_0203_cpu.c
                                    src/recovered/overlay_u38_0cc3_cpu.c
                                    src/recovered/overlay_u38_10de_cpu.c
                                    src/recovered/overlay_u38_handler_07e0.c
                                    src/recovered/overlay_u38_handler_0a65.c
                                    src/recovered/overlay_u38_handler_0bcf.c
                                    src/recovered/overlay_u38_handler_14eb.c
                                    src/recovered/overlay_u38_handler_16bb.c
                                    src/recovered/overlay_u38_handler_1935.c
                                    src/recovered/overlay_u38_handler_19d9.c
                                    src/recovered/startup_units.c
                                    src/recovered/overlay_u38_handler_1a19.c
                                    src/recovered/overlay_u38_handler_1a4c.c
                                    src/recovered/overlay_u38_handler_1aaa.c
                                    src/recovered/overlay_u38_handler_1cad.c
                                    src/recovered/overlay_u38_handler_1e77.c
                                    src/recovered/overlay_u38_handler_23a4.c
                                    src/recovered/overlay_u38_handler_05eb.c
                                    src/game/spells/slow_poison_gated_cleanup.c
                                    src/game/spells/animate_dead_state_callback.c
                                    src/game/spells/haste_associated_node_counter_modifier.c
                                    src/game/combat/allocate_battle_grid_and_dispatch_builder.c
                                    src/game/spells/mirror_image_counter_callback.c
                                    src/game/spells/disease_linked_strength_loss_stage.c
                                    src/game/combat/test_modified_roll_plus_argument_against_record_byte.c
                                    src/game/combat/roll_and_test_indexed_save_threshold.c
                                    src/game/display/apply_mode_one_crossed_palette_pairs.c
                                    src/game/spells/step_party_spell_countdowns_at_tick_threshold.c
                                    src/game/combat/apply_intervention_if_first_argument_matches.c
                                    src/game/display/display_spell_name_by_game_mode.c
                                    src/game/combat/handle_combat_turn_toggle_clear_and_intervention_keys.c
                                    src/game/party/drop_party_character.c
                                    src/game/encounters/ecl_store_party_strength_score.c
                                    src/game/encounters/ecl_query_party_statistics_or_sidecar.c
                                    src/game/encounters/ecl_store_party_byte_2f_match_results.c
                                    src/game/party/bound_party_member_bytes_with_effect_adjustments.c
                                    src/game/party/pick_party_member_by_runtime_byte_and_roll.c
                                    src/game/combat/roll_to_rewrite_grid_cells_with_byte_16h.c
                                    src/game/combat/roll_to_rewrite_eligible_vertical_grid_pairs.c
                                    src/game/combat/rewrite_eligible_grid_cells_by_dice_bands.c
                                    src/game/map/remove_keyed_map_object_and_restamp_remaining_cells.c
                                    src/game/spells/dispatch_effect_update_on_bit_match_or_decrement_counters.c
                                    src/game/spells/weigh_tagged_record_entries_and_store_tier.c
                                    src/game/party/move_active_party_member_toward_tail_with_wrap.c
                                    src/game/display/edit_numeric_input_line.c
                                    src/game/spells/append_spell_choice_string_with_optional_group_heading.c
                                    src/game/display/postprocess_bitmap_block_by_display_mode.c
                                    src/game/display/fill_ega_rectangle_on_requested_page_and_restore.c
                                    src/game/display/render_repeated_glyph_by_video_mode.c
                                    src/game/display/print_wrapped_text_in_window.c
                                    src/game/platform/return_without_key_poll.c
                                    src/game/combat/select_neighbor_occupant_or_fallback_record.c
                                    src/game/combat/test_gated_linked_direction_match.c
                                    src/game/party/free_record_sidecar_lists_and_record.c
                                    src/game/party/average_weighted_record_entries_with_active_adjustment.c
                                    src/game/party/test_item_contribution_against_record_capacity.c
                                    src/game/display/place_symbol_tile_by_band.c
                                    src/game/party/set_movement_rate_from_slot_two_item.c
                                    src/game/party/cap_movement_rate_by_adjusted_encumbrance.c
                                    src/game/combat/map_dexterity_to_combat_adjustment.c
                                    src/game/display/map_strength_with_suffix.c
                                    src/game/display/draw_one_space_glyph_if_coordinates_in_range.c
                                    src/game/party/join_matching_inventory_stacks_up_to_255.c
                                    src/game/display/draw_prompt_row_with_selection_colors_and_tail_spaces.c
                                    src/game/combat/sort_three_byte_candidates_by_distance_and_direction_tie_tests.c
                                    src/game/display/compose_indexed_bitmap_tile_and_mark_dirty_rows.c
                                    src/game/display/blit_bitmap_to_video_storage_by_layout.c
                                    src/game/display/flush_dirty_display_spans_and_reset_row_tables.c
                                    src/game/platform/expand_literal_and_repeat_runs_in_packed_block.c
                                    src/game/encounters/ecl_arithmetic_ops.c
                                    src/game/encounters/ecl_clear_monster_list_and_reset_state.c
                                    src/game/encounters/ecl_store_party_record_byte_search_result.c
                                    src/game/party/append_item_copy_to_active_inventory.c
                                    src/game/encounters/rec_ecl_unpack_text.c
                                    src/game/combat/lookup_facing_cell_code_with_edge_fallback.c
                                    src/game/combat/stamp_grid_block_with_selector_details.c
                                    src/game/combat/roll_to_stamp_diagonal_grid_pairs.c
                                    src/game/spells/clear_high_bits_on_selected_record_nodes.c
                                    src/game/party/propagate_threshold_carries_and_increment_party_counters.c
                                    src/game/spells/list_eligible_spell_slots_for_current_object.c
                                    src/game/shared/get_list_node_by_zero_based_index.c
                                    src/game/display/split_menu_text_into_marker_index_pairs.c
                                    src/game/display/check_sprite_slot_and_draw_record_bitmap.c
                                    src/game/party/apply_item_armor_and_save_modifiers.c
                                    src/game/platform/write_bios_character_run_on_selected_pages.c
                                    src/game/combat/compute_record_table_value_with_rejection_tests.c
                                    src/game/combat/build_and_copy_aim_candidates_to_parent_frame.c
                                    src/game/display/display_nonzero_active_character_wealth.c
                                    src/game/party/add_adjusted_award_to_eligible_party_records.c
                                    src/game/encounters/resolve_ecl_class1_load_hook.c
                                    src/game/party/roll_inventory_loss_with_cumulative_chance_reductions.c
                                    src/game/combat/test_target_row_candidate_eligibility.c
                                    src/game/combat/stamp_grid_pattern_at_column_offsets_1_2.c
                                    src/game/combat/stamp_grid_pattern_at_column_offsets_5_6.c
                                    src/game/combat/classify_grid_class_byte_into_generation_flags.c
                                    src/game/combat/search_rings_for_combat_slot_placement.c
                                    src/game/spells/decode_and_conditionally_exchange_record_byte_pair.c
                                    src/game/spells/select_parent_cell_index_by_tier_and_score_checks.c
                                    src/game/spells/sort_active_record_entries_by_low_seven_bits.c
                                    src/game/party/move_active_party_member_toward_head_with_wrap.c
                                    src/game/party/distribute_pool_to_party.c
                                    src/game/party/initialize_item_record_from_type_roll_and_optional_table.c
                                    src/game/display/load_wall_set_into_slots.c
                                    src/game/party/rebuild_equipment_slots_and_derived_character_fields.c
                                    src/game/spells/test_spell_level_rule_by_class_index_and_strength.c
                                    src/game/display/composite_sprite_rows_with_optional_clipping.c
                                    src/game/spells/shared_character_target_reset.c
                                    src/game/display/mirror_bitmap_rows_and_supported_mask_planes.c
                                    src/game/party/find_party_member_index_or_length.c
                                    src/game/combat/test_for_candidate_with_different_record_field.c
                                    src/game/combat/test_combat_step_against_scan_and_scaled_threshold.c
                                    src/game/combat/dispatch_guard_or_reset_after_checks.c
                                    src/game/combat/or_facing_cell_code_with_neighbour.c
                                    src/game/combat/stamp_grid_square_at_column_offsets_3_4.c
                                    src/game/combat/test_both_signed_axes_outside_11_by_6.c
                                    src/game/combat/claim_available_combat_placement_cell.c
                                    src/game/combat/find_first_accepted_slot_direction.c
                                    src/game/map/try_door_p_action.c
                                    src/game/spells/zero_tagged_record_entries_and_tier.c
                                    src/game/spells/subtract_matching_spell_slots_from_capacity.c
                                    src/game/display/append_attributed_pascal_string_node.c
                                    src/game/display/dispatch_stat_editor_row_display.c
                                    src/game/party/sum_record_table_bytes_with_threshold_increments.c
                                    src/game/party/average_positive_record_entries_with_input_adjustment.c
                                    src/game/party/sum_record_selected_dice_rolls_with_minimum.c
                                    src/game/display/draw_indexed_member_stat_row.c
                                    src/game/party/split_inventory_stack_into_linked_copy.c
                                    src/game/economy/compute_weighted_coin_word_value_with_offset.c
                                    src/game/economy/transfer_indexed_resource_if_load_allows.c
                                    src/game/party/pool_and_clear_eligible_party_resources.c
                                    src/game/party/count_party_members_with_zero_or_b3_status.c
                                    src/game/display/place_nonzero_view_piece_tiles_inside_11_by_11_bounds.c
                                    src/game/map/is_in_map_grid.c
                                    src/game/shared/get_signed_word_sign.c
                                    src/game/shared/initialize_line_record_from_endpoints.c
                                    src/game/shared/advance_line_record_and_store_step_direction.c
                                    src/game/combat/trace_grid_line_against_tile_height_and_range.c
                                    src/game/combat/test_grid_target_against_directional_region.c
                                    src/game/combat/build_and_sort_combat_slot_candidates.c
                                    src/game/display/load_8x8_symbol_set_into_slot.c
                                    src/game/encounters/ecl_compare.c
                                    src/game/encounters/ecl_random.c
                                    src/game/encounters/ecl_print_operand_with_optional_window_clear.c
                                    src/game/encounters/ecl_return.c
                                    src/game/encounters/ecl_conditional_skip.c
                                    src/game/encounters/ecl_store_value_at_base_plus_offset.c
                                    src/game/encounters/advance_ecl_pc_and_request_delay.c
                                    src/game/encounters/clear_ecl_text_box_and_mark_cleared.c
                                    src/game/encounters/draw_ecl_addressed_glyph_run.c
                                    src/game/encounters/read_tagged_ecl_operand_value.c
                                    src/game/encounters/allocate_monster_record_and_export_chain_pointers.c
                                    src/game/encounters/apply_ecl_class1_special_store_hook.c
                                    src/game/encounters/load_ecl_word_by_address_class.c
                                    src/game/encounters/rec_ecl_string_by_address.c
                                    src/game/encounters/rec_ecl_push_call_frame.c
                                    src/game/economy/scale_record_resource_words_by_real_factor.c
                                    src/game/combat/release_battle_resources_and_rebind_procvar.c
                                    src/game/combat/mark_record_and_clear_link_on_matching_record_byte.c
                                    src/game/combat/store_horizontal_grid_pair_and_increment_counter.c
                                    src/game/spells/effect_slot_16_noop.c
                                    src/game/spells/gate_threshold_100_avoidance_by_selected_target.c
                                    src/game/spells/effect_slot_54_noop.c
                                    src/game/spells/effect_slot_55_noop.c
                                    src/game/spells/linked_category_gated_paralysis_worker.c
                                    src/game/spells/party_walk_request_key_52_removal_and_stage_key_34.c
                                    src/game/spells/conditional_paired_effect_list_attach_with_payload_roll.c
                                    src/game/spells/magic_missile_or_damage_flag_pending_clear.c
                                    src/game/spells/append_effect_3bh_if_two_keys_absent.c
                                    src/game/spells/roll_against_adjusted_threshold_to_clear_pending_effect.c
                                    src/game/spells/class_adjusted_pending_clear_base_50.c
                                    src/game/spells/class_adjusted_pending_clear_base_15.c
                                    src/game/spells/roll_90_or_less_roll_clears_matching_pending_keys.c
                                    src/game/spells/clear_pending_on_key_34h.c
                                    src/game/spells/two_key_pending_clear_and_category_zero_saving_roll_override.c
                                    src/game/spells/halve_pending_damage_on_zero_or_bit0_target_entry.c
                                    src/game/spells/set_pending_damage_to_roll_plus_one_on_link_match.c
                                    src/game/spells/gate_avoidance_threshold_50_by_link_byte.c
                                    src/game/spells/roll_30_or_less_roll_clears_matching_pending_keys.c
                                    src/game/spells/four_key_pending_clear_and_category_zero_roll_override.c
                                    src/game/spells/shared_effect_dispatch_noop.c
                                    src/game/spells/install_effect_dispatch_pointers_skipping_slot_88.c
                                    src/game/party/normalize_6dc2_words_and_cap_folded_word_four.c
                                    src/game/display/format_byte_as_first_two_decimal_digits.c
                                    src/game/party/compute_strength_based_encumbrance_limit.c
                                    src/game/party/subtract_from_character_encumbrance.c
                                    src/game/party/add_to_character_encumbrance.c
                                    src/game/party/check_encumbrance_limit_and_output_remainder.c
                                    src/game/economy/divide_adjusted_weighted_resource_sum.c
                                    src/game/economy/credit_active_record_and_pool_excess.c
                                    src/game/economy/transfer_pooled_resource_to_record.c
                                    src/game/economy/parse_pooled_resource_prefix_and_store_label.c
                                    src/game/party/write_pool_and_item_list_presence_flags.c
                                    src/game/economy/roll_d20_and_return_three_band_selector.c
                                    src/game/spells/scan_character_sidecar_objects_for_spell_choices.c
                                    src/game/spells/compute_scaled_target_row_byte.c
                                    src/game/spells/install_spell_procedure_pointers_and_initialize_shared_state.c
                                    src/game/party/update_character_fields_from_class_tables.c
                                    src/game/party/seed_and_lower_five_record_bytes_from_class_tables.c
                                    src/game/party/write_indexed_record_bytes_from_base_and_adjustment_tables.c
                                    src/game/spells/encode_byte_pair_with_12h_selector.c
                                    src/game/display/count_nodes_in_far_linked_list.c
                                    src/game/display/get_last_flagged_list_node_before_bound.c
                                    src/game/display/redraw_list_viewport_with_row_padding.c
                                    src/game/display/find_leading_space_scan_bound_in_short_string.c
                                    src/game/display/find_trailing_space_scan_bound_in_short_string.c
                                    src/game/display/draw_trimmed_selected_list_row_with_parent_color.c
                                    src/game/display/draw_trimmed_selected_list_row_with_flagged_color.c
                                    src/game/display/scan_list_cursor_to_unflagged_node_or_page_limit.c
                                    src/game/display/move_list_page_preserving_cursor_offset_and_redraw.c
                                    src/game/display/step_list_cursor_with_wrap_then_scan.c
                                    src/game/display/prepare_indexed_member_bitmaps_and_dispatch_draw.c
                                    src/game/combat/read_shape_cell_offset_pair.c
                                    src/game/display/refresh_combat_slot_offsets_from_live_map_origin.c
                                    src/game/combat/read_bounded_combat_map_and_slot_cell_bytes.c
                                    src/game/combat/test_signed_byte_pair_in_0_to_6.c
                                    src/game/display/dispatch_offscreen_tile_from_high_bit_selected_set.c
                                    src/game/combat/update_attack_and_damage_from_weapon_slot.c
                                    src/game/display/display_record_11bh_byte_with_conditional_style.c
                                    src/game/spells/test_helplessness_effect_keys.c
                                    src/game/display/format_unsigned_byte_as_decimal_string.c
                                    src/game/combat/map_dexterity_to_first_armor_term.c
                                    src/game/combat/map_strength_to_attack_adjustment.c
                                    src/game/combat/map_strength_to_primary_damage_adjustment.c
                                    src/game/party/compute_strength_encumbrance_adjustment.c
                                    src/game/spells/clear_first_matching_active_character_spell_slot.c
                                    src/game/display/clear_mode_selected_text_rectangle.c
                                    src/game/display/print_node_text_with_optional_suffix.c
                                    src/game/combat/set_combatant_guarding.c
                                    src/game/display/clear_display_rectangle_03f1.c
                                    src/game/display/set_ega_draw_page_segment_from_byte.c
                                    src/game/display/print_pascal_string_at.c
                                    src/game/display/draw_current_text_span_with_optional_glyph_delay.c
                                    src/game/party/skip_printer_spaces_before_final_character.c
                                    src/game/platform/clear_video_screen_storage_by_mode.c
                                    src/game/platform/delay_by_225_times_calibration_byte.c
                                    src/game/platform/write_pascal_message_across_bios_columns.c
                                    src/game/display/show_status_prompt_wait_and_clear.c
                                    src/game/platform/open_data_file_with_optional_disk_retry.c
                                    src/game/platform/open_ecl_archive_pair_and_seek_past_header_index.c
                                    src/game/platform/close_archive_data_then_directory_with_io_checks.c
                                    src/game/spells/cast_shared_detection_spell.c
                                    src/game/spells/dispatch_protection_notice_with_zero_options.c
                                    src/game/spells/dispatch_cold_resistance_notice_with_zero_options.c
                                    src/game/spells/shield_spell_wrapper.c
                                    src/game/spells/dispatch_fire_resistance_notice_with_zero_options.c
                                    src/game/spells/dispatch_silence_notice_with_zero_options.c
                                    src/game/spells/dispatch_invisibility_notice_for_shared_spell_slots.c
                                    src/game/spells/dispatch_knock_notice_with_zero_options.c
                                    src/game/spells/dispatch_enfeeblement_notice_with_zero_options.c
                                    src/game/spells/dispatch_blindness_notice_with_zero_options.c
                                    src/game/spells/dispatch_disease_notice_with_second_option_one.c
                                    src/game/spells/dispatch_bestow_curse_notice_with_zero_options.c
                                    src/game/spells/blink_spell_wrapper.c
                                    src/game/spells/dispatch_paralysis_notice_with_zero_options.c
                                    src/game/spells/dispatch_invisibility_notice_with_zero_options.c
                                    src/game/spells/dispatch_reading_notice_with_ffh_and_one_options.c
                                    src/game/encounters/ecl_goto.c
                                    src/game/encounters/ecl_gosub.c
                                    src/game/encounters/ecl_save_value.c
                                    src/game/encounters/ecl_compare_and.c
                                    src/game/encounters/ecl_bitwise_and_or.c
                                    src/game/encounters/ecl_get_table_value.c
                                    src/game/encounters/store_party_query_results_in_ecl_variables.c
                                    src/game/encounters/ecl_store_surprise_roll_result.c
                                    src/game/encounters/ecl_indexed_goto_or_gosub.c
                                    src/game/encounters/find_ecl_item_in_party_and_set_compare_flags.c
                                    src/game/spells/charm_person_side_state_callback.c
                                    src/game/spells/gated_sidecar_damage_and_out_of_combat_redraw.c
                                    src/game/spells/spiritual_hammer_item_list_callback.c
                                    src/game/spells/set_veto_on_effect_18h_miss_and_reduce_check_byte.c
                                    src/game/spells/increment_check_byte_for_matches_in_eight_linked_string_rows.c
                                    src/game/spells/subtract_four_per_linked_string_match_under_active_member_gate.c
                                    src/game/spells/subtract_four_on_active_member_match_to_either_literal.c
                                    src/game/spells/append_fixed_effect_19h_payload.c
                                    src/game/spells/append_fixed_effect_62h_payload.c
                                    src/game/spells/flag_gated_wrapped_damage_subtraction_and_save_increment.c
                                    src/game/spells/request_gated_healing_and_healed_notice.c
                                    src/game/spells/append_effect_19h_on_percentile_roll_at_most_95.c
                                    src/game/unresolved/overlay_u38_handler_1935_dos16.c
                                    src/game/spells/halve_pending_damage_on_target_mask_81h.c
                                    src/game/spells/clear_pending_damage_unless_target_bytes_block.c
                                    src/game/spells/roll_3d6_and_request_effect_66h_if_flags_clear.c
                                    src/game/spells/clear_pending_on_keys_0bh_or_35h.c
                                    src/game/spells/flag_bit_1_unconditional_pending_clear.c
                                    src/game/spells/flag_bit_0_unconditional_pending_clear.c
                                    src/game/spells/halve_pending_damage_for_positive_target_byte_32h.c
                                    src/game/spells/clear_pending_damage_for_member_byte_gate.c
                                    src/game/spells/roll_pending_damage_on_link_match_then_apply_count_gate.c
                                    src/game/spells/halve_or_clear_pending_damage_from_target_bytes.c
                                    src/game/spells/clear_item_byte_and_dispatch_actor_update_on_nibble_mismatch.c
                                    src/game/spells/clear_record_byte_34h_and_show_gated_notice.c
                                    src/game/encounters/skip_ecl_statement_by_opcode_operand_count.c
                                    src/game/combat/store_encoded_glyph_in_bounded_grid_cell.c
                                    src/game/spells/increment_check_byte_for_matches_in_four_linked_string_rows.c
                                    src/game/economy/debit_record_resource_and_conditionally_pool_amount.c
                                    src/game/combat/count_combat_records_and_dispatch_removal_or_sidecar_release.c
                                    src/game/encounters/load_tagged_ecl_operands.c
                                    src/game/encounters/initialize_ecl_script_state.c
                                    src/game/encounters/load_ecl_block_payload_into_script_buffer.c
                                    src/game/map/probe_wall_nibble_for_up_to_two_steps.c
                                    src/game/encounters/store_classified_ecl_value.c
                                    src/game/encounters/store_ecl_string_by_address_class.c
                                    src/game/combat/stamp_party_neighbourhood_grid.c
                                    src/game/combat/fill_battle_grid_and_run_dice_passes.c
                                    src/game/combat/allocate_and_initialize_combat_attachment_for_party_records.c
                                    src/game/spells/clear_pending_damage_and_effect_for_zero_or_matching_key.c
                                    src/game/spells/append_effect_payload_if_681fh_clear.c
                                    src/game/spells/select_linked_target_with_original_link_fallback.c
                                    src/game/combat/halve_byte_after_flagged_wrapping_increment.c
                                    src/game/combat/select_candidate_with_lowest_admitted_positive_byte.c
                                    src/game/combat/accumulate_folded_linked_direction_delta.c
                                    src/game/party/publish_scaled_party_byte_ratio.c
                                    src/game/spells/clear_tagged_entry_state_for_party.c
                                    src/game/party/unlink_and_release_active_party_record.c
                                    src/game/display/merge_picture_bytes_with_primary_or_and_auxiliary_and.c
                                    src/game/encounters/load_monster_record_and_linked_data.c
                                    src/game/party/append_character_to_party_and_assign_slot.c
                                    src/game/party/select_active_party_member.c
                                    src/game/party/subtract_rest_time_column_with_borrow.c
                                    src/game/display/draw_rest_time_with_selected_field_highlight.c
                                    src/game/spells/build_spell_choice_list_for_mode.c
                                    src/game/spells/compute_selector_roll_or_scaled_table_value.c
                                    src/game/shared/test_nonnull_record_table_byte_between_10_and_14.c
                                    src/game/spells/latch_dice_count_and_roll.c
                                    src/game/spells/effect_list_append.c
                                    src/game/spells/decode_node_byte_into_two_output_bytes.c
                                    src/game/spells/update_character_byte_pair_and_encode_displaced_value.c
                                    src/game/display/clear_status_row_with_spaces.c
                                    src/game/shared/release_menu_list_nodes_without_clearing_head_cell.c
                                    src/game/display/map_byte_for_view_parameter_6a61.c
                                    src/game/display/map_byte_for_view_parameter_6a62.c
                                    src/game/display/map_byte_for_view_parameter_6a63.c
                                    src/game/display/draw_five_by_five_tile_window.c
                                    src/game/display/release_bitmap_set_and_reset_state.c
                                    src/game/display/refresh_two_portrait_bitmap_cache_slots.c
                                    src/game/combat/rebuild_combat_occupancy_and_relative_coordinates.c
                                    src/game/combat/test_slot_step_grid_range.c
                                    src/game/combat/scan_slot_shape_for_cell_class_and_other_occupant.c
                                    src/game/combat/try_combat_slot_placement_and_rebuild_occupancy.c
                                    src/game/display/release_non_nil_bitmaps_in_table_pair.c
                                    src/game/display/draw_table_bitmap_via_temporary_copy_or_mirror.c
                                    src/game/display/show_timed_status_line_message.c
                                    src/game/combat/apply_record_damage.c
                                    src/game/combat/filter_candidates_and_publish_slot_ids.c
                                    src/game/spells/select_effect_byte_from_active_record_or_default.c
                                    src/game/display/load_bitmap_object_from_archive_block.c
                                    src/game/display/construct_bitmap_object.c
                                    src/game/display/release_bitmap_object_and_clear_slot.c
                                    src/game/display/edit_bottom_row_text_and_return_upcased_string.c
                                    src/game/display/prompt_on_status_line_for_key.c
                                    src/game/display/display_timed_message.c
                                    src/game/display/clear_display_rectangle_0709.c
                                    src/game/platform/probe_file_by_open_and_close.c
                                    src/game/platform/load_numbered_dax_block.c
                                    src/game/platform/save_and_set_resource_file_selector.c
                                    src/game/platform/restore_saved_resource_file_selector.c
                                    src/game/platform/restore_sound_and_video_then_quit.c
                                    src/game/platform/read_key_with_game_hotkeys.c
                                    src/game/combat/roll_scale_and_dispatch_pending_attack_damage.c
                                    src/game/display/pick_linked_list_entry.c
                                    src/game/spells/collect_spell_target_pointers_by_row_mode.c
                                    src/game/economy/sell_character_item.c
                                    src/game/encounters/ecl_run_encounter_choice_loop.c
                                    src/game/party/create_character.c
                                    src/game/economy/collect_treasure_and_compute_post_combat_value.c
                                    src/game/display/draw_clipped_pattern_block_into_picture.c
                                    src/game/spells/count_down_party_effect_durations_in_chunks.c
                                    src/game/platform/initialize_startup_windows_and_assets.c
                                    src/game/party/run_active_character_stat_editor.c
                                    src/game/display/trace_and_animate_sprite_flight_path.c
                                    src/game/party/train_eligible_active_character_classes.c
                                    src/game/party/run_active_character_icon_editor.c
                                    src/game/display/reverse_bits_in_unsigned_byte.c
                                    src/game/display/format_unsigned_word_as_decimal_string.c
                                    src/game/display/show_character_message_window.c
                                    src/game/display/draw_directional_wall_view_or_map_fallback.c
                                    src/game/display/remap_bitmap_colors_by_display_mode.c
                                    src/game/economy/appraise_gems_and_jewelry.c
                                    src/game/display/run_manual_aim_cursor_loop.c
                                    src/game/platform/decode_channel_stream_entries_and_save_cursor.c
                                    src/game/spells/dispatch_0160_key_sequence_by_selector.c
                                    src/game/spells/return_from_empty_spell_handler.c
                                    src/game/platform/prompt_startup_code_word.c
                                    src/game/encounters/load_ecl_picture_with_state_gates.c
                                    src/game/party/prepare_party_flags_and_optionally_append_monster_clone.c
                                    src/game/save/write_roster_text_file.c
                                    src/game/save/check_save_directory_and_prompt_until_accepted_status.c
                                    src/game/display/load_picture_bitmap_set.c
                                    src/game/display/build_and_show_party_effects_list.c
                                    src/game/save/restore_selected_saved_game.c
                                    src/game/platform/gate_title_screen_palette.c
                                    src/game/encounters/ecl_load_monsters_and_append_party_records.c
                                    src/game/encounters/ecl_damage.c
                                    src/game/shared/run_gameplay_loop.c
                                    src/game/combat/process_post_combat_party_state_and_conditional_awards.c
                                    src/game/combat/dispatch_combat_keys.c
                                    src/game/combat/step_combatant_and_redraw_position.c
                                    src/game/combat/probe_combat_step_candidates.c
                                    src/game/combat/resolve_attack_hits_and_report_outcome.c
                                    src/game/combat/resolve_aim_target_and_publish_coordinates.c
                                    src/game/map/bash_door.c
                                    src/game/map/dispatch_map_move_and_obstacle.c
                                    src/game/economy/debit_record_coin_words_and_make_change.c
                                    src/game/economy/take_selected_pooled_resource.c
                                    src/game/display/run_key_menu_with_wrapping_highlight.c
                                    src/game/combat/clear_combat_slot_shape_and_rebuild_map.c
                                    src/game/combat/select_and_ready_combat_equipment.c
                                    src/game/save/write_character_files.c
                                    src/game/display/display_active_character_sheet.c
                                    src/game/party/run_active_character_item_commands_menu.c
                                    src/game/spells/append_cloud_node_and_process_four_grid_entries.c
                                    src/game/encounters/dispatch_current_ecl_opcode.c
                                    src/game/platform/free_runtime_block_with_size_rounded_to_8_bytes.c
                                    src/game/platform/allocate_runtime_block_with_size_rounded_to_8_bytes.c
                                    src/game/display/fill_text_prompt_block.c
                                    src/game/platform/read_driver_time_of_day.c
                                    src/game/platform/wait_driver_clock_interval.c
                                    src/game/platform/dispatch_device_command.c
                                    src/game/platform/save_driver_mode_and_maybe_silence.c
                                    src/game/platform/set_driver_active_state.c
                                    src/game/platform/install_driver_timer_vector.c
                                    src/game/platform/restore_driver_timer_vector_and_silence.c
                                    src/game/platform/service_timer_interrupt_and_chain_saved_vector.c
                                    src/game/platform/update_speaker_channels_and_gate_bits.c
                                    src/game/platform/update_driver_channels_and_write_port_c0.c
                                    src/game/platform/tick_driver_stream_record_and_timed_entries.c
                                    src/game/platform/load_driver_stream_records_from_table_055f.c
                                    src/game/platform/load_driver_stream_records_from_table_0607.c
                                    src/game/platform/update_driver_gate_byte.c
                                    src/game/platform/heap_error_hook.c
                                    src/game/platform/install_heap_error_hook.c
                                    src/game/combat/run_battle_turn_loop_and_cleanup.c
                                    src/game/combat/populate_combatant_slots_for_battle_placement.c
                                    src/game/spells/dispatch_selected_spell.c
                                    src/game/combat/prepare_and_dispatch_breath_area_attack.c
                                    src/game/spells/effect_dispatch.c
                                    src/game/platform/enter_main_program.c
                                    src/game/display/reset_ega_registers.c
                                    src/game/encounters/ecl_populate_treasure_totals_and_items.c
                                    src/game/economy/temple_raise_dead_option.c
                                    src/game/combat/select_and_execute_combatant_action.c
                                    src/game/party/dispatch_character_view_menu.c
                                    src/game/spells/dispatch_level_drain_result.c
                                    src/game/combat/dispatch_combat_move_attack_direction.c
                                    src/game/economy/run_treasure_menu.c
                                    src/game/spells/apply_restoration_quotient_and_update_record_slot.c
                                    src/game/party/find_max_halved_value_of_eligible_party_members.c
                                    src/game/economy/run_temple_service_picker.c
                                    src/game/economy/format_shop_list_labels_and_return_selection.c
                                    src/game/combat/process_combatant_movement_step.c
                                    src/game/combat/attack_listed_sweep_targets.c
                                    src/game/combat/try_turn_undead.c
                                    src/game/display/display_memorization_capacity_by_spell_level.c
                                    src/game/spells/select_and_mark_scroll_spells_for_scribing.c
                                    src/game/party/dispatch_main_party_menu.c
                                    src/game/save/save_game_to_selected_slot.c
                                    src/game/economy/trade_character_coins.c
                                    src/game/economy/drop_character_coins.c
                                    src/game/spells/run_spell_choice_selector_and_return_choice_byte.c
                                    src/game/spells/trace_and_apply_line_area_effect.c
                                    src/game/combat/retain_or_select_combat_target_record.c
                                    src/game/map/dispatch_exploration_map_keys.c
                                    src/game/party/toggle_item_readied_state.c
                                    src/game/display/format_item_display_line.c
                                    src/game/display/test_and_recenter_combat_viewport_before_redraw.c
                                    src/game/encounters/ecl_run_horizontal_menu_and_store_choice.c
                                    src/game/display/strip_menu_tildes_and_collect_uppercase_hotkeys.c
                                    src/game/spells/select_and_dispatch_memorized_spell.c
                                    src/game/party/cycle_and_keep_active_character_icon_head_and_body.c
                                    src/game/party/advance_calendar_time_column_in_steps.c
                                    src/game/spells/roll_to_remove_eligible_effect_nodes.c
                                    src/game/economy/run_shop_menu.c
                                    src/game/combat/choose_combat_aim_target_or_square.c
                                    src/game/party/add_saved_character_to_party.c
                                    src/game/spells/filter_targets_with_quota_and_dispatch_remaining_entries.c
                                    src/game/platform/initialize_startup_configuration_and_display_state.c
                                    src/game/encounters/ecl_apply_coin_and_item_loss.c
                                    src/game/combat/run_combatant_turn_action_sequence.c
                                    src/game/combat/check_combat_morale.c
                                    src/game/combat/resolve_combat_weapon_attack.c
                                    src/game/combat/add_two_then_three_on_positive_adjustment_differences.c
                                    src/game/spells/select_and_queue_spells_for_memorization.c
                                    src/game/party/confirm_party_member_drop_or_last_member_exit.c
                                    src/game/party/dispatch_rest_menu.c
                                    src/game/spells/scribe_item_spell_or_scan_pending_scribing.c
                                    src/game/spells/apply_spell_to_target_list.c
                                    src/game/spells/apply_hold_effect_to_eligible_targets.c
                                    src/game/combat/apply_and_report_effect_scaled_damage.c
                                    src/game/display/draw_eleven_by_eleven_map_section_and_marker.c
                                    src/game/display/draw_combatant_status_box.c
                                    src/game/combat/read_halved_candidate_entry_byte.c
                                    src/game/display/display_message.c
                                    src/game/combat/update_combat_attack_count.c
                                    src/game/display/draw_party_status_list.c
                                    src/game/display/show_combat_speed_menu_and_adjust_delay_byte.c
                                    src/game/economy/cure_payment.c
                                    src/game/combat/prepare_active_combatant_and_dispatch_turn.c
                                    src/game/display/draw_tile_border_with_selected_corner_and_edges.c
                                    src/game/display/allocate_and_initialize_linked_menu_nodes.c
                                    src/game/display/render_position_table_bitmap_animation.c
                                    src/game/display/draw_title_credits.c
                                    src/game/combat/run_secondary_combat_menu_and_dispatch_choice.c
                                    src/game/combat/prompt_for_combat_aim_option.c
                                    src/game/display/forward_bitmap_draw_at_byte_coordinates.c
                                    src/game/display/forward_bitmap_draw_with_x_plus_five.c
                                    src/game/display/draw_one_or_two_bitmaps_from_display_pair.c
                                    src/game/display/remove_matching_text_slices_with_forward_scan.c
                                    src/game/party/run_party_order_menu_and_dispatch_moves.c
                                    src/game/spells/lookup_and_dispatch_member_effect_key.c
                                    src/game/party/run_camp_alter_menu_and_preferences.c
                                    src/game/combat/dispatch_attacks_from_filtered_slots.c
                                    src/game/economy/run_temple_menu.c
                                    src/game/display/display_battle_outcome.c
                                    src/game/economy/run_treasure_take_menu.c
                                    src/game/combat/cycle_combat_slot_list_and_optionally_trace_selection.c
                                    src/game/save/load_character_items_and_effects.c
                                    src/game/party/prompt_camp_game_speed.c
                                    src/game/spells/dispatch_slot_linked_effect_cleanup_or_update.c
                                    src/game/display/redraw_combat_slot_cells_or_single_square.c
                                    src/game/display/run_final_scene_text_and_bitmap_sequence.c
                                    src/game/spells/filter_sleep_targets_by_rolled_budget.c
                                    src/game/display/display_active_character_combat_values.c
                                    src/game/combat/report_attack_result_and_run_cleanup.c
                                    src/game/spells/clear_last_matching_item_spell_slot_and_decrement_byte.c
                                    src/game/spells/remove_all_effect_nodes_with_key_19h.c
                                    src/game/platform/restore_video_mode.c
                                    src/game/spells/cure_disease_spell_wrapper.c
                                    src/game/spells/poison_worker_wrapper_mode_0.c
                                    src/game/spells/poison_worker_wrapper_mode_4.c
                                    src/game/spells/poison_worker_wrapper_mode_2.c
                                    src/game/spells/poison_worker_wrapper_mode_feh.c
                                    src/game/spells/call_link_gated_damage_avoidance_with_threshold_60.c
                                    src/game/spells/conditional_spiritual_hammer_key_removal.c
                                    src/game/display/apply_mode_one_matching_palette_pairs.c
                                    src/game/platform/set_video_mode.c
                                    src/game/encounters/load_and_draw_ecl_picture_by_selectors.c
                                    src/game/spells/cause_disease_two_stage_callback.c
                                    src/game/spells/remove_effects_for_sixteen_table_keys.c
                                    src/game/spells/request_removal_for_two_record_effect_keys.c
                                    src/game/encounters/run_ecl_interpreter_loop.c
                                    src/game/display/draw_bitmap_directly_or_at_decremented_coordinates.c
                                    src/game/display/draw_fixed_three_box_map_layout.c
                                    src/game/display/copy_and_prepare_menu_strings_before_dispatch.c
                                    src/game/display/dispatch_four_view_render_bands.c
                                    src/game/display/draw_three_fixed_ui_boxes_and_optional_fourth.c
                                    src/game/display/forward_map_draw_display_flush.c
                                    src/game/platform/select_bios_active_page_and_store_video_base.c
                                    src/game/display/swap_high_and_low_nibbles_of_byte.c
                                    src/game/display/stage_and_dispatch_palette_register_update.c
                                    src/game/platform/wait_for_key_poll_or_clock_deadline.c
                                    src/game/display/load_ega_font_block.c
                                    src/game/display/build_eight_nibble_match_mask.c
                                    src/game/display/reverse_word_two_bit_groups_using_mask_table.c
                                    src/game/display/read_numeric_text_until_parse_and_range_accept.c
                                    src/game/party/seed_rest_time_from_maximum_party_value.c
                                    src/game/spells/snake_charm_spell_wrapper.c
                                    src/game/spells/temple_cure_disease.c
                                    src/game/display/show_three_formatted_bytes_and_prompt_if_49f7_set.c
                                    src/game/encounters/dispatch_ecl_address_selected_actions.c
                                    src/game/display/play_timed_picture_frame_sweep.c
                                    src/game/economy/run_shop_item_purchase_loop.c
                                    src/game/party/take_selected_loot_item.c
                                    src/game/spells/effect_list_remove.c
                                    src/game/combat/select_available_spell_and_request_combat_cast.c
                                    src/game/party/select_and_dispatch_eligible_inventory_item.c
                                    src/game/encounters/ecl_load_files_or_pieces.c
                                    src/game/display/redraw_placed_shape_and_underlying_cells.c
                                    src/game/party/offer_paid_item_identification.c
                                    src/game/combat/prompt_combat_menu_key.c
                                    src/game/display/copy_bitmap_planes_between_slots_and_optionally_compose.c
                                    src/game/display/display_status_line.c
                                    src/game/display/load_picture_pair_into_slot.c
                                    src/game/encounters/run_ecl_entry_cycle_until_repeat_flag_clears.c
                                    src/game/display/show_loot_picker_and_write_selection.c
                                    src/game/party/subtract_party_shares_from_pool.c
                                    src/game/economy/run_treasure_or_show_end_text.c
                                    src/game/combat/process_party_and_check_battle_continuation.c
                                    src/game/spells/constitution_boost_effect_stage.c
                                    src/game/spells/apply_petrifying_gaze_with_reflection_check.c
                                    src/game/display/draw_projectile_flight.c
                                    src/game/combat/prepare_aim_target_and_optionally_attack.c
                                    src/game/spells/check_spell_action_and_report_refusal.c
                                    src/game/display/build_active_character_picture.c
                                    src/game/party/add_npc_to_party.c
                                    src/game/party/gate_item_removal_with_spell_loss_prompt.c
                                    src/game/spells/dispatch_item_spell_and_conditionally_consume.c
                                    src/game/party/run_party_rest_ticks_and_report_interruption.c
                                    src/game/spells/strength_spell_application.c
                                    src/game/spells/apply_cough_or_nausea_effect_after_save.c
                                    src/game/combat/announce_and_remove_character_from_combat.c
                                    src/game/display/draw_banded_map_position_overlay.c
                                    src/game/display/scan_combat_slots_after_viewport_update.c
                                    src/game/party/set_mode_three_and_redraw_map_and_party.c
                                    src/game/display/display_absolute_record_byte_delta_from_60.c
                                    src/game/display/format_longint_as_decimal_string.c
                                    src/game/display/copy_or_mirror_bitmap_into_current_sprite_slot.c
                                    src/game/display/populate_four_current_sprite_bitmap_slots.c
                                    src/game/display/report_full_or_partial_healing_from_record_comparison.c
                                    src/game/display/redraw_screen_for_game_mode.c
                                    src/game/display/draw_view_frames_clear_footer_and_dispatch_map_view.c
                                    src/game/party/select_party_member_with_wrapping_pointer_navigation.c
                                    src/game/display/draw_frame_with_optional_centered_caption.c
                                    src/game/display/read_high_first_nibble_from_eight_byte_copy.c
                                    src/game/platform/read_dos_clock_hundredths.c
                                    src/game/platform/retry_overlay_file_check_after_keypress.c
                                    src/game/display/strip_table_characters_and_uppercase_eight_byte_prefix.c
                                    src/game/platform/consume_one_pending_key_if_available.c
                                    src/game/encounters/ecl_prompt_for_number_and_store.c
                                    src/game/encounters/read_ecl_string_input_and_store_destination.c
                                    src/game/encounters/ecl_store_parlay_option_value.c
                                    src/game/encounters/read_ecl_slot_and_dispatch_clock_advance.c
                                    src/game/encounters/run_ecl_who_party_selection.c
                                    src/game/party/run_camp_script_entry_and_conditional_followup.c
                                    src/game/combat/gate_attack_and_store_runtime_target_pointer.c
                                    src/game/combat/combat_bandage_action.c
                                    src/game/spells/show_training_notice_and_request_effect_07h.c
                                    src/game/spells/stinking_cloud_target_state_callback.c
                                    src/game/spells/gated_effect_node_healing_and_notice.c
                                    src/game/spells/rot_state_charisma_adjustment_and_restaging.c
                                    src/game/spells/roll_2d8_and_dispatch_paralysis_helper.c
                                    src/game/spells/dice_fed_paralysis_wrapper_1d9_plus_ten.c
                                    src/game/spells/probe_gated_key_5f_append_and_node_release_request.c
                                    src/game/spells/request_effect_66h_if_get_up_returns_zero.c
                                    src/game/spells/guard_clearing_linked_effect_notice_stage.c
                                    src/game/spells/shared_payload_key_effect_remove_apply_adapter.c
                                    src/game/combat/choose_combat_notice_then_clear_linked_bytes.c
                                    src/game/combat/probe_with_temporary_linked_pointer_and_restore_on_return.c
                                    src/game/spells/set_rake_parameters_and_dispatch_linked_target.c
                                    src/game/spells/run_camp_magic_command_menu.c
                                    src/game/spells/complete_or_scan_pending_memorization_slots.c
                                    src/game/spells/filter_target_slots_by_record_byte_and_dispatch_notice.c
                                    src/game/spells/gate_charm_dispatch_and_check_effect_0bh.c
                                    src/game/spells/dispatch_12h_character_pair_update_and_effect_append.c
                                    src/game/spells/slow_poison_spell_wrapper.c
                                    src/game/spells/remove_curse_spell_application.c
                                    src/game/spells/apply_square_damage_after_save_and_flag_cell.c
                                    src/game/spells/roll_and_dispatch_grid_effect_then_followup.c
                                    src/game/spells/remove_effect_with_message.c
                                    src/game/display/prompt_yes_no.c
                                    src/game/spells/gaze_driven_charm_effect_application.c
                                    src/game/encounters/ecl_clamp_and_dispatch_monster_setup.c
                                    src/game/encounters/ecl_handle_picture_request_or_clear.c
                                    src/game/encounters/ecl_run_vertical_menu_and_store_result.c
                                    src/game/encounters/ecl_set_active_record_bytes_84_and_10e.c
                                    src/game/encounters/ecl_dispatch_program_selection.c
                                    src/game/economy/cure_confirm.c
                                    src/game/spells/temple_cure_blindness.c
                                    src/game/spells/temple_stone_to_flesh.c
                                    src/game/display/prompt_for_menu_hotkey_index.c
                                    src/game/spells/disease_linked_damage_refresh_stage.c
                                    src/game/spells/linked_pair_attach_and_dispatch_stage.c
                                    src/game/spells/dispatch_effect_variants_to_matching_party_records.c
                                    src/game/spells/strength_pair_replacement_and_character_refresh.c
                                    src/game/spells/double_adjusted_character_byte_and_dispatch_effects.c
                                    src/game/map/try_tile_map_step.c
                                    src/game/party/run_camp_menu_and_restore_mode.c
                                    src/game/save/read_roster_names_and_mark_party.c
                                    src/game/encounters/prompt_area_transition.c
                                    src/game/economy/trade_character_item.c
                                    src/game/display/show_spell_list_and_return_selection.c
                                    src/game/party/run_party_heal_pass_at_counter_threshold.c
                                    src/game/spells/show_reduction_notice_after_target_checks.c
                                    src/game/spells/add_2d4_to_target_byte_then_cap_at_19h.c
                                    src/game/spells/cast_magic_missile.c
                                    src/game/spells/animate_dead_spell_application.c
                                    src/game/spells/remove_disease.c
                                    src/game/spells/cast_lightning_bolt.c
                                    src/game/spells/spell_healing.c
                                    src/game/spells/fixed_strength_pair_request_and_effect_append_request.c
                                    src/game/spells/roll_2d4_plus_two_healing_wrapper.c
                                    src/game/display/refresh_selected_exploration_view.c
                                    src/game/display/redraw_combat_slot_shape.c
                                    src/game/encounters/ecl_exit.c
                                    src/game/encounters/ecl_select_active_party_record_by_index.c
                                    src/game/encounters/decrement_ecl_approach_counter_and_update_display.c
                                    src/game/encounters/handle_ecl_sprite_off_request.c
                                    src/game/economy/offer_tiered_wound_treatment_and_dispatch_rolled_amount.c
                                    src/game/spells/temple_neutralize_poison.c
                                    src/game/spells/temple_remove_curse.c
                                    src/game/encounters/show_ecl_damage_notice_and_forward_amount.c
                                    src/game/combat/gate_record_update_on_candidate_presence.c
                                    src/game/spells/silence_target_state_callback.c
                                    src/game/combat/roll_for_avoidance_and_clear_pending_damage.c
                                    src/game/spells/apply_poison_save_failure_effect.c
                                    src/game/spells/announce_paralysis_and_request_effect_34h.c
                                    src/game/spells/apply_blood_drinking_damage_effect.c
                                    src/game/spells/request_effect_4eh_if_get_up_returns_zero.c
                                    src/game/spells/flag_09h_dice_damage_stage.c
                                    src/game/spells/flag_10h_dice_damage_stage.c
                                    src/game/spells/level_drain_worker_wrapper_argument_1.c
                                    src/game/spells/level_drain_worker_wrapper_argument_2.c
                                    src/game/spells/clear_node_byte_and_dispatch_fall_notice_on_marked_record.c
                                    src/game/spells/run_gated_acid_spit_effect.c
                                    src/game/combat/initialize_character_combat_runtime_fields.c
                                    src/game/combat/confirm_ally_attack_and_mark_party_state_on_yes.c
                                    src/game/display/draw_display_patch_and_tile_pairs_then_flush.c
                                    src/game/spells/cast_bless_spell.c
                                    src/game/spells/dispatch_curse_notice_with_active_record_predicate.c
                                    src/game/spells/cast_cure_light_wounds.c
                                    src/game/spells/dispatch_spell_worker_with_004dh_result_and_empty_notice.c
                                    src/game/spells/dispatch_spell_worker_with_26c2_result_and_empty_notice.c
                                    src/game/spells/shocking_grasp_spell_wrapper.c
                                    src/game/spells/spiritual_hammer_spell_wrapper.c
                                    src/game/spells/mirror_image_spell_wrapper.c
                                    src/game/spells/spell_cure_blindness.c
                                    src/game/spells/prayer_spell_wrapper.c
                                    src/game/spells/haste_spell_wrapper.c
                                    src/game/spells/slow_spell_wrapper.c
                                    src/game/spells/request_key_2a_removal_or_call_spell_worker.c
                                    src/game/spells/roll_2d4_plus_two_damage_worker_caller.c
                                    src/game/spells/attach_effect_node_with_conditional_replacement.c
                                    src/game/display/redraw_cell_and_conditionally_draw_occupant.c
                                    src/game/spells/prepare_spell_target_list_by_spell_row_selector.c
                                    src/game/map/load_3d_map_geometry.c
                                    src/game/spells/apply_healing.c
                                    src/game/spells/run_fireball_associated_spell_path.c
                                    src/game/combat/initialize_battle_grid_and_party_state.c
                                    src/game/encounters/ecl_enter_combat.c
                                    src/game/spells/cast_spell_in_combat.c
                                    src/game/spells/set_incapacitation_status_and_clear_active_marker.c
                                    src/game/map/commit_wrapped_party_step.c
                                    src/game/combat/update_getting_up_record_if_placement_admits.c
                                    src/game/display/load_picture_block_into_24x24_tile_set.c
                                    src/game/encounters/ecl_load_new_script_block.c
                                    src/game/spells/tick_party_scribe_and_memorize_delays.c
                                    src/game/combat/roll_modified_check_against_threshold.c
                                    src/game/combat/update_combat_runtime_byte_09.c
                                    src/recovered/overlay_u38_handler_1ba8.c
                                    src/recovered/overlay_u38_handler_23c2.c
                                    src/recovered/overlay_u38_handler_23ec.c
                                    src/recovered/overlay_u38_handler_1086.c
                                    src/recovered/overlay_u38_handler_1168_cpu.c
                                    src/recovered/overlay_u38_handler_12fb_cpu.c
                                    src/recovered/overlay_u38_handler_1399_cpu.c
                                    src/recovered/overlay_u38_handler_165d_cpu.c
                                    src/recovered/overlay_u38_handler_176f_cpu.c
                                    src/recovered/overlay_u38_handler_18b5_cpu.c
                                    src/recovered/overlay_u38_handler_0775_cpu.c
                                    src/recovered/overlay_u38_0c4b_cpu.c
                                    src/recovered/overlay_u38_handler_09c0_cpu.c
                                    src/recovered/overlay_u7f_0a88_cpu.c
                                    src/recovered/overlay_u7f_div5_leaves_cpu.c
                                    src/recovered/overlay_u7f_063a_cpu.c
                                    src/recovered/overlay_u7f_044c_cpu.c
                                    src/recovered/overlay_u33_0b97_cpu.c
                                    src/recovered/overlay_u6a_0824_raw_cpu.c
                                    src/recovered/overlay_u3bd_entry1_0155_cpu.c
                                    src/recovered/overlay_u3bd_view_bands_0174_cpu.c
                                    src/recovered/overlay_u3bd_cell_057a_cpu.c
                                    src/recovered/overlay_u25_move_19db_cpu.c
                                    src/recovered/overlay_u68_up_preflight_068d_cpu.c
                                    src/recovered/resident_00ba_display_1693_cpu.c
                                    src/recovered/resident_00ba_display_1816_cpu.c
                                    src/recovered/resident_00ba_clear_17e3_cpu.c
                                    src/recovered/resident_00ba_window_16ec_cpu.c
                                    src/recovered/resident_03f1_clear_0137_cpu.c
                                    src/recovered/slot_a_glyph_plane_byte.c
                                    src/recovered/u19_row14_cpu_sources.c
                                    src/game/map/lookup_geo_quarter2_cell_byte.c
                                    src/game/map/map_wall_nibble.c
                                    src/recovered/overlay_u3bd_first_wall.c
                                    src/recovered/overlay_u3bd_view9_wall.c
                                    src/recovered/overlay_u3bd_loop_reset_07c7.c
                                    src/recovered/overlay_u3bd_first_call_07e9.c
                                    src/recovered/overlay_u3bd_leaf_call_07f9.c
                                    src/recovered/overlay_u3bd_in_grid_031f.c
                                    src/recovered/overlay_u3bd_lookup_fullstate.c
                                    src/recovered/overlay_u3b4_case_maps.c
                                    src/recovered/overlay_u31_step_gate_0675.c
                                    src/recovered/overlay_u33_cell_lookup_012b.c
                                    src/recovered/overlay_u33_cell_pair_01ad.c
                                    src/recovered/overlay_u33_grid_pattern_0615.c
                                    src/recovered/overlay_u33_grid_pattern_040f.c
                                    src/recovered/overlay_u3bd_place_0211.c src/recovered/overlay_u3bd_place_0211_cpu.c
                                    src/recovered/overlay_u3bd_jne_080a.c
                                    src/recovered/overlay_u3bd_dual_wall.c
                                    src/recovered/overlay_u3bd_view1_scan.c
                                    src/recovered/overlay_u3bd_view3_wall.c
                                    src/recovered/overlay_u3bd_view4_wall.c
                                    src/recovered/overlay_u40c_tile_plane.c
                                    src/recovered/overlay_u40c_group3_tile_plane.c
                                    src/recovered/resident_464_group3_dirty_metadata.c
                                    src/game/map/map_effective_door_state.c
                                    src/game/map/step_party_and_refresh_geo_cache.c
                                    src/recovered/overlay_u25_entry1_0136.c
                                    src/recovered/overlay_u25_tilde_caps_156d.c
                                    src/recovered/overlay_u25_entry14_1788.c
                                    src/recovered/overlay_u25_entry20_1cc3.c
                                    src/recovered/overlay_u25_entry13_1684.c
                                    src/recovered/overlay_u25_party_index_0756.c
                                    src/recovered/overlay_u25_store_string_0f53.c
                                    src/recovered/overlay_u25_load_word_0e0c.c
                                    src/recovered/overlay_u25_store_word_0c77.c
                                    src/recovered/overlay_u25_entry23_1fb1.c
                                    src/recovered/overlay_u25_entry24_20cc.c
                                    src/recovered/overlay_u25_entry0_2215.c
                                    src/recovered/overlay_u6a_sort_0824.c
                                    src/recovered/overlay_u6a_record_remaining_025c.c
                                    src/recovered/overlay_u6a_record_clear_high_0159.c
                                    src/recovered/overlay_u6a_record_weight_0000.c
                                    src/recovered/overlay_u6a_link_high_clear_019c.c
                                    src/recovered/overlay_u6a_record_walk_0214.c
                                    src/recovered/overlay_u2f_record_link_clear_122b.c
                                    src/recovered/overlay_u2f_speed_10f6_cpu.c
                                    src/recovered/overlay_u2f_bandage_0fff_cpu.c
                                    src/recovered/overlay_u3b9_handler_04f9.c
                                    src/recovered/overlay_u2f_handler_0000.c
                                    src/recovered/overlay_u3b9_entry6_05d9_cpu.c
                                    src/recovered/overlay_u3b9_entry7_0708_cpu.c
                                    src/recovered/overlay_u3b9_entry7_0708_composed.c
                                    src/recovered/overlay_u3c6_0105_cpu.c
                                    src/recovered/overlay_u6c_record_table_sum_3f31.c
                                    src/recovered/overlay_u33_both_outside_1403.c
                                    src/recovered/overlay_u6c_record_tier_3fb3.c
                                    src/recovered/overlay_u6c_record_weighted_408c.c
                                    src/recovered/overlay_u6c_record_roll_sum_4235.c
                                    src/recovered/overlay_u7f_record_word_add_003a.c
                                    src/recovered/overlay_u3c6_in_range_06e9.c
                                    src/recovered/overlay_u3c6_step_071a.c
                                    src/recovered/overlay_u38_pair_04ba.c
                                    src/recovered/overlay_u33_party_attach_12e1_cpu.c
                                    src/recovered/overlay_u9e_character_pair_115c_cpu.c
                                    src/recovered/resident_00ba_character_0bb8_cpu.c
                                    src/recovered/resident_00ba_character_helpers_cpu.c
                                    src/recovered/overlay_u6a_party_before_14a9.c
                                    src/recovered/overlay_u6a_party_after_1601.c
                                    src/recovered/overlay_u6f_vector_merge_032f.c
                                    src/recovered/overlay_u77_weighted_28be.c
                                    src/recovered/overlay_u77_split_17ed.c
                                    src/recovered/overlay_u77_split_17ed_cpu.c
                                    src/recovered/overlay_u77_trade_1734_cpu.c
                                    src/recovered/overlay_u77_wealth_050d_cpu.c
                                    src/recovered/overlay_u1c_sprite_off_2aa2.c
                                    src/recovered/overlay_u1c_clear_box_2b14.c
                                    src/recovered/overlay_u1c_clock_2ac1.c
                                    src/recovered/overlay_u1c_return_0a9f.c
                                    src/recovered/overlay_u1c_compare_and_0aed.c
                                    src/recovered/overlay_u1c_gosub_0111.c
                                    src/recovered/overlay_u1c_goto_00f4.c
                                    src/recovered/overlay_u1c_input_number_0951.c
                                    src/recovered/overlay_u1c_input_string_0994.c
                                    src/recovered/overlay_u1c_vertical_menu_prefix_0f08.c
                                    src/recovered/overlay_u3b0_entry6_1140.c
                                    src/recovered/overlay_u3b0_0874_di_load.c
                                    src/recovered/overlay_u3b0_0877_cmp_al.c
                                    src/recovered/overlay_u3b0_087b_jae.c
                                    src/recovered/overlay_u3b0_087d_les_di.c
                                    src/recovered/overlay_u3b0_0880_es_al_read.c
                                    src/recovered/overlay_u3b0_0883_xor_ah.c
                                    src/recovered/overlay_u3b0_0885_mov_dx_ax.c
                                    src/recovered/overlay_u3b0_0887_ss_di_read.c
                                    src/recovered/overlay_u3b0_088f_add_ax_dx.c
                                    src/recovered/overlay_u3b0_0891_push_ax.c
                                    src/recovered/overlay_u3b0_0895_push_ax.c
                                    src/recovered/overlay_u3b0_088a_ss_al_read.c
                                    src/recovered/overlay_u3b0_088e_cbw.c
                                    src/recovered/overlay_u3b0_08ba_les_di.c
                                    src/recovered/overlay_u3b0_08bd_es_ax_read.c
                                    src/recovered/overlay_u3b0_08c1_es_dx_read.c
                                    src/recovered/overlay_u3b0_08c5_ss_ax_store.c
                                    src/recovered/overlay_u3b0_08c8_ss_dx_store.c
                                    src/recovered/overlay_u3b0_08cb_ss_inc.c
                                    src/recovered/overlay_u3b0_08ce_jmp.c
                                    src/recovered/overlay_u3b0_0892_ss_al_load.c
                                    src/recovered/overlay_u3b0_0896_mov_al_zero.c
                                    src/recovered/overlay_u3b0_0898_push_ax.c
                                    src/recovered/overlay_u3b0_0899_les_di.c
                                    src/recovered/overlay_u3b0_089c_es_al_read.c
                                    src/recovered/overlay_u3b0_089f_xor_ah.c
                                    src/recovered/overlay_u3b0_leaf_0711.c
                                    src/recovered/overlay_u3b0_entry_0969_cpu.c
                                    src/recovered/overlay_u3b0_entry_0a08_cpu.c
                                    src/recovered/overlay_u3b0_entry_07a4_cpu.c
                                    src/recovered/overlay_u7d_entry_05f0_cpu.c
                                    src/recovered/overlay_u7d_heal_0871_cpu.c
                                    src/recovered/overlay_u7d_memorize_0925_cpu.c
                                    src/recovered/overlay_u7d_scribe_09e7_cpu.c
                                    src/recovered/overlay_u3b0_entry_0c33_cpu.c
                                    src/recovered/overlay_u3b0_entry_01da_cpu.c
                                    src/recovered/overlay_u3b0_entry1_0000.c
                                    src/recovered/overlay_u3b0_leaf_0067.c
                                    src/recovered/overlay_u38_sidecar_flag_0918.c
                                    src/recovered/overlay_u38_leaf_2002.c
                                    src/recovered/overlay_u38_target_select_101d.c
                                    src/recovered/overlay_u38_target_mask81_25bc.c
                                    src/recovered/overlay_u38_roll_dispatch_1699.c
                                    src/recovered/overlay_u38_roll_dispatch_16e6.c
                                    src/recovered/overlay_u38_target_reset_2b7d.c
                                    src/recovered/overlay_u38_link_message_2bc8.c
                                    src/recovered/overlay_u38_effect_match_12b2.c
                                    src/recovered/overlay_u38_effect_clear_264b.c
                                    src/recovered/overlay_u38_target_index_gate_2a87.c
                                    src/recovered/overlay_u38_effect_scale_clear_2d88.c
                                    src/recovered/overlay_u38_target_gate_2ae6.c
                                    src/recovered/overlay_u38_link_roll_2b20.c
                                    src/recovered/overlay_u1c_vertical_menu_one_node_0f73.c
                                    src/recovered/overlay_u1c_vertical_menu_null_head_0f73.c
                                    src/recovered/overlay_u1c_vertical_menu_two_node_0f73.c
                                    src/game/economy/clear_five_record_words_and_store_divide_by_five_split.c
                                    src/recovered/overlay_u7f_record_subtract_0020.c
                                    src/recovered/overlay_u7f_clear_0508.c
                                    src/recovered/overlay_u7f_caller_1010.c
                                    src/recovered/overlay_u7f_resource_subtract_0a01.c
                                    src/game/economy/clear_five_pool_dwords_and_store_divide_by_five_split.c
                                    src/recovered/overlay_u7f_party_count_05e0.c
                                    src/recovered/overlay_u7f_state_flags_0f7e.c
                                    src/recovered/overlay_u7f_roll_call_0fde.c
                                    src/recovered/overlay_u7f_roll_prefix_0fd2.c
                                    src/recovered/overlay_u7f_roll_return_0fe3.c
                                    src/recovered/overlay_u7f_roll_composed_0fd2.c
                                    src/recovered/overlay_u77_active_select_27df.c
                                    src/recovered/overlay_u33_byte_flags_08a4.c
                                    src/recovered/overlay_u33_pair_writer_0b97.c
                                    src/recovered/overlay_u33_clipped_writer_0221.c
                                    src/recovered/overlay_u33_stamp_block_02ba.c
                                    src/recovered/overlay_u33_stamp_square_0377.c
                                    src/recovered/overlay_u33_neighbourhood_0810.c
                                    src/recovered/overlay_u86_procvars_3413.c
                                    src/recovered/overlay_u86_record_predicate_323d.c
                                    src/recovered/overlay_u86_shocking_grasp_14c7_cpu.c
                                    src/recovered/overlay_u86_spiritual_hammer_19c3_cpu.c
                                    src/recovered/overlay_u86_invisibility_1a16_cpu.c
                                    src/recovered/overlay_u86_knock_1a4f_cpu.c
                                    src/recovered/overlay_u86_ray_of_enfeeblement_1acc_cpu.c
                                    src/recovered/overlay_u86_bestow_curse_2604_cpu.c
                                    src/recovered/overlay_u86_paralysis_message_2f99_cpu.c
                                    src/recovered/overlay_u86_invisibility_message_302a_cpu.c
                                    src/recovered/overlay_u86_slow_2c09_cpu.c
                                    src/recovered/overlay_u86_burning_hands_1190_cpu.c
                                    src/recovered/overlay_u86_target_filter_0f4f_cpu.c
                                    src/recovered/overlay_u86_status_100f_full.c
                                    src/recovered/overlay_u86_status_2892_full.c
                                    src/recovered/overlay_u86_curse_1040_cpu.c
                                    src/recovered/overlay_u86_protection_1123_cpu.c
                                    src/recovered/overlay_u86_silence_1822_cpu.c
                                    src/recovered/overlay_u86_detection_10e9_cpu.c
                                    src/recovered/overlay_u86_resist_fire_17e9_cpu.c
                                    src/recovered/overlay_u86_reading_message_30a2_cpu.c
                                    src/recovered/overlay_u86_status_1162_full.c
                                    src/recovered/overlay_u86_prayer_24d6_cpu.c
                                    src/recovered/overlay_u86_cause_blindness_225d_cpu.c
                                    src/recovered/overlay_u86_disease_removal_228a_cpu.c
                                    src/recovered/overlay_u86_remove_curse_2540_cpu.c
                                    src/recovered/overlay_u86_item_spell_clear_328a_cpu.c
                                    src/recovered/overlay_u86_cause_disease_234c_cpu.c
                                    src/recovered/overlay_u86_stinking_cloud_1b11_cpu.c
                                    src/recovered/overlay_u86_cure_blindness_2217_cpu.c
                                    src/recovered/overlay_u86_speedy_2e02_cpu.c
                                    src/recovered/overlay_u86_mirror_image_1a8a_cpu.c
                                    src/recovered/overlay_u86_effect_3058_cpu.c
                                    src/recovered/overlay_u86_cause_light_wounds_10a7_cpu.c
                                    src/recovered/overlay_u86_reduce_136e_cpu.c
                                    src/recovered/overlay_u86_friends_13d8_cpu.c
                                    src/recovered/overlay_u86_charm_person_11dd_cpu.c
                                    src/recovered/overlay_u86_enlarge_12a5_cpu.c
                                    src/recovered/overlay_u86_slow_poison_185b_cpu.c
                                    src/recovered/overlay_u86_snake_charm_190f_cpu.c
                                    src/recovered/overlay_u86_magic_missile_1439_cpu.c
    src/recovered/overlay_u86_cure_light_wounds_106b_cpu.c
    src/recovered/overlay_u86_healing_2fd0_cpu.c
    src/recovered/overlay_u86_healing_2e4d_cpu.c
    src/recovered/overlay_u86_strengthen_2ee5_cpu.c
    src/recovered/overlay_u86_restoration_2c43_cpu.c
    src/recovered/overlay_u86_coordinate_effect_2f4d_cpu.c
    src/recovered/overlay_u86_map_target_28bc_cpu.c
    src/recovered/overlay_u86_lightning_bolt_2bb7_cpu.c
                                    src/recovered/overlay_u86_status_1499_full.c
                                    src/recovered/overlay_u86_status_263d_full.c
                                    src/recovered/overlay_u38_effects_install_31a2.c
                                    src/recovered/overlay_u77_stack_189d.c
                                    src/recovered/overlay_u77_stack_189d_cpu.c
                                    src/game/map/preflight_up_grid_boundary.c
                                    src/recovered/overlay_u77_spell_299c.c
                                    src/recovered/overlay_u68_coordinate_writer.c
                                    src/recovered/overlay_u68_entry1.c
                                    src/recovered/overlay_u68_entry1_prefix.c
                                    src/game/party/test_for_positive_signed_indexed_party_byte.c
                                    src/game/map/clear_door_direction_field.c
                                    src/recovered/overlay_u68_roll_gate_0294.c
                                    src/recovered/overlay_u68_tile_step_0818.c
                                    src/recovered/overlay_u1c_loop_3387.c
                                    src/recovered/overlay_u1c_key_branch_33bd.c
                                    src/recovered/overlay_u1c_key_jmp_33ea.c
                                    src/recovered/overlay_u1c_script_load_al_318d.c
                                    src/recovered/overlay_u1c_script_store_al_3190.c
                                    src/recovered/overlay_u1c_script_load_ax_3193.c
                                    src/recovered/overlay_u1c_script_les_di_3196.c
                                    src/recovered/overlay_u1c_script_call_frame_31a4.c
                                    src/recovered/overlay_u1c_script_jmp_31a8.c
                                    src/recovered/overlay_u1c_and_or_0def.c
                                    src/recovered/overlay_u1c_and_or_0def_cpu.c
                                    src/recovered/overlay_u1c_picture_0856.c
                                    src/recovered/overlay_u1c_print_0a09.c src/recovered/overlay_u1c_print_0a09_cpu.c
                                    src/recovered/overlay_u1c_on_goto_18f8.c
                                    src/recovered/overlay_u1c_party_strength_12c6.c
                                    src/recovered/overlay_u1c_store_four_13d7.c
                                    src/recovered/overlay_u1c_random_0234.c
                                    src/recovered/overlay_u1c_random_0234_cpu.c
                                    src/recovered/overlay_u1c_party_stats_1435_cpu.c
                                    src/recovered/overlay_u5e_slot_minimum_1351_cpu.c
                                    src/recovered/overlay_u31_candidate_any_02eb_cpu.c
                                    src/recovered/overlay_u1c_store_frame_13d7_cpu.c
                                    src/recovered/overlay_u1c_ecl_compare_0126_cpu.c
                                    src/recovered/overlay_u1c_party_strength_12c6_cpu.c
                                    src/recovered/overlay_u1c_arith_01a3_cpu.c
                                    src/recovered/overlay_u1c_surprise_16c9_cpu.c
                                    src/recovered/overlay_u1c_party_surprise_1629_cpu.c
                                    src/recovered/overlay_u1c_record_search_2c03_cpu.c
                                    src/recovered/overlay_u6f_party_load.c
                                    src/game/party/increment_nonzero_record_counters_above_thresholds.c
                                    src/recovered/overlay_u9b_record_table_0255.c
                                    src/recovered/overlay_u9b_record_fields_0329.c
                                    src/recovered/overlay_u9b_entry_zero_0000.c
                                    src/recovered/overlay_u5e_party_value_2879.c
                                    src/recovered/overlay_u5e_ally_attack_2998_cpu.c
                                    src/recovered/overlay_u3c2_entry4_057b.c
                                    src/recovered/overlay_u5e_direction_263d.c
                                    src/recovered/overlay_u5e_neighbor_1bf8.c
                                    src/recovered/overlay_u5e_direction_gate_17f6.c
                                    src/recovered/overlay_u5e_direction_match_2574.c
                                    src/recovered/overlay_u5e_half_0e52.c
                                    src/recovered/overlay_u5e_entry2_0123.c
                                    src/recovered/overlay_u5e_member_setup_0000_cpu.c
                                    src/recovered/overlay_u5e_effect_predicate_1085_cpu.c
                                    src/recovered/overlay_u5e_attack_modifier_1b1e_cpu.c
                                    src/recovered/overlay_u5e_effect_39d2_cpu.c
                                    src/recovered/overlay_u1c_arith_01a3.c
                                    src/recovered/overlay_u1c_gettable_0e5e.c
                                    src/recovered/overlay_u1c_gettable_0e5e_cpu.c
                                    src/recovered/overlay_u1c_add_npc_2b7e.c
                                    src/recovered/overlay_u1c_party_surprise_1629.c
                                    src/recovered/overlay_u1c_surprise_16c9.c
                                    src/recovered/overlay_u1c_setup_monster_03b4.c
                                    src/recovered/overlay_u1c_approach_0817.c
                                    src/recovered/overlay_u1c_delay_271f.c
                                    src/recovered/resident_0709_delay_wrapper_0dbe.c
                                    src/recovered/resident_a40_delay_029c.c
                                    src/recovered/resident_a40_delay_029c_cpu.c
                                    src/recovered/ega_hw.c
                                    src/recovered/memory_bus.c
                                    src/recovered/system_fillchar_bus_16a8_cpu.c
                                    src/recovered/resident_0709_delay_wrapper_0dbe_cpu.c
                                    src/recovered/resident_0899_idle_0104_cpu.c
                                    src/recovered/resident_08ae_byte_181a_cpu.c
                                    src/recovered/resident_08ae_table_1742_cpu.c
                                    src/recovered/resident_08ae_table_17ae_cpu.c
                                    src/recovered/system_filecheck_14b6_cpu.c
                                    src/recovered/system_close_1491_cpu.c
                                    src/recovered/system_iocheck_04a9_cpu.c
                                    src/recovered/resident_08ae_state_01a5_cpu.c
                                    src/recovered/resident_08ae_dispatch_00dc_cpu.c
                                    src/recovered/resident_08ae_entry_017b_cpu.c
                                    src/recovered/resident_08ae_delay_006c_cpu.c
                                    src/recovered/resident_08ae_vector_137c_cpu.c
                                    src/recovered/resident_08ae_vector_13b1_cpu.c
                                    src/recovered/system_set_expand_0d12_cpu.c
                                    src/recovered/system_text_write_cpu.c
                                    src/recovered/overlay_u40c_tile_015d_cpu.c src/recovered/overlay_u40c_symbols_003b_cpu.c
                                    src/recovered/resident_03f1_box_0000_cpu.c
                                    src/recovered/overlay_u38_handler_0400_cpu.c
                                    src/recovered/overlay_u38_0b1b_cpu.c
                                    src/recovered/overlay_u38_070f_cpu.c
                                    src/recovered/overlay_u38_05eb_cpu.c
                                    src/recovered/overlay_u3ce_tile_00f1_cpu.c
                                    src/recovered/overlay_u3b6_window_0000_cpu.c
                                    src/recovered/resident_0709_skip_spaces_0714_cpu.c
                                    src/recovered/resident_0709_printer_0768_cpu.c
                                    src/recovered/resident_0709_page_select_00a0_cpu.c
                                    src/recovered/resident_0709_ega_reset_0000_cpu.c
                                    src/recovered/overlay_u1c_horizontal_menu_10d1.c
                                    src/recovered/overlay_u1c_clearmonsters_125d.c
                                    src/recovered/overlay_u25_entry5_0411.c
                                    src/recovered/overlay_u25_step_probe_0482.c
                                    src/recovered/overlay_u25_entry7_0511.c
                                    src/recovered/overlay_u25_entry8_054e.c
                                    src/recovered/overlay_u25_entry18_1a6f.c
                                    src/recovered/overlay_u1c_load_monster_prefix_0450.c
                                    src/recovered/overlay_u1c_load_monster_04af.c
                                    src/recovered/overlay_u3ce_entry4_01c8.c
                                    src/recovered/overlay_u1c_load_monster_tail_0537.c
                                    src/recovered/overlay_u1c_load_character_02e0.c
                                    src/recovered/overlay_u1c_who_2b33.c
                                    src/recovered/overlay_u1c_program_2e10.c
                                    src/recovered/overlay_u3b4_view_refresh_016d.c
                                    src/recovered/overlay_u3b4_entry2_0000.c
                                    src/recovered/overlay_u3b4_entry2_0000_effects.c
                                    src/recovered/resident_video_init_4426.c
                                    src/recovered/resident_palette_2a0d.c
                                    src/recovered/overlay_u6f_entry6_0ec4.c
                                    src/recovered/overlay_u6f_reader_adapter.c
                                    src/recovered/overlay_u1c_exit_0001.c
                                    src/game/map/find_byte_index_in_twenty_one_record_slots.c
                                    src/game/map/find_first_linked_record_with_matching_byte.c
                                    src/game/map/consume_knock_slot_for_door_k_action.c
                                    src/recovered/overlay_u68_movement_flag.c
                                    src/game/map/set_door_state_to_one.c
                                    src/recovered/overlay_u68_map_update_0109_cpu.c
                                    src/recovered/overlay_u68_movement_flag_04df_cpu.c
                                    src/recovered/overlay_u68_entry2_up.c
                                    src/recovered/overlay_u7d_entry1.c
                                    src/recovered/overlay_u7d_carry_02f2.c
                                    src/recovered/overlay_u7d_update_047a_cpu.c
                                    src/recovered/overlay_u7d_update_03a3.c
                                    src/recovered/overlay_u7d_list_timer_0000_cpu.c
                                    src/recovered/system_seed_fullstate_120f.c
                                    src/recovered/system_random_fullstate_11c0.c
                                    src/recovered/system_strstore_fullstate_0b25.c
                                    src/recovered/overlay_u25_compare_strings_1815_cpu.c
                                    src/recovered/overlay_u7f_coin_type_0b93_cpu.c
                                    src/recovered/overlay_u7f_weighted_00a8_cpu.c
                                    src/recovered/overlay_u7f_roll_class_0fd2_cpu.c
                                    src/recovered/overlay_u1c_goto_00f4_cpu.c
                                    src/recovered/overlay_u1c_party_item_scan_266a_cpu.c
                                    src/recovered/overlay_u1c_compare_and_0aed_cpu.c
                                    src/recovered/overlay_u1c_compare_0126_cpu.c
                                    src/recovered/overlay_u1c_text_2e7d_cpu.c
                                    src/recovered/system_runtime_leaves_cpu.c
                                    src/recovered/resident_00ba_damage_2228_cpu.c
                                    src/recovered/overlay_u31_table_value_128d_cpu.c
                                    src/recovered/overlay_u77_party_0901_cpu.c
                                    src/recovered/overlay_u77_weighted_28be_cpu.c
                                    src/recovered/overlay_u3b0_space_scan_cpu.c
                                    src/recovered/overlay_u3b0_item_split_00cb_cpu.c
                                    src/recovered/overlay_u3c2_record_sort_002e_cpu.c
                                    src/recovered/overlay_u3b0_step_scan_0b03_cpu.c
                                    src/recovered/system_longdiv_0a76_cpu.c
                                    src/recovered/system_longmul_0a5b_cpu.c
                                    src/recovered/system_real_cpu.c
                                    src/recovered/overlay_u25_entry20_1cc3_cpu.c
                                    src/recovered/overlay_u25_item_loss_1df0_cpu.c
                                    src/recovered/system_getmem_023f_cpu.c
                                    src/recovered/system_textassign_insert_cpu.c
                                    src/recovered/system_freemem_0254_cpu.c
                                    src/recovered/overlay_u1c_clearmonsters_125d_cpu.c
                                    src/recovered/overlay_u1c_return_0a9f_cpu.c
                                    src/recovered/overlay_u3b0_dispose_11f3_cpu.c
                                    src/recovered/system_string_leaves_cpu.c
                                    src/recovered/system_string_move_leaves_cpu.c
                                    src/recovered/overlay_u38_string_match_cpu.c
                                    src/recovered/overlay_u38_character_compare_1276_cpu.c
                                    src/recovered/overlay_u38_character_loop_11f9_cpu.c
                                    src/recovered/system_str_1366_cpu.c
                                    src/recovered/resident_00ba_0973_cpu.c
                                    src/recovered/resident_00ba_byte_string_1037_cpu.c
                                    src/recovered/resident_00ba_word_string_1073_cpu.c
                                    src/recovered/overlay_u7d_two_digits_0565_cpu.c
                                    src/recovered/system_ioresult_assign_cpu.c
                                    src/recovered/overlay_u25_alloc_1951_cpu.c
                                    src/recovered/overlay_u9e_list_append_0e52_cpu.c
                                    src/recovered/overlay_u1c_on_goto_18f8_cpu.c
                                    src/recovered/overlay_u86_string_node_028d.c
                                    src/recovered/overlay_u86_sidecar_list_044e.c
                                    src/recovered/overlay_u86_list_build_059c_cpu.c
                                    src/recovered/overlay_u86_sidecar_gate_051c_cpu.c
                                    src/recovered/overlay_u1c_gosub_0111_cpu.c
                                    src/recovered/overlay_u6a_string_node_0e37.c
                                    src/recovered/overlay_u20_party_award_0355_cpu.c
                                    src/recovered/overlay_u3b0_cursor_step_0cc5_cpu.c
                                    src/recovered/system_random_bit_fullstate_11d6.c
                                    src/recovered/overlay_u7d_zero.c
                                    src/recovered/overlay_u9e_entry2.c
                                    src/recovered/overlay_u3c6_0cb9_cpu.c
                                    src/game/combat/combat_slot_accessors.c
                                    src/recovered/overlay_u3c6_mov_sp_bp_0062.c
                                    src/recovered/overlay_u3c6_04be_cpu.c
                                    src/recovered/overlay_u3c6_rebuild_03a0.c
                                    src/recovered/overlay_u3c6_caller_10a7_cpu.c
                                    src/recovered/overlay_u3c6_table_pair_0000.c
                                    src/recovered/overlay_u3c6_1298_cpu.c
                                    src/recovered/overlay_u3c6_slot_offsets_0068.c
                                    src/recovered/overlay_u9e_0160.c
                                    src/game/shared/roll_dice.c
                                    src/recovered/overlay_u9e_entry8_fullstate_tail_0e1f.c
                                    src/recovered/overlay_u9e_entry8_fullstate_prefix_0de3.c
                                    src/recovered/overlay_u9e_entry8_fullstate_postcall_0e13.c
                                    src/recovered/overlay_u9e_entry8_fullstate_loop_0e05.c
                                    src/recovered/overlay_u9e_entry8_fullstate_compose_0de3.c
                                    src/recovered/overlay_u9e_entry8_system_call_0e0e.c
                                    src/recovered/overlay_u9e_entry9_roll_latch_0e2e.c
                                    src/recovered/overlay_u2f_party_pick_0131.c
                                    src/recovered/overlay_u38_record_roll_2d38.c
                                    src/recovered/overlay_u33_grid_roll_0000.c
                                    src/recovered/overlay_u33_grid_pair_0d13.c
                                    src/recovered/overlay_u33_grid_bands_0e9e.c
                                    src/recovered/overlay_u33_grid_diagonal_0bde.c
                                    src/recovered/overlay_u33_grid_driver_11b4.c
                                    src/recovered/overlay_u33_cell_claim_1434.c
                                    src/recovered/overlay_u33_place_search_1577.c
                                    src/recovered/overlay_u9e_entry_1081.c
                                    src/recovered/overlay_u9e_entry17_110d.c
                                    src/recovered/overlay_u9e_entry16_10e4.c
                                    src/recovered/resident_route_290b.c
                                    src/recovered/resident_field_08ef.c
                                    src/recovered/resident_field_0973.c
                                    src/recovered/resident_string_0356.c
                                    src/recovered/resident_string_0425.c
                                    src/recovered/overlay_u6f_party_string_chain.c
                                    src/recovered/overlay_u6f_party_filename.c
                                    src/recovered/overlay_u6f_postinsert_02ae.c
                                    src/recovered/overlay_u6f_01b8_write_list.c
                                    src/recovered/overlay_u6f_0010_read_list.c
                                    src/recovered/overlay_u6f_22d5_transition_prompt.c
                                    src/recovered/overlay_u6f_0482_picture_build.c
                                    src/recovered/overlay_u6f_1262_add_npc.c
                                    src/recovered/overlay_u6f_032f_picture_merge.c
                                    src/recovered/slot_a_directory_fullstate.c
                                    src/recovered/slot_a_u6f_02da_decision.c
                                    src/recovered/slot_a_u6f_031f_return.c
                                    src/recovered/slot_a_u6f_19ea_caller.c
                                    src/recovered/slot_a_u6f_1937_precall.c
                                    src/recovered/overlay_u6f_party_insert_1446.c
                                    src/recovered/overlay_u6f_party_insert_1446_dos.c
                                    src/recovered/overlay_u6f_insert_ss_probe.c
                                    src/recovered/overlay_u6f_party_insert_1446_ss.c
                                    src/recovered/overlay_u6f_party_insert_1446_cpu.c
                                    src/recovered/resident_handler_prefix_02e6.c
                                    src/recovered/resident_loader_prefix_0338.c
                                    src/recovered/resident_loader_0553.c
                                    src/recovered/resident_loader_0538.c
                                    src/recovered/resident_loader_0366.c
                                    src/recovered/resident_loader_0268.c
                                    src/recovered/resident_loader_seek_028f.c
                                    src/recovered/resident_loader_read_gate_0291.c
                                    src/recovered/resident_loader_dos_read_029f.c
                                    src/recovered/resident_loader_read_branch_02a1.c
                                    src/recovered/resident_loader_composed_028f.c
                                    src/recovered/resident_loader_0355.c
                                    src/recovered/resident_8ae_dispatch.c
                                    src/recovered/resident_8ae_table_17ae.c
                                    src/recovered/resident_8ae_table_1742.c
                                    src/recovered/resident_time_caller_prefix_08ae_001f.c
                                    src/recovered/resident_time_caller_return_08ae_002a.c
                                    src/recovered/resident_time_caller_08ae_0031.c
                                    src/recovered/resident_time_caller_composed_08ae_001f.c
                                    src/recovered/resident_time_caller_08ae_0033.c
                                    src/recovered/resident_time_caller_08ae_0036.c)
include(cmake/TypedMaps.cmake)
target_include_directories(poolrad_recovered
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/recovered)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(poolrad_formats PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(poolrad_recovered PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(poolrad_format_audit tests/formats/audit.c)
target_link_libraries(poolrad_format_audit PRIVATE poolrad_formats)
add_executable(poolrad_ecl_audit tests/formats/ecl_audit.c)
target_link_libraries(poolrad_ecl_audit PRIVATE poolrad_formats)
add_executable(poolrad_ega_audit tests/formats/ega_audit.c)
target_link_libraries(poolrad_ega_audit PRIVATE poolrad_formats)
add_executable(poolrad_walldef_audit tests/formats/walldef_audit.c)
target_link_libraries(poolrad_walldef_audit PRIVATE poolrad_formats)
add_executable(poolrad_dos_character_audit tests/formats/dos_character_audit.c)
target_link_libraries(poolrad_dos_character_audit PRIVATE poolrad_formats)
add_executable(poolrad_resident_ecl_dax_block_audit
               tests/recovered/audit_resident_ecl_dax_block.c)
target_link_libraries(poolrad_resident_ecl_dax_block_audit PRIVATE
                      poolrad_recovered poolrad_formats)
add_executable(poolrad_resident_dax_rle_audit
               tests/recovered/audit_resident_dax_rle.c)
target_link_libraries(poolrad_resident_dax_rle_audit PRIVATE
                      poolrad_recovered poolrad_formats)

include(CTest)
if(BUILD_TESTING)
    add_executable(poolrad_map_door_route tests/game/map/door_route.c)
    target_link_libraries(poolrad_map_door_route PRIVATE poolrad_recovered)
    if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        target_link_options(poolrad_map_door_route PRIVATE "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/door-route.map")
    endif()
    add_executable(poolrad_slot_a_store_classifier_call_chain_tests tests/replay/test_slot_a_store_classifier_call_chain.c)
    target_link_libraries(poolrad_slot_a_store_classifier_call_chain_tests PRIVATE poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_store_classifier_call_chain_tests COMMAND poolrad_slot_a_store_classifier_call_chain_tests)
    add_executable(poolrad_slot_a_store_classifier_return_chain_tests tests/replay/test_slot_a_store_classifier_return_chain.c)
    target_link_libraries(poolrad_slot_a_store_classifier_return_chain_tests PRIVATE poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_store_classifier_return_chain_tests COMMAND poolrad_slot_a_store_classifier_return_chain_tests)
    add_executable(poolrad_slot_a_store_class1_hook_entry_chain_tests tests/replay/test_slot_a_store_class1_hook_entry_chain.c)
    target_link_libraries(poolrad_slot_a_store_class1_hook_entry_chain_tests PRIVATE poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_store_class1_hook_entry_chain_tests COMMAND poolrad_slot_a_store_class1_hook_entry_chain_tests)
    add_executable(poolrad_slot_a_synthetic_hook_return_chain_tests tests/replay/test_slot_a_synthetic_hook_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_hook_return_chain_tests PRIVATE poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_hook_return_chain_tests COMMAND poolrad_slot_a_synthetic_hook_return_chain_tests)
    add_executable(poolrad_slot_a_synthetic_store_return_chain_tests tests/replay/test_slot_a_synthetic_store_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_store_return_chain_tests PRIVATE poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_store_return_chain_tests COMMAND poolrad_slot_a_synthetic_store_return_chain_tests)
    add_executable(poolrad_slot_a_synthetic_and_return_chain_tests tests/replay/test_slot_a_synthetic_and_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_and_return_chain_tests PRIVATE poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_and_return_chain_tests COMMAND poolrad_slot_a_synthetic_and_return_chain_tests)
    add_executable(poolrad_slot_a_synthetic_dispatch_return_chain_tests tests/replay/test_slot_a_synthetic_dispatch_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_dispatch_return_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_dispatch_return_chain_tests COMMAND poolrad_slot_a_synthetic_dispatch_return_chain_tests)
    add_executable(poolrad_slot_a_post_and_exit_fetch_chain_tests tests/replay/test_slot_a_post_and_exit_fetch_chain.c)
    target_link_libraries(poolrad_slot_a_post_and_exit_fetch_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_post_and_exit_fetch_chain_tests COMMAND poolrad_slot_a_post_and_exit_fetch_chain_tests)
    add_executable(poolrad_slot_a_synthetic_runner_fetch_chain_tests tests/replay/test_slot_a_synthetic_runner_fetch_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_runner_fetch_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_runner_fetch_chain_tests COMMAND poolrad_slot_a_synthetic_runner_fetch_chain_tests)
    add_executable(poolrad_slot_a_synthetic_if_dispatch_chain_tests tests/replay/test_slot_a_synthetic_if_dispatch_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_if_dispatch_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_if_dispatch_chain_tests COMMAND poolrad_slot_a_synthetic_if_dispatch_chain_tests)
    add_executable(poolrad_slot_a_synthetic_if_call_chain_tests tests/replay/test_slot_a_synthetic_if_call_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_if_call_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_if_call_chain_tests COMMAND poolrad_slot_a_synthetic_if_call_chain_tests)
    add_executable(poolrad_slot_a_synthetic_if_prefix_chain_tests tests/replay/test_slot_a_synthetic_if_prefix_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_if_prefix_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_if_prefix_chain_tests COMMAND poolrad_slot_a_synthetic_if_prefix_chain_tests)
    add_executable(poolrad_slot_a_synthetic_skip_entry_chain_tests tests/replay/test_slot_a_synthetic_skip_entry_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_skip_entry_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_skip_entry_chain_tests COMMAND poolrad_slot_a_synthetic_skip_entry_chain_tests)
    add_executable(poolrad_slot_a_synthetic_skip_fetch_chain_tests tests/replay/test_slot_a_synthetic_skip_fetch_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_skip_fetch_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_skip_fetch_chain_tests COMMAND poolrad_slot_a_synthetic_skip_fetch_chain_tests)
    add_executable(poolrad_slot_a_synthetic_skip_selection_chain_tests tests/replay/test_slot_a_synthetic_skip_selection_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_skip_selection_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_skip_selection_chain_tests COMMAND poolrad_slot_a_synthetic_skip_selection_chain_tests)
    add_executable(poolrad_slot_a_synthetic_skip_loader_entry_chain_tests tests/replay/test_slot_a_synthetic_skip_loader_entry_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_skip_loader_entry_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_skip_loader_entry_chain_tests COMMAND poolrad_slot_a_synthetic_skip_loader_entry_chain_tests)
    add_executable(poolrad_slot_a_synthetic_skip_loader_chain_tests tests/replay/test_slot_a_synthetic_skip_loader_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_skip_loader_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_skip_loader_chain_tests COMMAND poolrad_slot_a_synthetic_skip_loader_chain_tests)
    add_executable(poolrad_slot_a_synthetic_skip_return_chain_tests tests/replay/test_slot_a_synthetic_skip_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_skip_return_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_skip_return_chain_tests COMMAND poolrad_slot_a_synthetic_skip_return_chain_tests)
    add_executable(poolrad_slot_a_synthetic_if_return_chain_tests tests/replay/test_slot_a_synthetic_if_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_if_return_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_if_return_chain_tests COMMAND poolrad_slot_a_synthetic_if_return_chain_tests)
    add_executable(poolrad_slot_a_synthetic_if_dispatch_return_chain_tests tests/replay/test_slot_a_synthetic_if_dispatch_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_if_dispatch_return_chain_tests PRIVATE poolrad_slot_a_synthetic_dispatch_return poolrad_slot_a_synthetic_and_return poolrad_slot_a_store_classifier_call poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_if_dispatch_return_chain_tests COMMAND poolrad_slot_a_synthetic_if_dispatch_return_chain_tests)
    add_executable(poolrad_slot_a_and_store_stub_chain_tests tests/replay/test_slot_a_and_store_stub_chain.c)
    target_link_libraries(poolrad_slot_a_and_store_stub_chain_tests PRIVATE poolrad_slot_a_and_store_stub poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_store_stub_chain_tests COMMAND poolrad_slot_a_and_store_stub_chain_tests)
    add_executable(poolrad_slot_a_and_store_call_chain_tests tests/replay/test_slot_a_and_store_call_chain.c)
    target_link_libraries(poolrad_slot_a_and_store_call_chain_tests PRIVATE poolrad_slot_a_and_store_call poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_store_call_chain_tests COMMAND poolrad_slot_a_and_store_call_chain_tests)
    add_executable(poolrad_slot_a_and_store_args_chain_tests tests/replay/test_slot_a_and_store_args_chain.c)
    target_link_libraries(poolrad_slot_a_and_store_args_chain_tests PRIVATE poolrad_slot_a_and_store_args poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_store_args_chain_tests COMMAND poolrad_slot_a_and_store_args_chain_tests)
    add_executable(poolrad_slot_a_and_compare_helper_chain_tests tests/replay/test_slot_a_and_compare_helper_chain.c)
    target_link_libraries(poolrad_slot_a_and_compare_helper_chain_tests PRIVATE poolrad_slot_a_and_compare_helper poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_compare_helper_chain_tests COMMAND poolrad_slot_a_and_compare_helper_chain_tests)
    add_executable(poolrad_slot_a_and_compare_args_chain_tests tests/replay/test_slot_a_and_compare_args_chain.c)
    target_link_libraries(poolrad_slot_a_and_compare_args_chain_tests PRIVATE poolrad_slot_a_and_compare_args poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_compare_args_chain_tests COMMAND poolrad_slot_a_and_compare_args_chain_tests)
    add_executable(poolrad_slot_a_synthetic_and_arithmetic_chain_tests tests/replay/test_slot_a_synthetic_and_arithmetic_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_and_arithmetic_chain_tests PRIVATE poolrad_slot_a_synthetic_and_arithmetic poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_and_arithmetic_chain_tests COMMAND poolrad_slot_a_synthetic_and_arithmetic_chain_tests)
    add_executable(poolrad_slot_a_and_word_helper_chain_tests tests/replay/test_slot_a_and_word_helper_chain.c)
    target_link_libraries(poolrad_slot_a_and_word_helper_chain_tests PRIVATE poolrad_slot_a_and_word_helper poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_word_helper_chain_tests COMMAND poolrad_slot_a_and_word_helper_chain_tests)
    add_executable(poolrad_slot_a_and_return_args_chain_tests tests/replay/test_slot_a_and_return_args_chain.c)
    target_link_libraries(poolrad_slot_a_and_return_args_chain_tests PRIVATE poolrad_slot_a_and_return_args poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_return_args_chain_tests COMMAND poolrad_slot_a_and_return_args_chain_tests)
    add_executable(poolrad_slot_a_synthetic_reader_return_chain_tests tests/replay/test_slot_a_synthetic_reader_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_reader_return_chain_tests PRIVATE poolrad_slot_a_synthetic_reader_return poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_reader_return_chain_tests COMMAND poolrad_slot_a_synthetic_reader_return_chain_tests)
    add_executable(poolrad_slot_a_synthetic_loadword_return_chain_tests tests/replay/test_slot_a_synthetic_loadword_return_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_loadword_return_chain_tests PRIVATE poolrad_slot_a_synthetic_loadword_return poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_loadword_return_chain_tests COMMAND poolrad_slot_a_synthetic_loadword_return_chain_tests)
    add_executable(poolrad_slot_a_synthetic_cell_read_chain_tests tests/replay/test_slot_a_synthetic_cell_read_chain.c)
    target_link_libraries(poolrad_slot_a_synthetic_cell_read_chain_tests PRIVATE poolrad_slot_a_synthetic_cell_read poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_synthetic_cell_read_chain_tests COMMAND poolrad_slot_a_synthetic_cell_read_chain_tests)
    add_executable(poolrad_slot_a_loadword_index_chain_tests tests/replay/test_slot_a_loadword_index_chain.c)
    target_link_libraries(poolrad_slot_a_loadword_index_chain_tests PRIVATE poolrad_slot_a_loadword_index poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_loadword_index_chain_tests COMMAND poolrad_slot_a_loadword_index_chain_tests)
    add_executable(poolrad_slot_a_loadword_class4_chain_tests tests/replay/test_slot_a_loadword_class4_chain.c)
    target_link_libraries(poolrad_slot_a_loadword_class4_chain_tests PRIVATE poolrad_slot_a_loadword_class4 poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_loadword_class4_chain_tests COMMAND poolrad_slot_a_loadword_class4_chain_tests)
    add_executable(poolrad_slot_a_loadword_classifier_chain_tests tests/replay/test_slot_a_loadword_classifier_chain.c)
    target_link_libraries(poolrad_slot_a_loadword_classifier_chain_tests PRIVATE poolrad_slot_a_loadword_classifier poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_loadword_classifier_chain_tests COMMAND poolrad_slot_a_loadword_classifier_chain_tests)
    add_executable(poolrad_slot_a_loadword_classifier_call_chain_tests tests/replay/test_slot_a_loadword_classifier_call_chain.c)
    target_link_libraries(poolrad_slot_a_loadword_classifier_call_chain_tests PRIVATE poolrad_slot_a_loadword_classifier_call poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_loadword_classifier_call_chain_tests COMMAND poolrad_slot_a_loadword_classifier_call_chain_tests)
    add_executable(poolrad_slot_a_and_loadword_call_chain_tests tests/replay/test_slot_a_and_loadword_call_chain.c)
    target_link_libraries(poolrad_slot_a_and_loadword_call_chain_tests PRIVATE poolrad_slot_a_and_loadword_call poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_loadword_call_chain_tests COMMAND poolrad_slot_a_and_loadword_call_chain_tests)
    add_executable(poolrad_slot_a_and_reader_address_chain_tests tests/replay/test_slot_a_and_reader_address_chain.c)
    target_link_libraries(poolrad_slot_a_and_reader_address_chain_tests PRIVATE poolrad_slot_a_and_reader_address poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_reader_address_chain_tests COMMAND poolrad_slot_a_and_reader_address_chain_tests)
    add_executable(poolrad_slot_a_and_reader_tag_chain_tests tests/replay/test_slot_a_and_reader_tag_chain.c)
    target_link_libraries(poolrad_slot_a_and_reader_tag_chain_tests PRIVATE poolrad_slot_a_and_reader_tag poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_reader_tag_chain_tests COMMAND poolrad_slot_a_and_reader_tag_chain_tests)
    add_executable(poolrad_slot_a_and_reader_bytes_chain_tests tests/replay/test_slot_a_and_reader_bytes_chain.c)
    target_link_libraries(poolrad_slot_a_and_reader_bytes_chain_tests PRIVATE poolrad_slot_a_and_reader_bytes poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_reader_bytes_chain_tests COMMAND poolrad_slot_a_and_reader_bytes_chain_tests)
    add_executable(poolrad_slot_a_and_reader_prefix_chain_tests tests/replay/test_slot_a_and_reader_prefix_chain.c)
    target_link_libraries(poolrad_slot_a_and_reader_prefix_chain_tests PRIVATE poolrad_slot_a_and_reader_prefix poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_reader_prefix_chain_tests COMMAND poolrad_slot_a_and_reader_prefix_chain_tests)
    add_executable(poolrad_slot_a_and_second_stub_chain_tests tests/replay/test_slot_a_and_second_stub_chain.c)
    target_link_libraries(poolrad_slot_a_and_second_stub_chain_tests PRIVATE poolrad_slot_a_and_second_stub poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_second_stub_chain_tests COMMAND poolrad_slot_a_and_second_stub_chain_tests)
    add_executable(poolrad_slot_a_and_second_call_chain_tests tests/replay/test_slot_a_and_second_call_chain.c)
    target_link_libraries(poolrad_slot_a_and_second_call_chain_tests PRIVATE poolrad_slot_a_and_second_call poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_second_call_chain_tests COMMAND poolrad_slot_a_and_second_call_chain_tests)
    add_executable(poolrad_slot_a_and_first_value_chain_tests tests/replay/test_slot_a_and_first_value_chain.c)
    target_link_libraries(poolrad_slot_a_and_first_value_chain_tests PRIVATE poolrad_slot_a_and_first_value poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_first_value_chain_tests COMMAND poolrad_slot_a_and_first_value_chain_tests)
    add_executable(poolrad_slot_a_and_loader_chain_tests tests/replay/test_slot_a_and_loader_chain.c)
    target_link_libraries(poolrad_slot_a_and_loader_chain_tests PRIVATE poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_loader_chain_tests COMMAND poolrad_slot_a_and_loader_chain_tests)
    add_executable(poolrad_slot_a_and_loader_call_chain_tests tests/replay/test_slot_a_and_loader_call_chain.c)
    target_link_libraries(poolrad_slot_a_and_loader_call_chain_tests PRIVATE poolrad_slot_a_and_loader_call poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_loader_call_chain_tests COMMAND poolrad_slot_a_and_loader_call_chain_tests)
    add_executable(poolrad_slot_a_and_prefix_chain_tests tests/replay/test_slot_a_and_prefix_chain.c)
    target_link_libraries(poolrad_slot_a_and_prefix_chain_tests PRIVATE poolrad_slot_a_and_handler_prefix poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_prefix_chain_tests COMMAND poolrad_slot_a_and_prefix_chain_tests)
    add_executable(poolrad_slot_a_and_dispatch_chain_tests tests/replay/test_slot_a_and_dispatch_chain.c)
    target_link_libraries(poolrad_slot_a_and_dispatch_chain_tests PRIVATE poolrad_slot_a_and_dispatch poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_and_dispatch_chain_tests COMMAND poolrad_slot_a_and_dispatch_chain_tests)
    add_executable(poolrad_slot_a_goto_return_chain_tests tests/replay/test_slot_a_goto_return_chain.c)
    target_link_libraries(poolrad_slot_a_goto_return_chain_tests PRIVATE poolrad_slot_a_goto_dispatch_return poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_goto_return_chain_tests COMMAND poolrad_slot_a_goto_return_chain_tests)
    add_executable(poolrad_slot_a_goto_body_chain_tests tests/replay/test_slot_a_goto_body_chain.c)
    target_link_libraries(poolrad_slot_a_goto_body_chain_tests PRIVATE poolrad_slot_a_goto_body poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_goto_body_chain_tests COMMAND poolrad_slot_a_goto_body_chain_tests)
    add_executable(poolrad_slot_a_goto_dispatch_chain_tests tests/replay/test_slot_a_goto_dispatch_chain.c)
    target_link_libraries(poolrad_slot_a_goto_dispatch_chain_tests PRIVATE poolrad_slot_a_goto_dispatch poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_goto_dispatch_chain_tests COMMAND poolrad_slot_a_goto_dispatch_chain_tests)
    add_executable(poolrad_slot_a_if_equal_chain_tests tests/replay/test_slot_a_if_equal_chain.c)
    target_link_libraries(poolrad_slot_a_if_equal_chain_tests PRIVATE poolrad_slot_a_if_equal_path poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_equal_chain_tests COMMAND poolrad_slot_a_if_equal_chain_tests)
    add_executable(poolrad_slot_a_compare_6dd5_chain_tests tests/replay/test_slot_a_compare_6dd5_chain.c)
    target_link_libraries(poolrad_slot_a_compare_6dd5_chain_tests PRIVATE poolrad_slot_a_compare_6dd5_slot poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_6dd5_chain_tests COMMAND poolrad_slot_a_compare_6dd5_chain_tests)
    add_executable(poolrad_slot_a_compare_9934_loader_chain_tests tests/replay/test_slot_a_compare_9934_loader_chain.c)
    target_link_libraries(poolrad_slot_a_compare_9934_loader_chain_tests PRIVATE poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_9934_loader_chain_tests COMMAND poolrad_slot_a_compare_9934_loader_chain_tests)
    add_executable(poolrad_slot_a_save_49fe_return_chain_tests tests/replay/test_slot_a_save_49fe_return_chain.c)
    target_link_libraries(poolrad_slot_a_save_49fe_return_chain_tests PRIVATE poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_49fe_return_chain_tests COMMAND poolrad_slot_a_save_49fe_return_chain_tests)
    add_executable(poolrad_slot_a_save_49fe_body_chain_tests tests/replay/test_slot_a_save_49fe_body_chain.c)
    target_link_libraries(poolrad_slot_a_save_49fe_body_chain_tests PRIVATE poolrad_slot_a_save_49fe_store poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_49fe_body_chain_tests COMMAND poolrad_slot_a_save_49fe_body_chain_tests)
    add_executable(poolrad_slot_a_save_49fe_dispatch_chain_tests tests/replay/test_slot_a_save_49fe_dispatch_chain.c)
    target_link_libraries(poolrad_slot_a_save_49fe_dispatch_chain_tests PRIVATE poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_49fe_dispatch_chain_tests COMMAND poolrad_slot_a_save_49fe_dispatch_chain_tests)
    add_executable(poolrad_slot_a_save_retained_shape_chain_tests tests/replay/test_slot_a_save_retained_shape_chain.c)
    target_link_libraries(poolrad_slot_a_save_retained_shape_chain_tests PRIVATE poolrad_slot_a_save_6e7d_slot poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_retained_shape_chain_tests COMMAND poolrad_slot_a_save_retained_shape_chain_tests)
    add_executable(poolrad_slot_a_save_49fd_return_chain_tests tests/replay/test_slot_a_save_49fd_return_chain.c)
    target_link_libraries(poolrad_slot_a_save_49fd_return_chain_tests PRIVATE poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_49fd_return_chain_tests COMMAND poolrad_slot_a_save_49fd_return_chain_tests)
    add_executable(poolrad_slot_a_save_49fd_store_chain_tests tests/replay/test_slot_a_save_49fd_store_chain.c)
    target_link_libraries(poolrad_slot_a_save_49fd_store_chain_tests PRIVATE poolrad_slot_a_save_49fd_store poolrad_slot_a_save_store_args poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_49fd_store_chain_tests COMMAND poolrad_slot_a_save_49fd_store_chain_tests)
    add_executable(poolrad_slot_a_next_save_value_chain_tests tests/replay/test_slot_a_next_save_value_chain.c)
    target_link_libraries(poolrad_slot_a_next_save_value_chain_tests PRIVATE poolrad_slot_a_save_word_args poolrad_slot_a_save_word_helper poolrad_slot_a_save_tag_branch poolrad_slot_a_save_slot_value poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_next_save_value_chain_tests COMMAND poolrad_slot_a_next_save_value_chain_tests)
    add_executable(poolrad_slot_a_next_save_loader_chain_tests tests/replay/test_slot_a_next_save_loader_chain.c)
    target_link_libraries(poolrad_slot_a_next_save_loader_chain_tests PRIVATE poolrad_slot_a_save_handler_prefix poolrad_slot_a_save_loader_call poolrad_slot_a_save_loader_compose poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_next_save_loader_chain_tests COMMAND poolrad_slot_a_next_save_loader_chain_tests)
    add_executable(poolrad_slot_a_next_save_dispatch_chain_tests tests/replay/test_slot_a_next_save_dispatch_chain.c)
    target_link_libraries(poolrad_slot_a_next_save_dispatch_chain_tests PRIVATE poolrad_slot_a_dispatch_save_select poolrad_slot_a_save_call_frame poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_next_save_dispatch_chain_tests COMMAND poolrad_slot_a_next_save_dispatch_chain_tests)
    add_executable(poolrad_slot_a_if_runner_next_chain_tests tests/replay/test_slot_a_if_runner_next_chain.c)
    target_link_libraries(poolrad_slot_a_if_runner_next_chain_tests PRIVATE poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_runner_next_chain_tests COMMAND poolrad_slot_a_if_runner_next_chain_tests)
    add_executable(poolrad_slot_a_if_dispatch_return_chain_tests tests/replay/test_slot_a_if_dispatch_return_chain.c)
    target_link_libraries(poolrad_slot_a_if_dispatch_return_chain_tests PRIVATE poolrad_slot_a_if_dispatch_return poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_dispatch_return_chain_tests COMMAND poolrad_slot_a_if_dispatch_return_chain_tests)
    add_executable(poolrad_slot_a_if_return_chain_tests tests/replay/test_slot_a_if_return_chain.c)
    target_link_libraries(poolrad_slot_a_if_return_chain_tests PRIVATE poolrad_slot_a_if_return poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_return_chain_tests COMMAND poolrad_slot_a_if_return_chain_tests)
    add_executable(poolrad_slot_a_skip_return_chain_tests tests/replay/test_slot_a_skip_return_chain.c)
    target_link_libraries(poolrad_slot_a_skip_return_chain_tests PRIVATE poolrad_slot_a_skip_return poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_skip_return_chain_tests COMMAND poolrad_slot_a_skip_return_chain_tests)
    add_executable(poolrad_slot_a_skip_loader_body_chain_tests tests/replay/test_slot_a_skip_loader_body_chain.c)
    target_link_libraries(poolrad_slot_a_skip_loader_body_chain_tests PRIVATE poolrad_slot_a_skip_loader_body poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_skip_loader_body_chain_tests COMMAND poolrad_slot_a_skip_loader_body_chain_tests)
    add_executable(poolrad_slot_a_skip_loader_entry_chain_tests tests/replay/test_slot_a_skip_loader_entry_chain.c)
    target_link_libraries(poolrad_slot_a_skip_loader_entry_chain_tests PRIVATE poolrad_slot_a_skip_loader_entry poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_skip_loader_entry_chain_tests COMMAND poolrad_slot_a_skip_loader_entry_chain_tests)
    add_executable(poolrad_slot_a_skip_selection_chain_tests tests/replay/test_slot_a_skip_selection_chain.c)
    target_link_libraries(poolrad_slot_a_skip_selection_chain_tests PRIVATE poolrad_slot_a_skip_selection poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_skip_selection_chain_tests COMMAND poolrad_slot_a_skip_selection_chain_tests)
    add_executable(poolrad_slot_a_skip_fetch_chain_tests tests/replay/test_slot_a_skip_fetch_chain.c)
    target_link_libraries(poolrad_slot_a_skip_fetch_chain_tests PRIVATE poolrad_slot_a_skip_fetch poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_skip_fetch_chain_tests COMMAND poolrad_slot_a_skip_fetch_chain_tests)
    add_executable(poolrad_slot_a_if_skip_entry_chain_tests tests/replay/test_slot_a_if_skip_entry_chain.c)
    target_link_libraries(poolrad_slot_a_if_skip_entry_chain_tests PRIVATE poolrad_slot_a_if_skip_entry poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_skip_entry_chain_tests COMMAND poolrad_slot_a_if_skip_entry_chain_tests)
    add_executable(poolrad_slot_a_if_handler_prefix_chain_tests tests/replay/test_slot_a_if_handler_prefix_chain.c)
    target_link_libraries(poolrad_slot_a_if_handler_prefix_chain_tests PRIVATE poolrad_slot_a_if_handler_prefix poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_handler_prefix_chain_tests COMMAND poolrad_slot_a_if_handler_prefix_chain_tests)
    add_executable(poolrad_slot_a_if_call_chain_tests tests/replay/test_slot_a_if_call_chain.c)
    target_link_libraries(poolrad_slot_a_if_call_chain_tests PRIVATE poolrad_slot_a_if_call poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_call_chain_tests COMMAND poolrad_slot_a_if_call_chain_tests)
    add_executable(poolrad_slot_a_if_later_dispatch_chain_tests tests/replay/test_slot_a_if_later_dispatch_chain.c)
    target_link_libraries(poolrad_slot_a_if_later_dispatch_chain_tests PRIVATE poolrad_slot_a_if_later_dispatch poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_later_dispatch_chain_tests COMMAND poolrad_slot_a_if_later_dispatch_chain_tests)
    add_executable(poolrad_slot_a_if_dispatch_prefix_chain_tests tests/replay/test_slot_a_if_dispatch_prefix_chain.c)
    target_link_libraries(poolrad_slot_a_if_dispatch_prefix_chain_tests PRIVATE poolrad_slot_a_if_dispatch_prefix poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_if_dispatch_prefix_chain_tests COMMAND poolrad_slot_a_if_dispatch_prefix_chain_tests)
    add_executable(poolrad_slot_a_compare_runner_next_chain_tests tests/replay/test_slot_a_compare_runner_next_chain.c)
    target_link_libraries(poolrad_slot_a_compare_runner_next_chain_tests PRIVATE poolrad_slot_a_compare_runner_next poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_runner_next_chain_tests COMMAND poolrad_slot_a_compare_runner_next_chain_tests)
    add_executable(poolrad_slot_a_compare_dispatch_return_chain_tests tests/replay/test_slot_a_compare_dispatch_return_chain.c)
    target_link_libraries(poolrad_slot_a_compare_dispatch_return_chain_tests PRIVATE poolrad_slot_a_compare_dispatch_return poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_dispatch_return_chain_tests COMMAND poolrad_slot_a_compare_dispatch_return_chain_tests)
    add_executable(poolrad_slot_a_compare_return_chain_tests tests/replay/test_slot_a_compare_return_chain.c)
    target_link_libraries(poolrad_slot_a_compare_return_chain_tests PRIVATE poolrad_slot_a_compare_return poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_return_chain_tests COMMAND poolrad_slot_a_compare_return_chain_tests)
    add_executable(poolrad_slot_a_compare_word_effects_chain_tests tests/replay/test_slot_a_compare_word_effects_chain.c)
    target_link_libraries(poolrad_slot_a_compare_word_effects_chain_tests PRIVATE poolrad_slot_a_compare_word_effects poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_word_effects_chain_tests COMMAND poolrad_slot_a_compare_word_effects_chain_tests)
    add_executable(poolrad_slot_a_compare_second_slot_chain_tests tests/replay/test_slot_a_compare_second_slot_chain.c)
    target_link_libraries(poolrad_slot_a_compare_second_slot_chain_tests PRIVATE poolrad_slot_a_compare_second_slot poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_second_slot_chain_tests COMMAND poolrad_slot_a_compare_second_slot_chain_tests)
    add_executable(poolrad_slot_a_compare_first_slot_tests tests/replay/test_slot_a_compare_first_slot.c)
    target_link_libraries(poolrad_slot_a_compare_first_slot_tests PRIVATE poolrad_slot_a_compare_first_slot)
    add_test(NAME poolrad_slot_a_compare_first_slot_tests COMMAND poolrad_slot_a_compare_first_slot_tests)
    add_executable(poolrad_slot_a_compare_first_slot_chain_tests tests/replay/test_slot_a_compare_first_slot_chain.c)
    target_link_libraries(poolrad_slot_a_compare_first_slot_chain_tests PRIVATE poolrad_slot_a_compare_first_slot poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_first_slot_chain_tests COMMAND poolrad_slot_a_compare_first_slot_chain_tests)
    add_executable(poolrad_slot_a_compare_tag_unit_tests tests/replay/test_slot_a_compare_tag_tests.c)
    target_link_libraries(poolrad_slot_a_compare_tag_unit_tests PRIVATE poolrad_slot_a_compare_tag_tests)
    add_test(NAME poolrad_slot_a_compare_tag_unit_tests COMMAND poolrad_slot_a_compare_tag_unit_tests)
    add_executable(poolrad_slot_a_compare_tag_chain_tests tests/replay/test_slot_a_compare_tag_chain.c)
    target_link_libraries(poolrad_slot_a_compare_tag_chain_tests PRIVATE poolrad_slot_a_compare_tag_tests poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_tag_chain_tests COMMAND poolrad_slot_a_compare_tag_chain_tests)
    add_executable(poolrad_slot_a_compare_loader_tests tests/replay/test_slot_a_compare_loader.c)
    target_link_libraries(poolrad_slot_a_compare_loader_tests PRIVATE poolrad_slot_a_compare_loader)
    add_test(NAME poolrad_slot_a_compare_loader_tests COMMAND poolrad_slot_a_compare_loader_tests)
    add_executable(poolrad_slot_a_compare_loader_chain_tests tests/replay/test_slot_a_compare_loader_chain.c)
    target_link_libraries(poolrad_slot_a_compare_loader_chain_tests PRIVATE poolrad_slot_a_compare_loader poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_loader_chain_tests COMMAND poolrad_slot_a_compare_loader_chain_tests)
    add_executable(poolrad_slot_a_compare_handler_prefix_tests tests/replay/test_slot_a_compare_handler_prefix.c)
    target_link_libraries(poolrad_slot_a_compare_handler_prefix_tests PRIVATE poolrad_slot_a_compare_handler_prefix)
    add_test(NAME poolrad_slot_a_compare_handler_prefix_tests COMMAND poolrad_slot_a_compare_handler_prefix_tests)
    add_executable(poolrad_slot_a_compare_handler_chain_tests tests/replay/test_slot_a_compare_handler_chain.c)
    target_link_libraries(poolrad_slot_a_compare_handler_chain_tests PRIVATE poolrad_slot_a_compare_handler_prefix poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_handler_chain_tests COMMAND poolrad_slot_a_compare_handler_chain_tests)
    add_executable(poolrad_slot_a_compare_dispatch_tests tests/replay/test_slot_a_compare_dispatch.c)
    target_link_libraries(poolrad_slot_a_compare_dispatch_tests PRIVATE poolrad_slot_a_compare_dispatch)
    add_test(NAME poolrad_slot_a_compare_dispatch_tests COMMAND poolrad_slot_a_compare_dispatch_tests)
    add_executable(poolrad_slot_a_compare_dispatch_chain_tests tests/replay/test_slot_a_compare_dispatch_chain.c)
    target_link_libraries(poolrad_slot_a_compare_dispatch_chain_tests PRIVATE poolrad_slot_a_compare_dispatch poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_compare_dispatch_chain_tests COMMAND poolrad_slot_a_compare_dispatch_chain_tests)
    add_executable(poolrad_slot_a_runner_opcode_fetch_tests tests/replay/test_slot_a_runner_opcode_fetch.c)
    target_link_libraries(poolrad_slot_a_runner_opcode_fetch_tests PRIVATE poolrad_slot_a_runner_opcode_fetch)
    add_test(NAME poolrad_slot_a_runner_opcode_fetch_tests COMMAND poolrad_slot_a_runner_opcode_fetch_tests)
    add_executable(poolrad_slot_a_runner_fetch_chain_tests tests/replay/test_slot_a_runner_fetch_chain.c)
    target_link_libraries(poolrad_slot_a_runner_fetch_chain_tests PRIVATE poolrad_slot_a_runner_opcode_fetch poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_runner_fetch_chain_tests COMMAND poolrad_slot_a_runner_fetch_chain_tests)
    add_executable(poolrad_slot_a_runner_opcode_prefix_tests tests/replay/test_slot_a_runner_opcode_prefix.c)
    target_link_libraries(poolrad_slot_a_runner_opcode_prefix_tests PRIVATE poolrad_slot_a_runner_opcode_prefix)
    add_test(NAME poolrad_slot_a_runner_opcode_prefix_tests COMMAND poolrad_slot_a_runner_opcode_prefix_tests)
    add_executable(poolrad_slot_a_runner_opcode_chain_tests tests/replay/test_slot_a_runner_opcode_chain.c)
    target_link_libraries(poolrad_slot_a_runner_opcode_chain_tests PRIVATE poolrad_slot_a_runner_opcode_prefix poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_runner_opcode_chain_tests COMMAND poolrad_slot_a_runner_opcode_chain_tests)
    add_executable(poolrad_slot_a_save_runner_loop_tests tests/replay/test_slot_a_save_runner_loop.c)
    target_link_libraries(poolrad_slot_a_save_runner_loop_tests PRIVATE poolrad_slot_a_save_runner_loop)
    add_test(NAME poolrad_slot_a_save_runner_loop_tests COMMAND poolrad_slot_a_save_runner_loop_tests)
    add_executable(poolrad_slot_a_save_runner_loop_chain_tests tests/replay/test_slot_a_save_runner_loop_chain.c)
    target_link_libraries(poolrad_slot_a_save_runner_loop_chain_tests PRIVATE poolrad_slot_a_save_runner_loop poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_runner_loop_chain_tests COMMAND poolrad_slot_a_save_runner_loop_chain_tests)
    add_executable(poolrad_slot_a_save_runner_chain_tests tests/replay/test_slot_a_save_runner_chain.c)
    target_link_libraries(poolrad_slot_a_save_runner_chain_tests PRIVATE poolrad_slot_a_save_runner_jump poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_runner_chain_tests COMMAND poolrad_slot_a_save_runner_chain_tests)
    add_executable(poolrad_slot_a_save_dispatch_return_tests tests/replay/test_slot_a_save_dispatch_return.c)
    target_link_libraries(poolrad_slot_a_save_dispatch_return_tests PRIVATE poolrad_slot_a_save_dispatch_return)
    add_test(NAME poolrad_slot_a_save_dispatch_return_tests COMMAND poolrad_slot_a_save_dispatch_return_tests)
    add_executable(poolrad_slot_a_save_dispatch_chain_tests tests/replay/test_slot_a_save_dispatch_chain.c)
    target_link_libraries(poolrad_slot_a_save_dispatch_chain_tests PRIVATE poolrad_slot_a_save_dispatch_return poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_save_dispatch_chain_tests COMMAND poolrad_slot_a_save_dispatch_chain_tests)
    add_executable(poolrad_slot_a_save_epilogue_tests tests/replay/test_slot_a_save_epilogue.c)
    target_link_libraries(poolrad_slot_a_save_epilogue_tests PRIVATE poolrad_slot_a_save_epilogue)
    add_test(NAME poolrad_slot_a_save_epilogue_tests COMMAND poolrad_slot_a_save_epilogue_tests)
    add_executable(poolrad_slot_a_first_save_return_tests tests/replay/test_slot_a_first_save_return.c)
    target_link_libraries(poolrad_slot_a_first_save_return_tests PRIVATE poolrad_slot_a_save_epilogue poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_first_save_return_tests COMMAND poolrad_slot_a_first_save_return_tests)
    add_executable(poolrad_slot_a_first_save_compose_tests tests/replay/test_slot_a_first_save_compose.c)
    target_link_libraries(poolrad_slot_a_first_save_compose_tests PRIVATE poolrad_slot_a_first_save_compose)
    add_test(NAME poolrad_slot_a_first_save_compose_tests COMMAND poolrad_slot_a_first_save_compose_tests)
    add_executable(poolrad_resident_0709_clear_0dd3_cpu_tests
                   tests/recovered/test_resident_0709_clear_0dd3_cpu.c)
    target_link_libraries(poolrad_resident_0709_clear_0dd3_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_clear_0dd3_cpu_tests
             COMMAND poolrad_resident_0709_clear_0dd3_cpu_tests)
    add_executable(poolrad_resident_0709_rect_fill_00b7_cpu_tests
                   tests/recovered/test_resident_0709_rect_fill_00b7_cpu.c)
    target_link_libraries(poolrad_resident_0709_rect_fill_00b7_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_rect_fill_00b7_cpu_tests
             COMMAND poolrad_resident_0709_rect_fill_00b7_cpu_tests)
    add_executable(poolrad_resident_00ba_window_16ec_cpu_tests
                   tests/recovered/test_resident_00ba_window_16ec_cpu.c)
    target_link_libraries(poolrad_resident_00ba_window_16ec_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_window_16ec_cpu_tests
             COMMAND poolrad_resident_00ba_window_16ec_cpu_tests)

    add_executable(poolrad_resident_00ba_clear_17e3_cpu_tests
                   tests/recovered/test_resident_00ba_clear_17e3_cpu.c)
    target_link_libraries(poolrad_resident_00ba_clear_17e3_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_clear_17e3_cpu_tests
             COMMAND poolrad_resident_00ba_clear_17e3_cpu_tests)
    add_executable(poolrad_resident_03f1_clear_0137_cpu_tests
                   tests/recovered/test_resident_03f1_clear_0137_cpu.c)
    target_link_libraries(poolrad_resident_03f1_clear_0137_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_03f1_clear_0137_cpu_tests
             COMMAND poolrad_resident_03f1_clear_0137_cpu_tests)
    add_executable(poolrad_resident_00ba_display_1693_cpu_tests
                   tests/recovered/test_resident_00ba_display_1693_cpu.c)
    target_link_libraries(poolrad_resident_00ba_display_1693_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_display_1693_cpu_tests
             COMMAND poolrad_resident_00ba_display_1693_cpu_tests)
    add_executable(poolrad_resident_00ba_display_1816_cpu_tests
                   tests/recovered/test_resident_00ba_display_1816_cpu.c)
    target_link_libraries(poolrad_resident_00ba_display_1816_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_display_1816_cpu_tests
             COMMAND poolrad_resident_00ba_display_1816_cpu_tests)
    add_executable(poolrad_resident_0709_screen_0cab_cpu_tests
                   tests/recovered/test_resident_0709_screen_0cab_cpu.c)
    target_link_libraries(poolrad_resident_0709_screen_0cab_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_screen_0cab_cpu_tests
             COMMAND poolrad_resident_0709_screen_0cab_cpu_tests)
    add_executable(poolrad_resident_0709_space_05eb_cpu_tests
                   tests/recovered/test_resident_0709_space_05eb_cpu.c)
    target_link_libraries(poolrad_resident_0709_space_05eb_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_space_05eb_cpu_tests
             COMMAND poolrad_resident_0709_space_05eb_cpu_tests)
    add_executable(poolrad_resident_0709_text_06a7_cpu_tests
                   tests/recovered/test_resident_0709_text_06a7_cpu.c)
    target_link_libraries(poolrad_resident_0709_text_06a7_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_text_06a7_cpu_tests
             COMMAND poolrad_resident_0709_text_06a7_cpu_tests)
    add_executable(poolrad_dos_gettime_00a2_cpu_tests
                   tests/recovered/test_dos_gettime_00a2_cpu.c)
    target_link_libraries(poolrad_dos_gettime_00a2_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_dos_gettime_00a2_cpu_tests
             COMMAND poolrad_dos_gettime_00a2_cpu_tests)
    add_executable(poolrad_system_paramstr_16bc_cpu_tests
                   tests/recovered/test_system_paramstr_16bc_cpu.c)
    target_link_libraries(poolrad_system_paramstr_16bc_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_paramstr_16bc_cpu_tests
             COMMAND poolrad_system_paramstr_16bc_cpu_tests)
    add_executable(poolrad_system_val_13b1_cpu_tests
                   tests/recovered/test_system_val_13b1_cpu.c)
    target_link_libraries(poolrad_system_val_13b1_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_val_13b1_cpu_tests
             COMMAND poolrad_system_val_13b1_cpu_tests)
    add_executable(poolrad_system_reset_1410_cpu_tests
                   tests/recovered/test_system_reset_1410_cpu.c)
    target_link_libraries(poolrad_system_reset_1410_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_reset_1410_cpu_tests
             COMMAND poolrad_system_reset_1410_cpu_tests)
    add_executable(poolrad_system_seek_1563_cpu_tests
                   tests/recovered/test_system_seek_1563_cpu.c)
    target_link_libraries(poolrad_system_seek_1563_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_seek_1563_cpu_tests
             COMMAND poolrad_system_seek_1563_cpu_tests)
    add_executable(poolrad_system_blockread_14fb_cpu_tests
                   tests/recovered/test_system_blockread_14fb_cpu.c)
    target_link_libraries(poolrad_system_blockread_14fb_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_blockread_14fb_cpu_tests
             COMMAND poolrad_system_blockread_14fb_cpu_tests)
    add_executable(poolrad_system_filepos_1593_cpu_tests
                   tests/recovered/test_system_filepos_1593_cpu.c)
    target_link_libraries(poolrad_system_filepos_1593_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_filepos_1593_cpu_tests
             COMMAND poolrad_system_filepos_1593_cpu_tests)
    add_executable(poolrad_resident_0802_0716_cpu_tests
                   tests/recovered/test_resident_0802_0716_cpu.c)
    target_link_libraries(poolrad_resident_0802_0716_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_0716_cpu_tests
             COMMAND poolrad_resident_0802_0716_cpu_tests)
    add_executable(poolrad_resident_0802_06e7_cpu_tests
                   tests/recovered/test_resident_0802_06e7_cpu.c)
    target_link_libraries(poolrad_resident_0802_06e7_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_06e7_cpu_tests
             COMMAND poolrad_resident_0802_06e7_cpu_tests)
    add_executable(poolrad_resident_0802_02eb_cpu_tests
                   tests/recovered/test_resident_0802_02eb_cpu.c)
    target_link_libraries(poolrad_resident_0802_02eb_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_02eb_cpu_tests
             COMMAND poolrad_resident_0802_02eb_cpu_tests)
    add_executable(poolrad_resident_0802_025d_cpu_tests
                   tests/recovered/test_resident_0802_025d_cpu.c)
    target_link_libraries(poolrad_resident_0802_025d_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_025d_cpu_tests
             COMMAND poolrad_resident_0802_025d_cpu_tests)
    add_executable(poolrad_resident_0802_05cd_cpu_tests
                   tests/recovered/test_resident_0802_05cd_cpu.c)
    target_link_libraries(poolrad_resident_0802_05cd_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_05cd_cpu_tests
             COMMAND poolrad_resident_0802_05cd_cpu_tests)
    add_executable(poolrad_resident_0802_050f_cpu_tests
                   tests/recovered/test_resident_0802_050f_cpu.c)
    target_link_libraries(poolrad_resident_0802_050f_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_050f_cpu_tests
             COMMAND poolrad_resident_0802_050f_cpu_tests)
    add_executable(poolrad_resident_0802_0020_cpu_tests
                   tests/recovered/test_resident_0802_0020_cpu.c)
    target_link_libraries(poolrad_resident_0802_0020_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_0020_cpu_tests
             COMMAND poolrad_resident_0802_0020_cpu_tests)
    add_executable(poolrad_resident_0802_0000_cpu_tests
                   tests/recovered/test_resident_0802_0000_cpu.c)
    target_link_libraries(poolrad_resident_0802_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_0000_cpu_tests
             COMMAND poolrad_resident_0802_0000_cpu_tests)
    add_executable(poolrad_overlay_u7f_number_0294_cpu_tests
                   tests/recovered/test_overlay_u7f_number_0294_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_number_0294_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_number_0294_cpu_tests
             COMMAND poolrad_overlay_u7f_number_0294_cpu_tests)
    add_executable(poolrad_u3b0_draw_wait_047a_tests
                   tests/replay/test_u3b0_draw_wait_047a.c)
    target_link_libraries(poolrad_u3b0_draw_wait_047a_tests PRIVATE poolrad_recovered poolrad_crt_input)
    add_test(NAME poolrad_u3b0_draw_wait_047a_tests COMMAND poolrad_u3b0_draw_wait_047a_tests)
    add_executable(poolrad_u3b0_wait_048e_tests
                   tests/replay/test_u3b0_wait_048e.c)
    target_link_libraries(poolrad_u3b0_wait_048e_tests PRIVATE poolrad_recovered poolrad_crt_input)
    add_test(NAME poolrad_u3b0_wait_048e_tests COMMAND poolrad_u3b0_wait_048e_tests)
    add_executable(poolrad_u3b0_prompt_pass_tests
                   tests/replay/test_u3b0_prompt_pass.c)
    target_link_libraries(poolrad_u3b0_prompt_pass_tests PRIVATE poolrad_recovered poolrad_crt_input)
    add_test(NAME poolrad_u3b0_prompt_pass_tests COMMAND poolrad_u3b0_prompt_pass_tests)
    add_executable(poolrad_u3b0_text_0634_tests
                   tests/replay/test_u3b0_text_0634.c)
    target_link_libraries(poolrad_u3b0_text_0634_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_text_0634_tests COMMAND poolrad_u3b0_text_0634_tests)
    add_executable(poolrad_u3b0_mapped_060c_tests
                   tests/replay/test_u3b0_mapped_060c.c)
    target_link_libraries(poolrad_u3b0_mapped_060c_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_mapped_060c_tests COMMAND poolrad_u3b0_mapped_060c_tests)
    add_executable(poolrad_u3b0_selection_05c4_tests
                   tests/replay/test_u3b0_selection_05c4.c)
    target_link_libraries(poolrad_u3b0_selection_05c4_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_selection_05c4_tests COMMAND poolrad_u3b0_selection_05c4_tests)
    add_executable(poolrad_u3b0_character_059c_tests
                   tests/replay/test_u3b0_character_059c.c)
    target_link_libraries(poolrad_u3b0_character_059c_tests PRIVATE poolrad_recovered poolrad_crt_input)
    add_test(NAME poolrad_u3b0_character_059c_tests COMMAND poolrad_u3b0_character_059c_tests)
    add_executable(poolrad_u3b0_return_06cf_tests
                   tests/replay/test_u3b0_return_06cf.c)
    target_link_libraries(poolrad_u3b0_return_06cf_tests PRIVATE poolrad_recovered poolrad_crt_input)
    add_test(NAME poolrad_u3b0_return_06cf_tests COMMAND poolrad_u3b0_return_06cf_tests)
    add_executable(poolrad_u3b0_poll_0566_tests
                   tests/replay/test_u3b0_poll_0566.c)
    target_link_libraries(poolrad_u3b0_poll_0566_tests PRIVATE poolrad_recovered poolrad_crt_input)
    add_test(NAME poolrad_u3b0_poll_0566_tests COMMAND poolrad_u3b0_poll_0566_tests)
    add_executable(poolrad_crt_input_fifo_tests
                   tests/replay/test_crt_input_fifo.c
                   src/recovered/crt_keypressed_02fd_cpu.c
                   src/recovered/crt_readkey_030f_cpu.c)
    target_link_libraries(poolrad_crt_input_fifo_tests PRIVATE poolrad_crt_input)
    add_test(NAME poolrad_crt_input_fifo_tests COMMAND poolrad_crt_input_fifo_tests)
    add_executable(poolrad_crt_keypressed_02fd_cpu_tests
                   tests/recovered/test_crt_keypressed_02fd_cpu.c)
    target_link_libraries(poolrad_crt_keypressed_02fd_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_crt_keypressed_02fd_cpu_tests
             COMMAND poolrad_crt_keypressed_02fd_cpu_tests)
    add_executable(poolrad_crt_readkey_030f_cpu_tests
                   tests/recovered/test_crt_readkey_030f_cpu.c)
    target_link_libraries(poolrad_crt_readkey_030f_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_crt_readkey_030f_cpu_tests
             COMMAND poolrad_crt_readkey_030f_cpu_tests)
    add_executable(poolrad_dos_intr_000b_cpu_tests
                   tests/recovered/test_dos_intr_000b_cpu.c)
    target_link_libraries(poolrad_dos_intr_000b_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_dos_intr_000b_cpu_tests
             COMMAND poolrad_dos_intr_000b_cpu_tests)
    add_executable(poolrad_resident_0802_0040_cpu_tests
                   tests/recovered/test_resident_0802_0040_cpu.c)
    target_link_libraries(poolrad_resident_0802_0040_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_0040_cpu_tests
             COMMAND poolrad_resident_0802_0040_cpu_tests)
    add_executable(poolrad_resident_0802_0105_cpu_tests
                   tests/recovered/test_resident_0802_0105_cpu.c)
    target_link_libraries(poolrad_resident_0802_0105_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_0105_cpu_tests
             COMMAND poolrad_resident_0802_0105_cpu_tests)
    add_executable(poolrad_resident_0802_0175_cpu_tests
                   tests/recovered/test_resident_0802_0175_cpu.c)
    target_link_libraries(poolrad_resident_0802_0175_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_0175_cpu_tests
             COMMAND poolrad_resident_0802_0175_cpu_tests)
    add_executable(poolrad_resident_0802_0193_cpu_tests
                   tests/recovered/test_resident_0802_0193_cpu.c)
    target_link_libraries(poolrad_resident_0802_0193_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0802_0193_cpu_tests
             COMMAND poolrad_resident_0802_0193_cpu_tests)
    add_executable(poolrad_resident_1037_guarded_tests tests/replay/test_resident_1037_guarded.c)
    target_link_libraries(poolrad_resident_1037_guarded_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_1037_guarded_tests COMMAND poolrad_resident_1037_guarded_tests)
    add_executable(poolrad_resident_00ba_word_string_1073_cpu_tests
                   tests/recovered/test_resident_00ba_word_string_1073_cpu.c)
    target_link_libraries(poolrad_resident_00ba_word_string_1073_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_word_string_1073_cpu_tests
             COMMAND poolrad_resident_00ba_word_string_1073_cpu_tests)
    add_executable(poolrad_resident_0709_time_0c3f_cpu_tests
                   tests/recovered/test_resident_0709_time_0c3f_cpu.c)
    target_link_libraries(poolrad_resident_0709_time_0c3f_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_time_0c3f_cpu_tests
             COMMAND poolrad_resident_0709_time_0c3f_cpu_tests)
    add_executable(poolrad_resident_08ae_time_0000_cpu_tests
                   tests/recovered/test_resident_08ae_time_0000_cpu.c)
    target_link_libraries(poolrad_resident_08ae_time_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_time_0000_cpu_tests
             COMMAND poolrad_resident_08ae_time_0000_cpu_tests)
    add_executable(poolrad_resident_0899_quit_0000_cpu_tests
                   tests/recovered/test_resident_0899_quit_0000_cpu.c)
    target_link_libraries(poolrad_resident_0899_quit_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0899_quit_0000_cpu_tests
             COMMAND poolrad_resident_0899_quit_0000_cpu_tests)
    add_executable(poolrad_resident_0899_readkey_0059_cpu_tests
                   tests/recovered/test_resident_0899_readkey_0059_cpu.c)
    target_link_libraries(poolrad_resident_0899_readkey_0059_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0899_readkey_0059_cpu_tests
             COMMAND poolrad_resident_0899_readkey_0059_cpu_tests)
    add_executable(poolrad_resident_0464_blit_1951_cpu_tests
                   tests/recovered/test_resident_0464_blit_1951_cpu.c)
    target_link_libraries(poolrad_resident_0464_blit_1951_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0464_blit_1951_cpu_tests
             COMMAND poolrad_resident_0464_blit_1951_cpu_tests)
    add_executable(poolrad_resident_0709_printer_0626_cpu_tests
                   tests/recovered/test_resident_0709_printer_0626_cpu.c)
    target_link_libraries(poolrad_resident_0709_printer_0626_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_printer_0626_cpu_tests
             COMMAND poolrad_resident_0709_printer_0626_cpu_tests)
    add_executable(poolrad_resident_0709_msgbox_0bf5_cpu_tests
                   tests/recovered/test_resident_0709_msgbox_0bf5_cpu.c)
    target_link_libraries(poolrad_resident_0709_msgbox_0bf5_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_msgbox_0bf5_cpu_tests
             COMMAND poolrad_resident_0709_msgbox_0bf5_cpu_tests)
    add_executable(poolrad_resident_00ba_sidecar_remove_1509_cpu_tests
                   tests/recovered/test_resident_00ba_sidecar_remove_1509_cpu.c)
    target_link_libraries(poolrad_resident_00ba_sidecar_remove_1509_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_sidecar_remove_1509_cpu_tests
             COMMAND poolrad_resident_00ba_sidecar_remove_1509_cpu_tests)
    add_executable(poolrad_overlay_u6f_entry6_0ec4_cpu_tests
                   tests/recovered/test_overlay_u6f_entry6_0ec4_cpu.c)
    target_link_libraries(poolrad_overlay_u6f_entry6_0ec4_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_entry6_0ec4_cpu_tests
             COMMAND poolrad_overlay_u6f_entry6_0ec4_cpu_tests)
    add_executable(poolrad_overlay_u25_entry5_0411_cpu_tests
                   tests/recovered/test_overlay_u25_entry5_0411_cpu.c)
    target_link_libraries(poolrad_overlay_u25_entry5_0411_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry5_0411_cpu_tests
             COMMAND poolrad_overlay_u25_entry5_0411_cpu_tests)
    add_executable(poolrad_overlay_u25_entry4_0341_cpu_tests
                   tests/recovered/test_overlay_u25_entry4_0341_cpu.c)
    target_link_libraries(poolrad_overlay_u25_entry4_0341_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry4_0341_cpu_tests
             COMMAND poolrad_overlay_u25_entry4_0341_cpu_tests)
    add_executable(poolrad_overlay_u7f_entry0_0000_cpu_tests
                   tests/recovered/test_overlay_u7f_entry0_0000_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_entry0_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_entry0_0000_cpu_tests
             COMMAND poolrad_overlay_u7f_entry0_0000_cpu_tests)
    add_executable(poolrad_overlay_u7f_0054_cpu_tests
                   tests/recovered/test_overlay_u7f_0054_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_0054_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_0054_cpu_tests
             COMMAND poolrad_overlay_u7f_0054_cpu_tests)
    add_executable(poolrad_overlay_u7f_0203_cpu_tests
                   tests/recovered/test_overlay_u7f_0203_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_0203_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_0203_cpu_tests
             COMMAND poolrad_overlay_u7f_0203_cpu_tests)
    add_executable(poolrad_overlay_u38_0cc3_cpu_tests
                   tests/recovered/test_overlay_u38_0cc3_cpu.c)
    target_link_libraries(poolrad_overlay_u38_0cc3_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_0cc3_cpu_tests
             COMMAND poolrad_overlay_u38_0cc3_cpu_tests)
    add_executable(poolrad_overlay_u38_10de_cpu_tests
                   tests/recovered/test_overlay_u38_10de_cpu.c)
    target_link_libraries(poolrad_overlay_u38_10de_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_10de_cpu_tests
             COMMAND poolrad_overlay_u38_10de_cpu_tests)

    add_executable(poolrad_overlay_u38_handler_07e0_tests
                   tests/recovered/test_overlay_u38_handler_07e0.c)
    target_link_libraries(poolrad_overlay_u38_handler_07e0_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_07e0_tests
             COMMAND poolrad_overlay_u38_handler_07e0_tests)

    add_executable(poolrad_overlay_u38_handler_0a65_tests
                   tests/recovered/test_overlay_u38_handler_0a65.c)
    target_link_libraries(poolrad_overlay_u38_handler_0a65_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_0a65_tests
             COMMAND poolrad_overlay_u38_handler_0a65_tests)

    add_executable(poolrad_overlay_u38_handler_0bcf_tests
                   tests/recovered/test_overlay_u38_handler_0bcf.c)
    target_link_libraries(poolrad_overlay_u38_handler_0bcf_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_0bcf_tests
             COMMAND poolrad_overlay_u38_handler_0bcf_tests)

    add_executable(poolrad_overlay_u38_handler_14eb_tests
                   tests/recovered/test_overlay_u38_handler_14eb.c)
    target_link_libraries(poolrad_overlay_u38_handler_14eb_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_14eb_tests
             COMMAND poolrad_overlay_u38_handler_14eb_tests)

    add_executable(poolrad_overlay_u38_handler_16bb_tests
                   tests/recovered/test_overlay_u38_handler_16bb.c)
    target_link_libraries(poolrad_overlay_u38_handler_16bb_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_16bb_tests
             COMMAND poolrad_overlay_u38_handler_16bb_tests)

    add_executable(poolrad_overlay_u38_handler_1935_tests
                   tests/recovered/test_overlay_u38_handler_1935.c)
    target_link_libraries(poolrad_overlay_u38_handler_1935_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_1935_tests
             COMMAND poolrad_overlay_u38_handler_1935_tests)

    add_executable(poolrad_overlay_u38_handler_19d9_tests
                   tests/recovered/test_overlay_u38_handler_19d9.c)
    target_link_libraries(poolrad_overlay_u38_handler_19d9_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_19d9_tests
             COMMAND poolrad_overlay_u38_handler_19d9_tests)

    add_executable(poolrad_overlay_u38_handler_23a4_tests
                   tests/recovered/test_overlay_u38_handler_23a4.c)
    target_link_libraries(poolrad_overlay_u38_handler_23a4_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_23a4_tests
             COMMAND poolrad_overlay_u38_handler_23a4_tests)

    add_executable(poolrad_startup_units_tests tests/recovered/test_startup_units.c)
    target_link_libraries(poolrad_startup_units_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_startup_units_tests COMMAND poolrad_startup_units_tests)
    add_executable(poolrad_dos16_handlers_tests tests/recovered/test_dos16_handlers.c tests/recovered/test_dos16_adc16.c tests/recovered/test_dos16_helpers.c)
    target_link_libraries(poolrad_dos16_handlers_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_dos16_handlers_tests COMMAND poolrad_dos16_handlers_tests)

    add_executable(poolrad_res_08ae_160b_target_tests tests/recovered/test_res_08ae_160b_target.c)
    target_link_libraries(poolrad_res_08ae_160b_target_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_res_08ae_160b_target_tests COMMAND poolrad_res_08ae_160b_target_tests)

    add_executable(poolrad_overlay_u38_handler_05eb_tests
                   tests/recovered/test_overlay_u38_handler_05eb.c)
    target_link_libraries(poolrad_overlay_u38_handler_05eb_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_05eb_tests
             COMMAND poolrad_overlay_u38_handler_05eb_tests)

    add_executable(poolrad_overlay_u38_handler_1ba8_tests
                   tests/recovered/test_overlay_u38_handler_1ba8.c)
    target_link_libraries(poolrad_overlay_u38_handler_1ba8_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_1ba8_tests
             COMMAND poolrad_overlay_u38_handler_1ba8_tests)

    add_executable(poolrad_overlay_u38_handler_23c2_tests
                   tests/recovered/test_overlay_u38_handler_23c2.c)
    target_link_libraries(poolrad_overlay_u38_handler_23c2_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_23c2_tests
             COMMAND poolrad_overlay_u38_handler_23c2_tests)

    add_executable(poolrad_overlay_u38_handler_23ec_tests
                   tests/recovered/test_overlay_u38_handler_23ec.c)
    target_link_libraries(poolrad_overlay_u38_handler_23ec_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_23ec_tests
             COMMAND poolrad_overlay_u38_handler_23ec_tests)

    add_executable(poolrad_overlay_u38_handler_1086_tests
                   tests/recovered/test_overlay_u38_handler_1086.c)
    target_link_libraries(poolrad_overlay_u38_handler_1086_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_1086_tests
             COMMAND poolrad_overlay_u38_handler_1086_tests)

    add_executable(poolrad_overlay_u38_handler_1168_cpu_tests
                   tests/recovered/test_overlay_u38_handler_1168_cpu.c)
    target_link_libraries(poolrad_overlay_u38_handler_1168_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_1168_cpu_tests
             COMMAND poolrad_overlay_u38_handler_1168_cpu_tests)
    add_executable(poolrad_overlay_u38_handler_0775_cpu_tests
                   tests/recovered/test_overlay_u38_handler_0775_cpu.c)
    target_link_libraries(poolrad_overlay_u38_handler_0775_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_0775_cpu_tests
             COMMAND poolrad_overlay_u38_handler_0775_cpu_tests)
    add_executable(poolrad_overlay_u38_0c4b_cpu_tests
                   tests/recovered/test_overlay_u38_0c4b_cpu.c)
    target_link_libraries(poolrad_overlay_u38_0c4b_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_0c4b_cpu_tests
             COMMAND poolrad_overlay_u38_0c4b_cpu_tests)
    add_executable(poolrad_overlay_u38_handler_09c0_cpu_tests
                   tests/recovered/test_overlay_u38_handler_09c0_cpu.c)
    target_link_libraries(poolrad_overlay_u38_handler_09c0_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_09c0_cpu_tests
             COMMAND poolrad_overlay_u38_handler_09c0_cpu_tests)
    add_executable(poolrad_overlay_u7f_0a88_cpu_tests
                   tests/recovered/test_overlay_u7f_0a88_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_0a88_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_0a88_cpu_tests
             COMMAND poolrad_overlay_u7f_0a88_cpu_tests)
    add_executable(poolrad_overlay_u7f_div5_leaves_cpu_tests
                   tests/recovered/test_overlay_u7f_div5_leaves_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_div5_leaves_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_div5_leaves_cpu_tests
             COMMAND poolrad_overlay_u7f_div5_leaves_cpu_tests)
    add_executable(poolrad_overlay_u7f_063a_cpu_tests
                   tests/recovered/test_overlay_u7f_063a_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_063a_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_063a_cpu_tests
             COMMAND poolrad_overlay_u7f_063a_cpu_tests)
    add_executable(poolrad_overlay_u7f_044c_cpu_tests
                   tests/recovered/test_overlay_u7f_044c_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_044c_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_044c_cpu_tests
             COMMAND poolrad_overlay_u7f_044c_cpu_tests)
    add_executable(poolrad_overlay_u33_0b97_cpu_tests
                   tests/recovered/test_overlay_u33_0b97_cpu.c)
    target_link_libraries(poolrad_overlay_u33_0b97_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_0b97_cpu_tests
             COMMAND poolrad_overlay_u33_0b97_cpu_tests)
    add_executable(poolrad_overlay_u6a_0824_raw_cpu_tests
                   tests/recovered/test_overlay_u6a_0824_raw_cpu.c)
    target_link_libraries(poolrad_overlay_u6a_0824_raw_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_0824_raw_cpu_tests
             COMMAND poolrad_overlay_u6a_0824_raw_cpu_tests)
    add_executable(poolrad_overlay_u3bd_entry1_0155_cpu_tests
                   tests/recovered/test_overlay_u3bd_entry1_0155_cpu.c)
    target_link_libraries(poolrad_overlay_u3bd_entry1_0155_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_entry1_0155_cpu_tests
             COMMAND poolrad_overlay_u3bd_entry1_0155_cpu_tests)
    add_executable(poolrad_overlay_u3bd_cell_057a_cpu_tests
                   tests/recovered/test_overlay_u3bd_cell_057a_cpu.c)
    target_link_libraries(poolrad_overlay_u3bd_cell_057a_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_cell_057a_cpu_tests
             COMMAND poolrad_overlay_u3bd_cell_057a_cpu_tests)
    add_executable(poolrad_overlay_u25_move_19db_cpu_tests
                   tests/recovered/test_overlay_u25_move_19db_cpu.c)
    target_link_libraries(poolrad_overlay_u25_move_19db_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_move_19db_cpu_tests
             COMMAND poolrad_overlay_u25_move_19db_cpu_tests)
    add_executable(poolrad_overlay_u25_compare_strings_1815_cpu_tests
                   tests/recovered/test_overlay_u25_compare_strings_1815_cpu.c)
    target_link_libraries(poolrad_overlay_u25_compare_strings_1815_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_compare_strings_1815_cpu_tests
             COMMAND poolrad_overlay_u25_compare_strings_1815_cpu_tests)
    add_executable(poolrad_resident_00ba_link_check_2e03_cpu_tests
                   tests/recovered/test_resident_00ba_link_check_2e03_cpu.c)
    target_link_libraries(poolrad_resident_00ba_link_check_2e03_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_link_check_2e03_cpu_tests
             COMMAND poolrad_resident_00ba_link_check_2e03_cpu_tests)
    add_executable(poolrad_resident_00ba_link_flags_2e46_cpu_tests
                   tests/recovered/test_resident_00ba_link_flags_2e46_cpu.c)
    target_link_libraries(poolrad_resident_00ba_link_flags_2e46_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_link_flags_2e46_cpu_tests
             COMMAND poolrad_resident_00ba_link_flags_2e46_cpu_tests)
    add_executable(poolrad_resident_00ba_party_count_23db_cpu_tests
                   tests/recovered/test_resident_00ba_party_count_23db_cpu.c)
    target_link_libraries(poolrad_resident_00ba_party_count_23db_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_party_count_23db_cpu_tests
             COMMAND poolrad_resident_00ba_party_count_23db_cpu_tests)
    add_executable(poolrad_overlay_u68_up_preflight_068d_cpu_tests
                   tests/recovered/test_overlay_u68_up_preflight_068d_cpu.c)
    target_link_libraries(poolrad_overlay_u68_up_preflight_068d_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_up_preflight_068d_cpu_tests
             COMMAND poolrad_overlay_u68_up_preflight_068d_cpu_tests)
    add_executable(poolrad_resident_0709_glyph_01df_cpu_tests
                   tests/recovered/test_resident_0709_glyph_01df_cpu.c)
    target_link_libraries(poolrad_resident_0709_glyph_01df_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_glyph_01df_cpu_tests
             COMMAND poolrad_resident_0709_glyph_01df_cpu_tests)

    add_executable(poolrad_overlay_u33_grid_pattern_040f_tests
                   tests/recovered/test_overlay_u33_grid_pattern_040f.c)
    target_link_libraries(poolrad_overlay_u33_grid_pattern_040f_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_grid_pattern_040f_tests
             COMMAND poolrad_overlay_u33_grid_pattern_040f_tests)

    add_executable(poolrad_overlay_u33_grid_pattern_0615_tests
                   tests/recovered/test_overlay_u33_grid_pattern_0615.c)
    target_link_libraries(poolrad_overlay_u33_grid_pattern_0615_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_grid_pattern_0615_tests
             COMMAND poolrad_overlay_u33_grid_pattern_0615_tests)

    add_executable(poolrad_overlay_u3c2_line_check_0422_tests
                   tests/recovered/test_overlay_u3c2_line_check_0422.c)
    target_link_libraries(poolrad_overlay_u3c2_line_check_0422_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_line_check_0422_tests
             COMMAND poolrad_overlay_u3c2_line_check_0422_tests)

    add_executable(poolrad_overlay_u9e_sidecar_0160_cpu_tests
                   tests/recovered/test_overlay_u9e_sidecar_0160_cpu.c)
    target_link_libraries(poolrad_overlay_u9e_sidecar_0160_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_sidecar_0160_cpu_tests
             COMMAND poolrad_overlay_u9e_sidecar_0160_cpu_tests)
    add_executable(poolrad_overlay_u9e_sidecar_groups_02fa_cpu_tests
                   tests/recovered/test_overlay_u9e_sidecar_groups_02fa_cpu.c)
    target_link_libraries(poolrad_overlay_u9e_sidecar_groups_02fa_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_sidecar_groups_02fa_cpu_tests
             COMMAND poolrad_overlay_u9e_sidecar_groups_02fa_cpu_tests)

    add_executable(poolrad_overlay_u3c6_slot_getters_cpu_tests
                   tests/recovered/test_overlay_u3c6_slot_getters_cpu.c)
    target_link_libraries(poolrad_overlay_u3c6_slot_getters_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_slot_getters_cpu_tests
             COMMAND poolrad_overlay_u3c6_slot_getters_cpu_tests)

    add_executable(poolrad_overlay_u5e_caller_32e6_tests
                   tests/recovered/test_overlay_u5e_caller_32e6.c)
    target_link_libraries(poolrad_overlay_u5e_caller_32e6_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u5e_caller_32e6_tests
             COMMAND poolrad_overlay_u5e_caller_32e6_tests)

    add_executable(poolrad_overlay_u3c2_caller_0909_tests
                   tests/recovered/test_overlay_u3c2_caller_0909.c)
    target_link_libraries(poolrad_overlay_u3c2_caller_0909_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_caller_0909_tests
             COMMAND poolrad_overlay_u3c2_caller_0909_tests)
    add_executable(poolrad_overlay_u31_candidate_check_0255_cpu_tests
                   tests/recovered/test_overlay_u31_candidate_check_0255_cpu.c)
    target_link_libraries(poolrad_overlay_u31_candidate_check_0255_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u31_candidate_check_0255_cpu_tests
             COMMAND poolrad_overlay_u31_candidate_check_0255_cpu_tests)
    add_executable(poolrad_resident_00ba_zero_test_23b7_cpu_tests
                   tests/recovered/test_resident_00ba_zero_test_23b7_cpu.c)
    target_link_libraries(poolrad_resident_00ba_zero_test_23b7_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_zero_test_23b7_cpu_tests
             COMMAND poolrad_resident_00ba_zero_test_23b7_cpu_tests)
    add_executable(poolrad_overlay_u25_compare_words_18eb_cpu_tests
                   tests/recovered/test_overlay_u25_compare_words_18eb_cpu.c)
    target_link_libraries(poolrad_overlay_u25_compare_words_18eb_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_compare_words_18eb_cpu_tests
             COMMAND poolrad_overlay_u25_compare_words_18eb_cpu_tests)
    add_executable(poolrad_overlay_u3c2_entry5_0422_tests
                   tests/recovered/test_overlay_u3c2_entry5_0422.c)
    target_link_libraries(poolrad_overlay_u3c2_entry5_0422_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_entry5_0422_tests
             COMMAND poolrad_overlay_u3c2_entry5_0422_tests)

    add_executable(poolrad_overlay_u3c2_line_init_01a0_tests
                   tests/recovered/test_overlay_u3c2_line_init_01a0.c
                   src/recovered/overlay_u3c2_line_init_01a0.c
                   src/recovered/overlay_u3c2_sign_entry1_0000.c)
    target_include_directories(poolrad_overlay_u3c2_line_init_01a0_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u3c2_line_init_01a0_tests
             COMMAND poolrad_overlay_u3c2_line_init_01a0_tests)

    add_executable(poolrad_overlay_u3c2_sign_entry1_0000_tests
                   tests/recovered/test_overlay_u3c2_sign_entry1_0000.c)
    target_link_libraries(poolrad_overlay_u3c2_sign_entry1_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_sign_entry1_0000_tests
             COMMAND poolrad_overlay_u3c2_sign_entry1_0000_tests)

    add_executable(poolrad_resident_font_loader_017c_tests
                   tests/recovered/test_resident_font_loader_017c.c)
    target_link_libraries(poolrad_resident_font_loader_017c_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_font_loader_017c_tests
             COMMAND poolrad_resident_font_loader_017c_tests)

    add_executable(poolrad_overlay_u3c2_entry3_02cc_tests
                   tests/recovered/test_overlay_u3c2_entry3_02cc.c)
    target_link_libraries(poolrad_overlay_u3c2_entry3_02cc_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_entry3_02cc_tests
             COMMAND poolrad_overlay_u3c2_entry3_02cc_tests)

    add_executable(poolrad_overlay_u3c2_cmp_al_stack_0621_fixture_tests
                   tests/recovered/test_overlay_u3c2_cmp_al_stack_0621_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cmp_al_stack_0621_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cmp_al_stack_0621_fixture_tests
             COMMAND poolrad_overlay_u3c2_cmp_al_stack_0621_fixture_tests)

    add_executable(poolrad_overlay_u3c2_cmp_al_one_0676_fixture_tests
                   tests/recovered/test_overlay_u3c2_cmp_al_one_0676_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cmp_al_one_0676_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cmp_al_one_0676_fixture_tests
             COMMAND poolrad_overlay_u3c2_cmp_al_one_0676_fixture_tests)

    add_executable(poolrad_overlay_u3c2_stack_load_061e_fixture_tests
                   tests/recovered/test_overlay_u3c2_stack_load_061e_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_stack_load_061e_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_stack_load_061e_fixture_tests
             COMMAND poolrad_overlay_u3c2_stack_load_061e_fixture_tests)

    add_executable(poolrad_overlay_u3c2_jne_decision_061c_fixture_tests
                   tests/recovered/test_overlay_u3c2_jne_decision_061c_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_jne_decision_061c_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_jne_decision_061c_fixture_tests
             COMMAND poolrad_overlay_u3c2_jne_decision_061c_fixture_tests)

    add_executable(poolrad_overlay_u3c2_jne_decision_060e_fixture_tests
                   tests/recovered/test_overlay_u3c2_jne_decision_060e_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_jne_decision_060e_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_jne_decision_060e_fixture_tests
             COMMAND poolrad_overlay_u3c2_jne_decision_060e_fixture_tests)

    add_executable(poolrad_overlay_u3c2_cmp_al_zero_061a_fixture_tests
                   tests/recovered/test_overlay_u3c2_cmp_al_zero_061a_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cmp_al_zero_061a_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cmp_al_zero_061a_fixture_tests
             COMMAND poolrad_overlay_u3c2_cmp_al_zero_061a_fixture_tests)

    add_executable(poolrad_overlay_u3c2_cmp_al_stack_060b_fixture_tests
                   tests/recovered/test_overlay_u3c2_cmp_al_stack_060b_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cmp_al_stack_060b_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cmp_al_stack_060b_fixture_tests
             COMMAND poolrad_overlay_u3c2_cmp_al_stack_060b_fixture_tests)

    add_executable(poolrad_overlay_u3c2_stack_load_0617_fixture_tests
                   tests/recovered/test_overlay_u3c2_stack_load_0617_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_stack_load_0617_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_stack_load_0617_fixture_tests
             COMMAND poolrad_overlay_u3c2_stack_load_0617_fixture_tests)

    add_executable(poolrad_overlay_u3c2_stack_load_0608_fixture_tests
                   tests/recovered/test_overlay_u3c2_stack_load_0608_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_stack_load_0608_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_stack_load_0608_fixture_tests
             COMMAND poolrad_overlay_u3c2_stack_load_0608_fixture_tests)

    add_executable(poolrad_overlay_u3c2_jne_decision_0606_fixture_tests
                   tests/recovered/test_overlay_u3c2_jne_decision_0606_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_jne_decision_0606_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_jne_decision_0606_fixture_tests
             COMMAND poolrad_overlay_u3c2_jne_decision_0606_fixture_tests)

    add_executable(poolrad_overlay_u3c2_one_store_0610_fixture_tests
                   tests/recovered/test_overlay_u3c2_one_store_0610_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_one_store_0610_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_one_store_0610_fixture_tests
             COMMAND poolrad_overlay_u3c2_one_store_0610_fixture_tests)

    add_executable(poolrad_overlay_u3c2_cmp_al_stack_0603_fixture_tests
                   tests/recovered/test_overlay_u3c2_cmp_al_stack_0603_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cmp_al_stack_0603_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cmp_al_stack_0603_fixture_tests
             COMMAND poolrad_overlay_u3c2_cmp_al_stack_0603_fixture_tests)

    add_executable(poolrad_overlay_u3c2_je_decision_05fe_fixture_tests
                   tests/recovered/test_overlay_u3c2_je_decision_05fe_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_je_decision_05fe_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_je_decision_05fe_fixture_tests
             COMMAND poolrad_overlay_u3c2_je_decision_05fe_fixture_tests)

    add_executable(poolrad_overlay_u3c2_stack_load_0600_fixture_tests
                   tests/recovered/test_overlay_u3c2_stack_load_0600_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_stack_load_0600_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_stack_load_0600_fixture_tests
             COMMAND poolrad_overlay_u3c2_stack_load_0600_fixture_tests)

    add_executable(poolrad_overlay_u3c2_cmp_al_stack_05fb_fixture_tests
                   tests/recovered/test_overlay_u3c2_cmp_al_stack_05fb_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cmp_al_stack_05fb_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cmp_al_stack_05fb_fixture_tests
             COMMAND poolrad_overlay_u3c2_cmp_al_stack_05fb_fixture_tests)

    add_executable(poolrad_overlay_u3c2_stack_load_05f8_fixture_tests
                   tests/recovered/test_overlay_u3c2_stack_load_05f8_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_stack_load_05f8_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_stack_load_05f8_fixture_tests
             COMMAND poolrad_overlay_u3c2_stack_load_05f8_fixture_tests)

    add_executable(poolrad_overlay_u3c2_jne_decision_05f6_fixture_tests
                   tests/recovered/test_overlay_u3c2_jne_decision_05f6_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_jne_decision_05f6_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_jne_decision_05f6_fixture_tests
             COMMAND poolrad_overlay_u3c2_jne_decision_05f6_fixture_tests)

    add_executable(poolrad_overlay_u3c2_cmp_al_stack_05f3_fixture_tests
                   tests/recovered/test_overlay_u3c2_cmp_al_stack_05f3_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cmp_al_stack_05f3_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cmp_al_stack_05f3_fixture_tests
             COMMAND poolrad_overlay_u3c2_cmp_al_stack_05f3_fixture_tests)

    add_executable(poolrad_overlay_u3c2_stack_load_05f0_fixture_tests
                   tests/recovered/test_overlay_u3c2_stack_load_05f0_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_stack_load_05f0_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_stack_load_05f0_fixture_tests
             COMMAND poolrad_overlay_u3c2_stack_load_05f0_fixture_tests)

    add_executable(poolrad_overlay_u3c2_byte_store_05ed_fixture_tests
                   tests/recovered/test_overlay_u3c2_byte_store_05ed_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_byte_store_05ed_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_byte_store_05ed_fixture_tests
             COMMAND poolrad_overlay_u3c2_byte_store_05ed_fixture_tests)

    add_executable(poolrad_overlay_u3c2_add_ax_dx_05eb_fixture_tests
                   tests/recovered/test_overlay_u3c2_add_ax_dx_05eb_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_add_ax_dx_05eb_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_add_ax_dx_05eb_fixture_tests
             COMMAND poolrad_overlay_u3c2_add_ax_dx_05eb_fixture_tests)

    add_executable(poolrad_overlay_u3c2_cbw_05ea_fixture_tests
                   tests/recovered/test_overlay_u3c2_cbw_05ea_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cbw_05ea_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cbw_05ea_fixture_tests
             COMMAND poolrad_overlay_u3c2_cbw_05ea_fixture_tests)

    add_executable(poolrad_overlay_u3c2_mov_sp_0903_fixture_tests
                   tests/recovered/test_overlay_u3c2_mov_sp_0903_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_mov_sp_0903_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_mov_sp_0903_fixture_tests
             COMMAND poolrad_overlay_u3c2_mov_sp_0903_fixture_tests)

    add_test(NAME poolrad_ctest_source_paths
             COMMAND "${CMAKE_COMMAND}" -P
                     "${CMAKE_CURRENT_SOURCE_DIR}/tests/qa/test_ctest_source_paths.cmake")
    add_test(NAME poolrad_ctest_depends
             COMMAND "${CMAKE_COMMAND}" -P
                     "${CMAKE_CURRENT_SOURCE_DIR}/tests/qa/test_ctest_depends.cmake")
    add_test(NAME poolrad_ctest_depends_graph
             COMMAND "${CMAKE_COMMAND}" -P
                     "${CMAKE_CURRENT_SOURCE_DIR}/tests/qa/test_ctest_depends_graph.cmake")
    add_executable(poolrad_overlay_u3c2_stack_load_05e7_fixture_tests
                   tests/recovered/test_overlay_u3c2_stack_load_05e7_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_stack_load_05e7_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_stack_load_05e7_fixture_tests
             COMMAND poolrad_overlay_u3c2_stack_load_05e7_fixture_tests)

    add_executable(poolrad_overlay_u3c2_stack_load_0900_fixture_tests
                   tests/recovered/test_overlay_u3c2_stack_load_0900_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_stack_load_0900_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_stack_load_0900_fixture_tests
             COMMAND poolrad_overlay_u3c2_stack_load_0900_fixture_tests)

    add_executable(poolrad_overlay_u3c2_cbw_05e4_fixture_tests
                   tests/recovered/test_overlay_u3c2_cbw_05e4_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_cbw_05e4_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_cbw_05e4_fixture_tests
             COMMAND poolrad_overlay_u3c2_cbw_05e4_fixture_tests)

    add_executable(poolrad_overlay_u3c2_zero_store_05b1_fixture_tests
                   tests/recovered/test_overlay_u3c2_zero_store_05b1_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_zero_store_05b1_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_zero_store_05b1_fixture_tests
             COMMAND poolrad_overlay_u3c2_zero_store_05b1_fixture_tests)

    add_executable(poolrad_overlay_u3c2_mov_dx_05e5_fixture_tests
                   tests/recovered/test_overlay_u3c2_mov_dx_05e5_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_mov_dx_05e5_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_mov_dx_05e5_fixture_tests
             COMMAND poolrad_overlay_u3c2_mov_dx_05e5_fixture_tests)

    add_executable(poolrad_overlay_u3c2_jump_only_05b5_fixture_tests
                   tests/recovered/test_overlay_u3c2_jump_only_05b5_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_jump_only_05b5_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_jump_only_05b5_fixture_tests
             COMMAND poolrad_overlay_u3c2_jump_only_05b5_fixture_tests)

    add_executable(poolrad_overlay_u3c2_jle_decision_05af_fixture_tests
                   tests/recovered/test_overlay_u3c2_jle_decision_05af_fixture.c)
    target_link_libraries(poolrad_overlay_u3c2_jle_decision_05af_fixture_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_jle_decision_05af_fixture_tests
             COMMAND poolrad_overlay_u3c2_jle_decision_05af_fixture_tests)

    add_executable(poolrad_format_tests tests/formats/test_formats.c)
    target_link_libraries(poolrad_format_tests PRIVATE poolrad_formats)
    add_test(NAME poolrad_format_tests COMMAND poolrad_format_tests)
    add_executable(poolrad_ecl_tests tests/formats/test_ecl.c)
    target_link_libraries(poolrad_ecl_tests PRIVATE poolrad_formats)
    add_test(NAME poolrad_ecl_tests COMMAND poolrad_ecl_tests)
    add_executable(poolrad_ega_tests tests/formats/test_ega.c)
    target_link_libraries(poolrad_ega_tests PRIVATE poolrad_formats)
    add_test(NAME poolrad_ega_tests COMMAND poolrad_ega_tests)
    add_executable(poolrad_ega_planar_byte_probe
                   tools/replay/ega_planar_byte_probe.c)
    target_link_libraries(poolrad_ega_planar_byte_probe PRIVATE poolrad_formats)
    add_executable(poolrad_ega_planar_row_probe
                   tools/replay/ega_planar_row_probe.c)
    target_link_libraries(poolrad_ega_planar_row_probe PRIVATE poolrad_formats)
    add_executable(poolrad_slot_a_ega_row56_transfer_probe
                   tools/replay/slot_a_ega_row56_transfer_probe.c)
    target_link_libraries(poolrad_slot_a_ega_row56_transfer_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_ega_all_dirty_probe
                   tools/replay/slot_a_ega_all_dirty_probe.c)
    target_link_libraries(poolrad_slot_a_ega_all_dirty_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_ega_dirty_indexed_probe
                   tools/replay/slot_a_ega_dirty_indexed_probe.c)
    target_link_libraries(poolrad_slot_a_ega_dirty_indexed_probe PRIVATE
                          poolrad_recovered poolrad_formats)
    add_executable(poolrad_resident_464_dirty_indexed_tests
                   tests/recovered/test_resident_464_dirty_indexed.c)
    target_link_libraries(poolrad_resident_464_dirty_indexed_tests PRIVATE
                          poolrad_recovered poolrad_formats)
    add_test(NAME poolrad_resident_464_dirty_indexed_tests
             COMMAND poolrad_resident_464_dirty_indexed_tests)
    add_executable(poolrad_walldef_tests tests/formats/test_walldef.c)
    target_link_libraries(poolrad_walldef_tests PRIVATE poolrad_formats)
    add_test(NAME poolrad_walldef_tests COMMAND poolrad_walldef_tests)
    add_executable(poolrad_dos_character_tests tests/formats/test_dos_character.c)
    target_link_libraries(poolrad_dos_character_tests PRIVATE poolrad_formats)
    add_test(NAME poolrad_dos_character_tests COMMAND poolrad_dos_character_tests)
    add_executable(poolrad_dos_savgam_tests tests/formats/test_dos_savgam.c)
    target_link_libraries(poolrad_dos_savgam_tests PRIVATE poolrad_formats)
    add_test(NAME poolrad_dos_savgam_tests COMMAND poolrad_dos_savgam_tests)
    add_executable(poolrad_recovered_tests tests/recovered/test_ecl_helpers.c)
    target_link_libraries(poolrad_recovered_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_recovered_tests COMMAND poolrad_recovered_tests)
    add_executable(poolrad_resident_remove_tests tests/recovered/test_resident_sidecar_remove.c)
    target_link_libraries(poolrad_resident_remove_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_remove_tests COMMAND poolrad_resident_remove_tests)
    add_executable(poolrad_resident_append_tests tests/recovered/test_resident_sidecar_append.c)
    target_link_libraries(poolrad_resident_append_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_append_tests COMMAND poolrad_resident_append_tests)
    add_executable(poolrad_resident_lookup_tests tests/recovered/test_resident_sidecar_lookup.c)
    target_link_libraries(poolrad_resident_lookup_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_lookup_tests COMMAND poolrad_resident_lookup_tests)
    add_executable(poolrad_resident_00ba_sidecar_lookup_2199_cpu_tests
                   tests/recovered/test_resident_00ba_sidecar_lookup_2199_cpu.c)
    target_link_libraries(poolrad_resident_00ba_sidecar_lookup_2199_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_00ba_sidecar_lookup_2199_cpu_tests
             COMMAND poolrad_resident_00ba_sidecar_lookup_2199_cpu_tests)
    add_executable(poolrad_res26c2_u86_0729_tests tests/recovered/test_res26c2_u86_0729.c)
    target_link_libraries(poolrad_res26c2_u86_0729_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_res26c2_u86_0729_tests COMMAND poolrad_res26c2_u86_0729_tests)
    add_executable(poolrad_overlay_u86_roll_value_07d6_tests tests/recovered/test_overlay_u86_roll_value_07d6.c)
    target_link_libraries(poolrad_overlay_u86_roll_value_07d6_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_roll_value_07d6_tests COMMAND poolrad_overlay_u86_roll_value_07d6_tests)
    add_executable(poolrad_resident_party_count_tests tests/recovered/test_resident_party_count.c)
    target_link_libraries(poolrad_resident_party_count_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_party_count_tests COMMAND poolrad_resident_party_count_tests)
    add_executable(poolrad_resident_character_field_zero_tests
                   tests/recovered/test_resident_character_field_zero.c)
    target_link_libraries(poolrad_resident_character_field_zero_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_character_field_zero_tests
             COMMAND poolrad_resident_character_field_zero_tests)
    add_executable(poolrad_resident_character_link_check_tests
                   tests/recovered/test_resident_character_link_check.c)
    target_link_libraries(poolrad_resident_character_link_check_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_character_link_check_tests
             COMMAND poolrad_resident_character_link_check_tests)
    add_executable(poolrad_resident_character_link_flags_tests
                   tests/recovered/test_resident_character_link_flags.c)
    target_link_libraries(poolrad_resident_character_link_flags_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_character_link_flags_tests
             COMMAND poolrad_resident_character_link_flags_tests)
    add_executable(poolrad_overlay_u3b9_bitmap_set_release_048f_cpu_tests
                   tests/recovered/test_overlay_u3b9_bitmap_set_release_048f_cpu.c)
    target_link_libraries(poolrad_overlay_u3b9_bitmap_set_release_048f_cpu_tests PRIVATE poolrad_recovered)
    add_executable(poolrad_overlay_0077_275b_live_cs_tests
                   tests/recovered/test_overlay_0077_275b_live_cs.c
                   src/recovered/overlay_0077_275b_cpu.c)
    target_include_directories(poolrad_overlay_0077_275b_live_cs_tests PRIVATE include)
    add_test(NAME poolrad_overlay_0077_275b_live_cs_tests COMMAND poolrad_overlay_0077_275b_live_cs_tests)
    add_executable(poolrad_overlay_0077_275b_cpu_tests
                   tests/recovered/test_overlay_0077_275b_cpu.c)
    target_link_libraries(poolrad_overlay_0077_275b_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_0077_275b_cpu_tests
             COMMAND poolrad_overlay_0077_275b_cpu_tests)
    add_test(NAME poolrad_overlay_u3b9_bitmap_set_release_048f_cpu_tests
             COMMAND poolrad_overlay_u3b9_bitmap_set_release_048f_cpu_tests)

    add_executable(poolrad_resident_0464_bitmap_release_2595_cpu_tests
                   tests/recovered/test_resident_0464_bitmap_release_2595_cpu.c)
    target_link_libraries(poolrad_resident_0464_bitmap_release_2595_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0464_bitmap_release_2595_cpu_tests
             COMMAND poolrad_resident_0464_bitmap_release_2595_cpu_tests)

    add_executable(poolrad_overlay_u3ce_bitmap_pair_release_014e_cpu_tests
                   tests/recovered/test_overlay_u3ce_bitmap_pair_release_014e_cpu.c)
    target_link_libraries(poolrad_overlay_u3ce_bitmap_pair_release_014e_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3ce_bitmap_pair_release_014e_cpu_tests
             COMMAND poolrad_overlay_u3ce_bitmap_pair_release_014e_cpu_tests)

    add_executable(poolrad_resident_464_bitmap_release_tests
                   tests/recovered/test_resident_464_bitmap_release.c)
    target_link_libraries(poolrad_resident_464_bitmap_release_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_464_bitmap_release_tests
             COMMAND poolrad_resident_464_bitmap_release_tests)
    add_executable(poolrad_resident_464_block_wrapper_tests
                   tests/recovered/test_resident_464_block_wrapper.c)
    target_link_libraries(poolrad_resident_464_block_wrapper_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_block_wrapper_tests
             COMMAND poolrad_resident_464_block_wrapper_tests)
    add_executable(poolrad_resident_464_bitmap_constructor_tests
                   tests/recovered/test_resident_464_bitmap_constructor.c)
    target_link_libraries(poolrad_resident_464_bitmap_constructor_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_464_bitmap_constructor_tests
             COMMAND poolrad_resident_464_bitmap_constructor_tests)
    add_executable(poolrad_overlay_unit38_effects_tests
                   tests/recovered/test_overlay_unit38_effects.c)
    target_link_libraries(poolrad_overlay_unit38_effects_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_unit38_effects_tests
             COMMAND poolrad_overlay_unit38_effects_tests)
    add_executable(poolrad_resident_character_target_reset_tests
                   tests/recovered/test_resident_character_target_reset.c)
    target_link_libraries(poolrad_resident_character_target_reset_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_character_target_reset_tests
             COMMAND poolrad_resident_character_target_reset_tests)
    add_executable(poolrad_overlay_unit38_effects_next_tests
                   tests/recovered/test_overlay_unit38_effects_next.c)
    target_link_libraries(poolrad_overlay_unit38_effects_next_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_unit38_effects_next_tests
             COMMAND poolrad_overlay_unit38_effects_next_tests)
    add_executable(poolrad_resident_character_target_select_tests
                   tests/recovered/test_resident_character_target_select.c)
    target_link_libraries(poolrad_resident_character_target_select_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_character_target_select_tests
             COMMAND poolrad_resident_character_target_select_tests)
    add_executable(poolrad_overlay_unit38_helper_tests
                   tests/recovered/test_overlay_unit38_helper.c)
    target_link_libraries(poolrad_overlay_unit38_helper_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_unit38_helper_tests
             COMMAND poolrad_overlay_unit38_helper_tests)
    add_executable(poolrad_overlay_u9e_dispatch_0000_cpu_tests
                   tests/recovered/test_overlay_u9e_dispatch_0000_cpu.c)
    target_link_libraries(poolrad_overlay_u9e_dispatch_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_dispatch_0000_cpu_tests
             COMMAND poolrad_overlay_u9e_dispatch_0000_cpu_tests)
    add_executable(poolrad_overlay_u38_dispatch_nop_cpu_tests
                   tests/recovered/test_overlay_u38_dispatch_nop_cpu.c)
    target_link_libraries(poolrad_overlay_u38_dispatch_nop_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_dispatch_nop_cpu_tests
             COMMAND poolrad_overlay_u38_dispatch_nop_cpu_tests)
    add_executable(poolrad_overlay_u38_target_reset_133f_cpu_tests
                   tests/recovered/test_overlay_u38_target_reset_133f_cpu.c)
    target_link_libraries(poolrad_overlay_u38_target_reset_133f_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_target_reset_133f_cpu_tests
             COMMAND poolrad_overlay_u38_target_reset_133f_cpu_tests)

    add_executable(poolrad_overlay_u38_helper_cluster_cpu_tests
                   tests/recovered/test_overlay_u38_helper_cluster_cpu.c)
    target_link_libraries(poolrad_overlay_u38_helper_cluster_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_helper_cluster_cpu_tests
             COMMAND poolrad_overlay_u38_helper_cluster_cpu_tests)
    add_executable(poolrad_overlay_u9e_list_release_0026_cpu_tests
                   tests/recovered/test_overlay_u9e_list_release_0026_cpu.c)
    target_link_libraries(poolrad_overlay_u9e_list_release_0026_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_list_release_0026_cpu_tests
             COMMAND poolrad_overlay_u9e_list_release_0026_cpu_tests)

    add_executable(poolrad_overlay_u38_append_1363_cpu_tests
                   tests/recovered/test_overlay_u38_append_1363_cpu.c)
    target_link_libraries(poolrad_overlay_u38_append_1363_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_append_1363_cpu_tests
             COMMAND poolrad_overlay_u38_append_1363_cpu_tests)

    add_executable(poolrad_overlay_u38_lookup_append_2814_cpu_tests
                   tests/recovered/test_overlay_u38_lookup_append_2814_cpu.c)
    target_link_libraries(poolrad_overlay_u38_lookup_append_2814_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_lookup_append_2814_cpu_tests
             COMMAND poolrad_overlay_u38_lookup_append_2814_cpu_tests)
    add_executable(poolrad_overlay_u38_gated_append_001f_cpu_tests
                   tests/recovered/test_overlay_u38_gated_append_001f_cpu.c)
    target_link_libraries(poolrad_overlay_u38_gated_append_001f_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_gated_append_001f_cpu_tests
             COMMAND poolrad_overlay_u38_gated_append_001f_cpu_tests)
    add_executable(poolrad_overlay_u38_roll_append_1730_cpu_tests
                   tests/recovered/test_overlay_u38_roll_append_1730_cpu.c)
    target_link_libraries(poolrad_overlay_u38_roll_append_1730_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_roll_append_1730_cpu_tests
             COMMAND poolrad_overlay_u38_roll_append_1730_cpu_tests)

    add_executable(poolrad_overlay_u38_roll_effect_27d9_cpu_tests
                   tests/recovered/test_overlay_u38_roll_effect_27d9_cpu.c)
    target_link_libraries(poolrad_overlay_u38_roll_effect_27d9_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_roll_effect_27d9_cpu_tests
             COMMAND poolrad_overlay_u38_roll_effect_27d9_cpu_tests)
    add_executable(poolrad_overlay_u38_sidecar_1472_cpu_tests
                   tests/recovered/test_overlay_u38_sidecar_1472_cpu.c)
    target_link_libraries(poolrad_overlay_u38_sidecar_1472_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_sidecar_1472_cpu_tests
             COMMAND poolrad_overlay_u38_sidecar_1472_cpu_tests)

    add_executable(poolrad_overlay_u38_roll_clear_2de4_cpu_tests
                   tests/recovered/test_overlay_u38_roll_clear_2de4_cpu.c)
    target_link_libraries(poolrad_overlay_u38_roll_clear_2de4_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_roll_clear_2de4_cpu_tests
             COMMAND poolrad_overlay_u38_roll_clear_2de4_cpu_tests)
    add_executable(poolrad_overlay_u38_roll_gate_2915_cpu_tests
                   tests/recovered/test_overlay_u38_roll_gate_2915_cpu.c)
    target_link_libraries(poolrad_overlay_u38_roll_gate_2915_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_roll_gate_2915_cpu_tests
             COMMAND poolrad_overlay_u38_roll_gate_2915_cpu_tests)
    add_executable(poolrad_resident_ecl_dax_block_tests
                   tests/recovered/test_resident_ecl_dax_block.c)
    target_link_libraries(poolrad_resident_ecl_dax_block_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_ecl_dax_block_tests
             COMMAND poolrad_resident_ecl_dax_block_tests)
    add_executable(poolrad_resident_dax_rle_tests
                   tests/recovered/test_resident_dax_rle.c)
    target_link_libraries(poolrad_resident_dax_rle_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_dax_rle_tests
             COMMAND poolrad_resident_dax_rle_tests)
    add_executable(poolrad_overlay_unit38_walk_tests
                   tests/recovered/test_overlay_unit38_walk.c)
    target_link_libraries(poolrad_overlay_unit38_walk_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_unit38_walk_tests
             COMMAND poolrad_overlay_unit38_walk_tests)
    add_executable(poolrad_resident_dax_file_open_tests
                   tests/recovered/test_resident_dax_file_open.c)
    target_link_libraries(poolrad_resident_dax_file_open_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_dax_file_open_tests
             COMMAND poolrad_resident_dax_file_open_tests)
    add_executable(poolrad_resident_dax_nested_open_tests
                   tests/recovered/test_resident_dax_nested_open.c)
    target_link_libraries(poolrad_resident_dax_nested_open_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_dax_nested_open_tests
             COMMAND poolrad_resident_dax_nested_open_tests)
    add_executable(poolrad_overlay_ecl_store_hook_tests
                   tests/recovered/test_overlay_ecl_store_hook.c)
    target_link_libraries(poolrad_overlay_ecl_store_hook_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_ecl_store_hook_tests
             COMMAND poolrad_overlay_ecl_store_hook_tests)
    add_executable(poolrad_resident_dax_retry_display_tests
                   tests/recovered/test_resident_dax_retry_display.c)
    target_link_libraries(poolrad_resident_dax_retry_display_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_dax_retry_display_tests
             COMMAND poolrad_resident_dax_retry_display_tests)
    add_executable(poolrad_resident_dax_selector_02eb_tests
                   tests/recovered/test_resident_dax_selector_02eb.c)
    target_link_libraries(poolrad_resident_dax_selector_02eb_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_dax_selector_02eb_tests
             COMMAND poolrad_resident_dax_selector_02eb_tests)
    add_executable(poolrad_resident_dax_selector_push_tests
                   tests/recovered/test_resident_dax_selector_push.c)
    target_link_libraries(poolrad_resident_dax_selector_push_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_dax_selector_push_tests
             COMMAND poolrad_resident_dax_selector_push_tests)
    add_executable(poolrad_overlay_u3bd_pieces_tests
                   tests/recovered/test_overlay_u3bd_pieces.c)
    target_link_libraries(poolrad_overlay_u3bd_pieces_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_pieces_tests
             COMMAND poolrad_overlay_u3bd_pieces_tests)
    add_executable(poolrad_resident_load_route_27d9_tests
                   tests/recovered/test_resident_load_route_27d9.c)
    target_link_libraries(poolrad_resident_load_route_27d9_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_load_route_27d9_tests
             COMMAND poolrad_resident_load_route_27d9_tests)
    add_executable(poolrad_resident_load_pieces_0767_tests
                   tests/recovered/test_resident_load_pieces_0767.c)
    target_link_libraries(poolrad_resident_load_pieces_0767_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_load_pieces_0767_tests
             COMMAND poolrad_resident_load_pieces_0767_tests)
    add_executable(poolrad_resident_unequal_display_1816_tests
                   tests/recovered/test_resident_unequal_display_1816.c)
    target_link_libraries(poolrad_resident_unequal_display_1816_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_unequal_display_1816_tests
             COMMAND poolrad_resident_unequal_display_1816_tests)
    add_executable(poolrad_overlay_u3bd_wallset_tests
                   tests/recovered/test_overlay_u3bd_wallset.c)
    target_link_libraries(poolrad_overlay_u3bd_wallset_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_wallset_tests
             COMMAND poolrad_overlay_u3bd_wallset_tests)
    add_executable(poolrad_overlay_u3bd_cell_tests
                   tests/recovered/test_overlay_u3bd_cell.c)
    target_link_libraries(poolrad_overlay_u3bd_cell_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_cell_tests
             COMMAND poolrad_overlay_u3bd_cell_tests)
    add_executable(poolrad_overlay_u3bd_nibble_tests
                   tests/recovered/test_overlay_u3bd_nibble.c)
    target_link_libraries(poolrad_overlay_u3bd_nibble_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_nibble_tests
             COMMAND poolrad_overlay_u3bd_nibble_tests)
    add_executable(poolrad_overlay_u3bd_first_wall_tests
                   tests/recovered/test_overlay_u3bd_first_wall.c)
    target_link_libraries(poolrad_overlay_u3bd_first_wall_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_first_wall_tests
             COMMAND poolrad_overlay_u3bd_first_wall_tests)
    add_executable(poolrad_overlay_u3bd_view9_wall_tests
                   tests/recovered/test_overlay_u3bd_view9_wall.c)
    target_link_libraries(poolrad_overlay_u3bd_view9_wall_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_view9_wall_tests
             COMMAND poolrad_overlay_u3bd_view9_wall_tests)
    add_executable(poolrad_overlay_u3bd_loop_reset_07c7_tests
                   tests/recovered/test_overlay_u3bd_loop_reset_07c7.c)
    target_link_libraries(poolrad_overlay_u3bd_loop_reset_07c7_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_loop_reset_07c7_tests
             COMMAND poolrad_overlay_u3bd_loop_reset_07c7_tests)
    add_executable(poolrad_overlay_u3bd_first_call_07e9_tests
                   tests/recovered/test_overlay_u3bd_first_call_07e9.c)
    target_link_libraries(poolrad_overlay_u3bd_first_call_07e9_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_first_call_07e9_tests
             COMMAND poolrad_overlay_u3bd_first_call_07e9_tests)
    add_executable(poolrad_overlay_u3bd_leaf_call_07f9_tests
                   tests/recovered/test_overlay_u3bd_leaf_call_07f9.c)
    target_link_libraries(poolrad_overlay_u3bd_leaf_call_07f9_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_leaf_call_07f9_tests
             COMMAND poolrad_overlay_u3bd_leaf_call_07f9_tests)
    add_executable(poolrad_overlay_u3bd_in_grid_031f_tests
                   tests/recovered/test_overlay_u3bd_in_grid_031f.c)
    target_link_libraries(poolrad_overlay_u3bd_in_grid_031f_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_in_grid_031f_tests
             COMMAND poolrad_overlay_u3bd_in_grid_031f_tests)

    add_executable(poolrad_overlay_u3bd_place_0211_tests
                   tests/recovered/test_overlay_u3bd_place_0211.c)
    target_link_libraries(poolrad_overlay_u3bd_place_0211_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_place_0211_tests
             COMMAND poolrad_overlay_u3bd_place_0211_tests)
    add_executable(poolrad_overlay_u3bd_jne_080a_tests
                   tests/recovered/test_overlay_u3bd_jne_080a.c)
    target_link_libraries(poolrad_overlay_u3bd_jne_080a_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_jne_080a_tests
             COMMAND poolrad_overlay_u3bd_jne_080a_tests)
    add_executable(poolrad_overlay_u3bd_dual_wall_tests
                   tests/recovered/test_overlay_u3bd_dual_wall.c)
    target_link_libraries(poolrad_overlay_u3bd_dual_wall_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_dual_wall_tests
             COMMAND poolrad_overlay_u3bd_dual_wall_tests)
    add_executable(poolrad_overlay_u3bd_view1_scan_tests
                   tests/recovered/test_overlay_u3bd_view1_scan.c)
    target_link_libraries(poolrad_overlay_u3bd_view1_scan_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_view1_scan_tests
             COMMAND poolrad_overlay_u3bd_view1_scan_tests)
    add_executable(poolrad_overlay_u3bd_view3_wall_tests
                   tests/recovered/test_overlay_u3bd_view3_wall.c)
    target_link_libraries(poolrad_overlay_u3bd_view3_wall_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_view3_wall_tests
             COMMAND poolrad_overlay_u3bd_view3_wall_tests)
    add_executable(poolrad_overlay_u3bd_view4_wall_tests
                   tests/recovered/test_overlay_u3bd_view4_wall.c)
    target_link_libraries(poolrad_overlay_u3bd_view4_wall_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_view4_wall_tests
             COMMAND poolrad_overlay_u3bd_view4_wall_tests)
    add_executable(poolrad_overlay_u40c_tile_plane_tests
                   tests/recovered/test_overlay_u40c_tile_plane.c)
    target_link_libraries(poolrad_overlay_u40c_tile_plane_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u40c_tile_plane_tests
             COMMAND poolrad_overlay_u40c_tile_plane_tests)
    add_executable(poolrad_slot_a_view4_tile04_tests
                   tests/replay/test_slot_a_view4_tile04.c)
    target_link_libraries(poolrad_slot_a_view4_tile04_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_view4_tile04_tests
             COMMAND poolrad_slot_a_view4_tile04_tests)
    add_executable(poolrad_slot_a_view4_tile05_tests
                   tests/replay/test_slot_a_view4_tile05.c)
    target_link_libraries(poolrad_slot_a_view4_tile05_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_view4_tile05_tests
             COMMAND poolrad_slot_a_view4_tile05_tests)
    add_executable(poolrad_slot_a_view4_tile06_tests
                   tests/replay/test_slot_a_view4_tile06.c)
    target_link_libraries(poolrad_slot_a_view4_tile06_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_view4_tile06_tests
             COMMAND poolrad_slot_a_view4_tile06_tests)
    add_executable(poolrad_slot_a_view4_tile07_tests
                   tests/replay/test_slot_a_view4_tile07.c)
    target_link_libraries(poolrad_slot_a_view4_tile07_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_view4_tile07_tests
             COMMAND poolrad_slot_a_view4_tile07_tests)
    add_executable(poolrad_slot_a_view4_first8_compose_tests
                   tests/replay/test_slot_a_view4_first8_compose.c)
    target_link_libraries(poolrad_slot_a_view4_first8_compose_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_view4_first8_compose_tests
             COMMAND poolrad_slot_a_view4_first8_compose_tests)
    add_executable(poolrad_slot_a_view4_last6_compose_tests
                   tests/replay/test_slot_a_view4_last6_compose.c)
    target_link_libraries(poolrad_slot_a_view4_last6_compose_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_view4_last6_compose_tests
             COMMAND poolrad_slot_a_view4_last6_compose_tests)
    add_executable(poolrad_slot_a_view4_post16_first_writer_tests
                   tests/replay/test_slot_a_view4_post16_first_writer.c)
    target_link_libraries(poolrad_slot_a_view4_post16_first_writer_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_view4_post16_first_writer_tests
             COMMAND poolrad_slot_a_view4_post16_first_writer_tests)
    add_executable(poolrad_overlay_u40c_group3_tile_plane_tests
                   tests/recovered/test_overlay_u40c_group3_tile_plane.c)
    target_link_libraries(poolrad_overlay_u40c_group3_tile_plane_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u40c_group3_tile_plane_tests
             COMMAND poolrad_overlay_u40c_group3_tile_plane_tests)
    add_executable(poolrad_resident_464_group3_dirty_metadata_tests
                   tests/recovered/test_resident_464_group3_dirty_metadata.c)
    target_link_libraries(poolrad_resident_464_group3_dirty_metadata_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_464_group3_dirty_metadata_tests
             COMMAND poolrad_resident_464_group3_dirty_metadata_tests)
    add_executable(poolrad_slot_a_u40c_group3_dirty_probe
                   tools/replay/slot_a_u40c_group3_dirty_probe.c)
    target_link_libraries(poolrad_slot_a_u40c_group3_dirty_probe
                          PRIVATE poolrad_recovered)
    add_executable(poolrad_overlay_u3bd_field_tests
                   tests/recovered/test_overlay_u3bd_field.c)
    target_link_libraries(poolrad_overlay_u3bd_field_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3bd_field_tests
             COMMAND poolrad_overlay_u3bd_field_tests)
    add_executable(poolrad_overlay_u25_move_tests
                   tests/recovered/test_overlay_u25_move.c)
    target_link_libraries(poolrad_overlay_u25_move_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_move_tests
             COMMAND poolrad_overlay_u25_move_tests)
    add_executable(poolrad_overlay_u25_entry1_0136_tests
                   tests/recovered/test_overlay_u25_entry1_0136.c)
    target_link_libraries(poolrad_overlay_u25_entry1_0136_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry1_0136_tests
             COMMAND poolrad_overlay_u25_entry1_0136_tests)
    add_executable(poolrad_overlay_u25_tilde_caps_156d_tests
                   tests/recovered/test_overlay_u25_tilde_caps_156d.c)
    target_link_libraries(poolrad_overlay_u25_tilde_caps_156d_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_tilde_caps_156d_tests
             COMMAND poolrad_overlay_u25_tilde_caps_156d_tests)
    add_executable(poolrad_overlay_u25_entry14_1788_tests
                   tests/recovered/test_overlay_u25_entry14_1788.c)
    target_link_libraries(poolrad_overlay_u25_entry14_1788_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry14_1788_tests
             COMMAND poolrad_overlay_u25_entry14_1788_tests)
    add_executable(poolrad_overlay_u25_entry20_1cc3_tests
                   tests/recovered/test_overlay_u25_entry20_1cc3.c)
    target_link_libraries(poolrad_overlay_u25_entry20_1cc3_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry20_1cc3_tests
             COMMAND poolrad_overlay_u25_entry20_1cc3_tests)
    add_executable(poolrad_overlay_u25_entry13_1684_tests
                   tests/recovered/test_overlay_u25_entry13_1684.c)
    target_link_libraries(poolrad_overlay_u25_entry13_1684_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry13_1684_tests
             COMMAND poolrad_overlay_u25_entry13_1684_tests)
    add_executable(poolrad_overlay_u25_party_index_0756_tests
                   tests/recovered/test_overlay_u25_party_index_0756.c)
    target_link_libraries(poolrad_overlay_u25_party_index_0756_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_party_index_0756_tests
             COMMAND poolrad_overlay_u25_party_index_0756_tests)
    add_executable(poolrad_overlay_u25_store_string_0f53_tests
                   tests/recovered/test_overlay_u25_store_string_0f53.c)
    target_link_libraries(poolrad_overlay_u25_store_string_0f53_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_store_string_0f53_tests
             COMMAND poolrad_overlay_u25_store_string_0f53_tests)
    add_executable(poolrad_overlay_u25_store_string_0f53_composed_tests
                   tests/recovered/test_overlay_u25_store_string_0f53_composed.c)
    target_link_libraries(poolrad_overlay_u25_store_string_0f53_composed_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_store_string_0f53_composed_tests
             COMMAND poolrad_overlay_u25_store_string_0f53_composed_tests)
    add_executable(poolrad_overlay_u25_load_word_0e0c_tests
                   tests/recovered/test_overlay_u25_load_word_0e0c.c)
    target_link_libraries(poolrad_overlay_u25_load_word_0e0c_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_load_word_0e0c_tests
             COMMAND poolrad_overlay_u25_load_word_0e0c_tests)
    add_executable(poolrad_overlay_u25_store_word_0c77_tests
                   tests/recovered/test_overlay_u25_store_word_0c77.c)
    target_link_libraries(poolrad_overlay_u25_store_word_0c77_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_store_word_0c77_tests
             COMMAND poolrad_overlay_u25_store_word_0c77_tests)
    add_executable(poolrad_overlay_u25_entry23_1fb1_tests
                   tests/recovered/test_overlay_u25_entry23_1fb1.c)
    target_link_libraries(poolrad_overlay_u25_entry23_1fb1_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry23_1fb1_tests
             COMMAND poolrad_overlay_u25_entry23_1fb1_tests)
    add_executable(poolrad_overlay_u25_entry23_1fb1_composed_tests
                   tests/recovered/test_overlay_u25_entry23_1fb1_composed.c)
    target_link_libraries(poolrad_overlay_u25_entry23_1fb1_composed_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry23_1fb1_composed_tests
             COMMAND poolrad_overlay_u25_entry23_1fb1_composed_tests)
    add_executable(poolrad_overlay_u6a_sort_0824_tests
                   tests/recovered/test_overlay_u6a_sort_0824.c)
    target_link_libraries(poolrad_overlay_u6a_sort_0824_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_sort_0824_tests
             COMMAND poolrad_overlay_u6a_sort_0824_tests)
    add_executable(poolrad_overlay_u6a_record_remaining_025c_tests
                   tests/recovered/test_overlay_u6a_record_remaining_025c.c)
    target_link_libraries(poolrad_overlay_u6a_record_remaining_025c_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_record_remaining_025c_tests
             COMMAND poolrad_overlay_u6a_record_remaining_025c_tests)
    add_executable(poolrad_overlay_u6a_record_clear_high_0159_tests
                   tests/recovered/test_overlay_u6a_record_clear_high_0159.c)
    target_link_libraries(poolrad_overlay_u6a_record_clear_high_0159_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_record_clear_high_0159_tests
             COMMAND poolrad_overlay_u6a_record_clear_high_0159_tests)
    add_executable(poolrad_overlay_u6a_record_weight_0000_tests
                   tests/recovered/test_overlay_u6a_record_weight_0000.c)
    target_link_libraries(poolrad_overlay_u6a_record_weight_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_record_weight_0000_tests
             COMMAND poolrad_overlay_u6a_record_weight_0000_tests)
    add_executable(poolrad_overlay_u6a_link_high_clear_019c_tests
                   tests/recovered/test_overlay_u6a_link_high_clear_019c.c)
    target_link_libraries(poolrad_overlay_u6a_link_high_clear_019c_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_link_high_clear_019c_tests
             COMMAND poolrad_overlay_u6a_link_high_clear_019c_tests)
    add_executable(poolrad_overlay_u6a_record_walk_0214_tests
                   tests/recovered/test_overlay_u6a_record_walk_0214.c)
    target_link_libraries(poolrad_overlay_u6a_record_walk_0214_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_record_walk_0214_tests
             COMMAND poolrad_overlay_u6a_record_walk_0214_tests)
    add_executable(poolrad_overlay_u2f_record_link_clear_122b_tests
                   tests/recovered/test_overlay_u2f_record_link_clear_122b.c)
    target_link_libraries(poolrad_overlay_u2f_record_link_clear_122b_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u2f_record_link_clear_122b_tests
             COMMAND poolrad_overlay_u2f_record_link_clear_122b_tests)
    add_executable(poolrad_overlay_u3b9_handler_04f9_tests
                   tests/recovered/test_overlay_u3b9_handler_04f9.c
                   src/recovered/batch16d/vm_ovl_03b9_04f9_cpu.c)
    target_link_libraries(poolrad_overlay_u3b9_handler_04f9_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b9_handler_04f9_tests
             COMMAND poolrad_overlay_u3b9_handler_04f9_tests)
    add_executable(poolrad_overlay_u86_spell_callers_tests
                   tests/recovered/test_overlay_u86_spell_callers.c
                   src/recovered/batch16c/vm_ovl_0086_10e9_cpu.c
                   src/recovered/batch16c/vm_ovl_0086_1123_cpu.c
                   src/recovered/batch16c/vm_ovl_0086_1822_cpu.c
                   src/recovered/batch16c/vm_ovl_0086_1162_cpu.c
                   src/recovered/batch16c/vm_ovl_0086_1499_cpu.c
                   src/recovered/batch16c/vm_ovl_0086_17e9_cpu.c
                   src/recovered/batch16c/vm_ovl_0086_1a16_cpu.c
                   src/recovered/batch16c/vm_ovl_0086_1a4f_cpu.c
                   src/recovered/batch16c/vm_ovl_0086_1acc_cpu.c
                   src/recovered/batch16d/vm_ovl_0086_225d_cpu.c
                   src/recovered/batch16d/vm_ovl_0086_234c_cpu.c
                   src/recovered/batch16d/vm_ovl_0086_2604_cpu.c
                   src/recovered/batch16d/vm_ovl_0086_263d_cpu.c
                   src/recovered/batch16d/vm_ovl_0086_2f99_cpu.c
                   src/recovered/batch16d/vm_ovl_0086_302a_cpu.c
                   src/recovered/batch16d/vm_ovl_0086_30a2_cpu.c)
    target_link_libraries(poolrad_overlay_u86_spell_callers_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_spell_callers_tests
             COMMAND poolrad_overlay_u86_spell_callers_tests)
    add_executable(poolrad_overlay_u2f_handler_0000_tests
                   tests/recovered/test_overlay_u2f_handler_0000.c
                   src/recovered/batch16a/vm_ovl_002f_0000_cpu.c)
    target_link_libraries(poolrad_overlay_u2f_handler_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u2f_handler_0000_tests
             COMMAND poolrad_overlay_u2f_handler_0000_tests)
    add_executable(poolrad_overlay_u3b9_entry7_0708_cpu_tests
                   tests/recovered/test_overlay_u3b9_entry7_0708_cpu.c)
    target_link_libraries(poolrad_overlay_u3b9_entry7_0708_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b9_entry7_0708_cpu_tests
             COMMAND poolrad_overlay_u3b9_entry7_0708_cpu_tests)
    add_executable(poolrad_overlay_u3c6_0105_cpu_tests
                   tests/recovered/test_overlay_u3c6_0105_cpu.c)
    target_link_libraries(poolrad_overlay_u3c6_0105_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_0105_cpu_tests
             COMMAND poolrad_overlay_u3c6_0105_cpu_tests)
    add_executable(poolrad_overlay_u6c_record_table_sum_3f31_tests
                   tests/recovered/test_overlay_u6c_record_table_sum_3f31.c)
    target_link_libraries(poolrad_overlay_u6c_record_table_sum_3f31_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6c_record_table_sum_3f31_tests
             COMMAND poolrad_overlay_u6c_record_table_sum_3f31_tests)
    add_executable(poolrad_overlay_u33_both_outside_1403_tests
                   tests/recovered/test_overlay_u33_both_outside_1403.c)
    target_link_libraries(poolrad_overlay_u33_both_outside_1403_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_both_outside_1403_tests
             COMMAND poolrad_overlay_u33_both_outside_1403_tests)
    add_executable(poolrad_overlay_u6c_record_tier_3fb3_tests
                   tests/recovered/test_overlay_u6c_record_tier_3fb3.c)
    target_link_libraries(poolrad_overlay_u6c_record_tier_3fb3_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6c_record_tier_3fb3_tests
             COMMAND poolrad_overlay_u6c_record_tier_3fb3_tests)
    add_executable(poolrad_overlay_u6c_record_weighted_408c_tests
                   tests/recovered/test_overlay_u6c_record_weighted_408c.c)
    target_link_libraries(poolrad_overlay_u6c_record_weighted_408c_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6c_record_weighted_408c_tests
             COMMAND poolrad_overlay_u6c_record_weighted_408c_tests)
    add_executable(poolrad_overlay_u6c_record_roll_sum_4235_tests
                   tests/recovered/test_overlay_u6c_record_roll_sum_4235.c)
    target_link_libraries(poolrad_overlay_u6c_record_roll_sum_4235_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6c_record_roll_sum_4235_tests
             COMMAND poolrad_overlay_u6c_record_roll_sum_4235_tests)
    add_executable(poolrad_overlay_u7f_record_word_add_003a_tests
                   tests/recovered/test_overlay_u7f_record_word_add_003a.c)
    target_link_libraries(poolrad_overlay_u7f_record_word_add_003a_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_record_word_add_003a_tests
             COMMAND poolrad_overlay_u7f_record_word_add_003a_tests)
    add_executable(poolrad_overlay_u38_pair_04ba_tests
                   tests/recovered/test_overlay_u38_pair_04ba.c)
    add_executable(poolrad_overlay_u33_party_attach_12e1_cpu_tests
                   tests/recovered/test_overlay_u33_party_attach_12e1_cpu.c)
    target_link_libraries(poolrad_overlay_u33_party_attach_12e1_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_party_attach_12e1_cpu_tests
             COMMAND poolrad_overlay_u33_party_attach_12e1_cpu_tests)
    add_executable(poolrad_overlay_u9e_character_pair_115c_cpu_tests
                   tests/recovered/test_overlay_u9e_character_pair_115c_cpu.c)
    target_link_libraries(poolrad_overlay_u9e_character_pair_115c_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_character_pair_115c_cpu_tests
             COMMAND poolrad_overlay_u9e_character_pair_115c_cpu_tests)
    target_link_libraries(poolrad_overlay_u38_pair_04ba_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_pair_04ba_tests
             COMMAND poolrad_overlay_u38_pair_04ba_tests)
    add_executable(poolrad_overlay_u3c6_step_071a_tests
                   tests/recovered/test_overlay_u3c6_step_071a.c)
    target_link_libraries(poolrad_overlay_u3c6_step_071a_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_step_071a_tests
             COMMAND poolrad_overlay_u3c6_step_071a_tests)
    add_executable(poolrad_overlay_u3c6_in_range_06e9_tests
                   tests/recovered/test_overlay_u3c6_in_range_06e9.c)
    target_link_libraries(poolrad_overlay_u3c6_in_range_06e9_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_in_range_06e9_tests
             COMMAND poolrad_overlay_u3c6_in_range_06e9_tests)
    add_executable(poolrad_overlay_u6a_party_before_14a9_tests
                   tests/recovered/test_overlay_u6a_party_before_14a9.c)
    target_link_libraries(poolrad_overlay_u6a_party_before_14a9_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_party_before_14a9_tests
             COMMAND poolrad_overlay_u6a_party_before_14a9_tests)
    add_executable(poolrad_overlay_u6a_party_after_1601_tests
                   tests/recovered/test_overlay_u6a_party_after_1601.c)
    target_link_libraries(poolrad_overlay_u6a_party_after_1601_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_party_after_1601_tests
             COMMAND poolrad_overlay_u6a_party_after_1601_tests)
    add_executable(poolrad_overlay_u6f_vector_merge_032f_tests
                   tests/recovered/test_overlay_u6f_vector_merge_032f.c)
    target_link_libraries(poolrad_overlay_u6f_vector_merge_032f_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_vector_merge_032f_tests
             COMMAND poolrad_overlay_u6f_vector_merge_032f_tests)
    add_executable(poolrad_overlay_u7f_div5_tests
                   tests/recovered/test_overlay_u7f_div5.c)
    target_link_libraries(poolrad_overlay_u7f_div5_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_div5_tests
             COMMAND poolrad_overlay_u7f_div5_tests)
    add_executable(poolrad_overlay_u7f_caller_1010_tests
                   tests/recovered/test_overlay_u7f_caller_1010.c)
    target_link_libraries(poolrad_overlay_u7f_caller_1010_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_caller_1010_tests
             COMMAND poolrad_overlay_u7f_caller_1010_tests)
    add_executable(poolrad_overlay_u7f_caller_1010_live_cs_tests
                   tests/recovered/test_overlay_u7f_caller_1010_live_cs.c)
    if(APPLE)
        # Apple ld lacks --wrap; interpose by compiling the original caller once more
        # as an OBJECT library so its FillChar calls go to the test's wrapper, which
        # then calls the real leaf from poolrad_recovered. The library's own
        # overlay_u7f_caller_1010.o is not pulled because pr_u7f_caller_1010 is already
        # defined by these objects. Definitions set here never reach poolrad_recovered's
        # compile of the same file.
        add_library(poolrad_overlay_u7f_caller_1010_apple_wrap OBJECT
            ${CMAKE_CURRENT_SOURCE_DIR}/src/recovered/overlay_u7f_caller_1010.c)
        target_compile_definitions(poolrad_overlay_u7f_caller_1010_apple_wrap PRIVATE
            pr_system_fillchar_16a8=__wrap_pr_system_fillchar_16a8)
        target_include_directories(poolrad_overlay_u7f_caller_1010_apple_wrap PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/include
            ${CMAKE_CURRENT_SOURCE_DIR}/src/recovered)
        target_compile_options(poolrad_overlay_u7f_caller_1010_apple_wrap PRIVATE
            -Wall -Wextra -Wpedantic)
        target_sources(poolrad_overlay_u7f_caller_1010_live_cs_tests PRIVATE
            $<TARGET_OBJECTS:poolrad_overlay_u7f_caller_1010_apple_wrap>)
        target_compile_definitions(poolrad_overlay_u7f_caller_1010_live_cs_tests PRIVATE
            __real_pr_system_fillchar_16a8=pr_system_fillchar_16a8)
    else()
        target_link_options(poolrad_overlay_u7f_caller_1010_live_cs_tests PRIVATE -Wl,--wrap=pr_system_fillchar_16a8)
    endif()
    target_link_libraries(poolrad_overlay_u7f_caller_1010_live_cs_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_caller_1010_live_cs_tests
             COMMAND poolrad_overlay_u7f_caller_1010_live_cs_tests)

    add_executable(poolrad_overlay_u7f_clear_0508_tests
                   tests/recovered/test_overlay_u7f_clear_0508.c)
    target_link_libraries(poolrad_overlay_u7f_clear_0508_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_clear_0508_tests
             COMMAND poolrad_overlay_u7f_clear_0508_tests)
    add_executable(poolrad_overlay_u7f_resource_subtract_0a01_tests
                   tests/recovered/test_overlay_u7f_resource_subtract_0a01.c)
    target_link_libraries(poolrad_overlay_u7f_resource_subtract_0a01_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_resource_subtract_0a01_tests
             COMMAND poolrad_overlay_u7f_resource_subtract_0a01_tests)
    add_executable(poolrad_overlay_u7f_record_subtract_0020_tests
                   tests/recovered/test_overlay_u7f_record_subtract_0020.c)
    target_link_libraries(poolrad_overlay_u7f_record_subtract_0020_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_record_subtract_0020_tests
             COMMAND poolrad_overlay_u7f_record_subtract_0020_tests)
    add_executable(poolrad_overlay_u7f_div5_dwords_tests
                   tests/recovered/test_overlay_u7f_div5_dwords.c)
    target_link_libraries(poolrad_overlay_u7f_div5_dwords_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_div5_dwords_tests
             COMMAND poolrad_overlay_u7f_div5_dwords_tests)
    add_executable(poolrad_overlay_u7f_party_count_05e0_tests
                   tests/recovered/test_overlay_u7f_party_count_05e0.c)
    target_link_libraries(poolrad_overlay_u7f_party_count_05e0_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_party_count_05e0_tests
             COMMAND poolrad_overlay_u7f_party_count_05e0_tests)
    add_executable(poolrad_overlay_u7f_party_count_05e0_sweep_tests
                   tests/recovered/test_overlay_u7f_party_count_05e0_sweep.c)
    target_link_libraries(poolrad_overlay_u7f_party_count_05e0_sweep_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_party_count_05e0_sweep_tests
             COMMAND poolrad_overlay_u7f_party_count_05e0_sweep_tests)
    add_executable(poolrad_overlay_u7f_state_flags_0f7e_tests
                   tests/recovered/test_overlay_u7f_state_flags_0f7e.c)
    target_link_libraries(poolrad_overlay_u7f_state_flags_0f7e_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_state_flags_0f7e_tests
             COMMAND poolrad_overlay_u7f_state_flags_0f7e_tests)
    add_executable(poolrad_overlay_u7f_roll_call_0fde_tests
                   tests/recovered/test_overlay_u7f_roll_call_0fde.c)
    target_link_libraries(poolrad_overlay_u7f_roll_call_0fde_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_roll_call_0fde_tests
             COMMAND poolrad_overlay_u7f_roll_call_0fde_tests)
    add_executable(poolrad_overlay_u7f_roll_prefix_0fd2_tests
                   tests/recovered/test_overlay_u7f_roll_prefix_0fd2.c)
    target_link_libraries(poolrad_overlay_u7f_roll_prefix_0fd2_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_roll_prefix_0fd2_tests
             COMMAND poolrad_overlay_u7f_roll_prefix_0fd2_tests)
    add_executable(poolrad_overlay_u7f_roll_return_0fe3_tests
                   tests/recovered/test_overlay_u7f_roll_return_0fe3.c)
    target_link_libraries(poolrad_overlay_u7f_roll_return_0fe3_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_roll_return_0fe3_tests
             COMMAND poolrad_overlay_u7f_roll_return_0fe3_tests)
    add_executable(poolrad_overlay_u7f_roll_composed_0fd2_tests
                   tests/recovered/test_overlay_u7f_roll_composed_0fd2.c)
    target_link_libraries(poolrad_overlay_u7f_roll_composed_0fd2_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_roll_composed_0fd2_tests
             COMMAND poolrad_overlay_u7f_roll_composed_0fd2_tests)
    add_executable(poolrad_overlay_u33_byte_flags_08a4_tests
                   tests/recovered/test_overlay_u33_byte_flags_08a4.c)
    target_link_libraries(poolrad_overlay_u33_byte_flags_08a4_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_byte_flags_08a4_tests
             COMMAND poolrad_overlay_u33_byte_flags_08a4_tests)
    add_executable(poolrad_overlay_u33_pair_writer_0b97_tests
                   tests/recovered/test_overlay_u33_pair_writer_0b97.c)
    target_link_libraries(poolrad_overlay_u33_pair_writer_0b97_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_pair_writer_0b97_tests
             COMMAND poolrad_overlay_u33_pair_writer_0b97_tests)
    add_executable(poolrad_overlay_u33_clipped_writer_0221_tests
                   tests/recovered/test_overlay_u33_clipped_writer_0221.c)
    target_link_libraries(poolrad_overlay_u33_clipped_writer_0221_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_clipped_writer_0221_tests
             COMMAND poolrad_overlay_u33_clipped_writer_0221_tests)
    add_executable(poolrad_overlay_u33_stamp_block_02ba_tests
                   tests/recovered/test_overlay_u33_stamp_block_02ba.c)
    target_link_libraries(poolrad_overlay_u33_stamp_block_02ba_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_stamp_block_02ba_tests
             COMMAND poolrad_overlay_u33_stamp_block_02ba_tests)
    add_executable(poolrad_overlay_u33_stamp_square_0377_tests
                   tests/recovered/test_overlay_u33_stamp_square_0377.c)
    target_link_libraries(poolrad_overlay_u33_stamp_square_0377_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_stamp_square_0377_tests
             COMMAND poolrad_overlay_u33_stamp_square_0377_tests)
    add_executable(poolrad_overlay_u3b4_case_maps_tests
                   tests/recovered/test_overlay_u3b4_case_maps.c)
    target_link_libraries(poolrad_overlay_u3b4_case_maps_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b4_case_maps_tests
             COMMAND poolrad_overlay_u3b4_case_maps_tests)
    add_executable(poolrad_overlay_u31_step_gate_0675_tests
                   tests/recovered/test_overlay_u31_step_gate_0675.c)
    target_include_directories(poolrad_overlay_u31_step_gate_0675_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u31_step_gate_0675_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u31_step_gate_0675_tests
             COMMAND poolrad_overlay_u31_step_gate_0675_tests)
    add_executable(poolrad_overlay_u33_neighbourhood_0810_tests
                   tests/recovered/test_overlay_u33_neighbourhood_0810.c)
    target_include_directories(poolrad_overlay_u33_neighbourhood_0810_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u33_neighbourhood_0810_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_neighbourhood_0810_tests
             COMMAND poolrad_overlay_u33_neighbourhood_0810_tests)
    add_executable(poolrad_overlay_u33_cell_lookup_012b_tests
                   tests/recovered/test_overlay_u33_cell_lookup_012b.c)
    target_link_libraries(poolrad_overlay_u33_cell_lookup_012b_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_cell_lookup_012b_tests
             COMMAND poolrad_overlay_u33_cell_lookup_012b_tests)
    add_executable(poolrad_overlay_u33_cell_pair_01ad_tests
                   tests/recovered/test_overlay_u33_cell_pair_01ad.c)
    target_link_libraries(poolrad_overlay_u33_cell_pair_01ad_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_cell_pair_01ad_tests
             COMMAND poolrad_overlay_u33_cell_pair_01ad_tests)
    add_executable(poolrad_overlay_u86_record_predicate_323d_tests
                   tests/recovered/test_overlay_u86_record_predicate_323d.c)
    target_link_libraries(poolrad_overlay_u86_record_predicate_323d_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_record_predicate_323d_tests
             COMMAND poolrad_overlay_u86_record_predicate_323d_tests)
    add_executable(poolrad_overlay_u86_status_1499_full_tests
                   tests/recovered/test_overlay_u86_status_1499_full.c)
    target_link_libraries(poolrad_overlay_u86_status_1499_full_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_status_1499_full_tests
             COMMAND poolrad_overlay_u86_status_1499_full_tests)
    add_executable(poolrad_overlay_u86_status_263d_full_tests
                   tests/recovered/test_overlay_u86_status_263d_full.c)
    target_link_libraries(poolrad_overlay_u86_status_263d_full_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_status_263d_full_tests
             COMMAND poolrad_overlay_u86_status_263d_full_tests)
    add_executable(poolrad_overlay_u38_effects_install_31a2_tests
                   tests/recovered/test_overlay_u38_effects_install_31a2.c)
    target_link_libraries(poolrad_overlay_u38_effects_install_31a2_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_effects_install_31a2_tests
             COMMAND poolrad_overlay_u38_effects_install_31a2_tests)
    add_executable(poolrad_overlay_u86_procvars_3413_tests
                   tests/recovered/test_overlay_u86_procvars_3413.c)
    target_link_libraries(poolrad_overlay_u86_procvars_3413_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_procvars_3413_tests
             COMMAND poolrad_overlay_u86_procvars_3413_tests)
    add_executable(poolrad_overlay_u77_active_select_27df_tests
                   tests/recovered/test_overlay_u77_active_select_27df.c)
    target_link_libraries(poolrad_overlay_u77_active_select_27df_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u77_active_select_27df_tests
             COMMAND poolrad_overlay_u77_active_select_27df_tests)
    add_executable(poolrad_overlay_u77_weighted_28be_tests
                   tests/recovered/test_overlay_u77_weighted_28be.c)
    target_link_libraries(poolrad_overlay_u77_weighted_28be_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u77_weighted_28be_tests
             COMMAND poolrad_overlay_u77_weighted_28be_tests)
    add_executable(poolrad_overlay_u77_stack_189d_tests
                   tests/recovered/test_overlay_u77_stack_189d.c)
    target_link_libraries(poolrad_overlay_u77_stack_189d_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u77_stack_189d_tests
             COMMAND poolrad_overlay_u77_stack_189d_tests)
    add_executable(poolrad_overlay_u77_split_17ed_tests
                   tests/recovered/test_overlay_u77_split_17ed.c)
    target_link_libraries(poolrad_overlay_u77_split_17ed_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u77_split_17ed_tests
             COMMAND poolrad_overlay_u77_split_17ed_tests)
    add_executable(poolrad_overlay_u1c_sprite_off_2aa2_tests
                   tests/recovered/test_overlay_u1c_sprite_off_2aa2.c)
    target_link_libraries(poolrad_overlay_u1c_sprite_off_2aa2_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_sprite_off_2aa2_tests
             COMMAND poolrad_overlay_u1c_sprite_off_2aa2_tests)
    add_executable(poolrad_overlay_u1c_clear_box_2b14_tests
                   tests/recovered/test_overlay_u1c_clear_box_2b14.c)
    target_link_libraries(poolrad_overlay_u1c_clear_box_2b14_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_clear_box_2b14_tests
             COMMAND poolrad_overlay_u1c_clear_box_2b14_tests)
    add_executable(poolrad_overlay_u1c_clock_2ac1_tests
                   tests/recovered/test_overlay_u1c_clock_2ac1.c)
    target_link_libraries(poolrad_overlay_u1c_clock_2ac1_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_clock_2ac1_tests
             COMMAND poolrad_overlay_u1c_clock_2ac1_tests)
    add_executable(poolrad_overlay_u1c_return_0a9f_tests
                   tests/recovered/test_overlay_u1c_return_0a9f.c)
    target_link_libraries(poolrad_overlay_u1c_return_0a9f_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_return_0a9f_tests
             COMMAND poolrad_overlay_u1c_return_0a9f_tests)
    add_executable(poolrad_overlay_u1c_compare_and_0aed_tests
                   tests/recovered/test_overlay_u1c_compare_and_0aed.c)
    target_link_libraries(poolrad_overlay_u1c_compare_and_0aed_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_compare_and_0aed_tests
             COMMAND poolrad_overlay_u1c_compare_and_0aed_tests)
    add_executable(poolrad_overlay_u1c_gosub_0111_tests
                   tests/recovered/test_overlay_u1c_gosub_0111.c)
    target_link_libraries(poolrad_overlay_u1c_gosub_0111_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_gosub_0111_tests
             COMMAND poolrad_overlay_u1c_gosub_0111_tests)
    add_executable(poolrad_overlay_u1c_goto_00f4_tests
                   tests/recovered/test_overlay_u1c_goto_00f4.c)
    target_link_libraries(poolrad_overlay_u1c_goto_00f4_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_goto_00f4_tests
             COMMAND poolrad_overlay_u1c_goto_00f4_tests)
    add_executable(poolrad_overlay_u1c_input_number_0951_tests
                   tests/recovered/test_overlay_u1c_input_number_0951.c)
    target_link_libraries(poolrad_overlay_u1c_input_number_0951_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_input_number_0951_tests
             COMMAND poolrad_overlay_u1c_input_number_0951_tests)
    add_executable(poolrad_overlay_u1c_input_string_0994_tests
                   tests/recovered/test_overlay_u1c_input_string_0994.c)
    target_link_libraries(poolrad_overlay_u1c_input_string_0994_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_input_string_0994_tests
             COMMAND poolrad_overlay_u1c_input_string_0994_tests)
    add_executable(poolrad_overlay_u1c_vertical_menu_prefix_0f08_tests
                   tests/recovered/test_overlay_u1c_vertical_menu_prefix_0f08.c)
    target_link_libraries(poolrad_overlay_u1c_vertical_menu_prefix_0f08_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_vertical_menu_prefix_0f08_tests
             COMMAND poolrad_overlay_u1c_vertical_menu_prefix_0f08_tests)
    add_executable(poolrad_overlay_u3b0_entry6_1140_tests
                   tests/recovered/test_overlay_u3b0_entry6_1140.c)
    target_link_libraries(poolrad_overlay_u3b0_entry6_1140_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_entry6_1140_tests
             COMMAND poolrad_overlay_u3b0_entry6_1140_tests)
    add_executable(poolrad_overlay_u3b0_087b_jae_tests
                   tests/recovered/test_overlay_u3b0_087b_jae.c)
    target_link_libraries(poolrad_overlay_u3b0_087b_jae_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_087b_jae_tests
             COMMAND poolrad_overlay_u3b0_087b_jae_tests)
    add_executable(poolrad_overlay_u3b0_0880_es_al_read_tests
                   tests/recovered/test_overlay_u3b0_0880_es_al_read.c)
    target_link_libraries(poolrad_overlay_u3b0_0880_es_al_read_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0880_es_al_read_tests
             COMMAND poolrad_overlay_u3b0_0880_es_al_read_tests)
    add_executable(poolrad_overlay_u3b0_0883_xor_ah_tests
                   tests/recovered/test_overlay_u3b0_0883_xor_ah.c)
    target_link_libraries(poolrad_overlay_u3b0_0883_xor_ah_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0883_xor_ah_tests
             COMMAND poolrad_overlay_u3b0_0883_xor_ah_tests)
    add_executable(poolrad_overlay_u3b0_0885_mov_dx_ax_tests
                   tests/recovered/test_overlay_u3b0_0885_mov_dx_ax.c)
    target_link_libraries(poolrad_overlay_u3b0_0885_mov_dx_ax_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0885_mov_dx_ax_tests
             COMMAND poolrad_overlay_u3b0_0885_mov_dx_ax_tests)
    add_executable(poolrad_overlay_u3b0_0887_ss_di_read_tests
                   tests/recovered/test_overlay_u3b0_0887_ss_di_read.c)
    target_link_libraries(poolrad_overlay_u3b0_0887_ss_di_read_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0887_ss_di_read_tests
             COMMAND poolrad_overlay_u3b0_0887_ss_di_read_tests)
    add_executable(poolrad_overlay_u3b0_088a_ss_al_read_tests
                   tests/recovered/test_overlay_u3b0_088a_ss_al_read.c)
    target_link_libraries(poolrad_overlay_u3b0_088a_ss_al_read_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_088a_ss_al_read_tests
             COMMAND poolrad_overlay_u3b0_088a_ss_al_read_tests)
    add_executable(poolrad_overlay_u3b0_088e_cbw_tests
                   tests/recovered/test_overlay_u3b0_088e_cbw.c)
    target_link_libraries(poolrad_overlay_u3b0_088e_cbw_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_088e_cbw_tests
             COMMAND poolrad_overlay_u3b0_088e_cbw_tests)
    add_executable(poolrad_overlay_u3b0_08ba_les_di_tests
                   tests/recovered/test_overlay_u3b0_08ba_les_di.c)
    target_link_libraries(poolrad_overlay_u3b0_08ba_les_di_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_08ba_les_di_tests
             COMMAND poolrad_overlay_u3b0_08ba_les_di_tests)
    add_executable(poolrad_overlay_u3b0_08bd_es_ax_read_tests
                   tests/recovered/test_overlay_u3b0_08bd_es_ax_read.c)
    target_link_libraries(poolrad_overlay_u3b0_08bd_es_ax_read_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_08bd_es_ax_read_tests
             COMMAND poolrad_overlay_u3b0_08bd_es_ax_read_tests)
    add_executable(poolrad_overlay_u3b0_08c1_es_dx_read_tests
                   tests/recovered/test_overlay_u3b0_08c1_es_dx_read.c)
    target_link_libraries(poolrad_overlay_u3b0_08c1_es_dx_read_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_08c1_es_dx_read_tests
             COMMAND poolrad_overlay_u3b0_08c1_es_dx_read_tests)
    add_executable(poolrad_overlay_u3b0_08c5_ss_ax_store_tests
                   tests/recovered/test_overlay_u3b0_08c5_ss_ax_store.c)
    target_link_libraries(poolrad_overlay_u3b0_08c5_ss_ax_store_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_08c5_ss_ax_store_tests
             COMMAND poolrad_overlay_u3b0_08c5_ss_ax_store_tests)
    add_executable(poolrad_overlay_u3b0_08c8_ss_dx_store_tests
                   tests/recovered/test_overlay_u3b0_08c8_ss_dx_store.c)
    target_link_libraries(poolrad_overlay_u3b0_08c8_ss_dx_store_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_08c8_ss_dx_store_tests
             COMMAND poolrad_overlay_u3b0_08c8_ss_dx_store_tests)
    add_executable(poolrad_overlay_u3b0_088f_add_ax_dx_tests
                   tests/recovered/test_overlay_u3b0_088f_add_ax_dx.c)
    target_link_libraries(poolrad_overlay_u3b0_088f_add_ax_dx_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_088f_add_ax_dx_tests
             COMMAND poolrad_overlay_u3b0_088f_add_ax_dx_tests)
    add_executable(poolrad_overlay_u3b0_0891_push_ax_tests
                   tests/recovered/test_overlay_u3b0_0891_push_ax.c)
    target_link_libraries(poolrad_overlay_u3b0_0891_push_ax_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0891_push_ax_tests
             COMMAND poolrad_overlay_u3b0_0891_push_ax_tests)
    add_executable(poolrad_overlay_u3b0_0895_push_ax_tests
                   tests/recovered/test_overlay_u3b0_0895_push_ax.c)
    target_link_libraries(poolrad_overlay_u3b0_0895_push_ax_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0895_push_ax_tests
             COMMAND poolrad_overlay_u3b0_0895_push_ax_tests)
    add_executable(poolrad_overlay_u3b0_08cb_ss_inc_tests
                   tests/recovered/test_overlay_u3b0_08cb_ss_inc.c)
    target_link_libraries(poolrad_overlay_u3b0_08cb_ss_inc_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_08cb_ss_inc_tests
             COMMAND poolrad_overlay_u3b0_08cb_ss_inc_tests)
    add_executable(poolrad_overlay_u3b0_08ce_jmp_tests
                   tests/recovered/test_overlay_u3b0_08ce_jmp.c)
    target_link_libraries(poolrad_overlay_u3b0_08ce_jmp_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_08ce_jmp_tests
             COMMAND poolrad_overlay_u3b0_08ce_jmp_tests)
    add_executable(poolrad_overlay_u3b0_0892_ss_al_load_tests
                   tests/recovered/test_overlay_u3b0_0892_ss_al_load.c)
    target_link_libraries(poolrad_overlay_u3b0_0892_ss_al_load_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0892_ss_al_load_tests
             COMMAND poolrad_overlay_u3b0_0892_ss_al_load_tests)
    add_executable(poolrad_overlay_u3b0_0896_mov_al_zero_tests
                   tests/recovered/test_overlay_u3b0_0896_mov_al_zero.c)
    target_link_libraries(poolrad_overlay_u3b0_0896_mov_al_zero_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0896_mov_al_zero_tests
             COMMAND poolrad_overlay_u3b0_0896_mov_al_zero_tests)
    add_executable(poolrad_overlay_u3b0_0898_push_ax_tests
                   tests/recovered/test_overlay_u3b0_0898_push_ax.c)
    target_link_libraries(poolrad_overlay_u3b0_0898_push_ax_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0898_push_ax_tests
             COMMAND poolrad_overlay_u3b0_0898_push_ax_tests)
    add_executable(poolrad_overlay_u3b0_0899_les_di_tests
                   tests/recovered/test_overlay_u3b0_0899_les_di.c)
    target_link_libraries(poolrad_overlay_u3b0_0899_les_di_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0899_les_di_tests
             COMMAND poolrad_overlay_u3b0_0899_les_di_tests)
    add_executable(poolrad_overlay_u3b0_089c_es_al_read_tests
                   tests/recovered/test_overlay_u3b0_089c_es_al_read.c)
    target_link_libraries(poolrad_overlay_u3b0_089c_es_al_read_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_089c_es_al_read_tests
             COMMAND poolrad_overlay_u3b0_089c_es_al_read_tests)
    add_executable(poolrad_overlay_u3b0_089f_xor_ah_tests
                   tests/recovered/test_overlay_u3b0_089f_xor_ah.c)
    target_link_libraries(poolrad_overlay_u3b0_089f_xor_ah_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_089f_xor_ah_tests
             COMMAND poolrad_overlay_u3b0_089f_xor_ah_tests)
    add_executable(poolrad_overlay_u3b0_087d_les_di_tests
                   tests/recovered/test_overlay_u3b0_087d_les_di.c)
    target_link_libraries(poolrad_overlay_u3b0_087d_les_di_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_087d_les_di_tests
             COMMAND poolrad_overlay_u3b0_087d_les_di_tests)
    add_executable(poolrad_overlay_u3b0_0877_cmp_al_tests
                   tests/recovered/test_overlay_u3b0_0877_cmp_al.c)
    target_link_libraries(poolrad_overlay_u3b0_0877_cmp_al_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0877_cmp_al_tests
             COMMAND poolrad_overlay_u3b0_0877_cmp_al_tests)
    add_executable(poolrad_overlay_u3b0_0874_di_load_tests
                   tests/recovered/test_overlay_u3b0_0874_di_load.c)
    target_link_libraries(poolrad_overlay_u3b0_0874_di_load_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_0874_di_load_tests
             COMMAND poolrad_overlay_u3b0_0874_di_load_tests)
    add_executable(poolrad_overlay_u3b0_leaf_0711_tests
                   tests/recovered/test_overlay_u3b0_leaf_0711.c)
    target_link_libraries(poolrad_overlay_u3b0_leaf_0711_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_leaf_0711_tests
             COMMAND poolrad_overlay_u3b0_leaf_0711_tests)
    add_executable(poolrad_overlay_u3b0_entry1_0000_tests
                   tests/recovered/test_overlay_u3b0_entry1_0000.c)
    target_link_libraries(poolrad_overlay_u3b0_entry1_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_entry1_0000_tests
             COMMAND poolrad_overlay_u3b0_entry1_0000_tests)
    add_executable(poolrad_overlay_u3b0_leaf_0067_tests
                   tests/recovered/test_overlay_u3b0_leaf_0067.c)
    target_link_libraries(poolrad_overlay_u3b0_leaf_0067_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_leaf_0067_tests
             COMMAND poolrad_overlay_u3b0_leaf_0067_tests)
    add_executable(poolrad_overlay_u38_sidecar_flag_0918_tests
                   tests/recovered/test_overlay_u38_sidecar_flag_0918.c)
    target_link_libraries(poolrad_overlay_u38_sidecar_flag_0918_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_sidecar_flag_0918_tests
             COMMAND poolrad_overlay_u38_sidecar_flag_0918_tests)
    add_executable(poolrad_overlay_u38_leaf_2002_tests
                   tests/recovered/test_overlay_u38_leaf_2002.c)
    target_link_libraries(poolrad_overlay_u38_leaf_2002_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_leaf_2002_tests
             COMMAND poolrad_overlay_u38_leaf_2002_tests)
    add_executable(poolrad_overlay_u38_target_select_101d_tests
                   tests/recovered/test_overlay_u38_target_select_101d.c)
    target_link_libraries(poolrad_overlay_u38_target_select_101d_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_target_select_101d_tests
             COMMAND poolrad_overlay_u38_target_select_101d_tests)
    add_executable(poolrad_overlay_u38_target_mask81_25bc_tests
                   tests/recovered/test_overlay_u38_target_mask81_25bc.c)
    target_link_libraries(poolrad_overlay_u38_target_mask81_25bc_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_target_mask81_25bc_tests
             COMMAND poolrad_overlay_u38_target_mask81_25bc_tests)
    add_executable(poolrad_overlay_u38_roll_dispatch_1699_tests
                   tests/recovered/test_overlay_u38_roll_dispatch_1699.c)
    target_link_libraries(poolrad_overlay_u38_roll_dispatch_1699_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_roll_dispatch_1699_tests
             COMMAND poolrad_overlay_u38_roll_dispatch_1699_tests)
    add_executable(poolrad_overlay_u38_target_reset_2b7d_tests
                   tests/recovered/test_overlay_u38_target_reset_2b7d.c)
    target_link_libraries(poolrad_overlay_u38_target_reset_2b7d_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_target_reset_2b7d_tests
             COMMAND poolrad_overlay_u38_target_reset_2b7d_tests)
    add_executable(poolrad_overlay_u38_link_message_2bc8_tests
                   tests/recovered/test_overlay_u38_link_message_2bc8.c)
    target_link_libraries(poolrad_overlay_u38_link_message_2bc8_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_link_message_2bc8_tests
             COMMAND poolrad_overlay_u38_link_message_2bc8_tests)
    add_executable(poolrad_overlay_u38_effect_match_12b2_tests
                   tests/recovered/test_overlay_u38_effect_match_12b2.c)
    target_link_libraries(poolrad_overlay_u38_effect_match_12b2_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_effect_match_12b2_tests
             COMMAND poolrad_overlay_u38_effect_match_12b2_tests)
    add_executable(poolrad_overlay_u38_effect_clear_264b_tests
                   tests/recovered/test_overlay_u38_effect_clear_264b.c)
    target_link_libraries(poolrad_overlay_u38_effect_clear_264b_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_effect_clear_264b_tests
             COMMAND poolrad_overlay_u38_effect_clear_264b_tests)
    add_executable(poolrad_overlay_u38_target_index_gate_2a87_tests
                   tests/recovered/test_overlay_u38_target_index_gate_2a87.c)
    target_link_libraries(poolrad_overlay_u38_target_index_gate_2a87_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_target_index_gate_2a87_tests
             COMMAND poolrad_overlay_u38_target_index_gate_2a87_tests)
    add_executable(poolrad_overlay_u38_effect_scale_clear_2d88_tests
                   tests/recovered/test_overlay_u38_effect_scale_clear_2d88.c)
    target_link_libraries(poolrad_overlay_u38_effect_scale_clear_2d88_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_effect_scale_clear_2d88_tests
             COMMAND poolrad_overlay_u38_effect_scale_clear_2d88_tests)
    add_executable(poolrad_overlay_u38_target_gate_2ae6_tests
                   tests/recovered/test_overlay_u38_target_gate_2ae6.c)
    target_link_libraries(poolrad_overlay_u38_target_gate_2ae6_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_target_gate_2ae6_tests
             COMMAND poolrad_overlay_u38_target_gate_2ae6_tests)
    add_executable(poolrad_overlay_u38_link_roll_2b20_tests
                   tests/recovered/test_overlay_u38_link_roll_2b20.c)
    target_link_libraries(poolrad_overlay_u38_link_roll_2b20_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_link_roll_2b20_tests
             COMMAND poolrad_overlay_u38_link_roll_2b20_tests)
    add_executable(poolrad_overlay_u1c_vertical_menu_one_node_0f73_tests
                   tests/recovered/test_overlay_u1c_vertical_menu_one_node_0f73.c)
    target_link_libraries(poolrad_overlay_u1c_vertical_menu_one_node_0f73_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_vertical_menu_one_node_0f73_tests
             COMMAND poolrad_overlay_u1c_vertical_menu_one_node_0f73_tests)
    add_executable(poolrad_overlay_u1c_vertical_menu_null_head_0f73_tests
                   tests/recovered/test_overlay_u1c_vertical_menu_null_head_0f73.c)
    target_link_libraries(poolrad_overlay_u1c_vertical_menu_null_head_0f73_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_vertical_menu_null_head_0f73_tests
             COMMAND poolrad_overlay_u1c_vertical_menu_null_head_0f73_tests)
    add_executable(poolrad_overlay_u1c_vertical_menu_two_node_0f73_tests
                   tests/recovered/test_overlay_u1c_vertical_menu_two_node_0f73.c)
    target_link_libraries(poolrad_overlay_u1c_vertical_menu_two_node_0f73_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_vertical_menu_two_node_0f73_tests
             COMMAND poolrad_overlay_u1c_vertical_menu_two_node_0f73_tests)
    add_executable(poolrad_overlay_u68_up_preflight_tests
                   tests/recovered/test_overlay_u68_up_preflight.c)
    target_link_libraries(poolrad_overlay_u68_up_preflight_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_up_preflight_tests
             COMMAND poolrad_overlay_u68_up_preflight_tests)
    add_executable(poolrad_overlay_u77_spell_299c_tests
                   tests/recovered/test_overlay_u77_spell_299c.c)
    target_link_libraries(poolrad_overlay_u77_spell_299c_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u77_spell_299c_tests
             COMMAND poolrad_overlay_u77_spell_299c_tests)
    add_executable(poolrad_overlay_u68_coordinate_writer_tests
                   tests/recovered/test_overlay_u68_coordinate_writer.c)
    target_link_libraries(poolrad_overlay_u68_coordinate_writer_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_coordinate_writer_tests
             COMMAND poolrad_overlay_u68_coordinate_writer_tests)
    add_executable(poolrad_overlay_u68_entry1_prefix_tests tests/recovered/test_overlay_u68_entry1_prefix.c)
    target_link_libraries(poolrad_overlay_u68_entry1_prefix_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_entry1_prefix_tests COMMAND poolrad_overlay_u68_entry1_prefix_tests)

    add_executable(poolrad_overlay_u68_entry1_tests
                   tests/recovered/test_overlay_u68_entry1.c)
    target_link_libraries(poolrad_overlay_u68_entry1_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_entry1_tests
             COMMAND poolrad_overlay_u68_entry1_tests)
    add_executable(poolrad_overlay_u68_party_byte_0236_tests
                   tests/recovered/test_overlay_u68_party_byte_0236.c)
    target_link_libraries(poolrad_overlay_u68_party_byte_0236_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_party_byte_0236_tests
             COMMAND poolrad_overlay_u68_party_byte_0236_tests)
    add_executable(poolrad_overlay_u68_field_clear_0000_tests
                   tests/recovered/test_overlay_u68_field_clear_0000.c)
    target_link_libraries(poolrad_overlay_u68_field_clear_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_field_clear_0000_tests
             COMMAND poolrad_overlay_u68_field_clear_0000_tests)
    add_executable(poolrad_overlay_u68_roll_gate_0294_tests
                   tests/recovered/test_overlay_u68_roll_gate_0294.c)
    target_link_libraries(poolrad_overlay_u68_roll_gate_0294_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_roll_gate_0294_tests
             COMMAND poolrad_overlay_u68_roll_gate_0294_tests)
    add_executable(poolrad_overlay_u68_tile_step_0818_tests
                   tests/recovered/test_overlay_u68_tile_step_0818.c)
    target_link_libraries(poolrad_overlay_u68_tile_step_0818_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_tile_step_0818_tests
             COMMAND poolrad_overlay_u68_tile_step_0818_tests)
    add_executable(poolrad_overlay_u1c_loop_3387_tests
                   tests/recovered/test_overlay_u1c_loop_3387.c)
    target_link_libraries(poolrad_overlay_u1c_loop_3387_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_loop_3387_tests
             COMMAND poolrad_overlay_u1c_loop_3387_tests)
    add_executable(poolrad_overlay_u1c_key_branch_33bd_tests
                   tests/recovered/test_overlay_u1c_key_branch_33bd.c)
    target_link_libraries(poolrad_overlay_u1c_key_branch_33bd_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_key_branch_33bd_tests
             COMMAND poolrad_overlay_u1c_key_branch_33bd_tests)
    add_executable(poolrad_overlay_u1c_key_jmp_33ea_tests
                   tests/recovered/test_overlay_u1c_key_jmp_33ea.c)
    target_link_libraries(poolrad_overlay_u1c_key_jmp_33ea_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_key_jmp_33ea_tests
             COMMAND poolrad_overlay_u1c_key_jmp_33ea_tests)
    add_executable(poolrad_overlay_u1c_script_load_al_318d_tests
                   tests/recovered/test_overlay_u1c_script_load_al_318d.c)
    target_link_libraries(poolrad_overlay_u1c_script_load_al_318d_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_script_load_al_318d_tests
             COMMAND poolrad_overlay_u1c_script_load_al_318d_tests)
    add_executable(poolrad_overlay_u1c_script_store_al_3190_tests
                   tests/recovered/test_overlay_u1c_script_store_al_3190.c)
    target_link_libraries(poolrad_overlay_u1c_script_store_al_3190_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_script_store_al_3190_tests
             COMMAND poolrad_overlay_u1c_script_store_al_3190_tests)
    add_executable(poolrad_overlay_u1c_script_load_ax_3193_tests
                   tests/recovered/test_overlay_u1c_script_load_ax_3193.c)
    target_link_libraries(poolrad_overlay_u1c_script_load_ax_3193_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_script_load_ax_3193_tests
             COMMAND poolrad_overlay_u1c_script_load_ax_3193_tests)
    add_executable(poolrad_overlay_u1c_script_les_di_3196_tests
                   tests/recovered/test_overlay_u1c_script_les_di_3196.c)
    target_link_libraries(poolrad_overlay_u1c_script_les_di_3196_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_script_les_di_3196_tests
             COMMAND poolrad_overlay_u1c_script_les_di_3196_tests)
    add_executable(poolrad_overlay_u1c_script_call_frame_31a4_tests
                   tests/recovered/test_overlay_u1c_script_call_frame_31a4.c)
    target_link_libraries(poolrad_overlay_u1c_script_call_frame_31a4_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_script_call_frame_31a4_tests
             COMMAND poolrad_overlay_u1c_script_call_frame_31a4_tests)
    add_executable(poolrad_overlay_u1c_script_jmp_31a8_tests
                   tests/recovered/test_overlay_u1c_script_jmp_31a8.c)
    target_link_libraries(poolrad_overlay_u1c_script_jmp_31a8_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_script_jmp_31a8_tests
             COMMAND poolrad_overlay_u1c_script_jmp_31a8_tests)
    add_executable(poolrad_overlay_u1c_and_or_0def_tests
                   tests/recovered/test_overlay_u1c_and_or_0def.c)
    target_link_libraries(poolrad_overlay_u1c_and_or_0def_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_and_or_0def_tests
             COMMAND poolrad_overlay_u1c_and_or_0def_tests)
    add_executable(poolrad_overlay_u1c_picture_0856_tests
                   tests/recovered/test_overlay_u1c_picture_0856.c)
    target_link_libraries(poolrad_overlay_u1c_picture_0856_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_picture_0856_tests
             COMMAND poolrad_overlay_u1c_picture_0856_tests)
    add_executable(poolrad_overlay_u1c_print_0a09_tests
                   tests/recovered/test_overlay_u1c_print_0a09.c)
    target_link_libraries(poolrad_overlay_u1c_print_0a09_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_print_0a09_tests
             COMMAND poolrad_overlay_u1c_print_0a09_tests)
    add_executable(poolrad_overlay_u1c_on_goto_18f8_tests
                   tests/recovered/test_overlay_u1c_on_goto_18f8.c)
    target_link_libraries(poolrad_overlay_u1c_on_goto_18f8_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_on_goto_18f8_tests
             COMMAND poolrad_overlay_u1c_on_goto_18f8_tests)
    add_executable(poolrad_overlay_u1c_party_strength_12c6_tests
                   tests/recovered/test_overlay_u1c_party_strength_12c6.c)
    target_link_libraries(poolrad_overlay_u1c_party_strength_12c6_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_party_strength_12c6_tests
             COMMAND poolrad_overlay_u1c_party_strength_12c6_tests)
    add_executable(poolrad_overlay_u1c_random_0234_tests
                   tests/recovered/test_overlay_u1c_random_0234.c)
    target_link_libraries(poolrad_overlay_u1c_random_0234_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_random_0234_tests
             COMMAND poolrad_overlay_u1c_random_0234_tests)
    add_executable(poolrad_overlay_u6f_party_load_tests
                   tests/recovered/test_overlay_u6f_party_load.c)
    target_link_libraries(poolrad_overlay_u6f_party_load_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_party_load_tests
             COMMAND poolrad_overlay_u6f_party_load_tests)
    add_executable(poolrad_overlay_u9b_record_incr_01af_tests
                   tests/recovered/test_overlay_u9b_record_incr_01af.c)
    target_link_libraries(poolrad_overlay_u9b_record_incr_01af_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9b_record_incr_01af_tests
             COMMAND poolrad_overlay_u9b_record_incr_01af_tests)
    add_executable(poolrad_overlay_u9b_record_table_0255_tests
                   tests/recovered/test_overlay_u9b_record_table_0255.c)
    target_link_libraries(poolrad_overlay_u9b_record_table_0255_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9b_record_table_0255_tests
             COMMAND poolrad_overlay_u9b_record_table_0255_tests)
    add_executable(poolrad_overlay_u9b_record_fields_0329_tests
                   tests/recovered/test_overlay_u9b_record_fields_0329.c)
    target_link_libraries(poolrad_overlay_u9b_record_fields_0329_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9b_record_fields_0329_tests
             COMMAND poolrad_overlay_u9b_record_fields_0329_tests)
    add_executable(poolrad_overlay_u9b_entry_zero_0000_tests
                   tests/recovered/test_overlay_u9b_entry_zero_0000.c)
    target_link_libraries(poolrad_overlay_u9b_entry_zero_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9b_entry_zero_0000_tests
             COMMAND poolrad_overlay_u9b_entry_zero_0000_tests)
    add_executable(poolrad_overlay_u5e_party_value_2879_tests
                   tests/recovered/test_overlay_u5e_party_value_2879.c)
    target_link_libraries(poolrad_overlay_u5e_party_value_2879_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u5e_party_value_2879_tests
             COMMAND poolrad_overlay_u5e_party_value_2879_tests)
    add_executable(poolrad_overlay_u1c_if_0b52_tests
                   tests/recovered/test_overlay_u1c_if_0b52.c
                   src/recovered/overlay_u1c_if_0b52.c
                   src/recovered/overlay_u25_skip_1ea6.c
                   src/recovered/overlay_u25_loader_0000.c
                   src/recovered/overlay_u25_string_cores.c)
    target_include_directories(poolrad_overlay_u1c_if_0b52_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u1c_if_0b52_tests
             COMMAND poolrad_overlay_u1c_if_0b52_tests)
    add_executable(poolrad_overlay_u25_slot_value_0136_tests
                   tests/recovered/test_overlay_u25_slot_value_0136.c
                   src/recovered/overlay_u25_slot_value_0136.c
                   src/recovered/overlay_u25_entry1_0136.c
                   src/recovered/overlay_u25_load_word_0e0c.c
                   src/recovered/overlay_u25_party_index_0756.c)
    target_include_directories(poolrad_overlay_u25_slot_value_0136_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u25_slot_value_0136_tests
             COMMAND poolrad_overlay_u25_slot_value_0136_tests)
    add_executable(poolrad_overlay_u25_skip_1ea6_tests
                   tests/recovered/test_overlay_u25_skip_1ea6.c
                   src/recovered/overlay_u25_skip_1ea6.c
                   src/recovered/overlay_u25_loader_0000.c
                   src/recovered/overlay_u25_string_cores.c)
    target_include_directories(poolrad_overlay_u25_skip_1ea6_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u25_skip_1ea6_tests
             COMMAND poolrad_overlay_u25_skip_1ea6_tests)
    add_executable(poolrad_overlay_u25_init_01b6_tests
                   tests/recovered/test_overlay_u25_init_01b6.c)
    target_link_libraries(poolrad_overlay_u25_init_01b6_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_init_01b6_tests
             COMMAND poolrad_overlay_u25_init_01b6_tests)
    add_executable(poolrad_overlay_u25_loader_0000_tests
                   tests/recovered/test_overlay_u25_loader_0000.c
                   src/recovered/overlay_u25_loader_0000.c
                   src/recovered/overlay_u25_string_cores.c)
    target_include_directories(poolrad_overlay_u25_loader_0000_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u25_loader_0000_tests
             COMMAND poolrad_overlay_u25_loader_0000_tests)
    add_executable(poolrad_overlay_u25_string_cores_tests
                   tests/recovered/test_overlay_u25_string_cores.c
                   src/recovered/overlay_u25_string_cores.c)
    target_include_directories(poolrad_overlay_u25_string_cores_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u25_string_cores_tests
             COMMAND poolrad_overlay_u25_string_cores_tests)
    add_executable(poolrad_overlay_u25_06d3_06fb_cpu_tests
                   tests/recovered/test_overlay_u25_06d3_06fb_cpu.c)
    target_link_libraries(poolrad_overlay_u25_06d3_06fb_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_06d3_06fb_cpu_tests
             COMMAND poolrad_overlay_u25_06d3_06fb_cpu_tests)
    add_executable(poolrad_overlay_u3c2_entry4_057b_tests
                   tests/recovered/test_overlay_u3c2_entry4_057b.c
                   src/recovered/overlay_u3c2_entry4_057b.c)
    target_include_directories(poolrad_overlay_u3c2_entry4_057b_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u3c2_entry4_057b_tests
             COMMAND poolrad_overlay_u3c2_entry4_057b_tests)
    add_executable(poolrad_overlay_u5e_direction_gate_17f6_tests
                   tests/recovered/test_overlay_u5e_direction_gate_17f6.c
                   src/recovered/overlay_u5e_direction_gate_17f6.c
                   src/recovered/overlay_u5e_direction_263d.c
                   src/recovered/overlay_u3c2_entry4_057b.c)
    target_include_directories(poolrad_overlay_u5e_direction_gate_17f6_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u5e_direction_gate_17f6_tests
             COMMAND poolrad_overlay_u5e_direction_gate_17f6_tests)
    add_executable(poolrad_overlay_u5e_direction_match_2574_tests
                   tests/recovered/test_overlay_u5e_direction_match_2574.c
                   src/recovered/overlay_u5e_direction_match_2574.c
                   src/recovered/overlay_u5e_direction_263d.c
                   src/recovered/overlay_u3c2_entry4_057b.c)
    target_include_directories(poolrad_overlay_u5e_direction_match_2574_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u5e_direction_match_2574_tests
             COMMAND poolrad_overlay_u5e_direction_match_2574_tests)

    add_executable(poolrad_overlay_u5e_direction_263d_tests
                   tests/recovered/test_overlay_u5e_direction_263d.c
                   src/recovered/overlay_u5e_direction_263d.c
                   src/recovered/overlay_u3c2_entry4_057b.c)
    target_include_directories(poolrad_overlay_u5e_direction_263d_tests PRIVATE include)
    add_test(NAME poolrad_overlay_u5e_direction_263d_tests
             COMMAND poolrad_overlay_u5e_direction_263d_tests)
    add_executable(poolrad_overlay_u5e_half_0e52_tests
                   tests/recovered/test_overlay_u5e_half_0e52.c)
    target_link_libraries(poolrad_overlay_u5e_half_0e52_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u5e_half_0e52_tests
             COMMAND poolrad_overlay_u5e_half_0e52_tests)
    add_executable(poolrad_overlay_u5e_entry2_0123_tests
                   tests/recovered/test_overlay_u5e_entry2_0123.c)
    target_link_libraries(poolrad_overlay_u5e_entry2_0123_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u5e_entry2_0123_tests
             COMMAND poolrad_overlay_u5e_entry2_0123_tests)
    add_executable(poolrad_overlay_u3c6_0cb9_cpu_tests
                   tests/recovered/test_overlay_u3c6_0cb9_cpu.c)
    target_link_libraries(poolrad_overlay_u3c6_0cb9_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_0cb9_cpu_tests
             COMMAND poolrad_overlay_u3c6_0cb9_cpu_tests)
    add_executable(poolrad_overlay_u3c6_mov_sp_bp_0062_tests
                   tests/recovered/test_u3c6_mov_sp_bp_0062.c)
    target_link_libraries(poolrad_overlay_u3c6_mov_sp_bp_0062_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_mov_sp_bp_0062_tests
             COMMAND poolrad_overlay_u3c6_mov_sp_bp_0062_tests)
    add_executable(poolrad_overlay_u5e_neighbor_1bf8_tests
                   tests/recovered/test_overlay_u5e_neighbor_1bf8.c)
    target_link_libraries(poolrad_overlay_u5e_neighbor_1bf8_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u5e_neighbor_1bf8_tests
             COMMAND poolrad_overlay_u5e_neighbor_1bf8_tests)

    add_executable(poolrad_overlay_u3c6_04be_cpu_tests
                   tests/recovered/test_overlay_u3c6_04be_cpu.c)
    target_link_libraries(poolrad_overlay_u3c6_04be_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_04be_cpu_tests
             COMMAND poolrad_overlay_u3c6_04be_cpu_tests)
    add_executable(poolrad_overlay_u3c6_rebuild_03a0_tests
                   tests/recovered/test_overlay_u3c6_rebuild_03a0.c)
    target_link_libraries(poolrad_overlay_u3c6_rebuild_03a0_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_rebuild_03a0_tests
             COMMAND poolrad_overlay_u3c6_rebuild_03a0_tests)
    add_executable(poolrad_overlay_u3c6_caller_10a7_cpu_tests
                   tests/recovered/test_overlay_u3c6_caller_10a7_cpu.c)
    target_link_libraries(poolrad_overlay_u3c6_caller_10a7_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_caller_10a7_cpu_tests
             COMMAND poolrad_overlay_u3c6_caller_10a7_cpu_tests)

    add_executable(poolrad_overlay_u3c6_table_pair_0000_tests
                   tests/recovered/test_overlay_u3c6_table_pair_0000.c)
    target_link_libraries(poolrad_overlay_u3c6_table_pair_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_table_pair_0000_tests
             COMMAND poolrad_overlay_u3c6_table_pair_0000_tests)
    add_executable(poolrad_overlay_u3c6_1298_cpu_tests
                   tests/recovered/test_overlay_u3c6_1298_cpu.c)
    target_link_libraries(poolrad_overlay_u3c6_1298_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_1298_cpu_tests
             COMMAND poolrad_overlay_u3c6_1298_cpu_tests)
    add_executable(poolrad_overlay_u3c6_slot_offsets_0068_tests
                   tests/recovered/test_overlay_u3c6_slot_offsets_0068.c)
    target_link_libraries(poolrad_overlay_u3c6_slot_offsets_0068_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c6_slot_offsets_0068_tests
             COMMAND poolrad_overlay_u3c6_slot_offsets_0068_tests)
    add_executable(poolrad_overlay_u1c_arith_01a3_tests
                   tests/recovered/test_overlay_u1c_arith_01a3.c)
    target_link_libraries(poolrad_overlay_u1c_arith_01a3_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_arith_01a3_tests
             COMMAND poolrad_overlay_u1c_arith_01a3_tests)
    add_executable(poolrad_overlay_u1c_gettable_0e5e_tests
                   tests/recovered/test_overlay_u1c_gettable_0e5e.c)
    target_link_libraries(poolrad_overlay_u1c_gettable_0e5e_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_gettable_0e5e_tests
             COMMAND poolrad_overlay_u1c_gettable_0e5e_tests)
    add_executable(poolrad_overlay_u1c_add_npc_2b7e_tests
                   tests/recovered/test_overlay_u1c_add_npc_2b7e.c)
    target_link_libraries(poolrad_overlay_u1c_add_npc_2b7e_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_add_npc_2b7e_tests
             COMMAND poolrad_overlay_u1c_add_npc_2b7e_tests)
    add_executable(poolrad_overlay_u1c_party_surprise_1629_tests
                   tests/recovered/test_overlay_u1c_party_surprise_1629.c)
    target_link_libraries(poolrad_overlay_u1c_party_surprise_1629_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_party_surprise_1629_tests
             COMMAND poolrad_overlay_u1c_party_surprise_1629_tests)
    add_executable(poolrad_overlay_u1c_surprise_16c9_tests
                   tests/recovered/test_overlay_u1c_surprise_16c9.c)
    target_link_libraries(poolrad_overlay_u1c_surprise_16c9_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_surprise_16c9_tests
             COMMAND poolrad_overlay_u1c_surprise_16c9_tests)
    add_executable(poolrad_overlay_u1c_setup_monster_03b4_tests
                   tests/recovered/test_overlay_u1c_setup_monster_03b4.c)
    target_link_libraries(poolrad_overlay_u1c_setup_monster_03b4_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_setup_monster_03b4_tests
             COMMAND poolrad_overlay_u1c_setup_monster_03b4_tests)
    add_executable(poolrad_overlay_u1c_approach_0817_tests
                   tests/recovered/test_overlay_u1c_approach_0817.c)
    target_link_libraries(poolrad_overlay_u1c_approach_0817_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_approach_0817_tests
             COMMAND poolrad_overlay_u1c_approach_0817_tests)
    add_executable(poolrad_overlay_u1c_delay_271f_tests
                   tests/recovered/test_overlay_u1c_delay_271f.c)
    target_link_libraries(poolrad_overlay_u1c_delay_271f_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_delay_271f_tests
             COMMAND poolrad_overlay_u1c_delay_271f_tests)
    add_executable(poolrad_resident_0709_delay_wrapper_0dbe_tests
                   tests/recovered/test_resident_0709_delay_wrapper_0dbe.c)
    target_link_libraries(poolrad_resident_0709_delay_wrapper_0dbe_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_delay_wrapper_0dbe_tests
             COMMAND poolrad_resident_0709_delay_wrapper_0dbe_tests)
    add_executable(poolrad_resident_a40_delay_029c_tests
                   tests/recovered/test_resident_a40_delay_029c.c)
    target_link_libraries(poolrad_resident_a40_delay_029c_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_a40_delay_029c_tests
             COMMAND poolrad_resident_a40_delay_029c_tests)
    add_executable(poolrad_resident_0709_delay_wrapper_0dbe_cpu_tests
                   tests/recovered/test_resident_0709_delay_wrapper_0dbe_cpu.c)
    target_link_libraries(poolrad_resident_0709_delay_wrapper_0dbe_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_delay_wrapper_0dbe_cpu_tests
             COMMAND poolrad_resident_0709_delay_wrapper_0dbe_cpu_tests)
    add_executable(poolrad_ega_hw_tests tests/recovered/test_ega_hw.c)
    target_link_libraries(poolrad_ega_hw_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_ega_hw_tests COMMAND poolrad_ega_hw_tests)
    add_executable(poolrad_system_text_write_cpu_tests tests/recovered/test_system_text_write_cpu.c)
    target_link_libraries(poolrad_system_text_write_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_text_write_cpu_tests COMMAND poolrad_system_text_write_cpu_tests)
    add_executable(poolrad_overlay_u40c_tile_015d_cpu_tests tests/recovered/test_overlay_u40c_tile_015d_cpu.c)
    target_link_libraries(poolrad_overlay_u40c_tile_015d_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u40c_tile_015d_cpu_tests COMMAND poolrad_overlay_u40c_tile_015d_cpu_tests)
    add_executable(poolrad_resident_03f1_box_0000_cpu_tests tests/recovered/test_resident_03f1_box_0000_cpu.c)
    target_link_libraries(poolrad_resident_03f1_box_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_03f1_box_0000_cpu_tests COMMAND poolrad_resident_03f1_box_0000_cpu_tests)
    add_executable(poolrad_overlay_u38_handler_0400_cpu_tests tests/recovered/test_overlay_u38_handler_0400_cpu.c)
    target_link_libraries(poolrad_overlay_u38_handler_0400_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_handler_0400_cpu_tests COMMAND poolrad_overlay_u38_handler_0400_cpu_tests)
    add_executable(poolrad_overlay_u38_0b1b_cpu_tests tests/recovered/test_overlay_u38_0b1b_cpu.c)
    target_link_libraries(poolrad_overlay_u38_0b1b_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_0b1b_cpu_tests COMMAND poolrad_overlay_u38_0b1b_cpu_tests)
    add_executable(poolrad_overlay_u38_070f_cpu_tests tests/recovered/test_overlay_u38_070f_cpu.c)
    target_link_libraries(poolrad_overlay_u38_070f_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_070f_cpu_tests COMMAND poolrad_overlay_u38_070f_cpu_tests)
    add_executable(poolrad_overlay_u38_05eb_cpu_tests tests/recovered/test_overlay_u38_05eb_cpu.c)
    target_link_libraries(poolrad_overlay_u38_05eb_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_05eb_cpu_tests COMMAND poolrad_overlay_u38_05eb_cpu_tests)
    add_executable(poolrad_overlay_u3b6_window_0000_cpu_tests tests/recovered/test_overlay_u3b6_window_0000_cpu.c)
    target_link_libraries(poolrad_overlay_u3b6_window_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b6_window_0000_cpu_tests COMMAND poolrad_overlay_u3b6_window_0000_cpu_tests)
    add_executable(poolrad_resident_0464_compose_08d4_cpu_tests tests/recovered/test_resident_0464_compose_08d4_cpu.c)
    target_link_libraries(poolrad_resident_0464_compose_08d4_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0464_compose_08d4_cpu_tests COMMAND poolrad_resident_0464_compose_08d4_cpu_tests)
    add_executable(poolrad_resident_0464_video_mode_cpu_tests tests/recovered/test_resident_0464_video_mode_cpu.c)
    target_link_libraries(poolrad_resident_0464_video_mode_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0464_video_mode_cpu_tests COMMAND poolrad_resident_0464_video_mode_cpu_tests)
    add_executable(poolrad_resident_08ae_byte_181a_cpu_tests
                   tests/recovered/test_resident_08ae_byte_181a_cpu.c)
    target_link_libraries(poolrad_resident_08ae_byte_181a_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_byte_181a_cpu_tests
             COMMAND poolrad_resident_08ae_byte_181a_cpu_tests)
    add_executable(poolrad_resident_08ae_table_1742_cpu_tests
                   tests/recovered/test_resident_08ae_table_1742_cpu.c)
    target_link_libraries(poolrad_resident_08ae_table_1742_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_table_1742_cpu_tests
             COMMAND poolrad_resident_08ae_table_1742_cpu_tests)
    add_executable(poolrad_resident_08ae_table_17ae_cpu_tests
                   tests/recovered/test_resident_08ae_table_17ae_cpu.c)
    target_link_libraries(poolrad_resident_08ae_table_17ae_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_table_17ae_cpu_tests
             COMMAND poolrad_resident_08ae_table_17ae_cpu_tests)
    add_executable(poolrad_system_close_1491_cpu_tests
                   tests/recovered/test_system_close_1491_cpu.c)
    target_link_libraries(poolrad_system_close_1491_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_close_1491_cpu_tests
             COMMAND poolrad_system_close_1491_cpu_tests)
    add_executable(poolrad_system_filecheck_14b6_cpu_tests
                   tests/recovered/test_system_filecheck_14b6_cpu.c)
    target_link_libraries(poolrad_system_filecheck_14b6_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_filecheck_14b6_cpu_tests
             COMMAND poolrad_system_filecheck_14b6_cpu_tests)
    add_executable(poolrad_system_iocheck_04a9_cpu_tests
                   tests/recovered/test_system_iocheck_04a9_cpu.c)
    target_link_libraries(poolrad_system_iocheck_04a9_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_iocheck_04a9_cpu_tests
             COMMAND poolrad_system_iocheck_04a9_cpu_tests)
    add_executable(poolrad_resident_08ae_state_01a5_cpu_tests
                   tests/recovered/test_resident_08ae_state_01a5_cpu.c)
    target_link_libraries(poolrad_resident_08ae_state_01a5_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_state_01a5_cpu_tests
             COMMAND poolrad_resident_08ae_state_01a5_cpu_tests)
    add_executable(poolrad_resident_08ae_dispatch_00dc_cpu_tests
                   tests/recovered/test_resident_08ae_dispatch_00dc_cpu.c)
    target_link_libraries(poolrad_resident_08ae_dispatch_00dc_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_dispatch_00dc_cpu_tests
             COMMAND poolrad_resident_08ae_dispatch_00dc_cpu_tests)
    add_executable(poolrad_resident_08ae_entry_017b_cpu_tests
                   tests/recovered/test_resident_08ae_entry_017b_cpu.c)
    target_link_libraries(poolrad_resident_08ae_entry_017b_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_entry_017b_cpu_tests
             COMMAND poolrad_resident_08ae_entry_017b_cpu_tests)
    add_executable(poolrad_resident_08ae_delay_006c_cpu_tests
                   tests/recovered/test_resident_08ae_delay_006c_cpu.c)
    target_link_libraries(poolrad_resident_08ae_delay_006c_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_delay_006c_cpu_tests
             COMMAND poolrad_resident_08ae_delay_006c_cpu_tests)
    add_executable(poolrad_resident_08ae_vector_137c_cpu_tests
                   tests/recovered/test_resident_08ae_vector_137c_cpu.c)
    target_link_libraries(poolrad_resident_08ae_vector_137c_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_vector_137c_cpu_tests
             COMMAND poolrad_resident_08ae_vector_137c_cpu_tests)
    add_executable(poolrad_resident_08ae_vector_13b1_cpu_tests
                   tests/recovered/test_resident_08ae_vector_13b1_cpu.c)
    target_link_libraries(poolrad_resident_08ae_vector_13b1_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_08ae_vector_13b1_cpu_tests
             COMMAND poolrad_resident_08ae_vector_13b1_cpu_tests)

    add_executable(poolrad_res0768_pure_callees_cpu_tests
                   tests/recovered/test_res0768_pure_callees_cpu.c)
    target_link_libraries(poolrad_res0768_pure_callees_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_res0768_pure_callees_cpu_tests
             COMMAND poolrad_res0768_pure_callees_cpu_tests)
    add_executable(poolrad_resident_0709_skip_spaces_0714_cpu_tests
                   tests/recovered/test_resident_0709_skip_spaces_0714_cpu.c)
    target_link_libraries(poolrad_resident_0709_skip_spaces_0714_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_skip_spaces_0714_cpu_tests
             COMMAND poolrad_resident_0709_skip_spaces_0714_cpu_tests)
    add_executable(poolrad_resident_0709_printer_0768_cpu_tests
                   tests/recovered/test_resident_0709_printer_0768_cpu.c)
    target_link_libraries(poolrad_resident_0709_printer_0768_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_printer_0768_cpu_tests
             COMMAND poolrad_resident_0709_printer_0768_cpu_tests)
    add_executable(poolrad_resident_0709_page_select_00a0_cpu_tests
                   tests/recovered/test_resident_0709_page_select_00a0_cpu.c)
    target_link_libraries(poolrad_resident_0709_page_select_00a0_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_page_select_00a0_cpu_tests
             COMMAND poolrad_resident_0709_page_select_00a0_cpu_tests)
    add_executable(poolrad_resident_0709_ega_reset_0000_cpu_tests
                   tests/recovered/test_resident_0709_ega_reset_0000_cpu.c)
    target_link_libraries(poolrad_resident_0709_ega_reset_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_0709_ega_reset_0000_cpu_tests
             COMMAND poolrad_resident_0709_ega_reset_0000_cpu_tests)
    add_executable(poolrad_memory_bus_tests tests/recovered/test_memory_bus.c)
    target_link_libraries(poolrad_memory_bus_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_memory_bus_tests COMMAND poolrad_memory_bus_tests)
    add_executable(poolrad_overlay_u1c_horizontal_menu_10d1_tests
                   tests/recovered/test_overlay_u1c_horizontal_menu_10d1.c)
    target_link_libraries(poolrad_overlay_u1c_horizontal_menu_10d1_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_horizontal_menu_10d1_tests
             COMMAND poolrad_overlay_u1c_horizontal_menu_10d1_tests)
    add_executable(poolrad_overlay_u1c_clearmonsters_125d_tests
                   tests/recovered/test_overlay_u1c_clearmonsters_125d.c)
    target_link_libraries(poolrad_overlay_u1c_clearmonsters_125d_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_clearmonsters_125d_tests
             COMMAND poolrad_overlay_u1c_clearmonsters_125d_tests)
    add_executable(poolrad_overlay_u25_entry5_0411_tests
                   tests/recovered/test_overlay_u25_entry5_0411.c)
    target_link_libraries(poolrad_overlay_u25_entry5_0411_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry5_0411_tests
             COMMAND poolrad_overlay_u25_entry5_0411_tests)
    add_executable(poolrad_overlay_u25_step_probe_0482_tests
                   tests/recovered/test_overlay_u25_step_probe_0482.c)
    target_link_libraries(poolrad_overlay_u25_step_probe_0482_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_step_probe_0482_tests
             COMMAND poolrad_overlay_u25_step_probe_0482_tests)
    add_executable(poolrad_overlay_u25_entry7_0511_tests
                   tests/recovered/test_overlay_u25_entry7_0511.c)
    target_link_libraries(poolrad_overlay_u25_entry7_0511_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry7_0511_tests
             COMMAND poolrad_overlay_u25_entry7_0511_tests)
    add_executable(poolrad_overlay_u1c_load_monster_prefix_0450_tests
                   tests/recovered/test_overlay_u1c_load_monster_prefix_0450.c)
    target_link_libraries(poolrad_overlay_u1c_load_monster_prefix_0450_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_load_monster_prefix_0450_tests
             COMMAND poolrad_overlay_u1c_load_monster_prefix_0450_tests)
    add_executable(poolrad_overlay_u1c_load_monster_04af_tests
                   tests/recovered/test_overlay_u1c_load_monster_04af.c)
    target_link_libraries(poolrad_overlay_u1c_load_monster_04af_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_load_monster_04af_tests
             COMMAND poolrad_overlay_u1c_load_monster_04af_tests)
    add_executable(poolrad_overlay_u1c_load_character_02e0_tests
                   tests/recovered/test_overlay_u1c_load_character_02e0.c)
    target_link_libraries(poolrad_overlay_u1c_load_character_02e0_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_load_character_02e0_tests
             COMMAND poolrad_overlay_u1c_load_character_02e0_tests)
    add_executable(poolrad_overlay_u1c_who_2b33_tests
                   tests/recovered/test_overlay_u1c_who_2b33.c)
    target_link_libraries(poolrad_overlay_u1c_who_2b33_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_who_2b33_tests
             COMMAND poolrad_overlay_u1c_who_2b33_tests)
    add_executable(poolrad_overlay_u1c_program_2e10_tests
                   tests/recovered/test_overlay_u1c_program_2e10.c)
    target_link_libraries(poolrad_overlay_u1c_program_2e10_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_program_2e10_tests
             COMMAND poolrad_overlay_u1c_program_2e10_tests)
    add_executable(poolrad_overlay_u3b4_view_refresh_016d_tests
                   tests/recovered/test_overlay_u3b4_view_refresh_016d.c)
    target_link_libraries(poolrad_overlay_u3b4_view_refresh_016d_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b4_view_refresh_016d_tests
             COMMAND poolrad_overlay_u3b4_view_refresh_016d_tests)
    add_executable(poolrad_overlay_u3b4_entry2_0000_tests
                   tests/recovered/test_overlay_u3b4_entry2_0000.c)
    target_link_libraries(poolrad_overlay_u3b4_entry2_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b4_entry2_0000_tests
             COMMAND poolrad_overlay_u3b4_entry2_0000_tests)
    add_executable(poolrad_overlay_u3ce_entry4_01c8_tests
                   tests/recovered/test_overlay_u3ce_entry4_01c8.c)
    target_link_libraries(poolrad_overlay_u3ce_entry4_01c8_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3ce_entry4_01c8_tests
             COMMAND poolrad_overlay_u3ce_entry4_01c8_tests)
    add_executable(poolrad_overlay_u1c_load_monster_tail_0537_tests
                   tests/recovered/test_overlay_u1c_load_monster_tail_0537.c)
    target_link_libraries(poolrad_overlay_u1c_load_monster_tail_0537_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_load_monster_tail_0537_tests
             COMMAND poolrad_overlay_u1c_load_monster_tail_0537_tests)
    add_executable(poolrad_resident_video_init_4426_tests
                   tests/recovered/test_resident_video_init_4426.c)
    target_link_libraries(poolrad_resident_video_init_4426_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_video_init_4426_tests
             COMMAND poolrad_resident_video_init_4426_tests)
    add_executable(poolrad_resident_palette_2a0d_tests
                   tests/recovered/test_resident_palette_2a0d.c)
    target_link_libraries(poolrad_resident_palette_2a0d_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_palette_2a0d_tests
             COMMAND poolrad_resident_palette_2a0d_tests)
    add_executable(poolrad_overlay_u6f_entry6_0ec4_tests
                   tests/recovered/test_overlay_u6f_entry6_0ec4.c)
    target_link_libraries(poolrad_overlay_u6f_entry6_0ec4_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_entry6_0ec4_tests
             COMMAND poolrad_overlay_u6f_entry6_0ec4_tests)
    add_executable(poolrad_overlay_u6f_reader_adapter_tests
                   tests/recovered/test_overlay_u6f_reader_adapter.c)
    target_link_libraries(poolrad_overlay_u6f_reader_adapter_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_reader_adapter_tests
             COMMAND poolrad_overlay_u6f_reader_adapter_tests)
    add_executable(poolrad_overlay_u1c_exit_0001_tests
                   tests/recovered/test_overlay_u1c_exit_0001.c)
    target_link_libraries(poolrad_overlay_u1c_exit_0001_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_exit_0001_tests
             COMMAND poolrad_overlay_u1c_exit_0001_tests)
    add_executable(poolrad_overlay_u68_record_scan_tests
                   tests/recovered/test_overlay_u68_record_scan.c)
    target_link_libraries(poolrad_overlay_u68_record_scan_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_record_scan_tests
             COMMAND poolrad_overlay_u68_record_scan_tests)
    add_executable(poolrad_overlay_u68_list_search_tests
                   tests/recovered/test_overlay_u68_list_search.c)
    target_link_libraries(poolrad_overlay_u68_list_search_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_list_search_tests
             COMMAND poolrad_overlay_u68_list_search_tests)
    add_executable(poolrad_overlay_u68_record_clear_tests
                   tests/recovered/test_overlay_u68_record_clear.c)
    target_link_libraries(poolrad_overlay_u68_record_clear_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_record_clear_tests
             COMMAND poolrad_overlay_u68_record_clear_tests)
    add_executable(poolrad_overlay_u68_movement_flag_tests
                   tests/recovered/test_overlay_u68_movement_flag.c)
    target_link_libraries(poolrad_overlay_u68_movement_flag_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_movement_flag_tests
             COMMAND poolrad_overlay_u68_movement_flag_tests)
    add_executable(poolrad_overlay_u68_map_update_tests
                   tests/recovered/test_overlay_u68_map_update.c)
    target_link_libraries(poolrad_overlay_u68_map_update_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_map_update_tests
             COMMAND poolrad_overlay_u68_map_update_tests)
    add_executable(poolrad_overlay_u68_map_update_0109_cpu_tests
                   tests/recovered/test_overlay_u68_map_update_0109_cpu.c)
    target_link_libraries(poolrad_overlay_u68_map_update_0109_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_map_update_0109_cpu_tests
             COMMAND poolrad_overlay_u68_map_update_0109_cpu_tests)
    add_executable(poolrad_overlay_u68_movement_flag_04df_cpu_tests
                   tests/recovered/test_overlay_u68_movement_flag_04df_cpu.c)
    target_include_directories(poolrad_overlay_u68_movement_flag_04df_cpu_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u68_movement_flag_04df_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_movement_flag_04df_cpu_tests
             COMMAND poolrad_overlay_u68_movement_flag_04df_cpu_tests)
    add_executable(poolrad_overlay_u68_entry2_up_tests
                   tests/recovered/test_overlay_u68_entry2_up.c)
    target_link_libraries(poolrad_overlay_u68_entry2_up_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u68_entry2_up_tests
             COMMAND poolrad_overlay_u68_entry2_up_tests)
    add_executable(poolrad_overlay_u7d_entry1_tests
                   tests/recovered/test_overlay_u7d_entry1.c)
    target_link_libraries(poolrad_overlay_u7d_entry1_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7d_entry1_tests
             COMMAND poolrad_overlay_u7d_entry1_tests)
    add_executable(poolrad_overlay_u7d_carry_02f2_tests
                   tests/recovered/test_overlay_u7d_carry_02f2.c)
    target_link_libraries(poolrad_overlay_u7d_carry_02f2_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7d_carry_02f2_tests
             COMMAND poolrad_overlay_u7d_carry_02f2_tests)
    add_executable(poolrad_overlay_u7d_update_03a3_tests
                   tests/recovered/test_overlay_u7d_update_03a3.c)
    target_link_libraries(poolrad_overlay_u7d_update_03a3_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7d_update_03a3_tests
             COMMAND poolrad_overlay_u7d_update_03a3_tests)
    add_executable(poolrad_overlay_u7d_list_timer_0000_cpu_tests
                   tests/recovered/test_overlay_u7d_list_timer_0000_cpu.c)
    target_link_libraries(poolrad_overlay_u7d_list_timer_0000_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7d_list_timer_0000_cpu_tests
             COMMAND poolrad_overlay_u7d_list_timer_0000_cpu_tests)
    add_executable(poolrad_overlay_u7d_update_03a3_wrap_alias_tests
                   tests/recovered/test_overlay_u7d_update_03a3_wrap_alias.c)
    target_link_libraries(poolrad_overlay_u7d_update_03a3_wrap_alias_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7d_update_03a3_wrap_alias_tests
             COMMAND poolrad_overlay_u7d_update_03a3_wrap_alias_tests)

    add_executable(poolrad_system_seed_fullstate_120f_tests
                   tests/recovered/test_system_seed_fullstate_120f.c)
    target_link_libraries(poolrad_system_seed_fullstate_120f_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_seed_fullstate_120f_tests
             COMMAND poolrad_system_seed_fullstate_120f_tests)

    add_executable(poolrad_system_random_fullstate_11c0_tests
                   tests/recovered/test_system_random_fullstate_11c0.c)
    target_link_libraries(poolrad_system_random_fullstate_11c0_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_random_fullstate_11c0_tests
             COMMAND poolrad_system_random_fullstate_11c0_tests)
    add_executable(poolrad_system_strstore_fullstate_0b25_tests
                   tests/recovered/test_system_strstore_fullstate_0b25.c)
    target_link_libraries(poolrad_system_strstore_fullstate_0b25_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_strstore_fullstate_0b25_tests
             COMMAND poolrad_system_strstore_fullstate_0b25_tests)
    add_executable(poolrad_overlay_u7f_coin_type_0b93_cpu_tests
                   tests/recovered/test_overlay_u7f_coin_type_0b93_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_coin_type_0b93_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_coin_type_0b93_cpu_tests
             COMMAND poolrad_overlay_u7f_coin_type_0b93_cpu_tests)
    add_executable(poolrad_overlay_u7f_weighted_00a8_cpu_tests
                   tests/recovered/test_overlay_u7f_weighted_00a8_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_weighted_00a8_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_weighted_00a8_cpu_tests
             COMMAND poolrad_overlay_u7f_weighted_00a8_cpu_tests)
    add_executable(poolrad_overlay_u7f_roll_class_0fd2_cpu_tests
                   tests/recovered/test_overlay_u7f_roll_class_0fd2_cpu.c)
    target_link_libraries(poolrad_overlay_u7f_roll_class_0fd2_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7f_roll_class_0fd2_cpu_tests
             COMMAND poolrad_overlay_u7f_roll_class_0fd2_cpu_tests)
    add_executable(poolrad_overlay_u1c_goto_00f4_cpu_tests
                   tests/recovered/test_overlay_u1c_goto_00f4_cpu.c)
    target_link_libraries(poolrad_overlay_u1c_goto_00f4_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_goto_00f4_cpu_tests
             COMMAND poolrad_overlay_u1c_goto_00f4_cpu_tests)
    add_executable(poolrad_overlay_u1c_party_item_scan_266a_cpu_tests
                   tests/recovered/test_overlay_u1c_party_item_scan_266a_cpu.c)
    target_link_libraries(poolrad_overlay_u1c_party_item_scan_266a_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_party_item_scan_266a_cpu_tests
             COMMAND poolrad_overlay_u1c_party_item_scan_266a_cpu_tests)
    add_executable(poolrad_overlay_u1c_compare_and_0aed_cpu_tests
                   tests/recovered/test_overlay_u1c_compare_and_0aed_cpu.c)
    target_link_libraries(poolrad_overlay_u1c_compare_and_0aed_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_compare_and_0aed_cpu_tests
             COMMAND poolrad_overlay_u1c_compare_and_0aed_cpu_tests)
    add_executable(poolrad_system_runtime_leaves_cpu_tests
                   tests/recovered/test_system_runtime_leaves_cpu.c)
    target_link_libraries(poolrad_system_runtime_leaves_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_runtime_leaves_cpu_tests
             COMMAND poolrad_system_runtime_leaves_cpu_tests)
    add_executable(poolrad_overlay_u31_table_value_128d_cpu_tests
                   tests/recovered/test_overlay_u31_table_value_128d_cpu.c)
    target_link_libraries(poolrad_overlay_u31_table_value_128d_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u31_table_value_128d_cpu_tests
             COMMAND poolrad_overlay_u31_table_value_128d_cpu_tests)
    add_executable(poolrad_overlay_u77_weighted_28be_cpu_tests
                   tests/recovered/test_overlay_u77_weighted_28be_cpu.c)
    target_link_libraries(poolrad_overlay_u77_weighted_28be_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u77_weighted_28be_cpu_tests
             COMMAND poolrad_overlay_u77_weighted_28be_cpu_tests)
    add_executable(poolrad_overlay_u3b0_space_scan_cpu_tests
                   tests/recovered/test_overlay_u3b0_space_scan_cpu.c)
    target_link_libraries(poolrad_overlay_u3b0_space_scan_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_space_scan_cpu_tests
             COMMAND poolrad_overlay_u3b0_space_scan_cpu_tests)
    add_executable(poolrad_overlay_u3b0_item_split_00cb_cpu_tests
                   tests/recovered/test_overlay_u3b0_item_split_00cb_cpu.c)
    target_link_libraries(poolrad_overlay_u3b0_item_split_00cb_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_item_split_00cb_cpu_tests
             COMMAND poolrad_overlay_u3b0_item_split_00cb_cpu_tests)
    add_executable(poolrad_overlay_u3c2_record_sort_002e_cpu_tests
                   tests/recovered/test_overlay_u3c2_record_sort_002e_cpu.c)
    target_link_libraries(poolrad_overlay_u3c2_record_sort_002e_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3c2_record_sort_002e_cpu_tests
             COMMAND poolrad_overlay_u3c2_record_sort_002e_cpu_tests)
    add_executable(poolrad_overlay_u3b0_step_scan_0b03_cpu_tests
                   tests/recovered/test_overlay_u3b0_step_scan_0b03_cpu.c)
    target_link_libraries(poolrad_overlay_u3b0_step_scan_0b03_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_step_scan_0b03_cpu_tests
             COMMAND poolrad_overlay_u3b0_step_scan_0b03_cpu_tests)
    add_executable(poolrad_system_longdiv_0a76_cpu_tests
                   tests/recovered/test_system_longdiv_0a76_cpu.c)
    target_link_libraries(poolrad_system_longdiv_0a76_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_longdiv_0a76_cpu_tests
             COMMAND poolrad_system_longdiv_0a76_cpu_tests)
    add_executable(poolrad_system_longmul_0a5b_cpu_tests
                   tests/recovered/test_system_longmul_0a5b_cpu.c)
    target_link_libraries(poolrad_system_longmul_0a5b_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_longmul_0a5b_cpu_tests
             COMMAND poolrad_system_longmul_0a5b_cpu_tests)
    add_executable(poolrad_system_real_cpu_tests
                   tests/recovered/test_system_real_cpu.c)
    target_link_libraries(poolrad_system_real_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_real_cpu_tests
             COMMAND poolrad_system_real_cpu_tests)
    add_executable(poolrad_overlay_u25_entry20_1cc3_cpu_tests
                   tests/recovered/test_overlay_u25_entry20_1cc3_cpu.c)
    target_link_libraries(poolrad_overlay_u25_entry20_1cc3_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_entry20_1cc3_cpu_tests
             COMMAND poolrad_overlay_u25_entry20_1cc3_cpu_tests)
    add_executable(poolrad_overlay_u86_list_build_059c_cpu_tests
                   tests/recovered/test_overlay_u86_list_build_059c_cpu.c)
    target_link_libraries(poolrad_overlay_u86_list_build_059c_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_list_build_059c_cpu_tests
             COMMAND poolrad_overlay_u86_list_build_059c_cpu_tests)
    add_executable(poolrad_overlay_u86_sidecar_gate_051c_cpu_tests
                   tests/recovered/test_overlay_u86_sidecar_gate_051c_cpu.c)
    target_link_libraries(poolrad_overlay_u86_sidecar_gate_051c_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_sidecar_gate_051c_cpu_tests
             COMMAND poolrad_overlay_u86_sidecar_gate_051c_cpu_tests)

    add_executable(poolrad_overlay_u86_sidecar_list_044e_tests
                   tests/recovered/test_overlay_u86_sidecar_list_044e.c)
    target_link_libraries(poolrad_overlay_u86_sidecar_list_044e_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_sidecar_list_044e_tests
             COMMAND poolrad_overlay_u86_sidecar_list_044e_tests)

    add_executable(poolrad_overlay_u86_string_node_028d_tests
                   tests/recovered/test_overlay_u86_string_node_028d.c)
    target_link_libraries(poolrad_overlay_u86_string_node_028d_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_string_node_028d_tests
             COMMAND poolrad_overlay_u86_string_node_028d_tests)
    add_executable(poolrad_overlay_u1c_gosub_0111_cpu_tests
                   tests/recovered/test_overlay_u1c_gosub_0111_cpu.c)
    target_link_libraries(poolrad_overlay_u1c_gosub_0111_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_gosub_0111_cpu_tests
             COMMAND poolrad_overlay_u1c_gosub_0111_cpu_tests)

    add_executable(poolrad_overlay_u1c_on_goto_18f8_cpu_tests
                   tests/recovered/test_overlay_u1c_on_goto_18f8_cpu.c)
    target_link_libraries(poolrad_overlay_u1c_on_goto_18f8_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u1c_on_goto_18f8_cpu_tests
             COMMAND poolrad_overlay_u1c_on_goto_18f8_cpu_tests)

    add_executable(poolrad_overlay_u6a_string_node_0e37_tests
                   tests/recovered/test_overlay_u6a_string_node_0e37.c)
    target_link_libraries(poolrad_overlay_u6a_string_node_0e37_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6a_string_node_0e37_tests
             COMMAND poolrad_overlay_u6a_string_node_0e37_tests)
    add_executable(poolrad_system_freemem_0254_cpu_tests
                   tests/recovered/test_system_freemem_0254_cpu.c)
    target_link_libraries(poolrad_system_freemem_0254_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_freemem_0254_cpu_tests
             COMMAND poolrad_system_freemem_0254_cpu_tests)
    add_executable(poolrad_system_getmem_023f_cpu_tests
                   tests/recovered/test_system_getmem_023f_cpu.c)
    target_link_libraries(poolrad_system_getmem_023f_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_getmem_023f_cpu_tests
             COMMAND poolrad_system_getmem_023f_cpu_tests)
    add_executable(poolrad_system_textassign_insert_cpu_tests
                   tests/recovered/test_system_textassign_insert_cpu.c)
    target_link_libraries(poolrad_system_textassign_insert_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_textassign_insert_cpu_tests
             COMMAND poolrad_system_textassign_insert_cpu_tests)
    add_executable(poolrad_overlay_u86_status_1162_full_tests
                   tests/recovered/test_overlay_u86_status_1162_full.c)
    target_link_libraries(poolrad_overlay_u86_status_1162_full_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u86_status_1162_full_tests
             COMMAND poolrad_overlay_u86_status_1162_full_tests)

    add_executable(poolrad_system_string_leaves_cpu_tests
                   tests/recovered/test_system_string_leaves_cpu.c)
    target_link_libraries(poolrad_system_string_leaves_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_string_leaves_cpu_tests
             COMMAND poolrad_system_string_leaves_cpu_tests)
    add_executable(poolrad_system_string_move_leaves_cpu_tests
                   tests/recovered/test_system_string_move_leaves_cpu.c)
    target_link_libraries(poolrad_system_string_move_leaves_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_string_move_leaves_cpu_tests
             COMMAND poolrad_system_string_move_leaves_cpu_tests)
    add_executable(poolrad_overlay_u38_string_match_cpu_tests
                   tests/recovered/test_overlay_u38_string_match_cpu.c)
    target_link_libraries(poolrad_overlay_u38_string_match_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_string_match_cpu_tests
             COMMAND poolrad_overlay_u38_string_match_cpu_tests)

    add_executable(poolrad_overlay_u38_character_compare_1276_cpu_tests
                   tests/recovered/test_overlay_u38_character_compare_1276_cpu.c)
    target_link_libraries(poolrad_overlay_u38_character_compare_1276_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_character_compare_1276_cpu_tests
             COMMAND poolrad_overlay_u38_character_compare_1276_cpu_tests)
    add_executable(poolrad_overlay_u38_character_loop_11f9_cpu_tests
                   tests/recovered/test_overlay_u38_character_loop_11f9_cpu.c)
    target_link_libraries(poolrad_overlay_u38_character_loop_11f9_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_character_loop_11f9_cpu_tests
             COMMAND poolrad_overlay_u38_character_loop_11f9_cpu_tests)
    add_executable(poolrad_system_str_res1037_cpu_tests
                   tests/recovered/test_system_str_res1037_cpu.c)
    target_link_libraries(poolrad_system_str_res1037_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_str_res1037_cpu_tests
             COMMAND poolrad_system_str_res1037_cpu_tests)
    add_executable(poolrad_overlay_u7d_two_digits_0565_cpu_tests
                   tests/recovered/test_overlay_u7d_two_digits_0565_cpu.c)
    target_link_libraries(poolrad_overlay_u7d_two_digits_0565_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7d_two_digits_0565_cpu_tests
             COMMAND poolrad_overlay_u7d_two_digits_0565_cpu_tests)
    add_executable(poolrad_system_ioresult_assign_cpu_tests
                   tests/recovered/test_system_ioresult_assign_cpu.c)
    target_link_libraries(poolrad_system_ioresult_assign_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_ioresult_assign_cpu_tests
             COMMAND poolrad_system_ioresult_assign_cpu_tests)
    add_executable(poolrad_overlay_u25_alloc_1951_cpu_tests
                   tests/recovered/test_overlay_u25_alloc_1951_cpu.c)
    target_link_libraries(poolrad_overlay_u25_alloc_1951_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u25_alloc_1951_cpu_tests
             COMMAND poolrad_overlay_u25_alloc_1951_cpu_tests)
    add_executable(poolrad_overlay_u9e_list_append_0e52_cpu_tests
                   tests/recovered/test_overlay_u9e_list_append_0e52_cpu.c)
    target_link_libraries(poolrad_overlay_u9e_list_append_0e52_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_list_append_0e52_cpu_tests
             COMMAND poolrad_overlay_u9e_list_append_0e52_cpu_tests)
    add_executable(poolrad_overlay_u20_party_award_0355_cpu_tests
                   tests/recovered/test_overlay_u20_party_award_0355_cpu.c)
    target_link_libraries(poolrad_overlay_u20_party_award_0355_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u20_party_award_0355_cpu_tests
             COMMAND poolrad_overlay_u20_party_award_0355_cpu_tests)
    add_executable(poolrad_overlay_u3b0_cursor_step_0cc5_cpu_tests
                   tests/recovered/test_overlay_u3b0_cursor_step_0cc5_cpu.c)
    target_link_libraries(poolrad_overlay_u3b0_cursor_step_0cc5_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u3b0_cursor_step_0cc5_cpu_tests
             COMMAND poolrad_overlay_u3b0_cursor_step_0cc5_cpu_tests)
    add_executable(poolrad_system_random_bit_fullstate_11d6_tests
                   tests/recovered/test_system_random_bit_fullstate_11d6.c)
    target_link_libraries(poolrad_system_random_bit_fullstate_11d6_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_system_random_bit_fullstate_11d6_tests
             COMMAND poolrad_system_random_bit_fullstate_11d6_tests)
    add_executable(poolrad_overlay_u7d_zero_tests
                   tests/recovered/test_overlay_u7d_zero.c)
    target_link_libraries(poolrad_overlay_u7d_zero_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u7d_zero_tests
             COMMAND poolrad_overlay_u7d_zero_tests)
    add_executable(poolrad_overlay_u9e_entry2_tests
                   tests/recovered/test_overlay_u9e_entry2.c)
    target_link_libraries(poolrad_overlay_u9e_entry2_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry2_tests
             COMMAND poolrad_overlay_u9e_entry2_tests)
    add_executable(poolrad_overlay_u9e_0160_tests
                   tests/recovered/test_overlay_u9e_0160.c)
    target_link_libraries(poolrad_overlay_u9e_0160_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_0160_tests
             COMMAND poolrad_overlay_u9e_0160_tests)
    add_executable(poolrad_overlay_u9e_entry8_roll_tests
                   tests/recovered/test_overlay_u9e_entry8_roll.c)
    target_link_libraries(poolrad_overlay_u9e_entry8_roll_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry8_roll_tests
             COMMAND poolrad_overlay_u9e_entry8_roll_tests)
    add_executable(poolrad_overlay_u9e_entry8_fullstate_tail_0e1f_tests
                   tests/recovered/test_overlay_u9e_entry8_fullstate_tail_0e1f.c)
    target_link_libraries(poolrad_overlay_u9e_entry8_fullstate_tail_0e1f_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry8_fullstate_tail_0e1f_tests
             COMMAND poolrad_overlay_u9e_entry8_fullstate_tail_0e1f_tests)
    add_executable(poolrad_overlay_u9e_entry8_fullstate_prefix_0de3_tests
                   tests/recovered/test_overlay_u9e_entry8_fullstate_prefix_0de3.c)
    target_link_libraries(poolrad_overlay_u9e_entry8_fullstate_prefix_0de3_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry8_fullstate_prefix_0de3_tests
             COMMAND poolrad_overlay_u9e_entry8_fullstate_prefix_0de3_tests)
    add_executable(poolrad_overlay_u9e_entry8_fullstate_postcall_0e13_tests
                   tests/recovered/test_overlay_u9e_entry8_fullstate_postcall_0e13.c)
    target_link_libraries(poolrad_overlay_u9e_entry8_fullstate_postcall_0e13_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry8_fullstate_postcall_0e13_tests
             COMMAND poolrad_overlay_u9e_entry8_fullstate_postcall_0e13_tests)
    add_executable(poolrad_overlay_u9e_entry8_fullstate_loop_0e05_tests
                   tests/recovered/test_overlay_u9e_entry8_fullstate_loop_0e05.c)
    target_link_libraries(poolrad_overlay_u9e_entry8_fullstate_loop_0e05_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry8_fullstate_loop_0e05_tests
             COMMAND poolrad_overlay_u9e_entry8_fullstate_loop_0e05_tests)
    add_executable(poolrad_overlay_u9e_entry8_fullstate_compose_0de3_tests
                   tests/recovered/test_overlay_u9e_entry8_fullstate_compose_0de3.c)
    target_link_libraries(poolrad_overlay_u9e_entry8_fullstate_compose_0de3_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry8_fullstate_compose_0de3_tests
             COMMAND poolrad_overlay_u9e_entry8_fullstate_compose_0de3_tests)
    add_executable(poolrad_overlay_u9e_entry8_system_call_0e0e_tests
                   tests/recovered/test_overlay_u9e_entry8_system_call_0e0e.c)
    target_link_libraries(poolrad_overlay_u9e_entry8_system_call_0e0e_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry8_system_call_0e0e_tests
             COMMAND poolrad_overlay_u9e_entry8_system_call_0e0e_tests)
    add_executable(poolrad_overlay_u9e_entry9_roll_latch_0e2e_tests
                   tests/recovered/test_overlay_u9e_entry9_roll_latch_0e2e.c)
    target_link_libraries(poolrad_overlay_u9e_entry9_roll_latch_0e2e_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry9_roll_latch_0e2e_tests
             COMMAND poolrad_overlay_u9e_entry9_roll_latch_0e2e_tests)
    add_executable(poolrad_overlay_u2f_party_pick_0131_tests
                   tests/recovered/test_overlay_u2f_party_pick_0131.c)
    target_include_directories(poolrad_overlay_u2f_party_pick_0131_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u2f_party_pick_0131_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u2f_party_pick_0131_tests
             COMMAND poolrad_overlay_u2f_party_pick_0131_tests)
    add_executable(poolrad_overlay_u38_record_roll_2d38_tests
                   tests/recovered/test_overlay_u38_record_roll_2d38.c)
    target_include_directories(poolrad_overlay_u38_record_roll_2d38_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u38_record_roll_2d38_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u38_record_roll_2d38_tests
             COMMAND poolrad_overlay_u38_record_roll_2d38_tests)
    add_executable(poolrad_overlay_u33_grid_roll_0000_tests
                   tests/recovered/test_overlay_u33_grid_roll_0000.c)
    target_include_directories(poolrad_overlay_u33_grid_roll_0000_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u33_grid_roll_0000_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_grid_roll_0000_tests
             COMMAND poolrad_overlay_u33_grid_roll_0000_tests)
    add_executable(poolrad_overlay_u33_grid_pair_0d13_tests
                   tests/recovered/test_overlay_u33_grid_pair_0d13.c)
    target_include_directories(poolrad_overlay_u33_grid_pair_0d13_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u33_grid_pair_0d13_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_grid_pair_0d13_tests
             COMMAND poolrad_overlay_u33_grid_pair_0d13_tests)
    add_executable(poolrad_overlay_u33_grid_bands_0e9e_tests
                   tests/recovered/test_overlay_u33_grid_bands_0e9e.c)
    target_include_directories(poolrad_overlay_u33_grid_bands_0e9e_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u33_grid_bands_0e9e_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_grid_bands_0e9e_tests
             COMMAND poolrad_overlay_u33_grid_bands_0e9e_tests)
    add_executable(poolrad_overlay_u33_grid_diagonal_0bde_tests
                   tests/recovered/test_overlay_u33_grid_diagonal_0bde.c)
    target_include_directories(poolrad_overlay_u33_grid_diagonal_0bde_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u33_grid_diagonal_0bde_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_grid_diagonal_0bde_tests
             COMMAND poolrad_overlay_u33_grid_diagonal_0bde_tests)
    add_executable(poolrad_overlay_u33_grid_driver_11b4_tests
                   tests/recovered/test_overlay_u33_grid_driver_11b4.c)
    target_include_directories(poolrad_overlay_u33_grid_driver_11b4_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u33_grid_driver_11b4_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_grid_driver_11b4_tests
             COMMAND poolrad_overlay_u33_grid_driver_11b4_tests)
    add_executable(poolrad_overlay_u33_cell_claim_1434_tests
                   tests/recovered/test_overlay_u33_cell_claim_1434.c)
    target_include_directories(poolrad_overlay_u33_cell_claim_1434_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u33_cell_claim_1434_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_cell_claim_1434_tests
             COMMAND poolrad_overlay_u33_cell_claim_1434_tests)
    add_executable(poolrad_overlay_u33_place_search_1577_tests
                   tests/recovered/test_overlay_u33_place_search_1577.c)
    target_include_directories(poolrad_overlay_u33_place_search_1577_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_overlay_u33_place_search_1577_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u33_place_search_1577_tests
             COMMAND poolrad_overlay_u33_place_search_1577_tests)
    add_executable(poolrad_overlay_u9e_entry_1081_tests
                   tests/recovered/test_overlay_u9e_entry_1081.c)
    target_link_libraries(poolrad_overlay_u9e_entry_1081_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry_1081_tests
             COMMAND poolrad_overlay_u9e_entry_1081_tests)
    add_executable(poolrad_overlay_u9e_entry17_110d_tests
                   tests/recovered/test_overlay_u9e_entry17_110d.c)
    target_link_libraries(poolrad_overlay_u9e_entry17_110d_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry17_110d_tests
             COMMAND poolrad_overlay_u9e_entry17_110d_tests)
    add_executable(poolrad_overlay_u9e_entry16_10e4_tests
                   tests/recovered/test_overlay_u9e_entry16_10e4.c)
    target_link_libraries(poolrad_overlay_u9e_entry16_10e4_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u9e_entry16_10e4_tests
             COMMAND poolrad_overlay_u9e_entry16_10e4_tests)
    add_executable(poolrad_resident_route_290b_tests
                   tests/recovered/test_resident_route_290b.c)
    target_link_libraries(poolrad_resident_route_290b_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_route_290b_tests
             COMMAND poolrad_resident_route_290b_tests)
    add_executable(poolrad_resident_field_08ef_tests
                   tests/recovered/test_resident_field_08ef.c)
    target_link_libraries(poolrad_resident_field_08ef_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_field_08ef_tests
             COMMAND poolrad_resident_field_08ef_tests)
    add_executable(poolrad_resident_field_0973_tests
                   tests/recovered/test_resident_field_0973.c)
    target_link_libraries(poolrad_resident_field_0973_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_field_0973_tests
             COMMAND poolrad_resident_field_0973_tests)
    add_executable(poolrad_resident_string_0356_tests
                   tests/recovered/test_resident_string_0356.c)
    target_link_libraries(poolrad_resident_string_0356_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_string_0356_tests
             COMMAND poolrad_resident_string_0356_tests)
    add_executable(poolrad_resident_string_0425_tests
                   tests/recovered/test_resident_string_0425.c)
    target_link_libraries(poolrad_resident_string_0425_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_string_0425_tests
             COMMAND poolrad_resident_string_0425_tests)
    add_executable(poolrad_overlay_u6f_party_string_chain_tests
                   tests/recovered/test_overlay_u6f_party_string_chain.c
                   src/replay/slot_a_party_entry.c
                   src/replay/slot_a_native_save.c)
    target_link_libraries(poolrad_overlay_u6f_party_string_chain_tests
                          PRIVATE poolrad_recovered poolrad_formats)
    add_test(NAME poolrad_overlay_u6f_party_string_chain_tests
             COMMAND poolrad_overlay_u6f_party_string_chain_tests)
    add_executable(poolrad_overlay_u6f_party_filename_tests
                   tests/recovered/test_overlay_u6f_party_filename.c
                   src/replay/slot_a_party_entry.c
                   src/replay/slot_a_native_save.c)
    target_link_libraries(poolrad_overlay_u6f_party_filename_tests
                          PRIVATE poolrad_recovered poolrad_formats)
    add_test(NAME poolrad_overlay_u6f_party_filename_tests
             COMMAND poolrad_overlay_u6f_party_filename_tests)
    add_executable(poolrad_slot_a_static_view_tests
                   tests/replay/test_slot_a_static_view.c
                   src/replay/slot_a_static_view.c
                   src/replay/slot_a_native_save.c)
    target_link_libraries(poolrad_slot_a_static_view_tests PRIVATE
                          poolrad_formats)
    add_test(NAME poolrad_slot_a_static_view_tests
             COMMAND poolrad_slot_a_static_view_tests)
    add_executable(poolrad_slot_a_static_view_probe
                   tools/replay/slot_a_static_view_probe.c
                   src/replay/slot_a_static_view.c
                   src/replay/slot_a_native_save.c)
    target_link_libraries(poolrad_slot_a_static_view_probe PRIVATE
                          poolrad_formats)
    add_executable(poolrad_cold_start_title_rgb_tests
                   tests/replay/test_cold_start_title_rgb.c
                   src/replay/cold_start_title_rgb.c)
    target_link_libraries(poolrad_cold_start_title_rgb_tests PRIVATE
                          poolrad_formats)
    add_test(NAME poolrad_cold_start_title_rgb_tests
             COMMAND poolrad_cold_start_title_rgb_tests)
    add_executable(poolrad_cold_start_credits_rgb_tests
                   tests/replay/test_cold_start_credits_rgb.c
                   src/replay/cold_start_credits_rgb.c
                   src/recovered/font_8x8d_201.c)
    target_link_libraries(poolrad_cold_start_credits_rgb_tests PRIVATE
                          poolrad_formats)
    add_test(NAME poolrad_cold_start_credits_rgb_tests
             COMMAND poolrad_cold_start_credits_rgb_tests)
    add_executable(poolrad_cold_start_credits_expected_cells_tests
                   tests/replay/test_cold_start_credits_expected_cells.c
                   src/replay/cold_start_credits_expected_cells.c)
    target_include_directories(poolrad_cold_start_credits_expected_cells_tests
                               PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    add_test(NAME poolrad_cold_start_credits_expected_cells_tests
             COMMAND poolrad_cold_start_credits_expected_cells_tests)
    add_executable(poolrad_cold_start_title_credits_fixture_tests
                   tests/replay/test_cold_start_title_credits_fixture.c
                   src/replay/cold_start_title_credits_fixture.c
                   src/replay/cold_start_title_rgb.c
                   src/replay/cold_start_credits_rgb.c
                   src/recovered/font_8x8d_201.c)
    target_link_libraries(poolrad_cold_start_title_credits_fixture_tests
                          PRIVATE poolrad_formats)
    add_test(NAME poolrad_cold_start_title_credits_fixture_tests
             COMMAND poolrad_cold_start_title_credits_fixture_tests)
    add_executable(poolrad_cold_start_title_connector_tests
                   tests/replay/test_cold_start_title_connector.c
                   src/replay/cold_start_title_connector.c)
    target_include_directories(poolrad_cold_start_title_connector_tests PRIVATE
                               ${CMAKE_CURRENT_SOURCE_DIR}/include)
    file(MAKE_DIRECTORY
         "${CMAKE_CURRENT_BINARY_DIR}/cold_start_title_connector_test")
    add_test(NAME poolrad_cold_start_title_connector_tests
             COMMAND poolrad_cold_start_title_connector_tests
                     "${CMAKE_CURRENT_BINARY_DIR}/cold_start_title_connector_test")
    add_executable(poolrad_cold_start_publisher_rgb_tests
                   tests/replay/test_cold_start_publisher_rgb.c
                   src/replay/cold_start_publisher_rgb.c)
    target_link_libraries(poolrad_cold_start_publisher_rgb_tests PRIVATE
                          poolrad_formats)
    add_test(NAME poolrad_cold_start_publisher_rgb_tests
             COMMAND poolrad_cold_start_publisher_rgb_tests)
    add_executable(poolrad_overlay_u6f_postinsert_02ae_tests
                   tests/recovered/test_overlay_u6f_postinsert_02ae.c)
    target_link_libraries(poolrad_overlay_u6f_postinsert_02ae_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_postinsert_02ae_tests
             COMMAND poolrad_overlay_u6f_postinsert_02ae_tests)
    add_executable(poolrad_overlay_u6f_01b8_write_list_tests
                   tests/recovered/test_overlay_u6f_01b8_write_list.c)
    target_link_libraries(poolrad_overlay_u6f_01b8_write_list_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_01b8_write_list_tests
             COMMAND poolrad_overlay_u6f_01b8_write_list_tests)
    add_executable(poolrad_overlay_u6f_0010_read_list_tests
                   tests/recovered/test_overlay_u6f_0010_read_list.c)
    target_link_libraries(poolrad_overlay_u6f_0010_read_list_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_0010_read_list_tests
             COMMAND poolrad_overlay_u6f_0010_read_list_tests)
    add_executable(poolrad_overlay_u6f_22d5_transition_prompt_tests
                   tests/recovered/test_overlay_u6f_22d5_transition_prompt.c)
    target_link_libraries(poolrad_overlay_u6f_22d5_transition_prompt_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_22d5_transition_prompt_tests
             COMMAND poolrad_overlay_u6f_22d5_transition_prompt_tests)
    add_executable(poolrad_overlay_u6f_0482_picture_build_tests
                   tests/recovered/test_overlay_u6f_0482_picture_build.c)
    target_link_libraries(poolrad_overlay_u6f_0482_picture_build_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_0482_picture_build_tests
             COMMAND poolrad_overlay_u6f_0482_picture_build_tests)
    add_executable(poolrad_overlay_u6f_1262_add_npc_tests
                   tests/recovered/test_overlay_u6f_1262_add_npc.c)
    target_link_libraries(poolrad_overlay_u6f_1262_add_npc_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_1262_add_npc_tests
             COMMAND poolrad_overlay_u6f_1262_add_npc_tests)
    add_executable(poolrad_overlay_u6f_032f_picture_merge_tests
                   tests/recovered/test_overlay_u6f_032f_picture_merge.c)
    target_link_libraries(poolrad_overlay_u6f_032f_picture_merge_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_032f_picture_merge_tests
             COMMAND poolrad_overlay_u6f_032f_picture_merge_tests)
    add_executable(poolrad_slot_a_directory_fullstate_tests
                   tests/recovered/test_slot_a_directory_fullstate.c)
    target_link_libraries(poolrad_slot_a_directory_fullstate_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_directory_fullstate_tests
             COMMAND poolrad_slot_a_directory_fullstate_tests)
    add_executable(poolrad_slot_a_u6f_02da_decision_tests
                   tests/recovered/test_slot_a_u6f_02da_decision.c)
    target_link_libraries(poolrad_slot_a_u6f_02da_decision_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_u6f_02da_decision_tests
             COMMAND poolrad_slot_a_u6f_02da_decision_tests)
    add_executable(poolrad_slot_a_u6f_031f_return_tests
                   tests/recovered/test_slot_a_u6f_031f_return.c)
    target_link_libraries(poolrad_slot_a_u6f_031f_return_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_u6f_031f_return_tests
             COMMAND poolrad_slot_a_u6f_031f_return_tests)
    add_executable(poolrad_slot_a_u6f_19ea_caller_tests
                   tests/recovered/test_slot_a_u6f_19ea_caller.c)
    target_link_libraries(poolrad_slot_a_u6f_19ea_caller_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_u6f_19ea_caller_tests
             COMMAND poolrad_slot_a_u6f_19ea_caller_tests)
    add_executable(poolrad_slot_a_u6f_1937_precall_tests
                   tests/recovered/test_slot_a_u6f_1937_precall.c)
    target_link_libraries(poolrad_slot_a_u6f_1937_precall_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_slot_a_u6f_1937_precall_tests
             COMMAND poolrad_slot_a_u6f_1937_precall_tests)
    add_executable(poolrad_overlay_u6f_party_insert_1446_tests
                   tests/recovered/test_overlay_u6f_party_insert_1446.c)
    target_link_libraries(poolrad_overlay_u6f_party_insert_1446_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_party_insert_1446_tests
             COMMAND poolrad_overlay_u6f_party_insert_1446_tests)
    add_executable(poolrad_overlay_u6f_party_insert_1446_dos_tests
                   tests/recovered/test_overlay_u6f_party_insert_1446_dos.c)
    target_link_libraries(poolrad_overlay_u6f_party_insert_1446_dos_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_party_insert_1446_dos_tests
             COMMAND poolrad_overlay_u6f_party_insert_1446_dos_tests)
    add_executable(poolrad_overlay_u6f_insert_ss_probe_tests
                   tests/recovered/test_overlay_u6f_insert_ss_probe.c)
    target_link_libraries(poolrad_overlay_u6f_insert_ss_probe_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_insert_ss_probe_tests
             COMMAND poolrad_overlay_u6f_insert_ss_probe_tests)
    add_executable(poolrad_overlay_u6f_party_insert_1446_ss_tests
                   tests/recovered/test_overlay_u6f_party_insert_1446_ss.c)
    target_link_libraries(poolrad_overlay_u6f_party_insert_1446_ss_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_party_insert_1446_ss_tests
             COMMAND poolrad_overlay_u6f_party_insert_1446_ss_tests)
    add_executable(poolrad_overlay_u6f_party_insert_1446_cpu_tests
                   tests/recovered/test_overlay_u6f_party_insert_1446_cpu.c)
    target_link_libraries(poolrad_overlay_u6f_party_insert_1446_cpu_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_overlay_u6f_party_insert_1446_cpu_tests
             COMMAND poolrad_overlay_u6f_party_insert_1446_cpu_tests)
    add_executable(poolrad_resident_8ae_dispatch_tests
                   tests/recovered/test_resident_8ae_dispatch.c)
    target_link_libraries(poolrad_resident_8ae_dispatch_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_8ae_dispatch_tests
             COMMAND poolrad_resident_8ae_dispatch_tests)
    add_executable(poolrad_resident_8ae_table_17ae_tests
                   tests/recovered/test_resident_8ae_table_17ae.c)
    target_link_libraries(poolrad_resident_8ae_table_17ae_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_8ae_table_17ae_tests
             COMMAND poolrad_resident_8ae_table_17ae_tests)
    add_executable(poolrad_resident_8ae_table_1742_tests
                   tests/recovered/test_resident_8ae_table_1742.c)
    target_link_libraries(poolrad_resident_8ae_table_1742_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_8ae_table_1742_tests
             COMMAND poolrad_resident_8ae_table_1742_tests)
    add_executable(poolrad_resident_time_caller_prefix_08ae_001f_tests
                   tests/recovered/test_resident_time_caller_prefix_08ae_001f.c)
    target_link_libraries(poolrad_resident_time_caller_prefix_08ae_001f_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_time_caller_prefix_08ae_001f_tests
             COMMAND poolrad_resident_time_caller_prefix_08ae_001f_tests)
    add_executable(poolrad_resident_time_caller_return_08ae_002a_tests
                   tests/recovered/test_resident_time_caller_return_08ae_002a.c)
    target_link_libraries(poolrad_resident_time_caller_return_08ae_002a_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_time_caller_return_08ae_002a_tests
             COMMAND poolrad_resident_time_caller_return_08ae_002a_tests)
    add_executable(poolrad_resident_time_caller_08ae_0031_tests
                   tests/recovered/test_resident_time_caller_08ae_0031.c)
    target_link_libraries(poolrad_resident_time_caller_08ae_0031_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_time_caller_08ae_0031_tests
             COMMAND poolrad_resident_time_caller_08ae_0031_tests)
    add_executable(poolrad_resident_time_caller_composed_08ae_001f_tests
                   tests/recovered/test_resident_time_caller_composed_08ae_001f.c)
    target_link_libraries(poolrad_resident_time_caller_composed_08ae_001f_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_time_caller_composed_08ae_001f_tests
             COMMAND poolrad_resident_time_caller_composed_08ae_001f_tests)
    add_executable(poolrad_resident_time_caller_08ae_0033_tests
                   tests/recovered/test_resident_time_caller_08ae_0033.c)
    target_link_libraries(poolrad_resident_time_caller_08ae_0033_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_time_caller_08ae_0033_tests
             COMMAND poolrad_resident_time_caller_08ae_0033_tests)
    add_executable(poolrad_resident_time_caller_08ae_0036_tests
                   tests/recovered/test_resident_time_caller_08ae_0036.c)
    target_link_libraries(poolrad_resident_time_caller_08ae_0036_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_time_caller_08ae_0036_tests
             COMMAND poolrad_resident_time_caller_08ae_0036_tests)
    add_executable(poolrad_resident_464_bitmask_tests
                   tests/recovered/test_resident_464_bitmask.c)
    target_link_libraries(poolrad_resident_464_bitmask_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_bitmask_tests
             COMMAND poolrad_resident_464_bitmask_tests)
    add_executable(poolrad_resident_464_bitmask_frame_tests
                   tests/recovered/test_resident_464_bitmask_frame.c)
    target_link_libraries(poolrad_resident_464_bitmask_frame_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_bitmask_frame_tests
             COMMAND poolrad_resident_464_bitmask_frame_tests)
    add_executable(poolrad_resident_464_masked_byte_0c3d_tests
                   tests/recovered/test_resident_464_masked_byte_0c3d.c)
    target_link_libraries(poolrad_resident_464_masked_byte_0c3d_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_masked_byte_0c3d_tests
             COMMAND poolrad_resident_464_masked_byte_0c3d_tests)
    add_executable(poolrad_resident_464_loop_c6e_tests
                   tests/recovered/test_resident_464_loop_c6e.c)
    target_link_libraries(poolrad_resident_464_loop_c6e_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_loop_c6e_tests
             COMMAND poolrad_resident_464_loop_c6e_tests)
    add_executable(poolrad_resident_464_reverse_1484_tests
                   tests/recovered/test_resident_464_reverse_1484.c)
    target_link_libraries(poolrad_resident_464_reverse_1484_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_reverse_1484_tests
             COMMAND poolrad_resident_464_reverse_1484_tests)
    add_executable(poolrad_resident_464_row56_transfer_tests
                   tests/recovered/test_resident_464_row56_transfer.c)
    target_link_libraries(poolrad_resident_464_row56_transfer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_row56_transfer_tests
             COMMAND poolrad_resident_464_row56_transfer_tests)
    add_executable(poolrad_resident_464_dirty_transfer_tests
                   tests/recovered/test_resident_464_dirty_transfer.c)
    target_link_libraries(poolrad_resident_464_dirty_transfer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_dirty_transfer_tests
             COMMAND poolrad_resident_464_dirty_transfer_tests)
    add_executable(poolrad_resident_464_2632_run014_tests
                   tests/recovered/test_resident_464_2632_run014.c)
    target_link_libraries(poolrad_resident_464_2632_run014_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_2632_run014_tests
             COMMAND poolrad_resident_464_2632_run014_tests)
    add_executable(poolrad_resident_464_2632_first_call_tests
                   tests/recovered/test_resident_464_2632_first_call.c)
    target_link_libraries(poolrad_resident_464_2632_first_call_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_2632_first_call_tests
             COMMAND poolrad_resident_464_2632_first_call_tests)
    add_executable(poolrad_resident_464_second_postreturn_29cb_tests
                   tests/recovered/test_resident_464_second_postreturn_29cb.c)
    target_link_libraries(poolrad_resident_464_second_postreturn_29cb_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_464_second_postreturn_29cb_tests
             COMMAND poolrad_resident_464_second_postreturn_29cb_tests)
    add_executable(poolrad_resident_464_29d7_extent_branch_tests
                   tests/recovered/test_resident_464_29d7_extent_branch.c)
    target_link_libraries(poolrad_resident_464_29d7_extent_branch_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_464_29d7_extent_branch_tests
             COMMAND poolrad_resident_464_29d7_extent_branch_tests)
    add_executable(poolrad_resident_464_third_return_29cb_tests
                   tests/recovered/test_resident_464_third_return_29cb.c)
    target_link_libraries(poolrad_resident_464_third_return_29cb_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_464_third_return_29cb_tests
             COMMAND poolrad_resident_464_third_return_29cb_tests)
    add_executable(poolrad_resident_464_29e6_extent_store_tests
                   tests/recovered/test_resident_464_29e6_extent_store.c)
    target_link_libraries(poolrad_resident_464_29e6_extent_store_tests
                          PRIVATE poolrad_recovered)
    add_test(NAME poolrad_resident_464_29e6_extent_store_tests
             COMMAND poolrad_resident_464_29e6_extent_store_tests)
    add_executable(poolrad_resident_464_nibble_007b_tests
                   tests/recovered/test_resident_464_nibble_007b.c)
    target_link_libraries(poolrad_resident_464_nibble_007b_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_nibble_007b_tests
             COMMAND poolrad_resident_464_nibble_007b_tests)
    add_executable(poolrad_resident_464_mode2_tests
                   tests/recovered/test_resident_464_mode2.c)
    target_link_libraries(poolrad_resident_464_mode2_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode2_tests
             COMMAND poolrad_resident_464_mode2_tests)
    add_executable(poolrad_resident_464_mode1_tests
                   tests/recovered/test_resident_464_mode1.c)
    target_link_libraries(poolrad_resident_464_mode1_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode1_tests
             COMMAND poolrad_resident_464_mode1_tests)
    add_executable(poolrad_resident_464_mode0_prefix_tests
                   tests/recovered/test_resident_464_mode0_prefix.c)
    target_link_libraries(poolrad_resident_464_mode0_prefix_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode0_prefix_tests
             COMMAND poolrad_resident_464_mode0_prefix_tests)
    add_executable(poolrad_resident_464_mode0_primary_tests
                   tests/recovered/test_resident_464_mode0_primary.c)
    target_link_libraries(poolrad_resident_464_mode0_primary_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode0_primary_tests
             COMMAND poolrad_resident_464_mode0_primary_tests)
    add_executable(poolrad_resident_464_mode0_second_tests
                   tests/recovered/test_resident_464_mode0_second.c)
    target_link_libraries(poolrad_resident_464_mode0_second_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode0_second_tests
             COMMAND poolrad_resident_464_mode0_second_tests)
    add_executable(poolrad_resident_464_mode0_loops_tests
                   tests/recovered/test_resident_464_mode0_loops.c)
    target_link_libraries(poolrad_resident_464_mode0_loops_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode0_loops_tests
             COMMAND poolrad_resident_464_mode0_loops_tests)
    add_executable(poolrad_resident_464_mode0_single_tests
                   tests/recovered/test_resident_464_mode0_single.c)
    target_link_libraries(poolrad_resident_464_mode0_single_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode0_single_tests
             COMMAND poolrad_resident_464_mode0_single_tests)
    add_executable(poolrad_resident_464_mode0_two_y_tests
                   tests/recovered/test_resident_464_mode0_two_y.c)
    target_link_libraries(poolrad_resident_464_mode0_two_y_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode0_two_y_tests
             COMMAND poolrad_resident_464_mode0_two_y_tests)
    add_executable(poolrad_resident_464_mode0_iterator_tests
                   tests/recovered/test_resident_464_mode0_iterator.c)
    target_link_libraries(poolrad_resident_464_mode0_iterator_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_464_mode0_iterator_tests
             COMMAND poolrad_resident_464_mode0_iterator_tests)
    add_executable(poolrad_resident_handler_prefix_02e6_tests
                   tests/recovered/test_resident_handler_prefix_02e6.c)
    target_link_libraries(poolrad_resident_handler_prefix_02e6_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_handler_prefix_02e6_tests
             COMMAND poolrad_resident_handler_prefix_02e6_tests)
    add_executable(poolrad_resident_loader_prefix_0338_tests
                   tests/recovered/test_resident_loader_prefix_0338.c)
    target_link_libraries(poolrad_resident_loader_prefix_0338_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_prefix_0338_tests
             COMMAND poolrad_resident_loader_prefix_0338_tests)
    add_executable(poolrad_resident_loader_0553_tests
                   tests/recovered/test_resident_loader_0553.c)
    target_link_libraries(poolrad_resident_loader_0553_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_0553_tests
             COMMAND poolrad_resident_loader_0553_tests)
    add_executable(poolrad_resident_loader_0538_tests
                   tests/recovered/test_resident_loader_0538.c)
    target_link_libraries(poolrad_resident_loader_0538_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_0538_tests
             COMMAND poolrad_resident_loader_0538_tests)
    add_executable(poolrad_resident_loader_0366_tests
                   tests/recovered/test_resident_loader_0366.c)
    target_link_libraries(poolrad_resident_loader_0366_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_0366_tests
             COMMAND poolrad_resident_loader_0366_tests)
    add_executable(poolrad_resident_loader_0268_tests
                   tests/recovered/test_resident_loader_0268.c)
    target_link_libraries(poolrad_resident_loader_0268_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_0268_tests
             COMMAND poolrad_resident_loader_0268_tests)
    add_executable(poolrad_resident_loader_seek_028f_tests
                   tests/recovered/test_resident_loader_seek_028f.c)
    target_link_libraries(poolrad_resident_loader_seek_028f_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_seek_028f_tests
             COMMAND poolrad_resident_loader_seek_028f_tests)
    add_executable(poolrad_resident_loader_read_gate_0291_tests
                   tests/recovered/test_resident_loader_read_gate_0291.c)
    target_link_libraries(poolrad_resident_loader_read_gate_0291_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_read_gate_0291_tests
             COMMAND poolrad_resident_loader_read_gate_0291_tests)
    add_executable(poolrad_resident_loader_dos_read_029f_tests
                   tests/recovered/test_resident_loader_dos_read_029f.c)
    target_link_libraries(poolrad_resident_loader_dos_read_029f_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_dos_read_029f_tests
             COMMAND poolrad_resident_loader_dos_read_029f_tests)
    add_executable(poolrad_resident_loader_read_branch_02a1_tests
                   tests/recovered/test_resident_loader_read_branch_02a1.c)
    target_link_libraries(poolrad_resident_loader_read_branch_02a1_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_read_branch_02a1_tests
             COMMAND poolrad_resident_loader_read_branch_02a1_tests)
    add_executable(poolrad_resident_loader_composed_028f_tests
                   tests/recovered/test_resident_loader_composed_028f.c)
    target_link_libraries(poolrad_resident_loader_composed_028f_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_composed_028f_tests
             COMMAND poolrad_resident_loader_composed_028f_tests)
    add_executable(poolrad_resident_loader_0355_tests
                   tests/recovered/test_resident_loader_0355.c)
    target_link_libraries(poolrad_resident_loader_0355_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_loader_0355_tests
             COMMAND poolrad_resident_loader_0355_tests)
    add_executable(poolrad_font_8x8d_201_tests
                   tests/recovered/test_font_8x8d_201.c
                   src/replay/slot_a_static_view.c
                   src/replay/slot_a_native_save.c)
    target_link_libraries(poolrad_font_8x8d_201_tests PRIVATE
                          poolrad_recovered poolrad_formats)
    add_test(NAME poolrad_font_8x8d_201_tests
             COMMAND poolrad_font_8x8d_201_tests)
    add_executable(poolrad_slot_a_printer_page_tests
                   tests/recovered/test_slot_a_printer_page.c)
    target_link_libraries(poolrad_slot_a_printer_page_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_printer_page_tests
             COMMAND poolrad_slot_a_printer_page_tests)
    add_executable(poolrad_slot_a_u3b0_prompt_row_tests
                   tests/recovered/test_slot_a_u3b0_prompt_row.c)
    target_link_libraries(poolrad_slot_a_u3b0_prompt_row_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_u3b0_prompt_row_tests
             COMMAND poolrad_slot_a_u3b0_prompt_row_tests)
    add_executable(poolrad_slot_a_u3b0_prompt_row_probe
                   tools/replay/slot_a_u3b0_prompt_row_probe.c)
    target_link_libraries(poolrad_slot_a_u3b0_prompt_row_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_second_cycle_zero_row_tests
                   tests/recovered/test_slot_a_second_cycle_zero_row.c)
    target_link_libraries(poolrad_slot_a_second_cycle_zero_row_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_second_cycle_zero_row_tests
             COMMAND poolrad_slot_a_second_cycle_zero_row_tests)
    add_executable(poolrad_resident_0709_rect_fill_00b7_tests
                   tests/recovered/test_resident_0709_rect_fill_00b7.c)
    target_link_libraries(poolrad_resident_0709_rect_fill_00b7_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_resident_0709_rect_fill_00b7_tests
             COMMAND poolrad_resident_0709_rect_fill_00b7_tests)
    add_executable(poolrad_resident_0709_rect_fill_probe
                   tools/replay/resident_0709_rect_fill_probe.c)
    target_link_libraries(poolrad_resident_0709_rect_fill_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_third_printer_cells_tests
                   tests/replay/test_slot_a_third_printer_cells.c)
    target_link_libraries(poolrad_slot_a_third_printer_cells_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_third_printer_cells_tests
             COMMAND poolrad_slot_a_third_printer_cells_tests)
    add_executable(poolrad_slot_a_row5_col38_printer_tests
                   tests/replay/test_slot_a_row5_col38_printer.c)
    target_link_libraries(poolrad_slot_a_row5_col38_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row5_col38_printer_tests
             COMMAND poolrad_slot_a_row5_col38_printer_tests)
    add_executable(poolrad_slot_a_six_cell_printer_tests
                   tests/replay/test_slot_a_six_cell_printer.c)
    target_link_libraries(poolrad_slot_a_six_cell_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_six_cell_printer_tests
             COMMAND poolrad_slot_a_six_cell_printer_tests)
    add_executable(poolrad_slot_a_row5_one_cell_printer_tests
                   tests/replay/test_slot_a_row5_one_cell_printer.c)
    target_link_libraries(poolrad_slot_a_row5_one_cell_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row5_one_cell_printer_tests
             COMMAND poolrad_slot_a_row5_one_cell_printer_tests)
    add_executable(poolrad_slot_a_row6_eight_cell_printer_tests
                   tests/replay/test_slot_a_row6_eight_cell_printer.c)
    target_link_libraries(poolrad_slot_a_row6_eight_cell_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row6_eight_cell_printer_tests
             COMMAND poolrad_slot_a_row6_eight_cell_printer_tests)
    add_executable(poolrad_slot_a_row6_col34_printer_tests
                   tests/replay/test_slot_a_row6_col34_printer.c)
    target_link_libraries(poolrad_slot_a_row6_col34_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row6_col34_printer_tests
             COMMAND poolrad_slot_a_row6_col34_printer_tests)
    add_executable(poolrad_slot_a_row6_col38_printer_tests
                   tests/replay/test_slot_a_row6_col38_printer.c)
    target_link_libraries(poolrad_slot_a_row6_col38_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row6_col38_printer_tests
             COMMAND poolrad_slot_a_row6_col38_printer_tests)
    add_executable(poolrad_slot_a_row7_twelve_cell_printer_tests
                   tests/replay/test_slot_a_row7_twelve_cell_printer.c)
    target_link_libraries(poolrad_slot_a_row7_twelve_cell_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row7_twelve_cell_printer_tests
             COMMAND poolrad_slot_a_row7_twelve_cell_printer_tests)
    add_executable(poolrad_slot_a_printer_page_probe
                   tools/replay/slot_a_printer_page_probe.c)
    target_link_libraries(poolrad_slot_a_printer_page_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_row7_col34_printer_tests
                   tests/replay/test_slot_a_row7_col34_printer.c)
    target_link_libraries(poolrad_slot_a_row7_col34_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row7_col34_printer_tests
             COMMAND poolrad_slot_a_row7_col34_printer_tests)
    add_executable(poolrad_slot_a_row2_title_page_tests
                   tests/replay/test_slot_a_row2_title_page.c)
    target_link_libraries(poolrad_slot_a_row2_title_page_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row2_title_page_tests
             COMMAND poolrad_slot_a_row2_title_page_tests)
    add_executable(poolrad_slot_a_row2_title_page_probe
                   tools/replay/slot_a_printer_page_probe.c)
    target_compile_definitions(poolrad_slot_a_row2_title_page_probe PRIVATE
                               PR_PAGE_BASE=0 PR_PAGE_BYTES=8192)
    target_link_libraries(poolrad_slot_a_row2_title_page_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_row7_col37_two_cell_printer_tests
                   tests/replay/test_slot_a_row7_col37_two_cell_printer.c)
    target_link_libraries(poolrad_slot_a_row7_col37_two_cell_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row7_col37_two_cell_printer_tests
             COMMAND poolrad_slot_a_row7_col37_two_cell_printer_tests)
    add_executable(poolrad_slot_a_row8_eight_cell_printer_tests
                   tests/replay/test_slot_a_row8_eight_cell_printer.c)
    target_link_libraries(poolrad_slot_a_row8_eight_cell_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row8_eight_cell_printer_tests
             COMMAND poolrad_slot_a_row8_eight_cell_printer_tests)
    add_executable(poolrad_slot_a_row8_col34_printer_tests
                   tests/replay/test_slot_a_row8_col34_printer.c)
    target_link_libraries(poolrad_slot_a_row8_col34_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row8_col34_printer_tests
             COMMAND poolrad_slot_a_row8_col34_printer_tests)
    add_executable(poolrad_slot_a_row8_col38_printer_tests
                   tests/replay/test_slot_a_row8_col38_printer.c)
    target_link_libraries(poolrad_slot_a_row8_col38_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row8_col38_printer_tests
             COMMAND poolrad_slot_a_row8_col38_printer_tests)
    add_executable(poolrad_slot_a_row2_second_title_page_tests
                   tests/replay/test_slot_a_row2_second_title_page.c)
    target_link_libraries(poolrad_slot_a_row2_second_title_page_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row2_second_title_page_tests
             COMMAND poolrad_slot_a_row2_second_title_page_tests)
    add_executable(poolrad_slot_a_glyph_plane_byte_tests
                   tests/recovered/test_slot_a_glyph_plane_byte.c)
    target_link_libraries(poolrad_slot_a_glyph_plane_byte_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_glyph_plane_byte_tests
             COMMAND poolrad_slot_a_glyph_plane_byte_tests)
    add_executable(poolrad_u19_row14_cpu_sources_tests
                   tests/recovered/test_u19_row14_cpu_sources.c)
    target_link_libraries(poolrad_u19_row14_cpu_sources_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_u19_row14_cpu_sources_tests
             COMMAND poolrad_u19_row14_cpu_sources_tests)
    add_executable(poolrad_u19_row14_expected_rgb_tests
                   tests/replay/test_u19_row14_expected_rgb.c
                   src/replay/u19_row14_expected_rgb.c)
    target_include_directories(poolrad_u19_row14_expected_rgb_tests PRIVATE
                               ${CMAKE_CURRENT_SOURCE_DIR}/include)
    add_test(NAME poolrad_u19_row14_expected_rgb_tests
             COMMAND poolrad_u19_row14_expected_rgb_tests)
    add_executable(poolrad_slot_a_glyph_plane_probe
                   tools/replay/slot_a_glyph_plane_probe.c)
    target_link_libraries(poolrad_slot_a_glyph_plane_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_caller_to_entry1_tests
                   tests/replay/test_slot_a_caller_to_entry1.c
                   src/replay/slot_a_caller_to_entry1.c)
    target_include_directories(poolrad_slot_a_caller_to_entry1_tests PRIVATE
                               ${CMAKE_CURRENT_SOURCE_DIR}/include)
    add_test(NAME poolrad_slot_a_caller_to_entry1_tests
             COMMAND poolrad_slot_a_caller_to_entry1_tests)
    add_executable(poolrad_slot_a_row9_seven_cell_printer_tests
                   tests/replay/test_slot_a_row9_seven_cell_printer.c)
    target_link_libraries(poolrad_slot_a_row9_seven_cell_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row9_seven_cell_printer_tests
             COMMAND poolrad_slot_a_row9_seven_cell_printer_tests)
    add_executable(poolrad_slot_a_row9_col34_printer_tests
                   tests/replay/test_slot_a_row9_col34_printer.c)
    target_link_libraries(poolrad_slot_a_row9_col34_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row9_col34_printer_tests
             COMMAND poolrad_slot_a_row9_col34_printer_tests)
    add_executable(poolrad_slot_a_row9_col38_printer_tests
                   tests/replay/test_slot_a_row9_col38_printer.c)
    target_link_libraries(poolrad_slot_a_row9_col38_printer_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row9_col38_printer_tests
             COMMAND poolrad_slot_a_row9_col38_printer_tests)
    add_executable(poolrad_slot_a_row9_three_call_composition_tests
                   tests/replay/test_slot_a_row9_three_call_composition.c)
    target_link_libraries(poolrad_slot_a_row9_three_call_composition_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_row9_three_call_composition_tests
             COMMAND poolrad_slot_a_row9_three_call_composition_tests)
    add_executable(poolrad_slot_a_after_row9_full_page_tests
                   tests/replay/test_slot_a_after_row9_full_page.c)
    target_link_libraries(poolrad_slot_a_after_row9_full_page_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_after_row9_full_page_tests
             COMMAND poolrad_slot_a_after_row9_full_page_tests)
    add_executable(poolrad_slot_a_full_ega_printer_page_probe
                   tools/replay/slot_a_printer_page_probe.c)
    target_compile_definitions(poolrad_slot_a_full_ega_printer_page_probe
                               PRIVATE PR_PAGE_BASE=0 PR_PAGE_BYTES=8000)
    target_link_libraries(poolrad_slot_a_full_ega_printer_page_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_second_cycle_compose_probe
                   tools/replay/slot_a_second_cycle_compose_probe.c)
    target_link_libraries(poolrad_slot_a_second_cycle_compose_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_two_cycle_reset_compose_probe
                   tools/replay/slot_a_two_cycle_reset_compose_probe.c)
    target_link_libraries(poolrad_slot_a_two_cycle_reset_compose_probe PRIVATE
                          poolrad_recovered)
    add_executable(poolrad_slot_a_res464_second_flush_tests
                   tests/replay/test_slot_a_res464_second_flush.c)
    target_link_libraries(poolrad_slot_a_res464_second_flush_tests PRIVATE
                          poolrad_recovered)
    add_test(NAME poolrad_slot_a_res464_second_flush_tests
             COMMAND poolrad_slot_a_res464_second_flush_tests)
endif()

include(cmake/U6F01B8EntryAbi.cmake)
include(cmake/Platform.cmake)

if(BUILD_TESTING)
    add_executable(poolrad_u6c_record_release_0000_cpu_tests tests/recovered/test_overlay_u6c_record_release_0000_cpu.c)
    target_link_libraries(poolrad_u6c_record_release_0000_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u6c_record_release_0000_cpu_tests COMMAND poolrad_u6c_record_release_0000_cpu_tests)
    add_executable(poolrad_u6c_record_unlink_3291_cpu_tests tests/recovered/test_overlay_u6c_record_unlink_3291_cpu.c)
    target_link_libraries(poolrad_u6c_record_unlink_3291_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u6c_record_unlink_3291_cpu_tests COMMAND poolrad_u6c_record_unlink_3291_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u1c_text_2e7d_cpu_tests tests/recovered/test_overlay_u1c_text_2e7d_cpu.c)
    target_link_libraries(poolrad_u1c_text_2e7d_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u1c_text_2e7d_cpu_tests COMMAND poolrad_u1c_text_2e7d_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u77_party_0901_cpu_tests tests/recovered/test_overlay_u77_party_0901_cpu.c)
    target_link_libraries(poolrad_u77_party_0901_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u77_party_0901_cpu_tests COMMAND poolrad_u77_party_0901_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u3b0_entry_0969_cpu_tests tests/recovered/test_overlay_u3b0_entry_0969_cpu.c)
    target_link_libraries(poolrad_u3b0_entry_0969_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_entry_0969_cpu_tests COMMAND poolrad_u3b0_entry_0969_cpu_tests)
    add_executable(poolrad_u3b0_entry_0a08_cpu_tests tests/recovered/test_overlay_u3b0_entry_0a08_cpu.c)
    target_link_libraries(poolrad_u3b0_entry_0a08_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_entry_0a08_cpu_tests COMMAND poolrad_u3b0_entry_0a08_cpu_tests)
    add_executable(poolrad_u3b0_entry_07a4_cpu_tests tests/recovered/test_overlay_u3b0_entry_07a4_cpu.c)
    target_link_libraries(poolrad_u3b0_entry_07a4_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_entry_07a4_cpu_tests COMMAND poolrad_u3b0_entry_07a4_cpu_tests)
    add_executable(poolrad_u7d_entry_05f0_cpu_tests tests/recovered/test_overlay_u7d_entry_05f0_cpu.c)
    target_link_libraries(poolrad_u7d_entry_05f0_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u7d_entry_05f0_cpu_tests COMMAND poolrad_u7d_entry_05f0_cpu_tests)
    add_executable(poolrad_u3b0_entry_0c33_cpu_tests tests/recovered/test_overlay_u3b0_entry_0c33_cpu.c)
    target_link_libraries(poolrad_u3b0_entry_0c33_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_entry_0c33_cpu_tests COMMAND poolrad_u3b0_entry_0c33_cpu_tests)
    add_executable(poolrad_u3b0_entry_01da_cpu_tests tests/recovered/test_overlay_u3b0_entry_01da_cpu.c)
    target_link_libraries(poolrad_u3b0_entry_01da_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_entry_01da_cpu_tests COMMAND poolrad_u3b0_entry_01da_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u3b0_dispose_11f3_cpu_tests tests/recovered/test_overlay_u3b0_dispose_11f3_cpu.c)
    target_link_libraries(poolrad_u3b0_dispose_11f3_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_dispose_11f3_cpu_tests COMMAND poolrad_u3b0_dispose_11f3_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u1c_return_0a9f_cpu_tests tests/recovered/test_overlay_u1c_return_0a9f_cpu.c)
    target_link_libraries(poolrad_u1c_return_0a9f_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u1c_return_0a9f_cpu_tests COMMAND poolrad_u1c_return_0a9f_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u1c_clearmonsters_125d_cpu_tests tests/recovered/test_overlay_u1c_clearmonsters_125d_cpu.c)
    target_link_libraries(poolrad_u1c_clearmonsters_125d_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u1c_clearmonsters_125d_cpu_tests COMMAND poolrad_u1c_clearmonsters_125d_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(test_overlay_u7d_update_047a_cpu tests/recovered/test_overlay_u7d_update_047a_cpu.c)
    target_link_libraries(test_overlay_u7d_update_047a_cpu PRIVATE poolrad_recovered)
    add_test(NAME overlay_u7d_update_047a_cpu COMMAND test_overlay_u7d_update_047a_cpu)
endif()

if(BUILD_TESTING)
    add_executable(test_overlay_u38_clear_cycle_2e08_cpu tests/recovered/test_overlay_u38_clear_cycle_2e08_cpu.c)
    target_link_libraries(test_overlay_u38_clear_cycle_2e08_cpu PRIVATE poolrad_recovered)
    add_test(NAME overlay_u38_clear_cycle_2e08_cpu COMMAND test_overlay_u38_clear_cycle_2e08_cpu)
endif()

if(BUILD_TESTING)
    add_executable(test_u38_target_selector_cpu tests/recovered/test_u38_target_selector_cpu.c)
    target_link_libraries(test_u38_target_selector_cpu PRIVATE poolrad_recovered)
    add_test(NAME u38_target_selector_cpu COMMAND test_u38_target_selector_cpu)
endif()

if(BUILD_TESTING)
    add_executable(test_u38_effect_clear_264b_cpu tests/recovered/test_u38_effect_clear_264b_cpu.c)
    target_link_libraries(test_u38_effect_clear_264b_cpu PRIVATE poolrad_recovered)
    add_test(NAME u38_effect_clear_264b_cpu COMMAND test_u38_effect_clear_264b_cpu)
endif()

if(BUILD_TESTING)
    add_executable(test_u38_target_index_gate_2a87_cpu tests/recovered/test_u38_target_index_gate_2a87_cpu.c)
    target_link_libraries(test_u38_target_index_gate_2a87_cpu PRIVATE poolrad_recovered)
    add_test(NAME u38_target_index_gate_2a87_cpu COMMAND test_u38_target_index_gate_2a87_cpu)
endif()

if(BUILD_TESTING)
    add_executable(test_u38_target_reset_2b7d_cpu tests/recovered/test_u38_target_reset_2b7d_cpu.c)
    target_link_libraries(test_u38_target_reset_2b7d_cpu PRIVATE poolrad_recovered)
    add_test(NAME u38_target_reset_2b7d_cpu COMMAND test_u38_target_reset_2b7d_cpu)
endif()

if(BUILD_TESTING)
    add_executable(test_u38_effect_scale_clear_2d88_cpu tests/recovered/test_u38_effect_scale_clear_2d88_cpu.c)
    target_link_libraries(test_u38_effect_scale_clear_2d88_cpu PRIVATE poolrad_recovered)
    add_test(NAME u38_effect_scale_clear_2d88_cpu COMMAND test_u38_effect_scale_clear_2d88_cpu)
endif()

if(BUILD_TESTING)
  add_executable(test_u38_target_gate_2ae6_cpu tests/recovered/test_u38_target_gate_2ae6_cpu.c)
  target_link_libraries(test_u38_target_gate_2ae6_cpu PRIVATE poolrad_recovered)
  add_test(NAME u38_target_gate_2ae6_cpu COMMAND test_u38_target_gate_2ae6_cpu)
endif()

if(BUILD_TESTING)
    add_executable(test_u38_link_roll_2b20_cpu tests/recovered/test_u38_link_roll_2b20_cpu.c)
    target_link_libraries(test_u38_link_roll_2b20_cpu PRIVATE poolrad_recovered)
    add_test(NAME u38_link_roll_2b20_cpu COMMAND test_u38_link_roll_2b20_cpu)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u38_message_3134_cpu_tests
                   tests/recovered/test_overlay_u38_message_3134_cpu.c)
    target_link_libraries(poolrad_u38_message_3134_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u38_message_3134_cpu_tests
             COMMAND poolrad_u38_message_3134_cpu_tests)
    add_executable(poolrad_u23_append_0239_cpu_tests
                   tests/recovered/test_overlay_u23_append_0239_cpu.c)
    target_link_libraries(poolrad_u23_append_0239_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u23_append_0239_cpu_tests
             COMMAND poolrad_u23_append_0239_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u3b0_row_clear_06fb_cpu_tests
                   tests/recovered/test_u3b0_row_clear_06fb_cpu.c)
    target_link_libraries(poolrad_u3b0_row_clear_06fb_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u3b0_row_clear_06fb_cpu_tests
             COMMAND poolrad_u3b0_row_clear_06fb_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u1c_clear_box_2b14_cpu_tests
                   tests/recovered/test_u1c_clear_box_2b14_cpu.c)
    target_link_libraries(poolrad_u1c_clear_box_2b14_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u1c_clear_box_2b14_cpu_tests
             COMMAND poolrad_u1c_clear_box_2b14_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u1c_delay_271f_cpu_tests
                   tests/recovered/test_u1c_delay_271f_cpu.c)
    target_link_libraries(poolrad_u1c_delay_271f_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u1c_delay_271f_cpu_tests
             COMMAND poolrad_u1c_delay_271f_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_u68_roll_gate_0294_cpu_tests
                   tests/recovered/test_u68_roll_gate_0294_cpu.c)
    target_include_directories(poolrad_u68_roll_gate_0294_cpu_tests PRIVATE tests/recovered)
    target_link_libraries(poolrad_u68_roll_gate_0294_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_u68_roll_gate_0294_cpu_tests
             COMMAND poolrad_u68_roll_gate_0294_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_pr_vm_tests
                   tests/vm/test_pr_vm.c)
    target_link_libraries(poolrad_pr_vm_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_pr_vm_tests
             COMMAND poolrad_pr_vm_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_res0464_flush_1b52_cpu_tests
                   tests/recovered/test_resident_0464_flush_1b52_cpu.c)
    target_link_libraries(poolrad_res0464_flush_1b52_cpu_tests PRIVATE poolrad_recovered)
    add_test(NAME poolrad_res0464_flush_1b52_cpu_tests
             COMMAND poolrad_res0464_flush_1b52_cpu_tests)
endif()

if(BUILD_TESTING)
    add_executable(poolrad_test_readable_dos_helpers tests/readable/test_dos_helpers.c)
    target_include_directories(poolrad_test_readable_dos_helpers PRIVATE include src/recovered)
    add_test(NAME readable_dos_helpers COMMAND poolrad_test_readable_dos_helpers)
endif()

# ---------------------------------------------------------------------------
# C tests always run with assert() live (par-d2, 2026-10-23). A Release build
# defines NDEBUG, which compiled away the assert() of 211 test files and let the
# suite pass blind. Every executable built from tests/ gets -UNDEBUG (later on
# the command line than -DNDEBUG, so it wins), and the canary below refuses to
# build if NDEBUG still reaches a test target.
if(BUILD_TESTING)
    add_executable(poolrad_assert_canary_tests tests/recovered/test_assert_canary.c)
    add_test(NAME poolrad_assert_canary_tests COMMAND poolrad_assert_canary_tests)
endif()
get_property(_poolrad_all_targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
foreach(_poolrad_target IN LISTS _poolrad_all_targets)
    get_target_property(_poolrad_type ${_poolrad_target} TYPE)
    if(_poolrad_type STREQUAL "EXECUTABLE")
        get_target_property(_poolrad_sources ${_poolrad_target} SOURCES)
        foreach(_poolrad_source IN LISTS _poolrad_sources)
            if(_poolrad_source MATCHES "(^|/)tests/")
                target_compile_options(${_poolrad_target} PRIVATE -UNDEBUG)
                break()
            endif()
        endforeach()
    endif()
endforeach()
