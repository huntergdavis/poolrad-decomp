#include "../common/runtime.h"



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    OP_LOAD_FILES = 33,
    ACTION_KEY_BASE = 32767,
    ACTION_REFRESH_VIEW = 44177,
    ACTION_CLONE_ON = 1,
    ACTION_CLONE_OFF = 2,
    ACTION_SOUND = 14852,
    ACTION_STEP_PARTY = 16415,
    ACTION_REFRESH_WALL = 16409,
    SOUND_SELECT_A = 8,
    SOUND_SELECT_B = 10,
    PROGRAM_MAIN_MENU = 0,
    PROGRAM_FINAL_SCENE = 8,
    PROGRAM_CAMP_AND_EXIT = 9,
    MAP_SPECIAL_MODE_2 = 25,
    MAP_SPECIAL_MODE_3 = 26,
    MAP_SPECIAL_MODE_4 = 27,
    MODE_NORMAL = 1,
    GAME_MODE_MAP = 3,
    GAME_MODE_AREA = 4,
    SENTINEL_NONE = 255,
    SENTINEL_CLEAR = 127,
    DEFAULT_MONSTER_SLOT = 8,
    DEFAULT_TINT_A = 65,
    DEFAULT_TINT_B = 9,
    SCRIPT_ENTRY_COUNT = 5,
    AREA_INIT_CLEAR_COUNT = 32,
    VARS_INIT_CLEAR_COUNT = 10
};

/* Sound driver selector words owned outside the encounters area. */
  /* meaning not known yet */
  /* meaning not known yet */
  /* meaning not known yet */

/* Build the archive filename "ECL<resource_file>.DAX" (or prefix/suffix equivalent). */
static void build_ecl_archive_name(const struct game_state *game, char *out, size_t out_size)
{
    snprintf(out, out_size, "%s%u%s",
             game_text(TEXT_ECL_ARCHIVE_PREFIX), (unsigned)game->resource_file, game_text(TEXT_ECL_ARCHIVE_EXTENSION));
}

/* Switch to a new ECL script block file, prompting for transition and loading its payload. */
void ecl_load_new_script_block(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    char archive[256];

    load_tagged_ecl_operands(vm, 1);
    game->encounter.area.map_number = vm->game->map.id;
    vm->game->map.id = (uint8_t)read_tagged_ecl_operand_value(vm, 1);

    build_ecl_archive_name(game, archive, sizeof archive);
    prompt_area_transition(game, archive);
    load_ecl_block_payload_into_script_buffer(vm, vm->game->map.id);
    initialize_ecl_script_state(vm);

    game->encounter.exit_requested = 1;
    vm->reload_script = 1;
    vm->files_loaded = 0;
}

/* Run the exploration view redraw when all three load-stage flags are set. */
static void refresh_after_load_if_ready(struct ecl_vm *vm)
{
    if (!vm->wall_loaded || !vm->pic_cache_dirty || !vm->pic_pending_clear)
        return;

    redraw_screen_for_game_mode();
    draw_party_status_list(vm->game->party.active);
    vm->wall_loaded = 0;
}

/* Load wall sets for the three operand slots when the command is LOAD PIECES. */
static void load_wall_pieces(struct ecl_vm *vm, const uint8_t slots[3])
{
    struct area_variables *area = &vm->game->encounter.area;
    vm->pic_cache_dirty = 1;

    if (slots[2] == SENTINEL_CLEAR) {
        load_wall_set(0, 1);
        return;
    }

    if (area->unknown_b[0] != 0 && area->unknown_b[1] != 0) {
        load_wall_set(slots[2], 1);
        load_wall_set(slots[0], 3);
        return;
    }

    for (uint8_t i = 0; i < 3; ++i) {
        if (slots[i] == SENTINEL_NONE) {
            loaded_wall_pairs[i + 1][0] = 0xFFFFu;
            loaded_wall_pairs[i + 1][1] = 0xFFFFu;
        } else {
            load_wall_set(slots[i], (uint8_t)(i + 1));
        }
    }
}

/* Handle LOAD FILES and LOAD PIECES commands to load map geometry, wall sets, and tile pictures. */
void ecl_load_files_or_pieces(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;
    uint8_t slots[3];

    load_tagged_ecl_operands(vm, 3);
    vm->files_loaded = 1;
    for (uint8_t i = 0; i < 3; ++i)
        slots[i] = (uint8_t)read_tagged_ecl_operand_value(vm, (uint8_t)(i + 1));

    if (encounter->command != OP_LOAD_FILES) {
        load_wall_pieces(vm, slots);
        refresh_after_load_if_ready(vm);
        return;
    }

    vm->pic_pending_clear = 1;
    if (slots[2] != SENTINEL_NONE && slots[2] != SENTINEL_CLEAR &&
        encounter->area.picture_mode != 0) {
        encounter->area.unknown_a[197] = slots[2];
        load_3d_map_geometry(vm->game, slots[2]);
        encounter->variables.unknown_b[7] = 0;
    }

    if (slots[0] != SENTINEL_NONE && encounter->area.picture_mode == 0)
        load_tile_set_block(game_text(TEXT_ECL_TILE_BACKGROUND), 0);

    refresh_after_load_if_ready(vm);
}

