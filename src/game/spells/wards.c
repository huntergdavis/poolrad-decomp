#include "../common/runtime.h"



enum {
    SHIELD_MIN_ARMOR_RATING = 0x39,
    MAGIC_MISSILE_SPELL_ID = 0x0F,
    FLAG_DAMAGE_HALVE_PRIMARY = 0x01, /* meaning not known yet */
    FLAG_DAMAGE_CLEAR_ONLY = 0x04,    /* meaning not known yet */
    FLAG_DAMAGE_SKIP_CLEAR = 0x08,    /* meaning not known yet */
    RESIST_FIRE_SAVE_BONUS = 3,
    WRAPPED_WARD_SAVE_BONUS = 4,
    NOTICE_COLOR = 10,
    NOTICE_DELAY = 1
};

/* Raise armor rating to the Shield minimum, boost saving throw by 1, and negate Magic Missile damage. */
void apply_shield_ward(struct game_state *game, struct character *member)
{
    if (member->armor_rating < SHIELD_MIN_ARMOR_RATING)
        member->armor_rating = SHIELD_MIN_ARMOR_RATING;

    saving_throw_roll = (uint8_t)(saving_throw_roll + 1);
    if (game->current_spell == MAGIC_MISSILE_SPELL_ID)
        game->pending_damage = 0;
}

/* Halve pending damage and add 3 to the saving throw roll when damage flag bit 0 is set. */
void apply_resist_fire_ward(struct game_state *game)
{
    if ((game->damage_flags & FLAG_DAMAGE_HALVE_PRIMARY) == 0)
        return;

    game->pending_damage = (uint8_t)(game->pending_damage >> 1);
    saving_throw_roll = (uint8_t)(saving_throw_roll + RESIST_FIRE_SAVE_BONUS);
}

/* Subtract 2 per step with wrapped floor, add 4 to saving throw roll, and maybe clear pending effect. */
void apply_wrapped_damage_reduction_ward(struct game_state *game)
{
    if ((game->damage_flags & FLAG_DAMAGE_HALVE_PRIMARY) == 0)
        return;

    uint8_t steps = last_dice_count;
    for (uint8_t step = 0; step < steps; step++) {
        /* Matches original byte wraparound before the unsigned floor comparison. */
        game->pending_damage = (uint8_t)(game->pending_damage - 2);
        if (game->pending_damage < last_dice_count)
            game->pending_damage = last_dice_count;
    }

    saving_throw_roll = (uint8_t)(saving_throw_roll + WRAPPED_WARD_SAVE_BONUS);
    if ((game->damage_flags & FLAG_DAMAGE_SKIP_CLEAR) == 0)
        clear_pending_damage_and_effect(game, 0);
}

/* Clear pending damage on Magic Missile with a message, or on damage flag bit 2 without one. */
void clear_pending_on_missile_or_flag(struct game_state *game, const struct character *member)
{
    if (game->current_spell == MAGIC_MISSILE_SPELL_ID) {
        clear_pending_damage_and_effect(game, 0);
        show_character_message(member, game_text(TEXT_MAGIC_MISSILE_SHIELDED),
                                      NOTICE_COLOR, NOTICE_DELAY);
        return;
    }

    if ((game->damage_flags & FLAG_DAMAGE_CLEAR_ONLY) != 0)
        clear_pending_damage_and_effect(game, 0);
}

/* Halve pending damage when the specified damage flag bit mask matches. */
void halve_pending_damage_if_flag(struct game_state *game, uint8_t flag_mask)
{
    if ((game->damage_flags & flag_mask) != 0)
        game->pending_damage = (uint8_t)(game->pending_damage >> 1);
}

/* Subtract 1 per step with wrapped floor when damage flag bit 0 is set. */
void decrement_pending_damage_with_floor(struct game_state *game)
{
    if ((game->damage_flags & FLAG_DAMAGE_HALVE_PRIMARY) == 0)
        return;

    uint8_t steps = last_dice_count;
    for (uint8_t step = 0; step < steps; step++) {
        /* Matches original byte wraparound before the unsigned floor comparison. */
        game->pending_damage = (uint8_t)(game->pending_damage - 1);
        if (game->pending_damage < last_dice_count)
            game->pending_damage = last_dice_count;
    }
}
