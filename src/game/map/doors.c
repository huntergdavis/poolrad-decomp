#include "map.h"
#include "map_services.h"
#include "shared/shared.h"
#include "spells/spells_b.h"

enum { LOCK_PICK_SKILL = 1, PERCENTILE_DIE = 100, ONE_DIE = 1 };

/* Clear the door state on one side of an in-bounds square without wrapping. */
void clear_door_state(struct map *map, int x, int y, enum direction side)
{
    if (!map || !is_in_map_grid(x, y))
        return;
    if (side != NORTH && side != EAST && side != SOUTH && side != WEST)
        return;

    unsigned mask = (unsigned)DOOR_STATE_MASK << (unsigned)side;
    map->doors[y][x] &= (uint8_t)~mask;
}

/* Open the party's side first, then the far side if it is in the map. */
static void open_both_sides(struct game_state *game)
{
    const struct party *party = &game->party;
    open_door(&game->map, party->x, party->y, party->facing);
    int x, y;
    if (square_beyond(party, &x, &y))
        open_door(&game->map, x, y, opposite_direction(party->facing));
}

struct bash_chance {
    int winning_faces;
    uint8_t sides;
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
            int roll = roll_dice(ONE_DIE, chance.sides, &game_random_seed);
            success = roll <= chance.winning_faces;
        } else if (stuck_fast) {
            /* Even if the next member succeeds, Bash stays off the menu. */
            game->bash_menu_enabled = 0;
        }
    }
    if (success)
        open_both_sides(game);
    return success;
}

/* Try picking the lock, then disable Pick even if nobody tried. */
bool try_pick_door(struct game_state *game, uint8_t *pick_enabled)
{
    bool picked = false;
    for (const struct character *member = game->party.members; member; member = member->next) {
        /* Even a member who is down uses a roll. */
        int roll = roll_dice(ONE_DIE, PERCENTILE_DIE, &game_random_seed);
        if (roll <= member->thief_skills[LOCK_PICK_SKILL] && member->condition == CONDITION_UP) {
            picked = true;
            break;
        }
    }

    *pick_enabled = 0;
    if (picked)
        open_both_sides(game);
    return picked;
}

/* Spending the first Knock permits the step but does not open either side. */
bool consume_knock_spell(const struct game_state *game)
{
    struct character *caster = find_party_member_with_spell(game, SPELL_KNOCK);
    if (!caster)
        return false;

    uint8_t slot = find_memorized_spell_index(caster, SPELL_KNOCK);
    if (slot >= sizeof caster->memorized_spells / sizeof caster->memorized_spells[0])
        return false;
    caster->memorized_spells[slot] = 0;
    return true;
}
