#include "../common/runtime.h"
#include <stdio.h>



#include <stddef.h>
#include <string.h>

enum {
    NPC_MORALE_FLAG = 0x80,
    EXCLUDED_TURN_CONDITION = 1,
    INTERVENTION_TURN_RANK = 20,
    NO_DIRECTION = 8,
    KEY_CTRL_P = 0x10,
    MENU_STR_CAP = 40
};

static const uint8_t direction_keys[8] = {
    0x48, 0x49, 0x4D, 0x51, 0x50, 0x4F, 0x4B, 0x47
};

/* Append text to a bounded C string buffer. */
static void append_menu_text(char *dst, size_t cap, const char *piece)
{
    size_t len = strlen(dst);
    size_t avail = (len < cap) ? (cap - len) : 0;
    if (avail > 0)
        strncat(dst, piece, avail);
}

/* Stop automatic control for eligible party members and interrupt actor if manual. */
static bool stop_automatic_turns(struct game_state *game, struct character *actor)
{
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        if (member->npc_morale < NPC_MORALE_FLAG && member->condition != EXCLUDED_TURN_CONDITION)
            member->automatic_turn = 0;
    }
    if (actor->automatic_turn != 0)
        return false;
    actor->combat->turn_rank = INTERVENTION_TURN_RANK;
    return true;
}

/* Poll and handle combat toggle, spacebar interrupt, and intervention keys. */
bool handle_combat_turn_keys(struct game_state *game, struct character *actor)
{
    bool interrupted = false;
    if (key_pressed()) {
        uint8_t key = read_key_with_hotkeys();
        if (key == 0)
            key = read_key_with_hotkeys();

        switch (key) {
        case '2':
            combat_toggle_flag = !combat_toggle_flag;
            show_timed_status_message(combat_toggle_flag ? game_text(TEXT_TOGGLE_ON) : game_text(TEXT_TOGGLE_OFF));
            break;
        case ' ':
            interrupted = stop_automatic_turns(game, actor);
            break;
        case '-':
            apply_combat_intervention();
            break;
        }
    }
    return_without_key_poll();
    return interrupted;
}

/* Handle the View ('V') or Use ('U') combat menu command. */
static void handle_view_or_use(struct character *actor, bool is_use, bool *done_out)
{
    if (is_use)
        run_item_commands_menu(&current_game, done_out);
    else
        dispatch_character_view_menu(&current_game, done_out);

    update_combat_attack_count(actor);
    if (!*done_out)
        draw_combat_view_layout();
}

/* Dispatch one combat command key chosen from the main menu. */
static void dispatch_main_combat_command(struct game_state *game,
                                         struct character *actor,
                                         uint8_t cmd,
                                         bool *done_out)
{
    switch (cmd) {
    case 'M':
        run_combat_move_menu(game, actor, done_out);
        break;
    case 'V':
        handle_view_or_use(actor, false, done_out);
        break;
    case 'A': {
        struct aim_result result;
        choose_aim_target_or_square(game, actor, 0xFF, 1, false, 1, done_out, &result);
        break;
    }
    case 'U':
        handle_view_or_use(actor, true, done_out);
        break;
    case 'C':
        cast_spell_in_combat(false, false, done_out);
        break;
    case 'T':
        try_turn_undead(game, actor);
        *done_out = reset_combat_turn_state(actor);
        break;
    case 'Q':
        mark_automatic_and_clear_same_side_target(actor);
        clear_status_row();
        delay_by_calibration();
        delay_milliseconds(200);
        *done_out = true;
        run_combatant_turn_actions(game, actor);
        break;
    case 'D':
        run_secondary_combat_menu(game, actor, done_out);
        break;
    case '2':
        combat_toggle_flag = !combat_toggle_flag;
        show_timed_status_message(combat_toggle_flag ? game_text(TEXT_TOGGLE_ON) : game_text(TEXT_TOGGLE_OFF));
        break;
    case ' ':
        for (struct character *m = game->party.members; m != NULL; m = m->next) {
            if (m->npc_morale < NPC_MORALE_FLAG)
                m->automatic_turn = 0;
        }
        break;
    case KEY_CTRL_P:
        actor->combat->turn_rank = INTERVENTION_TURN_RANK;
        for (struct character *m = game->party.members; m != NULL; m = m->next)
            mark_automatic_and_clear_same_side_target(m);
        clear_status_row();
        delay_milliseconds(200);
        *done_out = true;
        break;
    case '-':
        if (apply_combat_intervention()) {
            redraw_combat_slot_shape(actor, 3, 0);
            *done_out = true;
        } else {
            show_timed_status_message(game_text(TEXT_INTERVENTION_REFUSED));
        }
        break;
    default:
        break;
    }
}

