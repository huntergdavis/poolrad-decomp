#include "../common/runtime.h"



enum {
    MODE_COMBAT = 5,
    NOTICE_COLOR = 10,
    NOTICE_DELAY_NONE = 0,
    CONDITION_UNCONSCIOUS = 4,
    CONDITION_DYING = 5,
    CONDITION_DEAD = 6,
    CONDITION_STONE_OR_GONE = 8,
    GET_UP_MAX_PROGRESS = 6,
    DISPATCH_ON_INCAPACITATE = 0x0D, /* meaning not known yet */
    EFFECT_KEY_RECOVERY_4E = 0x4E,   /* meaning not known yet */
    EFFECT_KEY_RECOVERY_5F = 0x5F,   /* meaning not known yet */
    EFFECT_KEY_RECOVERY_63 = 0x63,   /* meaning not known yet */
    EFFECT_KEY_RECOVERY_66 = 0x66,   /* meaning not known yet */
    FLAG_BLOCK_RECOVERY_A = 0x01,    /* meaning not known yet */
    FLAG_BLOCK_RECOVERY_B = 0x10,    /* meaning not known yet */
    REDRAW_MODE_REMOVED = 3
};

/* Announce incapacitation, update status if permitted, remove from combat, and refresh display. */
void set_incapacitation_status(struct game_state *game, struct character *member,
                               uint8_t new_condition, const char *message)
{
    show_character_message(member, message, NOTICE_COLOR, NOTICE_DELAY_NONE);

    uint8_t condition = member->condition;
    if (condition == CONDITION_DEAD || condition == CONDITION_PETRIFIED ||
        condition == CONDITION_STONE_OR_GONE) {
        return;
    }

    member->condition = new_condition;
    member->active_in_combat = 0;
    member->current_hp = 0;

    remove_effect_key_set(member, EFFECT_REMOVE_SET_SIXTEEN);
    effect_dispatch(DISPATCH_ON_INCAPACITATE, member, NULL, false);

    if (member->active_in_combat == 0)
        clear_combat_slot_and_rebuild(current_game.battlefield, member);

    delay_by_calibration();
    clear_mode_text_rectangle();

    if (game->mode != MODE_COMBAT)
        draw_party_status_list(game->party.active);
}

/* Reset the runtime combat target bytes for the character. */
bool reset_character_combat_target(struct character *member)
{
    return reset_combat_turn_state(member);
}

/* Attempt to get up and request the specified recovery effect if still unable to stand. */
void request_recovery_effect_if_down(struct character *member, const struct effect *effect,
                                     bool use_effect_66)
{
    uint8_t threshold = use_effect_66 ? member->maximum_hp : member->current_hp;
    uint8_t effect_key = use_effect_66 ? EFFECT_KEY_RECOVERY_66 : EFFECT_KEY_RECOVERY_4E;

    if (!try_get_up_from_downed(&current_game, member, threshold))
        append_effect_if_unblocked(member, effect_key, 1, effect->parameter);
}

/* Clear an effect's removal trigger and incapacitate an active character with a fall notice. */
void announce_fall_and_incapacitate(struct game_state *game, struct character *member,
                                    struct effect *effect)
{
    effect->trigger_on_removal = 0;
    if (member->active_in_combat == 0)
        return;

    set_incapacitation_status(game, member, CONDITION_DEAD, game_text(TEXT_FALL_NOTICE));
}

/* Attempt to recover an unconscious or dying character and replace the recovery effect. */
void try_recover_and_swap_effect(struct character *member, struct effect *effect)
{
    uint8_t count = 0;
    if (member->condition == CONDITION_DYING &&
        member->combat->condition_progress < GET_UP_MAX_PROGRESS) {
        count = (uint8_t)(GET_UP_MAX_PROGRESS - member->combat->condition_progress);
    }
    if (member->condition == CONDITION_UNCONSCIOUS)
        count = GET_UP_MAX_PROGRESS;

    if (count == 0)
        return;
    if (!try_get_up_from_downed(&current_game, member, count))
        return;

    uint16_t duration = (uint16_t)(roll_dice(1, 4, &poolrad_random_seed) + 1);
    effect_list_append(member, EFFECT_KEY_RECOVERY_5F, duration, 0xFF, 1);
    effect->trigger_on_removal = 0;
    effect_list_remove(member, EFFECT_KEY_RECOVERY_63, effect);
}

/* Append the recovery follow-up effect with a 3d6 duration when both blocking damage flags are clear. */
void append_recovery_effect_if_flags_clear(const struct game_state *game,
                                           struct character *member)
{
    if ((game->damage_flags & FLAG_BLOCK_RECOVERY_A) != 0)
        return;
    if ((game->damage_flags & FLAG_BLOCK_RECOVERY_B) != 0)
        return;

    uint16_t duration = roll_dice(3, 6, &poolrad_random_seed);
    effect_list_append(member, EFFECT_KEY_RECOVERY_66, duration, 0xFF, 1);
}

/* Clear an effect's removal trigger, redraw the combat slot, and remove the character. */
void clear_guard_and_remove_from_combat(struct character *member, struct effect *effect)
{
    effect->trigger_on_removal = 0;
    redraw_combat_slot_shape(member, REDRAW_MODE_REMOVED, 0);
    announce_and_remove_from_combat(&current_game, member, REDRAW_MODE_REMOVED, game_text(TEXT_GUARD_REMOVED));
}
