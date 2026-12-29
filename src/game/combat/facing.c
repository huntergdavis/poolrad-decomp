#include "../common/runtime.h"


#include <stddef.h>

enum {
    DIRECTION_COUNT = 8,
    MAX_FOLDED_DELTA = 4,
    DIR_ITEM_SPECIAL_A = 7,
    DIR_ITEM_SPECIAL_B = 8,
    DIR_ITEM_RANGE_MIN = 0x23,
    DIR_ITEM_RANGE_MAX = 0x25,
    MOVEMENT_ITEM_TYPE_REQUIRED = 0x32
};

/* Return the first direction from 0 upward accepted for first looking at second. */
uint8_t find_first_direction_between(const struct grid *grid,
                                     const struct character *first,
                                     const struct character *second)
{
    int8_t fx = (int8_t)read_combat_slot_field(grid, first, SLOT_FIELD_X);
    int8_t fy = (int8_t)read_combat_slot_field(grid, first, SLOT_FIELD_Y);
    int8_t sx = (int8_t)read_combat_slot_field(grid, second, SLOT_FIELD_X);
    int8_t sy = (int8_t)read_combat_slot_field(grid, second, SLOT_FIELD_Y);

    uint8_t direction = 0;
    for (;;) {
        if (test_target_in_direction(fx, fy, sx, sy, direction))
            return direction;
        /* Original wraps byte past 255 without an upper bound. */
        direction = (uint8_t)(direction + 1);
    }
}

/* Increment a combatant's direction update count and add the folded turn delta. */
void accumulate_folded_direction_delta(const struct grid *grid,
                                       struct character *actor,
                                       const struct character *other)
{
    struct combat_state *state = actor->combat;
    state->direction_updates = (uint8_t)(state->direction_updates + 1);

    uint8_t dir = find_first_direction_between(grid, actor, other);
    /* Match original byte narrowing before folding (> 4 becomes 8 - delta mod 256). */
    uint8_t delta = (uint8_t)(((int)dir - (int)state->direction + DIRECTION_COUNT) % DIRECTION_COUNT);
    if (delta > MAX_FOLDED_DELTA)
        delta = (uint8_t)(DIRECTION_COUNT - delta);

    state->folded_direction_total = (uint8_t)(((uint16_t)state->folded_direction_total + delta) % DIRECTION_COUNT);
}

/* Adjust the bonus counter when halved candidate distance exceeds the range term. */
void add_directional_distance_bonuses(const struct grid *grid,
                                      struct character *actor,
                                      const struct character *target,
                                      uint8_t *bonus_out)
{
    int8_t current = (int8_t)read_halved_candidate_distance(grid, actor, target);
    int8_t adjusted = current;

    if (has_ranged_weapon(actor)) {
        uint8_t weapon_type = actor->readied[SLOT_WEAPON]->type;
        uint8_t range = item_type_table[weapon_type].range;
        adjusted = (int8_t)((uint8_t)(range - 1) / 3);
    }

    if (current > adjusted) {
        current = (int8_t)(current - adjusted);
        *bonus_out = (uint8_t)(*bonus_out + 2);
    }
    if (current > adjusted)
        *bonus_out = (uint8_t)(*bonus_out + 3);
}

/* Test whether actor's readied weapon permits directional matching. */
static bool weapon_allows_direction_match(const struct character *actor)
{
    const struct item *weapon = actor->readied[SLOT_WEAPON];
    if (weapon == NULL)
        return true;

    uint8_t type = weapon->type;
    return type == DIR_ITEM_SPECIAL_A ||
           type == DIR_ITEM_SPECIAL_B ||
           (type >= DIR_ITEM_RANGE_MIN && type <= DIR_ITEM_RANGE_MAX);
}

/* Return true if the attacker passes equipment gates and the search matches the defender's direction. */
bool test_gated_direction_match(const struct grid *grid,
                                const struct character *attacker,
                                const struct character *defender)
{
    bool allowed = false;
    if (attacker->class_levels[LEVEL_THIEF] > 0) {
        const struct item *move_item = attacker->readied[SLOT_MOVEMENT_ITEM];
        if (move_item == NULL || move_item->type == MOVEMENT_ITEM_TYPE_REQUIRED)
            allowed = weapon_allows_direction_match(attacker);
    }

    if (!allowed || defender->combat->direction_updates <= 1)
        return false;

    uint8_t found = find_first_direction_between(grid, attacker, defender);
    return found == defender->combat->direction;
}

/* Update a combatant's facing direction and optionally redraw and notify observers. */
void update_combatant_direction(struct grid *grid, struct character *actor,
                                uint8_t new_direction, uint8_t force_notify, uint8_t skip_notify)
{
    uint8_t slot = find_combat_slot_index(grid, actor);
    if (!is_slot_in_viewport(grid, actor, true)) {
        uint8_t x = read_combat_slot_field(grid, actor, SLOT_FIELD_X);
        uint8_t y = read_combat_slot_field(grid, actor, SLOT_FIELD_Y);
        redraw_combat_viewport((int8_t)x, (int8_t)y, 3, 8);
    }

    uint8_t old_direction = actor->combat->direction;
    if ((new_direction >> 2) != (old_direction >> 2) || force_notify != 0 || skip_notify != 0)
        redraw_combat_slot_cells(0, 0, slot);

    if (actor->combat->direction != new_direction)
        actor->combat->direction = new_direction;

    if (skip_notify != 0 || !is_slot_in_viewport(grid, actor, true))
        return;

    draw_picture_pair_bitmap(actor->party_slot, force_notify, new_direction,
                             combat_slot_rel_x[slot], combat_slot_rel_y[slot]);
    flush_dirty_spans();
}
