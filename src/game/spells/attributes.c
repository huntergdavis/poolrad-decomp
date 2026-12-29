#include "../common/runtime.h"
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>







enum {
    CON_BOOST_DURATION = 0xA8C0,
    CON_STAGE_DURATION = 0x003C,
    CON_STAGE_FOLLOWUP_EFFECT = 0x3E,
    CON_HIGH_THRESHOLD = 15,
    CON_FIGHTER_CAP_THRESHOLD = 17,
    CON_MAX_STAGE_THRESHOLD = 20,
    CLASS_SLOT_COUNT = 8,
    CHARISMA_CAP = 25,
    ATTRIBUTE_MESSAGE_COLOR = 10,
    EFFECT_SAVE_CATEGORY_CONSTITUTION_A = 0,
    EFFECT_SAVE_CATEGORY_CONSTITUTION_B = 2,
    EFFECT_SAVE_CATEGORY_CONSTITUTION_C = 4
};

/* Announce and schedule the Constitution boost. */
void show_notice_and_request_constitution_boost(struct character *target)
{
    show_character_message(target, game_text(TEXT_CON_BOOST_NOTICE),
                                  ATTRIBUTE_MESSAGE_COLOR, 1);
    effect_list_append(target, EFFECT_SLOT_CONSTITUTION_BOOST,
                       CON_BOOST_DURATION, 0xFF, 1);
}

/* Sum per-class weights used to scale the Constitution HP adjustment. */
static uint8_t compute_constitution_weight(const struct character *target)
{
    uint8_t weight = 0;
    uint8_t constitution = target->abilities.constitution;

    for (uint8_t class_index = 0; class_index < CLASS_SLOT_COUNT; ++class_index) {
        int8_t level = target->class_levels[class_index];
        if (level <= 0)
            continue;
        if (class_index == LEVEL_FIGHTER)
            weight = (uint8_t)(weight +
                               (uint8_t)((constitution - CON_HIGH_THRESHOLD) * level));
        else if (constitution > CON_HIGH_THRESHOLD)
            weight = (uint8_t)(weight + (uint8_t)(level * 2));
        else
            weight = (uint8_t)(weight + (uint8_t)level);
    }

    return (weight == 0) ? 1 : weight;
}

/* Raise Constitution, then schedule a follow-up at 20 or check for an HP increase. */
void constitution_boost_effect_stage(struct character *target)
{
    show_character_message(target, game_text(TEXT_CON_BOOST_STAGE),
                                  ATTRIBUTE_MESSAGE_COLOR, 1);
    target->abilities.constitution = (uint8_t)(target->abilities.constitution + 1);

    if (target->abilities.constitution >= CON_MAX_STAGE_THRESHOLD) {
        effect_list_append(target, CON_STAGE_FOLLOWUP_EFFECT,
                           CON_STAGE_DURATION, 0xFF, 1);
        return;
    }

    uint8_t delta = (uint8_t)(target->maximum_hp - target->hp_seed);
    if (target->abilities.constitution < CON_HIGH_THRESHOLD)
        return;

    uint8_t weight = compute_constitution_weight(target);
    delta = (uint8_t)(delta / weight);

    if (target->abilities.constitution >= CON_FIGHTER_CAP_THRESHOLD &&
        target->class_levels[LEVEL_FIGHTER] <= 0) {
        return;
    }

    target->maximum_hp = (uint8_t)(target->maximum_hp + delta);
    target->current_hp = (uint8_t)(target->current_hp + delta);
}

/* Set the target's Charisma to the score stored by Friends. */
void friends_charisma_payload_copy(struct character *target, const struct effect *node)
{
    target->abilities.charisma = node->parameter;
}

/* Look up the Constitution save bonus; return false if no bracket applies. */
static bool lookup_constitution_save_bonus(uint8_t constitution, uint8_t *bonus_out)
{
    if (constitution >= 4 && constitution <= 6) {
        *bonus_out = 1;
        return true;
    }
    if (constitution >= 7 && constitution <= 10) {
        *bonus_out = 2;
        return true;
    }
    if (constitution >= 11 && constitution <= 13) {
        *bonus_out = 3;
        return true;
    }
    if (constitution >= 14 && constitution <= 17) {
        *bonus_out = 4;
        return true;
    }
    if (constitution >= 18 && constitution <= 20) {
        *bonus_out = 5;
        return true;
    }
    return false;
}

/* Add the Constitution saving-throw bonus for the active save category. */
void apply_constitution_save_bonus(const struct character *target, bool for_categories_2_4)
{
    bool applies = for_categories_2_4
        ? (saving_throw_category == EFFECT_SAVE_CATEGORY_CONSTITUTION_B ||
           saving_throw_category == EFFECT_SAVE_CATEGORY_CONSTITUTION_C)
        : (saving_throw_category == EFFECT_SAVE_CATEGORY_CONSTITUTION_A);

    if (!applies)
        return;

    uint8_t bonus = 0;
    /* Constitution scores outside 4–20 have no defined saving-throw bonus. */
    if (!lookup_constitution_save_bonus(target->abilities.constitution, &bonus))
        assert(false && "constitution outside 4..20 uses uninitialized stack byte in original");

    saving_throw_roll = (uint8_t)(saving_throw_roll + bonus);
}

/* Cast Friends: raise the target's Charisma by 2d4 (capped at 25) and attach the effect. */
void cast_friends_spell(void)
{
    struct character *target = spell_target_list[1];
    uint8_t old_charisma = target->abilities.charisma;
    uint8_t boosted = (uint8_t)(old_charisma + roll_dice(2, 4, &poolrad_random_seed));
    if (boosted > CHARISMA_CAP)
        boosted = CHARISMA_CAP;
    target->abilities.charisma = boosted;

    apply_spell_to_target_list(current_game.current_spell, old_charisma, 1, 0, 0,
                               game_text(TEXT_FRIENDS_CHARISMA_MSG));
}
