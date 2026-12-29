#include "../common/runtime.h"



#include <string.h>

enum {
    SURPRISE_RESULT_ADDRESS = 28107,
    TEXT_WIN_LEFT = 1,
    TEXT_WIN_TOP = 17,
    TEXT_WIN_RIGHT = 38,
    TEXT_WIN_BOTTOM = 22,
    STATUS_ROW = 24,
    SCREEN_RIGHT = 39,
    TEXT_COLOR_GREEN = 10,
    TEXT_COLOR_WHITE = 15,
    MENU_ATTR_HIGHLIGHT = 13,
    MODE_NORMAL = 1,
    GAME_MODE_MAP = 3,
    GAME_MODE_AREA = 4,
    VARS_SHOP_FLAG_INDEX = 45,
    VARS_TEMPLE_FLAG_INDEX = 0,
    VARS_COMBAT_MASK_INDEX = 8
};

struct encounter_menu_state {
    uint16_t result_dest;
    uint8_t modes[5];
    char texts[4][ECL_STRING_CAPACITY + 1];
    uint8_t min_move;
    uint8_t max_move;
    uint8_t threshold_slow;
    uint8_t threshold_fast;
    uint8_t choice;
    bool repeat;
};

/* Decrement the remaining approach counter when nonzero, refresh the encounter picture, and advance PC. */
void decrement_ecl_approach_counter_and_update_display(struct ecl_vm *vm)
{
    struct encounter_variables *vars = &vm->game->encounter.variables;
    if (vars->approach_remaining > 0) {
        vars->approach_remaining--;
        load_ecl_picture_with_state_gates(
            vm, vm->pic_state, (uint8_t)vars->approach_remaining,
            vm->approach_pic_b, vm->approach_pic_a);
    }
    vm->game->encounter.next_instruction++;
}

/* Roll two d6 surprise checks against operand thresholds and store the result word. */
void ecl_store_surprise_roll_result(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 4);
    uint8_t slot1 = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    uint8_t slot2 = (uint8_t)read_tagged_ecl_operand_value(vm, 2);
    uint8_t slot3 = (uint8_t)read_tagged_ecl_operand_value(vm, 3);
    uint8_t slot4 = (uint8_t)read_tagged_ecl_operand_value(vm, 4);

    int8_t first_threshold = (int8_t)((uint8_t)(slot4 + 2u - slot1));
    int8_t second_threshold = (int8_t)((uint8_t)(slot2 + 2u - slot3));

    int16_t first_roll = (int16_t)roll_dice(1, 6, &poolrad_random_seed);
    int16_t second_roll = (int16_t)roll_dice(1, 6, &poolrad_random_seed);

    /* Second success takes precedence (2) even if both succeed (intermediate 3). */
    uint8_t result = 0;
    if (first_roll <= first_threshold)
        result = 1;
    if (second_roll <= second_threshold)
        result = 2;

    store_classified_ecl_value(vm, SURPRISE_RESULT_ADDRESS, result);
}

