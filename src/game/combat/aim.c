#include "../common/runtime.h"
#include <stdio.h>



#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    AIM_TRIES = 20,
    AIM_BUILD_RADIUS = 0x7F,
    DIRECTION_ALL = 0xFF,
    CORPSE_TERRAIN = 0x1F,
    NPC_MORALE_FLAG = 0x80,
    TURN_CHECK_CODES = 4,
    BLOCKED_WEIGHT = 0xFF,
    VAR_F_HOSTILE_FLAG = 32
};

/* Shared candidate-cycling state replacing the original's parent stack frame slots. */
struct aim_picker_state {
    uint8_t count;
    uint8_t index;
    int8_t prev_x;
    int8_t prev_y;
    int8_t cur_x;
    int8_t cur_y;
    struct combat_candidate candidates[MAX_COMBAT_CANDIDATES + 1];
};

/* Write target's battlefield coordinates into result and mark success. */
static void publish_target_coords(const struct grid *grid, struct aim_result *result, bool *ok)
{
    result->x = (int8_t)read_combat_slot_field(grid, result->target, SLOT_FIELD_X);
    result->y = (int8_t)read_combat_slot_field(grid, result->target, SLOT_FIELD_Y);
    *ok = true;
}

/* Return true if the actor can validly target candidate under the current weapon rules. */
static bool is_valid_weapon_target(const struct grid *grid,
                                   struct character *actor,
                                   struct character *candidate,
                                   uint8_t mode)
{
    if (!probe_target_with_temp_link(candidate, actor))
        return false;
    if (mode != 1)
        return true;
    if (candidate == actor)
        return false;

    if (!has_ranged_weapon(actor))
        return true;

    struct item *ammo = NULL;
    if (!select_attack_item(actor, &ammo))
        return false;
    if (filter_candidates_by_side(grid, actor, 1) > 0 && !has_melee_target_override(actor))
        return false;
    return true;
}

/* Search randomly for an automated aim target suitable for spell row. */
static bool try_find_auto_aim_target(struct game_state *game,
                                     struct character *actor,
                                     uint8_t spell_row,
                                     struct aim_result *result,
                                     bool *ok)
{
    struct grid *grid = game->battlefield;
    uint8_t range = compute_spell_scaled_range(spell_row);
    if (!retain_or_select_combat_target(grid, actor, range, false, true))
        return true;

    struct character *target = actor->combat->target;
    bool valid = true;
    uint8_t radius = spell_table[spell_row].target_radius;
    if (radius > 0) {
        int8_t tx = (int8_t)read_combat_slot_field(grid, target, SLOT_FIELD_X);
        int8_t ty = (int8_t)read_combat_slot_field(grid, target, SLOT_FIELD_Y);
        build_and_sort_combat_candidates(grid, tx, ty, radius, DIRECTION_ALL, 1);

        uint8_t actor_side = is_character_on_side_zero(actor);
        for (uint8_t i = 1; i <= combat_candidate_count; i++) {
            struct character *cand = combat_slots[combat_candidates[i].slot].actor;
            if ((uint8_t)cand->combat_side != actor_side)
                valid = false;
        }
    }

    if (is_character_helpless(target)) {
        for (uint8_t i = 1; i <= TURN_CHECK_CODES; i++) {
            if (spell_table[spell_row].effect_id == helpless_blocked_codes[i])
                valid = false;
        }
    }

    if (valid) {
        result->target = target;
        publish_target_coords(grid, result, ok);
    }
    return true;
}

/* Resolve an aim target interactively or automatically and publish global aim coordinates. */
bool resolve_aim_target(struct game_state *game, uint8_t spell_row,
                        uint8_t mode, bool allow_empty, struct aim_result *result)
{
    struct character *actor = game->party.active;
    struct grid *grid = game->battlefield;
    bool ok = false;

    if (mode == 0) {
        uint8_t range = compute_spell_scaled_range(spell_row);
        choose_aim_target_or_square(game, actor, range, 0, allow_empty, allow_empty, &ok, result);
        actor->combat->target = result->target;
    } else if (spell_table[spell_row].target_filter == 0) {
        result->target = actor;
        if (spell_row == 3) {
            if (select_neighbor_ally_or_fallback(grid, actor, &result->target))
                publish_target_coords(grid, result, &ok);
        } else {
            publish_target_coords(grid, result, &ok);
        }
    } else {
        for (uint8_t tries = AIM_TRIES; tries > 0 && !ok; tries--)
            try_find_auto_aim_target(game, actor, spell_row, result, &ok);
    }

    if (ok) {
        aim_target_x = result->x;
        aim_target_y = result->y;
        return true;
    }

    memset(result, 0, sizeof(*result));
    return false;
}

