#include "../common/runtime.h"
#include <stdio.h>


#include <stddef.h>

enum {
    DIRECTIONS = 8,
    HALF_TURN = 4,
    MOVEMENT_PATTERNS = 6,
    STEP_CHOICES = 5,
    ANY_DIRECTION = 0xFF,
    EFFECT_DEPENDENT_TERRAIN = 30,
    EFFECT_KEY_TERRAIN_A = 32,
    EFFECT_KEY_TERRAIN_B = 30,
    EFFECT_KEY_TERRAIN_C = 111,
    EFFECT_KEY_TERRAIN_D = 125,
    EFFECT_KEY_PROBE_A = 0x4B,
    EFFECT_KEY_PROBE_B = 0x4A,
    TERRAIN_GRID_LIMIT = 6,
    SHAPE_CELL_COUNT = 4,
    MOVES_DISPLAY_X = 0,
    MOVES_DISPLAY_Y = 24,
    MOVES_DISPLAY_COLOR = 10,
    MAX_CANDIDATES = 72
};

/* Return true if the actor has any effect that preserves normal terrain movement cost. */
static bool keeps_normal_movement_cost(const struct character *actor)
{
    struct effect *match = NULL;
    return effect_list_find(actor, EFFECT_KEY_TERRAIN_A, &match) ||
           effect_list_find(actor, EFFECT_KEY_TERRAIN_B, &match) ||
           effect_list_find(actor, EFFECT_KEY_TERRAIN_C, &match) ||
           effect_list_find(actor, EFFECT_KEY_TERRAIN_D, &match);
}

/* Test whether actor can take a step along an attempt offset from base_direction. */
bool can_take_combat_step(const struct grid *grid, const struct character *actor,
                          uint8_t attempt, uint8_t base_direction, bool *zero_terrain_out)
{
    *zero_terrain_out = false;
    uint8_t delta = movement_direction_delta[actor->combat->movement_pattern][attempt];
    uint8_t direction = (uint8_t)((base_direction + delta) % DIRECTIONS);

    uint8_t occupant = 0;
    uint8_t terrain = 0;
    scan_slot_shape_step(grid, actor, direction, &occupant, &terrain);
    if (terrain == 0) {
        *zero_terrain_out = true;
        return false;
    }
    if (occupant != 0)
        return false;

    uint8_t weight = tile_info_table[terrain].movement_cost;
    if (weight >= actor->combat->movement_left)
        return false;

    uint8_t cost = (uint8_t)(weight * ((direction % 2) != 0 ? 3 : 2));
    if (terrain == EFFECT_DEPENDENT_TERRAIN && !keeps_normal_movement_cost(actor))
        /* At maximum movement left (255), the replacement cost wraps to zero. */
        cost = (uint8_t)(actor->combat->movement_left + 1);
    return actor->combat->movement_left >= cost;
}

/* Choose a base movement direction toward the target or relative to party facing. */
static uint8_t choose_base_direction(const struct game_state *game, struct character *actor)
{
    if (actor->combat->alternate_movement == 0)
        return find_first_direction_between(game->battlefield, actor, actor->combat->target);

    actor->combat->movement_pattern = roll_dice(1, 2, &poolrad_random_seed);
    uint8_t facing = game->party.facing;
    uint8_t direction = (uint8_t)(facing - ((facing + 2) % HALF_TURN) / 2);
    if (actor->combat_side == 0)
        direction = (uint8_t)(direction + HALF_TURN);
    return (uint8_t)(direction % DIRECTIONS);
}

/* Switch movement patterns when blocked or reversing, giving up after repeated stalls. */
static bool stop_when_stuck(struct game_state *game, struct character *actor)
{
    stuck_step_count = (uint8_t)(stuck_step_count + 1);
    actor->combat->movement_pattern =
        (uint8_t)((actor->combat->movement_pattern % MOVEMENT_PATTERNS) + 1);

    if (stuck_step_count <= 1)
        return false;

    actor->combat->target = NULL;
    if (stuck_step_count > 2) {
        actor->combat->movement_left = 0;
        return true;
    }
    return !retain_or_select_combat_target(game->battlefield, actor, ANY_DIRECTION, 1, 0) &&
           guard_or_reset_combatant(game, actor);
}

