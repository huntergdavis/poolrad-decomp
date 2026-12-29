#include "../common/runtime.h"


#include <assert.h>
#include <stddef.h>

enum {
    POOL_ELIGIBLE_NPC_MARKER = 179,  /* meaning not known yet */
    NUM_CLASS_SLOTS = 8,
    NUM_COMBAT_SIDES = 2,
    HP_RATIO_STEPS = 20,
    HP_RATIO_STEP_PERCENT = 5,
    TURN_RANK_DIE_SIDES = 100
};

/* Return the member's movement rate after applying haste or slow effects. */
static uint8_t effect_adjusted_movement_rate(const struct character *member)
{
    uint8_t value = member->movement_rate;
    struct effect *found = NULL;

    /* Haste takes precedence over slow; doubling keeps only the low byte. */
    if (effect_list_find(member, EFFECT_SLOT_HASTE, &found))
        return (uint8_t)(value << 1);
    if (effect_list_find(member, EFFECT_SLOT_SLOW, &found))
        return (uint8_t)(value >> 1);
    return value;
}

/* Seed min and max from the unadjusted head rate, then bound all haste/slow-adjusted party rates. */
void bound_party_movement_rates(const struct party *party, uint8_t *min_out, uint8_t *max_out)
{
    if (!party || !party->members) {
        *min_out = 0;
        *max_out = 0;
        return;
    }

    uint8_t initial = party->members->movement_rate;
    *max_out = initial;
    *min_out = initial;

    for (struct character *member = party->members; member; member = member->next) {
        uint8_t value = effect_adjusted_movement_rate(member);
        if (value > *max_out)
            *max_out = value;
        if (value < *min_out)
            *min_out = value;
    }
}

/* Pick the party member with the highest combat turn rank, breaking ties with a 1d100 roll. */
struct character *pick_member_by_turn_rank_and_roll(const struct party *party)
{
    uint8_t best_rank = 0;
    uint8_t best_roll = 0;
    struct character *winner = NULL;

    for (struct character *member = party->members; member; member = member->next) {
        if (!member->combat)
            continue;
        uint8_t roll = roll_dice(1, TURN_RANK_DIE_SIDES, &poolrad_random_seed);
        int16_t rank = member->combat->turn_rank;

        if (rank > (int16_t)best_rank)
            best_roll = roll;
        /* Ties in both rank and roll favor the later party member. */
        if (rank >= (int16_t)best_rank && roll >= best_roll) {
            best_roll = roll;
            best_rank = (uint8_t)rank;
            winner = member;
        }
    }

    return best_rank == 0 ? NULL : winner;
}

/* Publish the active party's total current-to-maximum HP ratio rounded down to a multiple of five percent. */
void publish_party_hp_percentage(const struct party *party)
{
    uint16_t total_max_hp = 0;
    uint16_t active_current_hp = 0;

    for (struct character *member = party->members; member; member = member->next) {
        if (member->combat_side != 1)
            continue;
        if (member->active_in_combat != 0)
            active_current_hp = (uint16_t)(active_current_hp + member->current_hp);
        total_max_hp = (uint16_t)(total_max_hp + member->maximum_hp);
    }

    if (total_max_hp != 0) {
        /* Wrapping 16-bit sums and multiply match the original arithmetic. */
        uint16_t five_percent_steps = (uint16_t)((uint16_t)(HP_RATIO_STEPS * active_current_hp) / total_max_hp);
        party_hp_ratio_percent = (uint8_t)(five_percent_steps * HP_RATIO_STEP_PERCENT);
    }
}

/* Return the highest halved movement value among active party members on the opposite combat side from reference. */
uint8_t find_max_halved_movement_on_side(const struct party *party, const struct character *reference)
{
    uint8_t best = 0;

    for (struct character *member = party->members; member; member = member->next) {
        /* Match original OVL_005E_2908 (+2927): call 00BA:23B7(reference) once per visited node. */
        uint8_t target_side = is_character_on_side_zero(reference) ? 1 : 0;
        if ((uint8_t)member->combat_side != target_side || member->active_in_combat == 0)
            continue;

        uint8_t halved = (uint8_t)(double_adjusted_movement_rate(member) >> 1);
        if (halved > best)
            best = halved;
    }

    return best;
}

/* Return whether any party member has a positive level in the indexed class slot. */
bool has_positive_class_level(const struct party *party, int8_t class_index)
{
    assert(class_index >= 0 && class_index < NUM_CLASS_SLOTS);
    if (class_index < 0 || class_index >= NUM_CLASS_SLOTS)
        return false;

    for (struct character *member = party->members; member; member = member->next) {
        if (member->class_levels[class_index] > 0)
            return true;
    }
    return false;
}

/* Count party members whose NPC morale byte is zero or the pool-eligible marker value. */
uint8_t count_pool_eligible_members(const struct party *party)
{
    uint8_t count = 0;

    for (struct character *member = party->members; member; member = member->next) {
        if (member->npc_morale == 0 || member->npc_morale == POOL_ELIGIBLE_NPC_MARKER)
            count++;
    }
    return count;
}

/* Return whether a character is on combat side zero. */
bool is_character_on_side_zero(const struct character *character)
{
    return character->combat_side == 0;
}

/* Count active party members per combat side into the side-count globals. */
void count_active_characters_by_side(const struct party *party)
{
    side_active_character_count[0] = 0;
    side_active_character_count[1] = 0;

    for (struct character *member = party->members; member; member = member->next) {
        if (member->active_in_combat == 0)
            continue;
        /* Only sides 0 and 1 have storage in side_active_character_count. */
        if (member->combat_side >= 0 && member->combat_side < NUM_COMBAT_SIDES)
            side_active_character_count[member->combat_side]++;
    }
}