/* Confirm attacking an ally and mark party/NPCs hostile if the player chooses Yes. */
bool confirm_ally_attack(struct game_state *game, struct character *attacker,
                         struct character *target)
{
    if (is_character_on_side_zero(attacker) == (uint8_t)target->combat_side)
        return true;
    if (target->automatic_turn != 0)
        return true;

    char ch = prompt_yes_no(game_text(TEXT_ATTACK_ALLY_PROMPT), 13, 10, 15);
    if (ch != 'Y')
        return false;

    ally_attacked_flag = true;
    game->encounter.variables.unknown_f[VAR_F_HOSTILE_FLAG] = 1;

    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        if (member->condition == 0 && member->npc_morale >= NPC_MORALE_FLAG) {
            member->combat_side = 1;
            member->combat->target = NULL;
        }
    }
    count_active_characters_by_side(&game->party);
    return true;
}

/* Prompt the player for an aim menu key while showing target distance and attack option. */
uint8_t prompt_combat_aim_option(struct game_state *game,
                                 struct character *attacker,
                                 struct character *target,
                                 uint8_t max_range,
                                 bool attack_mode,
                                 bool show_range)
{
    (void)show_range;
    uint8_t distance = read_halved_candidate_distance(game->battlefield, attacker, target);
    find_first_direction_between(game->battlefield, attacker, target);

    if (attack_mode)
        {
            char line[64];
            snprintf(line,sizeof line,"%s%u%s",game_text(TEXT_COMBAT_AIM_RANGE_PREFIX),
                     (unsigned)(distance),game_text(TEXT_COMBAT_AIM_RANGE_SUFFIX));
            print_text_at(0,23,10,line);
        }

    bool allow_target = false;
    if (distance <= max_range) {
        if (!attack_mode) {
            allow_target = true;
        } else if (attacker != target) {
            if (!has_ranged_weapon(attacker)) {
                allow_target = true;
            } else {
                struct item *ammo = NULL;
                if (select_attack_item(attacker, &ammo) &&
                    (filter_candidates_by_side(game->battlefield, attacker, 1) == 0 ||
                     has_melee_target_override(attacker))) {
                    allow_target = true;
                }
            }
        }
    }

    redraw_combat_slot_shape(target, 3, 1);
    draw_combatant_status_box(target);
    char menu[41];
    uint8_t extended;
    snprintf(menu, sizeof menu, "%s%s%s", game_text(TEXT_AIM_MENU_PREFIX),
             allow_target ? game_text(TEXT_AIM_TARGET_OPT) : "", game_text(TEXT_AIM_MENU_SUFFIX));
    return run_prompted_key_menu_with_wrapping_highlight(game_text(TEXT_AIM_MENU_KEYS),
                                                         menu, 13, 10, 15, 0, 0, &extended);
}

/* Finalize an aimed target or square and perform a weapon attack in attack mode. */
void prepare_aim_and_maybe_attack(struct game_state *game,
                                  struct character *attacker,
                                  struct character *target,
                                  uint8_t mode,
                                  bool *ok_out,
                                  struct aim_result *result)
{
    struct grid *grid = game->battlefield;
    struct item *ammo = NULL;
    *ok_out = true;

    if (mode == 1 && !confirm_ally_attack(game, attacker, target))
        *ok_out = false;

    if (!*ok_out) {
        memset(result, 0, sizeof(*result));
        return;
    }

    result->target = target;
    result->x = (int8_t)read_combat_slot_field(grid, target, SLOT_FIELD_X);
    result->y = (int8_t)read_combat_slot_field(grid, target, SLOT_FIELD_Y);
    grid->show_marker = 0;
    redraw_combat_viewport((int8_t)(grid->view_x + 3), (int8_t)(grid->view_y + 3), 3, 8);

    if (mode != 1)
        return;

    if (attack_sweep_targets(game, attacker, target)) {
        *ok_out = reset_combat_turn_state(attacker);
        return;
    }

    accumulate_folded_direction_delta(grid, attacker, target);
    if (has_ranged_weapon(attacker) &&
        select_attack_item(attacker, &ammo) &&
        has_melee_target_override(attacker) &&
        read_halved_candidate_distance(grid, attacker, target) == 1) {
        ammo = NULL;
    }

    resolve_combat_weapon_attack(game, attacker, target, false, ammo, ok_out);
}

/* Build aim candidates around actor and snapshot them into the picker state. */
static void build_aim_candidates(const struct grid *grid,
                                 const struct character *actor,
                                 struct aim_picker_state *state)
{
    int8_t x = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t y = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
    uint8_t shape = read_combat_slot_field(grid, actor, SLOT_FIELD_SHAPE);
    build_and_sort_combat_candidates(grid, x, y, AIM_BUILD_RADIUS, DIRECTION_ALL, shape);