/* Search the pattern's candidate step offsets for an open step. */
static bool choose_movement_direction(struct game_state *game, struct character *actor,
                                      uint8_t *direction_out)
{
    uint8_t base = choose_base_direction(game, actor);
    uint8_t attempt = 1;

    while (attempt <= STEP_CHOICES) {
        bool zero_terrain = false;
        if (can_take_combat_step(game->battlefield, actor, attempt, base, &zero_terrain))
            break;
        if (actor->combat->alternate_movement == 0 || !zero_terrain) {
            attempt = (uint8_t)(attempt + 1);
            continue;
        }
        if (try_flee_or_report_blocked(game, actor)) {
            actor->combat->movement_left = 0;
            actor->combat->alternate_movement = 0;
            reset_combat_turn_state(actor);
            return false;
        }
    }

    if (attempt > STEP_CHOICES) {
        stop_when_stuck(game, actor);
        return false;
    }

    uint8_t delta = movement_direction_delta[actor->combat->movement_pattern][attempt];
    *direction_out = (uint8_t)((base + delta) % DIRECTIONS);
    bool reversed = ((*direction_out + HALF_TURN) % DIRECTIONS) == last_step_direction;
    bool stopped = reversed && stop_when_stuck(game, actor);
    last_step_direction = *direction_out;
    return !stopped;
}

/* Process one automated movement step, allowing intervention before stepping. */
void process_combatant_movement_step(struct game_state *game, struct character *actor)
{
    char moves[8], line[256];
    format_decimal(actor->combat->movement_left / 2, false, moves, sizeof moves);
    snprintf(line, sizeof line, "%s%s%s", game_text(TEXT_COMBAT_AUTOMATED_REMAINING_MOVES_PREFIX),
             moves, game_text(TEXT_COMBAT_AUTOMATED_REMAINING_MOVES_SUFFIX));
    print_text_at(MOVES_DISPLAY_X, MOVES_DISPLAY_Y, MOVES_DISPLAY_COLOR, line);
    if (handle_combat_turn_keys(game, actor))
        return;

    if (actor->combat->movement_left < 2 || actor->combat->turn_rank <= 0 ||
        (actor->combat->alternate_movement == 0 && actor->class_code == CLASS_MAGIC_USER)) {
        guard_or_reset_combatant(game, actor);
        return;
    }

    uint8_t direction = 0;
    if (!choose_movement_direction(game, actor, &direction))
        return;

    update_combatant_direction(game->battlefield, actor, direction, 0, 0);
    probe_step_opportunity_attacks(game, actor, actor->combat->direction);
    if (actor->active_in_combat == 0) {
        reset_combat_turn_state(actor);
        return;
    }
    step_combatant_and_redraw(game, actor, actor->combat->direction);
    if (actor->active_in_combat == 0)
        reset_combat_turn_state(actor);
    apply_cough_or_nausea_effect_after_save(actor);
}

/* Spend movement to step actor one square, redraw it, and trigger opportunity attacks. */
void step_combatant_and_redraw(struct game_state *game, struct character *actor,
                               uint8_t direction)
{
    struct grid *grid = game->battlefield;
    uint8_t cost = ((direction & 1) != 0) ? 3 : 2;
    if (cost > actor->combat->movement_left) {
        actor->combat->movement_left = 0;
        return;
    }
    actor->combat->movement_left = (uint8_t)(actor->combat->movement_left - cost);

    uint8_t slot = find_combat_slot_index(grid, actor);
    int8_t old_x = combat_slots[slot].x;
    int8_t old_y = combat_slots[slot].y;
    int8_t new_x = (int8_t)(old_x + direction_dx[direction]);
    int8_t new_y = (int8_t)(old_y + direction_dy[direction]);

    uint8_t scroll_mode = 1;
    if (actor->automatic_turn != 0) {
        scroll_mode = 3;
        if (!is_viewport_cell_in_range((int8_t)(new_x - grid->view_x),
                                      (int8_t)(new_y - grid->view_y))) {
            redraw_combat_viewport(old_x, old_y, 2, 8);
        }
    }

    redraw_combat_slot_cells(0, 0, slot);
    combat_slots[slot].x = new_x;
    combat_slots[slot].y = new_y;
    rebuild_combat_occupancy(grid);
    redraw_combat_viewport(new_x, new_y, scroll_mode, 8);

    actor->combat->direction_updates = 0;
    actor->combat->folded_direction_total = 0;
    dispatch_sound_command(step_sound_command);

    dispatch_adjacent_attacks(game, actor);

    if (actor->active_in_combat != 0 && !is_character_helpless(actor))
        return;
    actor->combat->movement_left = 0;
}

/* Choose a primary or secondary attack selector for an opportunity attacker. */
static uint8_t choose_opportunity_attack_selector(struct character *attacker)
{
    uint8_t pick = (attacker->base_attacks[0].count == 0) ? 2 : 1;
    for (uint8_t k = 1; k <= 2; k++) {
        if (attacker->attacks[k - 1].count > 0)
            pick = k;
    }
    if (attacker->attacks[pick - 1].count == 0)
        attacker->attacks[pick - 1].count = 1;
    return pick;
}