/* Refresh the exploration view when any of the five dirty flags is active. */
static void refresh_exploration_if_dirty(struct ecl_vm *vm)
{
    struct party *party = &vm->game->party;
    party->cell = map_special(&vm->game->map, (uint8_t)party->x, (uint8_t)party->y);

    if (!vm->files_loaded)
        return;
    if (!vm->picture_request_active && !vm->sprite_dirty &&
        !vm->dirty_tint && !vm->dirty_position && !vm->dirty_portrait)
        return;

    refresh_selected_exploration_view();
    display_status_line();
    vm->picture_request_active = 0;
    vm->sprite_dirty = 0;
    vm->dirty_tint = 0;
    vm->dirty_position = 0;
    vm->dirty_portrait = 0;
}

/* Dispatch engine actions selected by the encoded command address operand. */
void dispatch_ecl_address_selected_actions(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 1);
    uint16_t raw = ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);
    uint16_t key = (uint16_t)(raw - ACTION_KEY_BASE);

    if (key == ACTION_REFRESH_VIEW) {
        refresh_exploration_if_dirty(vm);
    } else if (key == ACTION_CLONE_ON) {
        prepare_party_flags_and_clone(vm->game, 1);
    } else if (key == ACTION_CLONE_OFF) {
        prepare_party_flags_and_clone(vm->game, 0);
    } else if (key == ACTION_SOUND) {
        if (vm->special_word_a == SOUND_SELECT_A)
            dispatch_sound_command(step_sound_command);
        else if (vm->special_word_a == SOUND_SELECT_B)
            dispatch_sound_command(sound_command_b);
    } else if (key == ACTION_STEP_PARTY) {
        step_party_and_refresh_geo_cache(vm->game);
    } else if (key == ACTION_REFRESH_WALL && vm->game->unknown_a == MODE_NORMAL) {
        struct party *party = &vm->game->party;
        party->facing_wall = map_wall_nibble((uint8_t)party->x, (uint8_t)party->y, party->facing);
    }
}

/* Execute the program-selection command (main menu, final scene, or reload/exit). */
void ecl_dispatch_program_selection(struct ecl_vm *vm)
{
    if (vm->refresh_pending) {
        vm->game->party.active = vm->saved_refresh_char;
        vm->refresh_pending = 0;
    }

    load_tagged_ecl_operands(vm, 1);
    uint8_t selection = (uint8_t)read_tagged_ecl_operand_value(vm, 1);

    if (selection == PROGRAM_MAIN_MENU) {
        dispatch_main_party_menu(vm->game);
        redraw_screen_for_game_mode();
    } else if (selection == PROGRAM_FINAL_SCENE) {
        run_final_scene_sequence();
    } else if (selection == PROGRAM_CAMP_AND_EXIT) {
        uint16_t saved_pc = vm->game->encounter.next_instruction;
        run_camp_script(vm->game);
        vm->game->encounter.next_instruction = saved_pc;
        ecl_exit(vm);
    }
}

/* Handle PRINT RETURN: advance the PC, move the text cursor to column 1 of the next row. */
static void vm_print_return(struct ecl_vm *vm)
{
    vm->game->encounter.next_instruction++;
    vm->text_cursor_x = 1;
    vm->text_cursor_y++;
    vm->glyph_box_active = 0;
}