    state->count = combat_candidate_count;
    for (uint8_t i = 1; i <= state->count; i++)
        state->candidates[i] = combat_candidates[i];
}

/* Step through the picker's candidate list and optionally trace the line to the new target. */
static struct character *cycle_aim_candidate(struct aim_picker_state *state,
                                             int8_t delta, bool trace_line)
{
    uint8_t slot = state->candidates[state->index].slot;
    if (trace_line) {
        state->prev_x = combat_slots[slot].x;
        state->prev_y = combat_slots[slot].y;
    } else {
        redraw_combat_cell(state->prev_x, state->prev_y);
    }

    state->index = (uint8_t)(state->index + delta);
    if (state->index == 0)
        state->index = state->count;
    if (state->index > state->count)
        state->index = 1;

    slot = state->candidates[state->index].slot;
    state->cur_x = combat_slots[slot].x;
    state->cur_y = combat_slots[slot].y;

    if (trace_line) {
        animate_projectile_flight(state->prev_x, state->prev_y,
                            state->cur_x, state->cur_y, 1, 0);
        state->prev_x = state->cur_x;
        state->prev_y = state->cur_y;
    }
    return combat_slots[slot].actor;
}

/* Compute the default aim range limit from the actor's readied weapon. */
static uint8_t resolve_aim_range_limit(const struct character *actor, uint8_t requested)
{
    uint8_t limit = requested;
    if (limit == 0xFF) {
        const struct item *weapon = actor->readied[SLOT_WEAPON];
        limit = (weapon != NULL) ? (uint8_t)(item_type_table[weapon->type].range - 1) : 1;
    }
    if (limit == 0 || limit == 0xFF)
        limit = 1;
    return limit;
}

/* Let the player cycle targets, aim manually, or confirm a target or square. */
void choose_aim_target_or_square(struct game_state *game,
                                 struct character *actor,
                                 uint8_t requested_range,
                                 uint8_t mode,
                                 bool allow_empty,
                                 uint8_t show_range,
                                 bool *ok_out,
                                 struct aim_result *result)
{
    struct aim_picker_state state = { .index = 1 };
    copy_bitmap_to_sprite_slot(25, 0, 0, false);
    memset(result, 0, sizeof(*result));
    *ok_out = false;

    uint8_t max_range = resolve_aim_range_limit(actor, requested_range);
    build_aim_candidates(game->battlefield, actor, &state);

    struct character *current = cycle_aim_candidate(&state, 0, true);
    int8_t dir = 1;
    uint8_t key = ' ';

    while (!*ok_out && (key == ' ' || key == 'N' || key == 'P' || key == 'M' || key == 'C')) {
        if (!probe_target_with_temp_link(current, actor)) {
            current = cycle_aim_candidate(&state, dir, false);
            continue;
        }

        key = prompt_combat_aim_option(game, actor, current, max_range, mode == 1, show_range != 0);
        int8_t step = 0;

        if (key == 'N') {
            dir = 1;
            step = 1;
        } else if (key == 'P') {
            dir = -1;
            step = -1;
        } else if (key == 'M') {
            run_manual_aim_cursor(game, actor, current, max_range, mode, allow_empty, ok_out, result);
            copy_bitmap_to_sprite_slot(25, 0, 0, false);
            build_aim_candidates(game->battlefield, actor, &state);
        } else if (key == 'T') {
            prepare_aim_and_maybe_attack(game, actor, current, mode, ok_out, result);
            copy_bitmap_to_sprite_slot(25, 0, 0, false);
            build_aim_candidates(game->battlefield, actor, &state);
        } else if (key == 'C') {
            int8_t cx = (int8_t)read_combat_slot_field(game->battlefield, current, SLOT_FIELD_X);
            int8_t cy = (int8_t)read_combat_slot_field(game->battlefield, current, SLOT_FIELD_Y);
            redraw_combat_viewport(cx, cy, 0, 8);
        }

        int8_t cx = (int8_t)read_combat_slot_field(game->battlefield, current, SLOT_FIELD_X);
        int8_t cy = (int8_t)read_combat_slot_field(game->battlefield, current, SLOT_FIELD_Y);
        redraw_combat_cell(cx, cy);
        bool keep_tracing = (!*ok_out && (key == ' ' || key == 'N' || key == 'P' || key == 'M' || key == 'C'));
        current = cycle_aim_candidate(&state, step, keep_tracing);
    }

    if (mode != 0)
        clear_display_rectangle(0, 23, 39, 23, CLEAR_LAYER_WINDOW);
}

/* Find the corpse marker at (x, y) if any, returning the last match. */
static struct character *find_marker_at(int8_t x, int8_t y)
{
    struct character *found = NULL;
    for (uint8_t i = 1; i <= combat_marker_count; i++) {
        if (combat_markers[i].x == x && combat_markers[i].y == y)
            found = combat_markers[i].actor;
    }
    return found;
}