/* Enter combat, shop, temple, or post-combat treasure flow, then restore the exploration view. */
void ecl_enter_combat(struct ecl_vm *vm)
{
    struct game_state *game = vm->game;
    struct encounter_variables *vars = &game->encounter.variables;
    game->encounter.next_instruction++;

    if (!vm->monster_load_since_reset && !vm->force_combat_flag) {
        if (vars->unknown_g[VARS_SHOP_FLAG_INDEX] == 1) {
            vars->unknown_g[VARS_SHOP_FLAG_INDEX] = 0;
            run_shop_menu(game, vm->treasure_items, vm->treasure_totals);
        } else if (vars->unknown_e[VARS_TEMPLE_FLAG_INDEX] == 1) {
            vars->unknown_e[VARS_TEMPLE_FLAG_INDEX] = 0;
            run_temple_menu(game, vm->treasure_totals);
        } else {
            run_treasure_or_show_end_text(game, vm->treasure_totals, &vm->treasure_items);
        }
    } else {
        uint8_t distance = probe_clear_steps(vm->game, 
            (uint8_t)game->party.x, (uint8_t)game->party.y, game->party.facing);
        if (distance < vars->approach_remaining)
            vars->approach_remaining = distance;

        run_battle_turn_loop(vm->game);
        run_treasure_or_show_end_text(game, vm->treasure_totals, &vm->treasure_items);

        if (game->encounter.area.picture_mode == 0) {
            load_tile_set_block(game_text(TEXT_ECL_COMBAT_BACKGROUND), 0);
            load_picture_pair(game_text(TEXT_ECL_COMBAT_ICON), 9, 0);
            load_picture_pair(game_text(TEXT_ECL_COMBAT_ICON), 10, 1);
            load_picture_pair(game_text(TEXT_ECL_COMBAT_ICON), 11, 2);
        }

        vm->force_combat_flag = 0;
    }

    game->mode = (vm->game->unknown_a == MODE_NORMAL) ? GAME_MODE_AREA : GAME_MODE_MAP;
    vars->unknown_b[VARS_COMBAT_MASK_INDEX] &= 1u;
    vm->approach_pic_a = 0;
    vm->approach_pic_b = 0;
    vm->picture_request_active = 0;
    redraw_screen_for_game_mode();
}

/* Refresh the encounter distance picture after decrementing the remaining approach count. */
static void step_closer_and_refresh(struct ecl_vm *vm)
{
    struct encounter_variables *vars = &vm->game->encounter.variables;
    vars->approach_remaining--;
    load_ecl_picture_with_state_gates(
        vm, vm->pic_state, (uint8_t)vars->approach_remaining,
        vm->approach_pic_b, vm->approach_pic_a);
}

/* Show a short status message inside the encounter text window. */
static void show_encounter_message(const char *message)
{
    print_wrapped_text(TEXT_WIN_LEFT, TEXT_WIN_TOP, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM,
                                 TEXT_COLOR_GREEN, 1, message);
}

/* Load the 14 encounter choice operands and compute the starting approach distance. */
static void init_encounter_menu(struct ecl_vm *vm, struct encounter_menu_state *menu)
{
    struct game_state *game = vm->game;
    struct encounter_variables *vars = &game->encounter.variables;

    memset(menu, 0, sizeof *menu);
    vm->in_encounter_menu = 1;
    vm->message_area_cleared = 0;
    vm->glyph_delay_enabled = 1;
    bound_party_movement_rates(&game->party, &menu->min_move, &menu->max_move);

    load_tagged_ecl_operands(vm, 14);
    vm->approach_pic_a = (uint8_t)read_tagged_ecl_operand_value(vm, 1);
    vars->approach_limit = read_tagged_ecl_operand_value(vm, 2);
    vm->approach_pic_b = (uint8_t)read_tagged_ecl_operand_value(vm, 3);
    menu->result_dest = ecl_pack_word(vm->operand_low[4], vm->operand_high[4]);

    for (uint8_t i = 0; i < 5; ++i)
        menu->modes[i] = (uint8_t)read_tagged_ecl_operand_value(vm, (uint8_t)(5 + i));
    for (uint8_t i = 1; i <= 3; ++i) {
        strncpy(menu->texts[i], vm->strings[i], ECL_STRING_CAPACITY);
        menu->texts[i][ECL_STRING_CAPACITY] = '\0';
    }

    menu->threshold_slow = (uint8_t)read_tagged_ecl_operand_value(vm, 13);
    menu->threshold_fast = (uint8_t)read_tagged_ecl_operand_value(vm, 14);

    uint8_t distance = probe_clear_steps(vm->game, 
        (uint8_t)game->party.x, (uint8_t)game->party.y, game->party.facing);
    vars->approach_remaining = distance;
    if (vars->approach_limit < vars->approach_remaining)
        vars->approach_remaining = vars->approach_limit;

    load_ecl_picture_with_state_gates(
        vm, vm->pic_state, (uint8_t)vars->approach_remaining,
        vm->approach_pic_b, vm->approach_pic_a);
}

