#include "../common/runtime.h"



#include <stddef.h>

enum {
    WEAPON_FLAG_SLOT_11 = 0x01,
    WEAPON_FLAG_LAUNCHER = 0x08,
    WEAPON_FLAG_SELF = 0x10,
    WEAPON_FLAG_SLOT_12 = 0x80,
    WEAPON_FLAG_THROWN_MASK = 0x14,
    WEAPON_FLAG_SPECIAL_NONE = 0x0A,
    CANDIDATE_DIRECTION_ALL = 0xFF,
    CANDIDATE_SHAPE_SINGLE = 1,
    TARGET_SEARCH_TRIES = 20,
    CORPSE_TERRAIN = 0x1F,
    FALLBACK_MIN_HP = 8,
    DIRECTION_COUNT = 8
};

/* Clear a combatant's turn rank, pending spell, guard flag, and movement left. */
bool reset_combat_turn_state(struct character *actor)
{
    struct combat_state *state = actor->combat;
    state->turn_rank = 0;
    state->pending_spell_index = 0;
    state->guarding = 0;
    state->movement_left = 0;
    return true;
}

/* Return true if the actor has a readied weapon with range greater than one. */
bool has_ranged_weapon(const struct character *actor)
{
    const struct item *weapon = actor->readied[SLOT_WEAPON];
    if (weapon == NULL)
        return false;
    return item_type_table[weapon->type].range > 1;
}

/* Return true if the actor's ranged weapon carries both flags 0x10 and 0x04. */
bool has_melee_target_override(const struct character *actor)
{
    if (!has_ranged_weapon(actor))
        return false;
    const struct item *weapon = actor->readied[SLOT_WEAPON];
    return (item_type_table[weapon->type].flags & WEAPON_FLAG_THROWN_MASK) == WEAPON_FLAG_THROWN_MASK;
}

/* Select the weapon or ammunition item used to attack, returning true if usable. */
bool select_attack_item(const struct character *actor, struct item **item_out)
{
    const struct item *weapon = actor->readied[SLOT_WEAPON];
    *item_out = NULL;
    uint8_t flags = 0;

    if (weapon != NULL) {
        flags = item_type_table[weapon->type].flags;
        if ((flags & WEAPON_FLAG_SELF) != 0)
            *item_out = (struct item *)weapon;
        if ((flags & WEAPON_FLAG_LAUNCHER) != 0) {
            if ((flags & WEAPON_FLAG_SLOT_11) != 0)
                *item_out = actor->readied[11];
            if ((flags & WEAPON_FLAG_SLOT_12) != 0)
                *item_out = actor->readied[12];
        }
    }

    return *item_out != NULL || flags == WEAPON_FLAG_SPECIAL_NONE;
}

/* Validate weapon range, store the target pointer, and run a weapon attack if able. */
void gate_and_attack_target(struct game_state *game, struct character *attacker,
                            struct character *target, bool *hit_out)
{
    if (has_ranged_weapon(attacker) && !has_melee_target_override(attacker)) {
        show_timed_status_message(game_text(TEXT_CANNOT_USE_RANGED_MELEE));
        return;
    }

    if (!confirm_ally_attack(game, attacker, target))
        return;

    attacker->combat->target = target;
    if (attack_sweep_targets(game, attacker, target)) {
        *hit_out = true;
        return;
    }

    accumulate_folded_direction_delta(game->battlefield, attacker, target);
    resolve_combat_weapon_attack(game, attacker, target, false, NULL, hit_out);
}

/* Enable automatic turn on actor and clear its target if both share a combat side. */
void mark_automatic_and_clear_same_side_target(struct character *actor)
{
    actor->automatic_turn = 1;
    struct character *target = actor->combat->target;
    if (target != NULL && target->combat_side == actor->combat_side)
        actor->combat->target = NULL;
}

/* Attempt turning if the cleric has not tried yet and a valid candidate exists. */
bool attempt_turning_if_eligible(struct character *actor)
{
    if (actor->combat->attempted_turning != 0 || actor->class_levels[LEVEL_CLERIC] <= 0)
        return false;

    struct character *candidate = NULL;
    if (!find_turning_candidate(game_state_current->battlefield, actor, &candidate))
        return false;

    try_turn_undead(game_state_current, actor);
    return true;
}

/* Return true if any candidate for row has a different combat side than the active member. */
bool candidate_side_differs(const struct grid *grid, int8_t x, int8_t y, uint8_t row)
{
    uint8_t radius = spell_table[row].target_radius;
    build_and_sort_combat_candidates(grid, x, y, radius, CANDIDATE_DIRECTION_ALL,
                                     CANDIDATE_SHAPE_SINGLE);

    bool differs = false;
    uint8_t count = combat_candidate_count;
    for (uint8_t i = 1; i <= count; i++) {
        uint8_t expected = is_character_on_side_zero(game_state_current->party.active);
        struct character *actor = combat_slots[combat_candidates[i].slot].actor;
        if ((uint8_t)actor->combat_side != expected)
            differs = true;
    }
    return differs;
}

