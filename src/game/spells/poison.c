#include "../common/runtime.h"



enum {
    EFFECT_KEY_POISON = 0x37,
    EFFECT_KEY_SLOW_POISON_CLEANUP = 0x0F,
    EFFECT_KEY_SLOW_POISON_TRIGGER = 0x4E,
    EFFECT_DEFAULT_PARAM = 0xFF, /* meaning not known yet */
    SLOW_POISON_DURATION = 10,
    SLOW_POISON_BLOCKED_CONDITION = 1, /* meaning not known yet */
    CONDITION_DEAD = 6,
    NOTICE_COLOR = 10,
    NOTICE_DELAY = 0
};

/* Announce Slow Poison cleanup if poisoned and remove the poison effect. */
void slow_poison_gated_cleanup(struct game_state *game, struct character *member)
{
    struct effect *found = NULL;
    if (effect_list_find(member, EFFECT_KEY_POISON, &found)) {
        set_incapacitation_status(game, member, CONDITION_DEAD,
                                  game_text(TEXT_POISON_SLOWED_CLEANUP));
    }

    effect_removal_blocked = 1;
    effect_list_remove(member, EFFECT_KEY_SLOW_POISON_CLEANUP, NULL);
    effect_removal_blocked = 0;
}

/* Roll a poison saving throw for the actor's combat target and apply lethal poison on failure. */
void apply_poison_save_failure_effect(struct game_state *game, const struct character *member,
                                      uint8_t save_modifier)
{
    effect_target_character = member->combat->target;
    if (roll_and_test_indexed_save_threshold(effect_target_character, 0, save_modifier))
        return;

    show_character_message(effect_target_character, game_text(TEXT_POISON_SAVE_FAILED),
                                  NOTICE_COLOR, NOTICE_DELAY);
    delay_by_calibration();

    effect_list_append(effect_target_character, EFFECT_KEY_POISON, 0, EFFECT_DEFAULT_PARAM, 0);
    set_incapacitation_status(game, effect_target_character, CONDITION_DEAD,
                              game_text(TEXT_POISON_LETHAL));
}

/* Apply poison with the specified save modifier. */
void apply_poison_with_modifier(struct game_state *game, const struct character *member,
                              uint8_t save_modifier)
{
    apply_poison_save_failure_effect(game, member, save_modifier);
}

/* Cast Slow Poison on the selected spell target if poisoned and still up. */
void spell_slow_poison(struct game_state *game)
{
    struct character *target = spell_target_list[1];
    if (target->condition == SLOW_POISON_BLOCKED_CONDITION) {
        spell_target_list[1] = NULL;
        return;
    }

    struct effect *found = NULL;
    if (!effect_list_find(target, EFFECT_KEY_POISON, &found))
        return;

    if (target->current_hp == 0)
        target->current_hp = 1;

    apply_spell_to_target_list(game->current_spell, EFFECT_DEFAULT_PARAM, 1, 0, 0,
                               game_text(TEXT_SLOW_POISON));
    effect_dispatch(EFFECT_KEY_SLOW_POISON_TRIGGER, target, NULL, true);
    effect_list_append(target, EFFECT_KEY_SLOW_POISON_CLEANUP, SLOW_POISON_DURATION,
                       EFFECT_DEFAULT_PARAM, 1);
}