/* Choose the first non-empty description string starting from approach_remaining + 1. */
static void pick_encounter_text(const struct ecl_vm *vm, struct encounter_menu_state *menu)
{
    uint16_t remaining = vm->game->encounter.variables.approach_remaining;
    menu->texts[0][0] = '\0';
    if (remaining > 2)
        return;

    uint8_t start = (uint8_t)(remaining + 1);
    uint8_t index = start;
    for (;;) {
        strncpy(menu->texts[0], menu->texts[index], ECL_STRING_CAPACITY);
        menu->texts[0][ECL_STRING_CAPACITY] = '\0';
        index++;
        if (remaining == 0) {
            if (menu->texts[0][0] != '\0' || index > 3)
                break;
        } else {
            if (index > 3)
                index = 1;
            if (menu->texts[0][0] != '\0' || index == start)
                break;
        }
    }
}

/* Return whether the party can still advance closer to the encounter. */
static bool can_advance_closer(const struct ecl_vm *vm)
{
    const struct encounter *encounter = &vm->game->encounter;
    return encounter->variables.approach_remaining != 0 && encounter->area.picture_mode != 0;
}

/* Handle mode 0 encounter choices. */
static void handle_encounter_mode_0(struct ecl_vm *vm, const struct encounter_menu_state *menu)
{
    if (menu->choice != 2) {
        store_classified_ecl_value(vm, menu->result_dest, 1);
        return;
    }
    uint16_t code = (menu->max_move >= menu->threshold_slow) ? 2 : 1;
    store_classified_ecl_value(vm, menu->result_dest, code);
}

/* Handle mode 1 encounter choices. */
static void handle_encounter_mode_1(struct ecl_vm *vm, struct encounter_menu_state *menu)
{
    uint16_t remaining = vm->game->encounter.variables.approach_remaining;
    switch (menu->choice) {
    case 0:
        store_classified_ecl_value(vm, menu->result_dest, 1);
        break;
    case 1:
        menu->repeat = true;
        show_encounter_message(game_text(TEXT_ENCOUNTER_BOTH_WAIT));
        break;
    case 2:
        store_classified_ecl_value(vm, menu->result_dest, 2);
        break;
    case 3:
        if (remaining != 0)
            step_closer_and_refresh(vm);
        else
            show_encounter_message(game_text(TEXT_ENCOUNTER_BOTH_WAIT));
        menu->repeat = true;
        break;
    case 4:
        if (remaining == 0) {
            store_classified_ecl_value(vm, menu->result_dest, 3);
        } else {
            step_closer_and_refresh(vm);
            menu->repeat = true;
        }
        break;
    default:
        break;
    }
}

/* Handle mode 2 encounter choices. */
static void handle_encounter_mode_2(struct ecl_vm *vm, const struct encounter_menu_state *menu)
{
    if (menu->choice == 0) {
        if (menu->threshold_fast <= menu->min_move) {
            store_classified_ecl_value(vm, menu->result_dest, 1);
            return;
        }
    } else if (menu->choice > 4) {
        return;
    }

    store_classified_ecl_value(vm, menu->result_dest, 0);
    vm->text_cursor_x = TEXT_WIN_LEFT;
    vm->text_cursor_y = TEXT_WIN_TOP;
    show_encounter_message(game_text(TEXT_ENCOUNTER_MONSTERS_FLEE));
}

/* Handle mode 3 encounter choices. */
static void handle_encounter_mode_3(struct ecl_vm *vm, struct encounter_menu_state *menu)
{
    uint16_t remaining = vm->game->encounter.variables.approach_remaining;
    switch (menu->choice) {
    case 0:
        store_classified_ecl_value(vm, menu->result_dest, 1);
        break;
    case 1:
    case 3:
        if (remaining != 0)
            step_closer_and_refresh(vm);
        else
            show_encounter_message(game_text(TEXT_ENCOUNTER_BOTH_WAIT));
        menu->repeat = true;
        break;
    case 2:
        store_classified_ecl_value(vm, menu->result_dest, 2);
        break;
    case 4:
        if (remaining == 0) {
            store_classified_ecl_value(vm, menu->result_dest, 3);
        } else {
            step_closer_and_refresh(vm);
            menu->repeat = true;
        }
        break;
    default:
        break;
    }
}