/* Test whether actor can target candidate using a temporary target link override. */
bool probe_target_with_temp_link(struct character *candidate, struct character *actor)
{
    if (candidate == NULL)
        return false;
    if (candidate == actor)
        return true;

    target_vetoed = false;
    dispatch_effect_sequence(candidate, 1);
    if (!target_vetoed) {
        struct character *saved = actor->combat->target;
        actor->combat->target = candidate;
        dispatch_effect_sequence(actor, 0);
        actor->combat->target = saved;
    }
    return !target_vetoed;
}

/* Return true if condition is excluded from neighbor fallback selection. */
static bool is_fallback_condition_excluded(uint8_t condition)
{
    return (death_slain_conditions[condition >> 3] & (1u << (condition & 7))) != 0;
}

/* Find the lowest-HP adjacent ally, or a corpse marker fallback on terrain 0x1F. */
bool select_neighbor_ally_or_fallback(const struct grid *grid,
                                      const struct character *subject,
                                      struct character **selected_out)
{
    struct character *best_actor = NULL;
    uint8_t best_hp = 0xFF;
    uint8_t fallback_index = 0;

    int8_t base_x = (int8_t)read_combat_slot_field(grid, subject, SLOT_FIELD_X);
    int8_t base_y = (int8_t)read_combat_slot_field(grid, subject, SLOT_FIELD_Y);

    for (uint8_t dir = 0; dir <= DIRECTION_COUNT; dir++) {
        int8_t cx = (int8_t)(base_x + direction_dx[dir]);
        int8_t cy = (int8_t)(base_y + direction_dy[dir]);
        uint8_t terrain = 0;
        uint8_t occupant = 0;
        read_combat_cell(grid, cx, cy, &terrain, &occupant);

        if (occupant != 0) {
            struct character *other = combat_slots[occupant].actor;
            *selected_out = other;
            if (other->combat_side != subject->combat_side)
                continue;
            if (other->current_hp >= other->maximum_hp)
                continue;

            bool self_hurt = (other == subject && other->current_hp < other->maximum_hp / 2);
            if (other->current_hp < best_hp || self_hurt) {
                best_actor = other;
                best_hp = other->current_hp;
            }
        } else if (terrain == CORPSE_TERRAIN) {
            for (uint8_t i = 1; i <= combat_marker_count; i++) {
                struct character *marker_actor = combat_markers[i].actor;
                if (marker_actor == NULL)
                    continue;
                if (is_fallback_condition_excluded(marker_actor->condition))
                    continue;
                if (combat_markers[i].x == cx && combat_markers[i].y == cy)
                    fallback_index = i;
            }
        }
    }

    if (best_hp >= FALLBACK_MIN_HP && fallback_index != 0)
        *selected_out = combat_markers[fallback_index].actor;
    else
        *selected_out = best_actor;

    return *selected_out != NULL;
}

/* Keep actor's current target if still valid, or clear it before searching. */
static bool validate_existing_target(struct character *actor, bool force_new)
{
    struct character *target = actor->combat->target;
    bool keep = false;

    if (!force_new) {
        if (target == NULL) {
            keep = true;
        } else if (target->combat_side != actor->combat_side &&
                   target->active_in_combat != 0 &&
                   probe_target_with_temp_link(target, actor)) {
            keep = true;
        }
    }

    if (!keep)
        actor->combat->target = NULL;
    return actor->combat->target != NULL;
}

/* Clear a rejected filtered slot and report whether any candidates remain. */
static void drop_filtered_candidate(uint8_t index, uint8_t *count)
{
    filtered_slot_ids[index] = 0;
    for (uint8_t i = 1; i <= *count; i++) {
        if (filtered_slot_ids[i] != 0)
            return;
    }
    *count = 0;
}

/* Retain the current target if still eligible, or randomly pick a new one in radius. */
bool retain_or_select_combat_target(struct grid *grid, struct character *actor,
                                    uint8_t radius, bool allow_bypass, bool force_new)
{
    bool found = validate_existing_target(actor, force_new);
    bool tried_second_pass = false;
    uint8_t pass = 0;

    while (!found && !tried_second_pass) {
        tried_second_pass = (pass != 0);
        if (pass != 0 && !force_new)
            grid->selecting_target = 1;

        uint8_t tries = TARGET_SEARCH_TRIES;
        uint8_t count = filter_candidates_by_side(grid, actor, radius);

        while (tries > 0 && !found && count > 0) {
            tries = (uint8_t)(tries - 1);
            uint8_t pick = roll_dice(1, count, &poolrad_random_seed);
            if (filtered_slot_ids[pick] == 0)
                continue;

            struct character *candidate = combat_slots[filtered_slot_ids[pick]].actor;
            bool accept = (allow_bypass && grid->selecting_target != 0) ||
                          probe_target_with_temp_link(candidate, actor);

            if (accept) {
                actor->combat->target = candidate;
                found = true;
            } else {
                drop_filtered_candidate(pick, &count);
            }
        }

        if (pass == 0)
            pass = 1;
    }

    grid->selecting_target = 0;
    return found;
}