/* Dispatch the current latched ECL command byte to its handler. */
void dispatch_current_ecl_opcode(struct ecl_vm *vm)
{
    switch (vm->game->encounter.command) {
    case 0x00: ecl_exit(vm); break;
    case 0x01: ecl_goto(vm); break;
    case 0x02: ecl_gosub(vm); break;
    case 0x03: ecl_compare(vm); break;
    case 0x04: case 0x05: case 0x06: case 0x07:
        ecl_arithmetic_ops(vm); break;
    case 0x08: ecl_random(vm); break;
    case 0x09: ecl_save_value(vm); break;
    case 0x0A: ecl_select_active_party_record_by_index(vm); break;
    case 0x0B: ecl_load_monsters_and_append_party_records(vm); break;
    case 0x0C: ecl_clamp_and_dispatch_monster_setup(vm); break;
    case 0x0D: decrement_ecl_approach_counter_and_update_display(vm); break;
    case 0x0E: ecl_handle_picture_request_or_clear(vm); break;
    case 0x0F: ecl_prompt_for_number_and_store(vm); break;
    case 0x10: read_ecl_string_input_and_store_destination(vm); break;
    case 0x11: case 0x12:
        ecl_print_operand_with_optional_window_clear(vm); break;
    case 0x13: ecl_return(vm); break;
    case 0x14: ecl_compare_and(vm); break;
    case 0x15: ecl_run_vertical_menu_and_store_result(vm); break;
    case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
        ecl_conditional_skip(vm); break;
    case 0x1C: ecl_clear_monster_list_and_reset_state(vm); break;
    case 0x1D: ecl_store_party_strength_score(vm); break;
    case 0x1E: ecl_query_party_statistics_or_sidecar(vm); break;
    /* Opcode 0x1F and values above 0x3D have no dispatch case in the original. */
    case 0x20: ecl_load_new_script_block(vm); break;
    case 0x21: case 0x37:
        ecl_load_files_or_pieces(vm); break;
    case 0x22: ecl_store_party_byte_2f_match_results(vm); break;
    case 0x23: ecl_store_surprise_roll_result(vm); break;
    case 0x24: ecl_enter_combat(vm); break;
    case 0x25: case 0x26:
        ecl_indexed_goto_or_gosub(vm); break;
    case 0x27: ecl_populate_treasure_totals_and_items(vm); break;
    case 0x28: ecl_apply_coin_and_item_loss(vm); break;
    case 0x29: ecl_run_encounter_choice_loop(vm); break;
    case 0x2A: ecl_get_table_value(vm); break;
    case 0x2B: ecl_run_horizontal_menu_and_store_choice(vm); break;
    case 0x2C: ecl_store_parlay_option_value(vm); break;
    case 0x2D: dispatch_ecl_address_selected_actions(vm); break;
    case 0x2E: ecl_damage(vm); break;
    case 0x2F: case 0x30:
        ecl_bitwise_and_or(vm); break;
    case 0x31: handle_ecl_sprite_off_request(vm); break;
    case 0x32: find_ecl_item_in_party_and_set_compare_flags(vm); break;
    case 0x33: vm_print_return(vm); break;
    case 0x34: read_ecl_slot_and_dispatch_clock_advance(vm); break;
    case 0x35: ecl_store_value_at_base_plus_offset(vm); break;
    case 0x36: ecl_set_active_record_bytes_84_and_10e(vm); break;
    case 0x38: ecl_dispatch_program_selection(vm); break;
    case 0x39: run_ecl_who_party_selection(vm); break;
    case 0x3A: advance_ecl_pc_and_request_delay(vm); break;
    case 0x3B: ecl_store_party_record_byte_search_result(vm); break;
    case 0x3C: draw_ecl_addressed_glyph_run(vm); break;
    case 0x3D: clear_ecl_text_box_and_mark_cleared(vm); break;
    default:
        break;
    }
}

/* Run the ECL interpreter fetch-dispatch loop starting at entry_pc until stopped. */
void run_ecl_interpreter_loop(struct ecl_vm *vm, uint16_t entry_pc)
{
    struct encounter *encounter = &vm->game->encounter;
    encounter->next_instruction = entry_pc;
    encounter->exit_requested = 0;

    while (!encounter->exit_requested && !encounter->interrupted) {
        encounter->previous_command = encounter->command;
        encounter->command = ecl_script_byte_at(encounter, encounter->next_instruction);
        dispatch_current_ecl_opcode(vm);
    }

    encounter->exit_requested = 0;
}

/* Update the exploration and game modes based on the newly loaded map ID. */
static void update_mode_from_map_id(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    struct area_variables *area = &game->encounter.area;
    if (area->picture_mode != 0)
        return;

    if (vm->game->map.id == MAP_SPECIAL_MODE_2) {
        vm->game->unknown_a = 2;
        game->mode = GAME_MODE_MAP;
    } else if (vm->game->map.id == MAP_SPECIAL_MODE_3) {
        vm->game->unknown_a = 3;
        game->mode = GAME_MODE_MAP;
        if (area->unknown_h[147] == 254 && area->unknown_h[130] == 0)
            render_position_table_animation(1);
    } else if (vm->game->map.id == MAP_SPECIAL_MODE_4) {
        vm->game->unknown_a = 4;
        game->mode = GAME_MODE_MAP;
    }
}