/* Run the main interactive command loop for an active party member's turn. */
void dispatch_combat_commands(struct game_state *game, struct character *actor)
{
    bool done = false;
    if (actor->active_in_combat == 0) {
        reset_combat_turn_state(actor);
        return;
    }

    if (actor->combat->pending_spell_index > 0) {
        uint8_t spell = actor->combat->pending_spell_index;
        actor->combat->pending_spell_index = 0;
        dispatch_selected_spell(spell, false, true, &done);
        reset_combat_turn_state(actor);
        return;
    }

    while (!done) {
        uint8_t cmd = 0;
        prompt_combat_menu_key(game, actor, &cmd);
        dispatch_main_combat_command(game, actor, cmd, &done);
        if (!done) {
            redraw_combat_slot_shape(actor, 2, 1);
            draw_combatant_status_box(actor);
        }
    }
}

/* Build the main combat menu label string and read a valid command key. */
void prompt_combat_menu_key(const struct game_state *game,
                            struct character *actor,
                            uint8_t *key_out)
{
    dispatch_effect_sequence(actor, 15);

    char menu[MENU_STR_CAP + 1] = "";
    if (actor->combat->movement_left != 0)
        append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_MENU_MOVE));
    append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_MENU_AIM));
    if (actor->inventory_count != 0)
        append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_MENU_USE));

    bool has_spells = false;
    for (size_t i = 0; i < sizeof(actor->memorized_spells); i++) {
        if (actor->memorized_spells[i] != 0)
            has_spells = true;
    }
    if (has_spells && actor->combat->count_spells != 0 &&
        game->encounter.area.spellcasting_blocked == 0) {
        append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_MENU_CAST));
    }
    if (actor->class_levels[LEVEL_CLERIC] > 0 && actor->combat->attempted_turning == 0)
        append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_MENU_TURN));
    append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_MENU_DONE));

    bool valid = false;
    while (!valid) {
        uint8_t extended = 0;
        *key_out = run_prompted_key_menu_with_wrapping_highlight(game_text(TEXT_MENU_PROMPT_TITLE),
                                                                 menu, 13, 10, 15, 1, 0, &extended);
        /* Only these four navigation keys remain valid when extended. */
        bool navigation_key = *key_out == 16 || *key_out == 19 || *key_out == '-' || *key_out == '2';
        if (extended && !navigation_key)
            *key_out = 0;
        switch (*key_out) {
        case 16: case 19: case ' ': case '-': case '2':
        case 'A': case 'C': case 'D': case 'M': case 'Q': case 'T': case 'U': case 'V':
            valid = true;
            break;
        default:
            break;
        }
    }
}

/* Handle a cancel key during movement by restoring the combatant's starting position. */
static void cancel_combat_move(struct game_state *game, struct character *actor,
                               int8_t start_x, int8_t start_y,
                               uint8_t saved_moves, uint8_t saved_dir,
                               bool *done_out)
{
    struct grid *grid = game->battlefield;
    actor->combat->movement_left = saved_moves;
    uint8_t slot = find_combat_slot_index(grid, actor);
    redraw_combat_slot_cells(0, 0, slot);

    *done_out = !try_place_combat_slot(grid, actor, start_x, start_y, false);
    int8_t x = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t y = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
    redraw_combat_viewport(x, y, 0, 8);
    actor->combat->direction = saved_dir;
}

/* Execute one directional move, flee prompt, or melee bump attack. */
static void execute_move_step(struct game_state *game, struct character *actor,
                              uint8_t dir, bool *done_out)
{
    struct grid *grid = game->battlefield;
    update_combatant_direction(grid, actor, dir, 0, 0);

    uint8_t occupant = 0;
    uint8_t terrain = 0;
    scan_slot_shape_step(grid, actor, dir, &occupant, &terrain);
    if (occupant > 0) {
        gate_and_attack_target(game, actor, combat_slots[occupant].actor, done_out);
        return;
    }

    if (terrain == 0) {
        char ch = prompt_yes_no(game_text(TEXT_FLEE_PROMPT), 13, 10, 15);
        if (ch == 'Y')
            *done_out = try_flee_or_report_blocked(game, actor);
        else if (ch == 'N')
            *done_out = false;
        return;
    }

    uint8_t cost = tile_info_table[terrain].movement_cost;
    if (cost > actor->combat->movement_left) {
        show_timed_status_message(game_text(TEXT_NOT_ENOUGH_MOVE));
        return;
    }

    probe_step_opportunity_attacks(game, actor, dir);
    if (actor->active_in_combat == 0) {
        *done_out = reset_combat_turn_state(actor);
        return;
    }

    step_combatant_and_redraw(game, actor, dir);
    if (actor->active_in_combat == 0)
        *done_out = reset_combat_turn_state(actor);

    apply_cough_or_nausea_effect_after_save(actor);
    if (is_character_helpless(actor))
        *done_out = reset_combat_turn_state(actor);
}

