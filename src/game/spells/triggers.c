#include "../common/runtime.h"
#include <assert.h>




enum {
    EFFECT_KEY_19 = 0x19, /* meaning not known yet */
    EFFECT_KEY_3A = 0x3A, /* meaning not known yet */
    EFFECT_KEY_3B = 0x3B, /* meaning not known yet */
    EFFECT_KEY_4A = 0x4A, /* meaning not known yet */
    EFFECT_KEY_4B = 0x4B, /* meaning not known yet */
    EFFECT_KEY_62 = 0x62, /* meaning not known yet */
    EFFECT_PARAM_DEFAULT = 0xFF, /* meaning not known yet */
    EFFECT_19_DURATION = 1,
    EFFECT_19_PARAM = 0x0C,
    EFFECT_3B_DURATION = 3,
    EFFECT_4B_DURATION = 0xCF,
    EFFECT_19_ROLL_LIMIT = 95,
    STRENGTH_BELOW_TRIGGER = 19,
    NOTICE_COLOR = 10,
    NOTICE_DELAY = 1
};

/* Append one of the predefined fixed effect trigger payloads to the character. */
void append_fixed_effect(struct character *member, enum fixed_effect_kind kind)
{
    assert(kind == FIXED_EFFECT_KEY_19 || kind == FIXED_EFFECT_KEY_62);
    if (kind == FIXED_EFFECT_KEY_19)
        effect_list_append(member, EFFECT_KEY_19, EFFECT_19_DURATION, EFFECT_19_PARAM, 0);
    else
        effect_list_append(member, EFFECT_KEY_62, 0, EFFECT_PARAM_DEFAULT, 0);
}

/* Roll 1d100 and append effect 0x19 when the roll is at most 95. */
void append_effect_19_on_roll(struct character *member)
{
    if (roll_dice(1, 100, &poolrad_random_seed) <= EFFECT_19_ROLL_LIMIT)
        effect_list_append(member, EFFECT_KEY_19, EFFECT_19_DURATION, EFFECT_19_PARAM, 0);
}

/* Attach paired effects linking the character and its combat target. */
void attach_linked_pair_effects(struct character *member)
{
    effect_target_character = member->combat->target;
    uint8_t slot = find_combat_slot_index(current_game.battlefield, effect_target_character);
    effect_list_append(member, EFFECT_KEY_4B, EFFECT_4B_DURATION, slot, 1);
    effect_list_append(effect_target_character, EFFECT_KEY_3A, 0, EFFECT_PARAM_DEFAULT, 0);
    effect_dispatch(EFFECT_KEY_3A, effect_target_character, NULL, false);
}

/* Append effect 0x3B if neither effect 0x62 nor effect 0x3B is already present. */
void append_effect_3b_if_absent(struct character *member)
{
    struct effect *found = NULL;
    if (effect_list_find(member, EFFECT_KEY_62, &found))
        return;
    if (effect_list_find(member, EFFECT_KEY_3B, &found))
        return;

    effect_list_append(member, EFFECT_KEY_3B, EFFECT_3B_DURATION, EFFECT_PARAM_DEFAULT, 1);
}

/* Clean up or advance a slot-linked effect and its paired combatant state. */
void update_slot_linked_effect(struct character *member, struct effect *effect, bool removing)
{
    effect_target_character = combat_slots[effect->parameter].actor;
    bool paired_active = !removing &&
                         member->active_in_combat != 0 &&
                         effect_target_character->active_in_combat != 0;

    if (!paired_active) {
        effect_list_remove(effect_target_character, EFFECT_KEY_3A, NULL);
        if (!removing) {
            effect->trigger_on_removal = 0;
            effect_list_remove(member, EFFECT_KEY_4A, effect);
        }
        return;
    }

    member->attacks[0].count = 1;
    member->attacks[1].count = 0;
    member->attacks[0].dice = 3;
    member->attacks[0].sides = 4;

    bool attack_flag = false;
    resolve_combat_weapon_attack(&current_game, member, effect_target_character, true, NULL, &attack_flag);
    (void)reset_combat_turn_state(member);

    if (effect_target_character->active_in_combat == 0)
        effect_list_remove(member, EFFECT_KEY_4A, effect);
}

/* Link and announce paired effects between a character and its target when Strength is below 19. */
void trigger_linked_pair_if_strength_below_19(struct character *member)
{
    effect_target_character = member->combat->target;
    if (effect_target_character->abilities.strength >= STRENGTH_BELOW_TRIGGER)
        return;

    uint8_t slot = find_combat_slot_index(current_game.battlefield, effect_target_character);
    effect_list_append(member, EFFECT_KEY_4A, 0, slot, 1);
    effect_list_append(effect_target_character, EFFECT_KEY_3A, 0, EFFECT_PARAM_DEFAULT, 0);
    effect_dispatch(EFFECT_KEY_3A, effect_target_character, NULL, false);
    show_character_message(effect_target_character, game_text(TEXT_TRIGGER_LINKED_PAIR),
                                  NOTICE_COLOR, NOTICE_DELAY);
}
