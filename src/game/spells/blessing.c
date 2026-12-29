#include "../common/runtime.h"
#include <stdbool.h>
#include <stdint.h>





enum {
    BLESS_MORALE_BONUS = 5,
    BLESS_CHECK_ROLL_BONUS = 1,
    BLESS_SPELL_ID = 1,
    COMBAT_GAME_MODE = 5
};

/* Raise the morale score by 5 and the modified check roll by 1. */
void bless_morale_check_modifier(void)
{
    morale_score = (uint8_t)(morale_score + BLESS_MORALE_BONUS);
    modified_check_roll = (int8_t)((uint8_t)modified_check_roll + BLESS_CHECK_ROLL_BONUS);
}

/* Lower the morale score by 5 (clamped at 0) and the modified check roll by 1. */
void curse_morale_check_modifier(void)
{
    morale_score = (morale_score >= BLESS_MORALE_BONUS)
        ? (uint8_t)(morale_score - BLESS_MORALE_BONUS)
        : 0;
    modified_check_roll = (int8_t)((uint8_t)modified_check_roll - BLESS_CHECK_ROLL_BONUS);
}

/* Apply the spell to the chosen side, skipping ineligible targets for Bless in combat. */
void filter_targets_by_side_and_dispatch(int8_t wanted_side, const char *message)
{
    spell_area_effect_active = 1;
    uint8_t count = spell_target_count;

    for (uint8_t i = 1; i <= count; ++i) {
        struct character *target = spell_target_list[i];
        bool clear = (target->combat_side != wanted_side);

        if (!clear && current_game.current_spell == BLESS_SPELL_ID
            && current_game.mode == COMBAT_GAME_MODE)
            clear = filter_candidates_by_side(current_game.battlefield, target, 1) != 0;

        if (clear)
            spell_target_list[i] = NULL;
    }

    apply_spell_to_target_list(current_game.current_spell, 0, 0, 0, 0, message);
}

/* Cast Bless on targets sharing the active character's combat side. */
void cast_bless_spell(void)
{
    filter_targets_by_side_and_dispatch(
        current_game.party.active->combat_side, game_text(TEXT_IS_BLESSED));
}

/* Cast Curse on side 1 when the active character is on side 0, or side 0 otherwise. */
void cast_curse_spell(void)
{
    filter_targets_by_side_and_dispatch(
        (int8_t)is_character_on_side_zero(current_game.party.active),
        game_text(TEXT_IS_CURSED));
}

/* Cast Prayer, packing the caster's combat side into the upper nibble with caster level below. */
void cast_prayer_spell(void)
{
    uint8_t level = select_spell_caster_level(current_game.current_spell);
    uint8_t packed_side_and_level =
        (uint8_t)(((uint8_t)(int8_t)current_game.party.active->combat_side << 4) + level);

    apply_spell_to_target_list(current_game.current_spell, packed_side_and_level, 0, 0, 0,
                               game_text(TEXT_PRAYER_MSG));
}
