#include "../common/runtime.h"
#include <assert.h>
#include <stddef.h>



enum {
    MEMORIZED_SPELL_SLOTS = 21,
    SPELL_SLOT_MISSING = -1,
    LOCK_PICK_SKILL = 1,
    PERCENTILE_DIE = 100
};

struct bash_chance {
    int winning_faces;
    int sides;
    bool automatic;
};

static const struct bash_chance no_chance = {0};
static const struct bash_chance one_in_six = {1, 6, false};
static const struct bash_chance two_in_six = {2, 6, false};
static const struct bash_chance three_in_six = {3, 6, false};
static const struct bash_chance four_in_six = {4, 6, false};
static const struct bash_chance five_in_six = {5, 6, false};
static const struct bash_chance seven_in_eight = {7, 8, false};
static const struct bash_chance certain = {.automatic = true};

/* Clear the two door-state bits on one side of a map square. */
void clear_door_state(struct map *map, int x, int y, enum direction side)
{
    uint8_t side_mask;

    if (side != NORTH && side != EAST && side != SOUTH && side != WEST)
        return;

    /* The original did not bounds-check x or y here. */
    assert(map != NULL);
    assert(is_in_map_grid(x, y));

    side_mask = (uint8_t)(DOOR_STATE_MASK << (unsigned)side);
    map->doors[y][x] = (uint8_t)(map->doors[y][x] & (uint8_t)~side_mask);
}

/* Opens the door on one side of a map square. */
void open_door(struct map *map, int x, int y, enum direction side)
{
    unsigned shift;
    uint8_t side_mask;

    if (x < 0 || x >= MAP_SIZE || y < 0 || y >= MAP_SIZE) {
        return;
    }

    if (side != NORTH && side != EAST && side != SOUTH && side != WEST) {
        return;
    }

    shift = (unsigned)side;
    side_mask = (uint8_t)(DOOR_STATE_MASK << shift);
    map->doors[y][x] = (uint8_t)((map->doors[y][x] & (uint8_t)~side_mask) |
                                 ((unsigned)DOOR_OPEN << shift));
}

/* How likely is this party member to force the door open? */
static struct bash_chance chance_to_bash(const struct character *member, bool stuck_fast)
{
    int strength = member->abilities.strength;
    if (stuck_fast) {
        /* Strength 18/91 is the first chance; only 25 needs no roll. */
        if (strength == 18) {
            int extra = member->abilities.exceptional_strength;
            if (extra >= 91 && extra <= 99) return one_in_six;
            if (extra == 100) return two_in_six;
        }
        if (strength == 19 || strength == 20) return three_in_six;
        if (strength == 21 || strength == 22) return four_in_six;
        if (strength == 23) return five_in_six;
        if (strength == 24) return seven_in_eight;
        if (strength == 25) return certain;
        return no_chance;
    }

    /* On other doors the chances stop at 18/100, even for stronger members. */
    if (strength >= 3 && strength <= 7) return one_in_six;
    if (strength >= 8 && strength <= 15) return two_in_six;
    if (strength == 16 || strength == 17) return three_in_six;
    if (strength == 18) {
        int extra = member->abilities.exceptional_strength;
        if (extra <= 50) return three_in_six;
        if (extra <= 99) return four_in_six;
        if (extra == 100) return five_in_six;
    }
    return no_chance;
}

/* Let the party try in order until someone forces the door open. */
bool bash_door(struct game_state *game)
{
    const struct party *party = &game->party;
    bool success = false;
    for (const struct character *member = party->members; member && !success; member = member->next) {
        enum door_state state = map_door_state(&game->map, party->x, party->y, party->facing);
        bool stuck_fast = state == DOOR_HELD_FAST;
        struct bash_chance chance = chance_to_bash(member, stuck_fast);
        if (chance.automatic) {
            success = true;
        } else if (chance.sides) {
            int roll = roll_dice(1, chance.sides, &poolrad_random_seed);
            success = roll <= chance.winning_faces;
        } else if (stuck_fast) {
            /* Even if the next member succeeds, Bash stays off the menu. */
            game->bash_menu_enabled = 0;
        }
    }
    if (!success)
        return false;

    open_door(&game->map, party->x, party->y, party->facing);
    int x, y;
    if (square_beyond(party, &x, &y))
        open_door(&game->map, x, y, opposite_direction(party->facing));
    return true;
}

/* Give each party member a chance to pick the lock, then retire the menu option. */
bool try_pick_door(struct game_state *game, uint8_t *pick_enabled)
{
    const struct party *party = &game->party;
    bool picked = false;

    for (const struct character *member = party->members; member; member = member->next) {
        /* Even a member who is down uses a roll. */
        int roll = roll_dice(1, PERCENTILE_DIE, &poolrad_random_seed);
        if (roll <= member->thief_skills[LOCK_PICK_SKILL] && member->condition == CONDITION_UP) {
            picked = true;
            break;
        }
    }

    *pick_enabled = 0;
    if (!picked)
        return false;

    open_door(&game->map, party->x, party->y, party->facing);
    int x, y;
    if (square_beyond(party, &x, &y))
        open_door(&game->map, x, y, opposite_direction(party->facing));
    return true;
}

/* Return the index of the first memorized slot holding spell_id, or -1 if absent. */
static int find_memorized_spell_slot(const struct character *member, uint8_t spell_id)
{
    for (int i = 0; i < MEMORIZED_SPELL_SLOTS; i++) {
        if (member->memorized_spells[i] == spell_id)
            return i;
    }
    return SPELL_SLOT_MISSING;
}

/* Find the first party member who has the given spell memorized. */
struct character *find_member_with_memorized_spell(struct character *members, uint8_t spell_id)
{
    for (struct character *member = members; member; member = member->next) {
        if (find_memorized_spell_slot(member, spell_id) != SPELL_SLOT_MISSING)
            return member;
    }
    return NULL;
}

/* Spend the first memorized Knock spell found in the party. */
bool consume_knock_spell(struct character *members)
{
    struct character *caster = find_member_with_memorized_spell(members, SPELL_KNOCK);
    if (!caster)
        return false;

    int slot = find_memorized_spell_slot(caster, SPELL_KNOCK);
    /* The original did not re-check for a miss here and would write past the array. */
    assert(slot != SPELL_SLOT_MISSING);
    caster->memorized_spells[slot] = 0;
    return true;
}
