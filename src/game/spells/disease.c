#include "../common/runtime.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>







enum {
    COMBAT_GAME_MODE = 5,
    DISEASE_MESSAGE_COLOR = 10,
    DISEASE_STRENGTH_EFFECT = 0x2B,
    DISEASE_DAMAGE_EFFECT = 0x2C,
    DISEASE_FOLLOWUP_EFFECT = 0x1F,
    DISEASE_PAIRED_EFFECT_A = 0x32,
    DISEASE_PAIRED_EFFECT_B = 0x39,
    DISEASE_STRENGTH_PERIOD = 60,
    DISEASE_DAMAGE_PERIOD = 10,
    DISEASE_ROT_DURATION = 0xA8C0,
    DISEASE_PAIRED_DURATION = 0x3840,
    MIN_STRENGTH_FOR_LOSS = 3,
    MIN_CHARISMA_AFTER_ROT = 3,
    ROT_CHARISMA_LOSS = 2,
    ROT_STAGE_SHIFT = 4,
    ROT_STAGE_STEP = 0x10,
    ROT_STAGE_LOW_BITS = 15,
    CONDITION_DYING = 8
};

/* Dispatch both disease strength-loss and disease damage stages. */
void cause_disease_two_stage_callback(struct character *target, struct effect *node, uint8_t mode)
{
    effect_dispatch(DISEASE_STRENGTH_EFFECT, target, node, mode);
    effect_dispatch(DISEASE_DAMAGE_EFFECT, target, node, mode);
}

/* Add the follow-up disease effect if the target does not already have it. */
static void ensure_disease_followup_effect(struct character *target)
{
    struct effect *existing = NULL;
    if (!effect_list_find(target, DISEASE_FOLLOWUP_EFFECT, &existing))
        effect_list_append(target, DISEASE_FOLLOWUP_EFFECT, 0, 0xFF, 0);
}

/* Renew the disease and weaken the target, or add the follow-up at minimum Strength. */
void disease_strength_loss_stage(struct character *target, const struct effect *node)
{
    if (!append_effect_if_unblocked(target, DISEASE_STRENGTH_EFFECT,
                                    DISEASE_STRENGTH_PERIOD, node->parameter)) {
        return;
    }

    if (target->abilities.strength <= MIN_STRENGTH_FOR_LOSS) {
        ensure_disease_followup_effect(target);
        return;
    }

    show_character_message(target, game_text(TEXT_DISEASE_WEAKENS),
                                  DISEASE_MESSAGE_COLOR, 1);
    target->abilities.strength = (uint8_t)(target->abilities.strength - 1);
}

/* Renew the disease and deal damage, or add the follow-up when HP is too low. */
void disease_damage_refresh_stage(struct character *target, const struct effect *node)
{
    if (!append_effect_if_unblocked(target, DISEASE_DAMAGE_EFFECT,
                                    DISEASE_DAMAGE_PERIOD, node->parameter)) {
        return;
    }

    if (target->current_hp > 1) {
        current_game.damage_flags = 0;
        apply_effect_scaled_damage(&current_game, target, 1, 0, 0);
        if (current_game.mode != COMBAT_GAME_MODE)
            draw_party_status_list(current_game.party.active);
        return;
    }

    ensure_disease_followup_effect(target);
}

/* Lower Charisma and either renew the rot or leave the target dying. */
void rot_charisma_adjustment_and_restaging(struct character *target, struct effect *node)
{
    if (effect_removal_blocked != 0)
        return;

    show_character_message(target, game_text(TEXT_ROT_MESSAGE),
                                  DISEASE_MESSAGE_COLOR, 1);

    target->abilities.charisma = (target->abilities.charisma <= ROT_CHARISMA_LOSS)
        ? 0
        : (uint8_t)(target->abilities.charisma - ROT_CHARISMA_LOSS);
    if (target->abilities.charisma < MIN_CHARISMA_AFTER_ROT)
        target->abilities.charisma = MIN_CHARISMA_AFTER_ROT;

    /* The high bits count rot stages; the meaning of the low bits is not known yet. */
    if ((node->parameter >> ROT_STAGE_SHIFT) > 1) {
        node->parameter = (uint8_t)(node->parameter - ROT_STAGE_STEP);
        append_effect_if_unblocked(target, DISEASE_PAIRED_EFFECT_B,
                                   DISEASE_ROT_DURATION, node->parameter);
        return;
    }

    set_incapacitation_status(&current_game, 
        target, CONDITION_DYING, game_text(TEXT_ROT_DEATH));
}

/* Infect the character's combat opponent unless the first effect is already present. */
void attach_paired_disease_effects(const struct character *character)
{
    struct character *target = character->combat->target;
    struct effect *existing = NULL;
    effect_target_character = target;

    if (effect_list_find(target, DISEASE_PAIRED_EFFECT_A, &existing))
        return;

    effect_list_append(target, DISEASE_PAIRED_EFFECT_A,
                       DISEASE_PAIRED_DURATION, 0xFF, 1);

    uint8_t rot_parameter = (uint8_t)((roll_dice(1, 6, &poolrad_random_seed) << ROT_STAGE_SHIFT)
                                      + ROT_STAGE_LOW_BITS);
    effect_list_append(target, DISEASE_PAIRED_EFFECT_B,
                       DISEASE_ROT_DURATION, rot_parameter, 1);

    show_character_message(target, game_text(TEXT_DISEASE_CONTRACTED),
                                  DISEASE_MESSAGE_COLOR, 1);
}

/* Cast Cause Disease on the target list with the disease notice. */
void cast_cause_disease(void)
{
    apply_spell_to_target_list(current_game.current_spell, 0, 1, 0, 0,
                               game_text(TEXT_CAUSE_DISEASE_MSG));
}