/* Let the player move a manual cursor across the battlefield and confirm a target or cell. */
void run_manual_aim_cursor(struct game_state *game,
                           struct character *actor,
                           struct character *initial_target,
                           uint8_t max_range,
                           uint8_t mode,
                           bool allow_empty,
                           bool *ok_out,
                           struct aim_result *result)
{
    static const uint8_t dir_keys[8] = { 0x48, 0x49, 0x4D, 0x51, 0x50, 0x4F, 0x4B, 0x47 };
    struct grid *grid = game->battlefield;
    memset(result, 0, sizeof(*result));
    *ok_out = false;

    int8_t cx = (int8_t)read_combat_slot_field(grid, initial_target, SLOT_FIELD_X);
    int8_t cy = (int8_t)read_combat_slot_field(grid, initial_target, SLOT_FIELD_Y);
    int8_t actor_x = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_X);
    int8_t actor_y = (int8_t)read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
    uint8_t key = ' ';
    uint8_t dir = 8;

    grid->show_marker = 1;
    grid->draw_shape = 1;

    while (key != 0 && key != 'E' && key != '\r' && key != 'T') {
        redraw_combat_viewport(cx, cy, 3, dir);
        cx = (int8_t)(cx + direction_dx[dir]);
        cy = (int8_t)(cy + direction_dy[dir]);
        if (cx < 0) cx = 0;
        if (cy < 0) cy = 0;
        if (cx >= GRID_WIDTH) cx = GRID_WIDTH - 1;
        if (cy >= GRID_HEIGHT) cy = GRID_HEIGHT - 1;

        uint8_t terrain = 0;
        uint8_t occupant = 0;
        read_combat_cell(grid, cx, cy, &terrain, &occupant);
        return_without_key_poll();

        int8_t end_x = cx;
        int8_t end_y = cy;
        uint16_t dist = 0xFF;
        bool valid = trace_grid_line(grid, actor_x, actor_y, &end_x, &end_y, &dist);
        if (mode != 0) {
            if (valid)
                {
            char line[64];
            snprintf(line,sizeof line,"%s%u%s",game_text(TEXT_COMBAT_MANUAL_AIM_RANGE_PREFIX),
                     (unsigned)((uint16_t)(dist >> 1)),game_text(TEXT_COMBAT_MANUAL_AIM_RANGE_SUFFIX));
            print_text_at(0,23,10,line);
        }
            else
                clear_display_rectangle(0, 23, 39, 23, CLEAR_LAYER_WINDOW);
        }
        dist >>= 1;

        struct character *target = NULL;
        if (valid) {
            if (occupant > 0)
                target = combat_slots[occupant].actor;
            else if (terrain == CORPSE_TERRAIN)
                target = find_marker_at(cx, cy);
        }

        if (target != NULL)
            draw_combatant_status_box(target);
        else
            clear_display_rectangle(23, 1, 38, 21, CLEAR_LAYER_WINDOW);

        if (max_range < dist || tile_info_table[terrain].movement_cost == BLOCKED_WEIGHT)
            valid = false;

        if (target != NULL) {
            if (!is_valid_weapon_target(grid, actor, target, mode))
                valid = false;
            if (mode == 1 && occupant == 0 && terrain == CORPSE_TERRAIN)
                valid = false;
        } else if (!allow_empty) {
            valid = false;
        }

        char menu[41];
        uint8_t extended;
        snprintf(menu, sizeof menu, "%s%s", valid ? game_text(TEXT_AIM_TARGET_OPT) : "",
                 game_text(TEXT_MANUAL_AIM_KEYS));
        key = run_prompted_key_menu_with_wrapping_highlight(game_text(TEXT_MANUAL_AIM_PREFIX),
                                                           menu, 13, 10, 15, 1, 0, &extended);

        if (key == '\r' || key == 'T') {
            grid->show_marker = 0;
            if (valid) {
                result->x = cx;
                result->y = cy;
                result->target = target;
                if (mode == 1)
                    prepare_aim_and_maybe_attack(game, actor, target, mode, ok_out, result);
                else
                    *ok_out = true;
            }
            if (!valid || !*ok_out) {
                redraw_combat_cell(cx, cy);
                *ok_out = false;
                memset(result, 0, sizeof(*result));
            }
            return;
        }

        dir = 8;
        for (uint8_t i = 0; i < 8; i++) {
            if (key == dir_keys[i])
                dir = i;
        }
        if (key == 0 || key == 'E') {
            redraw_combat_cell(cx, cy);
            memset(result, 0, sizeof(*result));
            *ok_out = false;
        } else if (key == 'C') {
            redraw_combat_viewport(cx, cy, 0, 8);
        }
    }
}