/* Handle mode 4 encounter choices. */
static void handle_encounter_mode_4(struct ecl_vm *vm, struct encounter_menu_state *menu)
{
    uint16_t remaining = vm->game->encounter.variables.approach_remaining;
    switch (menu->choice) {
    case 0:
        store_classified_ecl_value(vm, menu->result_dest, 1);
        break;
    case 1:
    case 3:
    case 4:
        if (remaining == 0) {
            store_classified_ecl_value(vm, menu->result_dest, 3);
        } else {
            step_closer_and_refresh(vm);
            menu->repeat = true;
        }
        break;
    case 2:
        store_classified_ecl_value(vm, menu->result_dest, 2);
        break;
    default:
        break;
    }
}

/* Run the interactive encounter distance, text, and choice loop and store the outcome code. */
void ecl_run_encounter_choice_loop(struct ecl_vm *vm)
{
    struct encounter_menu_state menu;
    init_encounter_menu(vm, &menu);

    do {
        uint8_t pic_flag = (vm->picture_request_active && vm->picture_loaded) ? 1 : 0;
        char menu_prompt[2] = {0};

        menu.repeat = false;
        vm->text_cursor_x = TEXT_WIN_LEFT;
        vm->text_cursor_y = TEXT_WIN_TOP;
        pick_encounter_text(vm, &menu);

        uint8_t clear_box = (menu.texts[0][0] != '\0') ? 1 : 0;
        print_wrapped_text(TEXT_WIN_LEFT, TEXT_WIN_TOP, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM,
                                     TEXT_COLOR_GREEN, clear_box, menu.texts[0]);

        const char *options = can_advance_closer(vm)
            ? game_text(TEXT_ENCOUNTER_ADVANCE_OPTIONS) : game_text(TEXT_ENCOUNTER_PARLAY_OPTIONS);
        menu.choice = prompt_menu_hotkey_index(menu_prompt,
            options, MENU_ATTR_HIGHLIGHT, TEXT_COLOR_GREEN, TEXT_COLOR_WHITE, 0, pic_flag);
        if (!can_advance_closer(vm) && menu.choice == 3)
            menu.choice = 4;

        uint8_t mode = (menu.choice < 5) ? menu.modes[menu.choice] : 0;
        switch (mode) {
        case 0: handle_encounter_mode_0(vm, &menu); break;
        case 1: handle_encounter_mode_1(vm, &menu); break;
        case 2: handle_encounter_mode_2(vm, &menu); break;
        case 3: handle_encounter_mode_3(vm, &menu); break;
        case 4: handle_encounter_mode_4(vm, &menu); break;
        default: break;
        }
    } while (menu.repeat);

    clear_display_rectangle(0, STATUS_ROW, SCREEN_RIGHT, STATUS_ROW, CLEAR_LAYER_WINDOW);
    vm->glyph_delay_enabled = 0;
    vm->in_encounter_menu = 0;
}

/* Show the parlay menu and store the value selected from the five operand bytes. */
void ecl_store_parlay_option_value(struct ecl_vm *vm)
{
    uint8_t options[5];
    char menu_prompt[2] = {0x20, 0}; /* 001C:25CB local char -> Pascal string */

    load_tagged_ecl_operands(vm, 6);
    for (uint8_t i = 0; i < 5; ++i)
        options[i] = (uint8_t)read_tagged_ecl_operand_value(vm, (uint8_t)(i + 1));

    uint8_t choice = prompt_menu_hotkey_index(menu_prompt,
        game_text(TEXT_ENCOUNTER_PARLAY_ATTITUDES), MENU_ATTR_HIGHLIGHT, TEXT_COLOR_GREEN, TEXT_COLOR_WHITE,
        0, 0);
    uint16_t destination = ecl_pack_word(vm->operand_low[6], vm->operand_high[6]);
    uint8_t value = (choice < 5) ? options[choice] : 0;
    store_classified_ecl_value(vm, destination, value);
}