/* Repeatedly run the encounter initial, run, and after-run script entries until no reload is pending. */
void run_ecl_entry_cycle_until_repeat_flag_clears(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    struct encounter *encounter = &game->encounter;

    do {
        game->party.cell =
            map_special(&vm->game->map, (uint8_t)game->party.x, (uint8_t)game->party.y);
        encounter->variables.unknown_d[1] = 0;
        struct character *saved_active = game->party.active;

        vm->prev_exploration_mode = vm->game->unknown_a;
        vm->game->unknown_a = MODE_NORMAL;

        run_ecl_interpreter_loop(vm, encounter->entries.initial);
        game->mode = GAME_MODE_AREA;
        update_mode_from_map_id(vm);

        if (vm->prev_exploration_mode > MODE_NORMAL && vm->game->unknown_a == MODE_NORMAL) {
            draw_frame_with_caption(
                3, 3, 13, 13, 0, 10, game_text(TEXT_ECL_ENTRY_BOX_CAPTION));
        }

        bool need_refresh = (vm->prev_exploration_mode > MODE_NORMAL && vm->files_loaded) ||
                            (vm->game->unknown_a == MODE_NORMAL && vm->files_loaded) ||
                            (vm->prev_exploration_mode == MODE_NORMAL &&
                             vm->game->unknown_a == MODE_NORMAL);
        if (need_refresh)
            refresh_selected_exploration_view();

        vm->reload_script = 0;
        run_ecl_interpreter_loop(vm, encounter->entries.run);
        if (!vm->reload_script) {
            run_ecl_interpreter_loop(vm, encounter->entries.search);
            game->party.active = saved_active;
            draw_party_status_list(game->party.active);
        }
    } while (vm->reload_script);
}

/* Initialize ECL runtime state, read the five entry jump targets, and optionally clear script tables. */
void initialize_ecl_script_state(struct ecl_vm *vm)
{
    struct encounter *encounter = &vm->game->encounter;

    vm->picture_request_active = 0;
    vm->exit_box_redraw_pending = 0;
    vm->refresh_char_zero = 0;
    vm->refresh_party_zero = 0;
    vm->wall_tint_a = DEFAULT_TINT_A;
    vm->wall_tint_b = DEFAULT_TINT_B;
    vm->dirty_tint = 1;
    vm->approach_pic_a = 0;
    vm->approach_pic_b = 0;
    vm->monster_picture_slot = DEFAULT_MONSTER_SLOT;
    encounter->next_instruction = ECL_SCRIPT_BASE;
    vm->script_loaded = 0;
    encounter->calls = NULL;
    ecl_clear_comparisons(encounter);

    encounter->variables.picture_slot = SENTINEL_NONE;
    encounter->variables.unknown_c[0] = 0;
    encounter->variables.unknown_c[1] = 0;
    encounter->area.spellcasting_blocked = 0;

    uint16_t *entries[SCRIPT_ENTRY_COUNT] = {
        &encounter->entries.run,
        &encounter->entries.search,
        &encounter->entries.camp,
        &encounter->entries.after_camp,
        &encounter->entries.initial
    };
    for (int i = 0; i < SCRIPT_ENTRY_COUNT; ++i) {
        load_tagged_ecl_operands(vm, 1);
        *entries[i] = ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);
    }

    encounter->area.picture_mode = 1;
    if (!vm->preserve_vars_on_init) {
        for (int i = 0; i < AREA_INIT_CLEAR_COUNT; ++i)
            encounter->area.unknown_g[i] = 0;
        for (int i = 0; i < VARS_INIT_CLEAR_COUNT; ++i)
            encounter->variables.unknown_h[i] = 0;
    } else {
        vm->preserve_vars_on_init = 0;
    }
}

/* Load a numbered ECL archive block into the script buffer, retrying until a valid block is read. */
void load_ecl_block_payload_into_script_buffer(struct ecl_vm *vm, uint8_t block_id)
{
    struct encounter *encounter = &vm->game->encounter;
    uint8_t *data = NULL;
    uint16_t size = 0;
    char archive[256];

    memset(encounter->script, 0, sizeof encounter->script);
    disk_prompt_mode = 0;

    do {
        clear_status_row();
        print_text_at(0, 24, 15, game_text(TEXT_ECL_LOADING_BANNER));
        build_ecl_archive_name(vm->game, archive, sizeof archive);
        load_numbered_dax_block(archive, "", block_id, &size, &data);
    } while (size < 2);

    uint16_t payload_size = (uint16_t)(size - 2);
    if (payload_size > ECL_SCRIPT_SIZE)
        payload_size = ECL_SCRIPT_SIZE;
    memcpy(encounter->script, data + 2, payload_size);
    free(data);
    clear_status_row();
}
