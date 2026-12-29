#include "../common/runtime.h"
#include <assert.h>



enum {
    RESISTANCE_BASE_THRESHOLD_50 = 50,
    RESISTANCE_BASE_THRESHOLD_15 = 15,
    RESISTANCE_LEVEL_OFFSET = 11,
    RESISTANCE_LEVEL_SCALE = 5,
    RESISTANCE_FLAG_ALLOW_ROLL = 0x08, /* meaning not known yet */
    PERCENT_ROLL_90 = 90,
    PERCENT_ROLL_30 = 30,
    FLAG_CLEAR_BIT_0 = 0x01, /* meaning not known yet */
    FLAG_CLEAR_BIT_1 = 0x02, /* meaning not known yet */
    EFFECT_KEY_CHARM = 0x0B,
    EFFECT_KEY_PARALYSIS = 0x34,
    EFFECT_KEY_SLEEP = 0x35,
    EFFECT_KEY_POISON = 0x37,
    FORCED_SAVE_ROLL = 100
};

/* Clear pending damage and pending effect when key is zero or matches pending effect. */
void clear_pending_damage_and_effect(struct game_state *game, uint8_t key)
{
    if (key == 0 || game->pending_effect == key) {
        game->pending_damage = 0;
        game->pending_effect = 0;
    }
}

/* Adjust a base resistance threshold by caster level and clear pending effect on a successful roll. */
void roll_adjusted_resistance_threshold(struct game_state *game, uint8_t base_threshold)
{
    uint8_t level = select_spell_caster_level(game->current_spell);
    /* Matches original 8-bit wraparound of base - 5 * (11 - level). */
    uint8_t threshold = (uint8_t)(base_threshold -
                                  RESISTANCE_LEVEL_SCALE * (RESISTANCE_LEVEL_OFFSET - level));

    bool enabled = (game->pending_effect != 0) ||
                   ((game->damage_flags & RESISTANCE_FLAG_ALLOW_ROLL) != 0);
    if (!enabled)
        return;

    if (roll_dice(1, 100, &poolrad_random_seed) <= threshold)
        clear_pending_damage_and_effect(game, 0);
}

/* Run the adjusted resistance roll using one of the standard base thresholds. */
void apply_standard_resistance_threshold(struct game_state *game,
                                         enum resistance_threshold_kind kind)
{
    uint8_t base = (kind == RESISTANCE_THRESHOLD_50)
                       ? RESISTANCE_BASE_THRESHOLD_50
                       : RESISTANCE_BASE_THRESHOLD_15;
    assert(kind == RESISTANCE_THRESHOLD_50 || kind == RESISTANCE_THRESHOLD_15);
    roll_adjusted_resistance_threshold(game, base);
}

/* Roll 1d100 and try clearing the matching pending keys when the roll is within the threshold. */
void roll_percent_clear_pending_keys(struct game_state *game, enum resistance_percent_kind kind)
{
    assert(kind == RESISTANCE_PERCENT_90 || kind == RESISTANCE_PERCENT_30);
    uint8_t limit = (kind == RESISTANCE_PERCENT_90) ? PERCENT_ROLL_90 : PERCENT_ROLL_30;
    if (roll_dice(1, 100, &poolrad_random_seed) > limit)
        return;

    if (kind == RESISTANCE_PERCENT_90) {
        clear_pending_damage_and_effect(game, EFFECT_KEY_SLEEP);
        clear_pending_damage_and_effect(game, EFFECT_KEY_CHARM);
    } else {
        clear_pending_damage_and_effect(game, EFFECT_KEY_CHARM);
        clear_pending_damage_and_effect(game, EFFECT_KEY_SLEEP);
    }
}

/* Clear pending damage and effect for the selected fixed key set. */
void clear_pending_for_keys(struct game_state *game, enum resistance_clear_keys_kind kind)
{
    assert(kind == RESISTANCE_CLEAR_0B_35 || kind == RESISTANCE_CLEAR_34);
    if (kind == RESISTANCE_CLEAR_0B_35) {
        clear_pending_damage_and_effect(game, EFFECT_KEY_CHARM);
        clear_pending_damage_and_effect(game, EFFECT_KEY_SLEEP);
    } else {
        clear_pending_damage_and_effect(game, EFFECT_KEY_PARALYSIS);
    }
}

/* Clear pending damage and effect unconditionally when the selected damage flag bit is set. */
void clear_pending_if_damage_flag_set(struct game_state *game, enum resistance_flag_bit_kind kind)
{
    assert(kind == RESISTANCE_FLAG_BIT_1 || kind == RESISTANCE_FLAG_BIT_0);
    uint8_t mask = (kind == RESISTANCE_FLAG_BIT_1) ? FLAG_CLEAR_BIT_1 : FLAG_CLEAR_BIT_0;
    if ((game->damage_flags & mask) != 0)
        clear_pending_damage_and_effect(game, 0);
}

/* Clear the selected keys and set saving throw roll to 100 when saving throw category is zero. */
void clear_keys_and_force_save_roll(struct game_state *game, enum resistance_save_keys_kind kind)
{
    assert(kind == RESISTANCE_SAVE_KEYS_TWO || kind == RESISTANCE_SAVE_KEYS_FOUR);
    if (kind == RESISTANCE_SAVE_KEYS_TWO) {
        clear_pending_damage_and_effect(game, EFFECT_KEY_POISON);
        clear_pending_damage_and_effect(game, EFFECT_KEY_PARALYSIS);
    } else {
        clear_pending_damage_and_effect(game, EFFECT_KEY_CHARM);
        clear_pending_damage_and_effect(game, EFFECT_KEY_SLEEP);
        clear_pending_damage_and_effect(game, EFFECT_KEY_PARALYSIS);
        clear_pending_damage_and_effect(game, EFFECT_KEY_POISON);
    }

    if (saving_throw_category == 0)
        saving_throw_roll = FORCED_SAVE_ROLL;
}