/* Check enemies left behind by a step and run qualifying opportunity attacks. */
void probe_step_opportunity_attacks(struct game_state *game, struct character *mover,
                                    uint8_t step_direction)
{
    struct grid *grid = game->battlefield;
    uint8_t saved_slots[MAX_CANDIDATES + 1] = { 0 };
    uint8_t mover_slot = find_combat_slot_index(grid, mover);

    uint8_t before_count = filter_candidates_by_side(grid, mover, 1);
    if (before_count == 0)
        return;

    for (uint8_t i = 1; i <= before_count; i++)
        saved_slots[i] = filtered_slot_ids[i];

    combat_slots[mover_slot].x = (int8_t)(combat_slots[mover_slot].x + direction_dx[step_direction]);
    combat_slots[mover_slot].y = (int8_t)(combat_slots[mover_slot].y + direction_dy[step_direction]);
    uint8_t after_count = filter_candidates_by_side(grid, mover, 1);
    combat_slots[mover_slot].x = (int8_t)(combat_slots[mover_slot].x - direction_dx[step_direction]);
    combat_slots[mover_slot].y = (int8_t)(combat_slots[mover_slot].y - direction_dy[step_direction]);

    for (uint8_t i = 1; i <= before_count; i++) {
        for (uint8_t j = 1; j <= after_count; j++) {
            if (filtered_slot_ids[j] == saved_slots[i])
                saved_slots[i] = 0;
        }
    }

    for (uint8_t i = 1; i <= before_count; i++) {
        if (saved_slots[i] == 0 || mover->active_in_combat == 0)
            continue;

        struct character *attacker = combat_slots[saved_slots[i]].actor;
        struct effect *unused = NULL;
        if (is_character_helpless(attacker) ||
            !probe_target_with_temp_link(attacker, mover) ||
            effect_list_find(attacker, EFFECT_KEY_PROBE_A, &unused) ||
            effect_list_find(attacker, EFFECT_KEY_PROBE_B, &unused)) {
            continue;
        }

        uint8_t base_dir = attacker->combat->direction;
        bool attacked = false;
        for (int step = base_dir + 6; step <= base_dir + 10 && !attacked; step++) {
            if (attacker->combat->turn_rank <= 0 && attacker->combat->direction_updates != 0) {
                int8_t ax = (int8_t)read_combat_slot_field(grid, attacker, SLOT_FIELD_X);
                int8_t ay = (int8_t)read_combat_slot_field(grid, attacker, SLOT_FIELD_Y);
                int8_t mx = (int8_t)read_combat_slot_field(grid, mover, SLOT_FIELD_X);
                int8_t my = (int8_t)read_combat_slot_field(grid, mover, SLOT_FIELD_Y);
                if (!test_target_in_direction(ax, ay, mx, my, (uint8_t)(step % DIRECTIONS)))
                    continue;
            }

            attacker->combat->attack_selector = choose_opportunity_attack_selector(attacker);
            struct character *saved_target = attacker->combat->target;
            resolve_combat_weapon_attack(game, attacker, mover, true, NULL, &last_attack_hit);
            attacked = true;
            attacker->combat->target = saved_target;

            if (mover->active_in_combat != 0)
                draw_combatant_status_box(mover);
        }
    }
}

/* Return true if both signed coordinates fall within the inclusive 0..6 viewport range. */
bool is_viewport_cell_in_range(int8_t x, int8_t y)
{
    return x >= 0 && x <= TERRAIN_GRID_LIMIT && y >= 0 && y <= TERRAIN_GRID_LIMIT;
}

/* Test whether actor's shape cells are inside (require_all) or intersect the viewport. */
bool is_slot_in_viewport(const struct grid *grid, const struct character *actor,
                         bool require_all)
{
    uint8_t slot = find_combat_slot_index(grid, actor);
    uint8_t shape = combat_slots[slot].shape;
    if (shape == 0)
        return false;

    bool result = true;
    for (uint8_t cell = 0; cell < SHAPE_CELL_COUNT; cell++) {
        int8_t dx = 0;
        int8_t dy = 0;
        if (!read_shape_cell_offset(shape, cell, &dx, &dy))
            continue;

        bool inside = is_viewport_cell_in_range((int8_t)(combat_slot_rel_x[slot] + dx),
                                                (int8_t)(combat_slot_rel_y[slot] + dy));
        if (!inside) {
            result = false;
            if (require_all)
                break;
        } else {
            result = true;
            if (!require_all)
                break;
        }
    }
    return result;
}