/* Run the interactive directional move and bump-attack loop for actor. */
void run_combat_move_menu(struct game_state *game, struct character *actor, bool *done_out)
{
    struct grid *grid = game->battlefield;
    uint8_t saved_moves = actor->combat->movement_left;
    uint8_t saved_dir = actor->combat->direction;
    int8_t start_x = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t start_y = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
    uint8_t key = ' ';
    *done_out = false;

    while (actor->combat->movement_left > 1 && key != 0 && key != '\r') {
        clear_display_rectangle(24, 24, 39, 24, CLEAR_LAYER_WINDOW);
        char moves[8], options[256];
        format_decimal(actor->combat->movement_left / 2, false, moves, sizeof moves);
        snprintf(options, sizeof options, "%s%s%s", game_text(TEXT_COMBAT_MOVE_MENU_PREFIX),
                 moves, game_text(TEXT_COMBAT_MOVE_MENU_SUFFIX));
        key = run_key_menu(game_text(TEXT_COMBAT_MOVE_MENU_HEADER), options,
                           10, 10, 15, 1, 1, 0, &last_attack_hit);

        uint8_t dir = NO_DIRECTION;
        if (key == 0) {
            cancel_combat_move(game, actor, start_x, start_y, saved_moves, saved_dir, done_out);
        } else {
            for (uint8_t i = 0; i < 8; i++) {
                if (key == direction_keys[i]) {
                    dir = i;
                    break;
                }
            }
        }

        if (dir < NO_DIRECTION)
            execute_move_step(game, actor, dir, done_out);
    }

    if (actor->combat->movement_left < 2)
        actor->combat->movement_left = 0;
}

/* Run the secondary combat menu (Guard, Delay, Quit/Pass, Bandage, Speed). */
void run_secondary_combat_menu(struct game_state *game, struct character *actor, bool *done_out)
{
    *done_out = false;
    char menu[MENU_STR_CAP + 1] = "";

    if (!has_ranged_weapon(actor) || has_melee_target_override(actor))
        append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_SUBMENU_GUARD));
    append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_SUBMENU_DELAY));
    if (combat_bandage_action(game, false))
        append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_SUBMENU_BANDAGE));
    append_menu_text(menu, MENU_STR_CAP, game_text(TEXT_SUBMENU_QUIT_SPEED));

    uint8_t key = ' ';
    while (!*done_out && key != 0 && key != 'E') {
        uint8_t extended;
        key = run_prompted_key_menu_with_wrapping_highlight(game_text(TEXT_SUBMENU_PROMPT),
                                                           menu, 13, 10, 15, 0, 0, &extended);
        switch (key) {
        case 'G':
            *done_out = set_combatant_guarding(actor);
            break;
        case 'D':
            actor->combat->turn_rank = 1;
            *done_out = true;
            break;
        case 'Q':
            *done_out = reset_combat_turn_state(actor);
            break;
        case 'B':
            *done_out = combat_bandage_action(game, true);
            *done_out = reset_combat_turn_state(actor);
            break;
        case 'S':
            show_combat_speed_menu();
            break;
        default:
            break;
        }
    }
}

/* Prompt for a debug/intervention code and defeat all enemies when it matches. */
bool apply_combat_intervention(void)
{
    char input[256];
    runtime_command_arg(1, input, sizeof input);
    if (strcmp(input, game_text(TEXT_INTERVENTION_CODE)) != 0)
        return false;

    show_timed_status_message(game_text(TEXT_INTERVENTION_APPLIED));
    struct grid *grid = game_state_current->battlefield;
    for (struct character *member = game_state_current->party.members;
         member != NULL; member = member->next) {
        if (member->combat_side == 1) {
            member->active_in_combat = 0;
            member->condition = 6;
            uint8_t slot = find_combat_slot_index(grid, member);
            combat_slots[slot].shape = 0;
        }
        reset_combat_turn_state(member);
    }

    redraw_combat_viewport((int8_t)(grid->view_x + 3), (int8_t)(grid->view_y + 3), 0xFF, 8);
    return true;
}
