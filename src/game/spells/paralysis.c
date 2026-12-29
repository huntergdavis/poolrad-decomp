#include "../common/runtime.h"
#include <assert.h>




enum {
    EFFECT_KEY_PARALYSIS = 0x34,
    EFFECT_KEY_REMOVED_BEFORE_PARALYSIS = 0x52, /* meaning not known yet */
    PARALYSIS_PARAM = 12,
    PARALYSIS_FIXED_DURATION = 63,
    PARALYSIS_IMMUNE_RACE = 2, /* race identity not known yet */
    PARALYSIS_BONUS_RACE = 7,  /* race identity not known yet */
    PARALYSIS_SIDE_CROWD_THRESHOLD = 6,
    PARALYSIS_RACE_BONUS = 2,
    HOLD_SAVE_CATEGORY = 4,
    HELPLESS_KEY_COUNT = 4
};

/* Roll a saving throw for the actor's combat target and apply paralysis on failure. */
void announce_paralysis_and_request_effect(const struct character *member, uint16_t duration)
{
    effect_target_character = member->combat->target;
    if (roll_and_test_indexed_save_threshold(effect_target_character, 0, 0))
        return;

    display_message(effect_target_character, game_text(TEXT_PARALYZED), true);
    effect_list_append(effect_target_character, EFFECT_KEY_PARALYSIS, duration, PARALYSIS_PARAM, 0);
}

/* Roll a paralysis duration from the selected profile and apply paralysis to the combat target. */
void apply_rolled_paralysis(const struct character *member, enum paralysis_roll_kind kind)
{
    uint16_t duration = 0;
    if (kind == PARALYSIS_ROLL_2D8) {
        duration = roll_dice(2, 8, &poolrad_random_seed);
    } else if (kind == PARALYSIS_ROLL_1D9_PLUS_10) {
        duration = (uint16_t)(roll_dice(1, 9, &poolrad_random_seed) + 10);
    } else {
        assert(false && "unknown paralysis roll kind");
        return;
    }

    announce_paralysis_and_request_effect(member, duration);
}

/* Paralyze the actor's combat target for 63 rounds unless its race code is 2. */
void apply_race_gated_paralysis(const struct character *member)
{
    const struct character *target = member->combat->target;
    if (target->race != PARALYSIS_IMMUNE_RACE)
        announce_paralysis_and_request_effect(member, PARALYSIS_FIXED_DURATION);
}

/* Apply class-level hold effects to active opposing party members. */
void apply_hold_effect_to_party_by_class(const struct game_state *game,
                                         const struct character *source)
{
    for (struct character *node = game->party.members; node != NULL; node = node->next) {
        if (!node->active_in_combat)
            continue;
        if (node->combat_side != is_character_on_side_zero(source))
            continue;

        bool saved = roll_and_test_indexed_save_threshold(node, HOLD_SAVE_CATEGORY, 0);
        int8_t level = node->highest_class_level;
        if (level >= 0 && level <= 3) {
            attach_effect_with_replacement(node, EFFECT_KEY_PARALYSIS, 0, PARALYSIS_PARAM, 0,
                                           true, (uint8_t)saved, game_text(TEXT_PARTY_EFFECT_HOLD_A));
        } else if (level == 4 || level == 5) {
            attach_effect_with_replacement(node, EFFECT_SLOT_CURSE, 0, PARALYSIS_PARAM, 0,
                                           true, (uint8_t)saved, game_text(TEXT_PARTY_EFFECT_HOLD_B));
        }
    }
}

/* Compute the paralysis save bonus from side crowding and race code. */
static uint8_t paralysis_save_bonus(const struct character *member)
{
    uint8_t bonus = 0;
    assert(member->combat_side >= 0 && member->combat_side < 2);
    if (side_active_character_count[member->combat_side] >= PARALYSIS_SIDE_CROWD_THRESHOLD)
        bonus = (uint8_t)(bonus + 1);
    if (member->race == PARALYSIS_BONUS_RACE)
        bonus = (uint8_t)(bonus + PARALYSIS_RACE_BONUS);
    return bonus;
}

/* Remove the pre-paralysis effect from party members and stage paralysis against active opposing members. */
void remove_key_and_stage_effect_on_party(const struct game_state *game,
                                          const struct character *source)
{
    for (struct character *node = game->party.members; node != NULL; node = node->next) {
        effect_list_remove(node, EFFECT_KEY_REMOVED_BEFORE_PARALYSIS, NULL);
        if (!node->active_in_combat)
            continue;
        if (node->combat_side != is_character_on_side_zero(source))
            continue;

        uint8_t bonus = paralysis_save_bonus(node);
        bool saved = roll_and_test_indexed_save_threshold(node, 0, bonus);
        uint16_t duration = roll_dice(1, 4, &poolrad_random_seed);
        attach_effect_with_replacement(node, EFFECT_KEY_PARALYSIS, duration, PARALYSIS_PARAM, 0,
                                       true, (uint8_t)saved, game_text(TEXT_PARTY_EFFECT_PARALYZED));
    }
}

/* Return true if the character has any of the four helpless condition effects. */
bool is_character_helpless(const struct character *member)
{
    bool helpless = false;
    struct effect *found = NULL;
    for (int i = 0; i < HELPLESS_KEY_COUNT; i++) {
        if (effect_list_find(member, helpless_blocked_codes[i+1], &found))
            helpless = true;
    }
    return helpless;
}
