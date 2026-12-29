#include "../common/runtime.h"



enum {
    HASTE_AGED_FLAG = 0x10,
    RATE_DISPATCH_SELECTOR = 0x12,
    MAX_ADJUSTED_RATE = 0x60,
    EFFECT_KEY_HASTE = 0x2A,
    EFFECT_KEY_SLOW = 0x27,
    NOTICE_COLOR = 10,
    NOTICE_DELAY = 1
};

/* Age a character by one year on first Haste application and double the rate byte. */
void apply_haste_age_and_double_rate(struct character *member, struct effect *effect)
{
    if ((effect->parameter & HASTE_AGED_FLAG) == 0) {
        effect->parameter = (uint8_t)(effect->parameter + HASTE_AGED_FLAG);
        show_character_message(member, game_text(TEXT_HASTE_AGED), NOTICE_COLOR, NOTICE_DELAY);
        member->age = (uint16_t)(member->age + 1);
    }

    attack_count_input = (uint8_t)(attack_count_input << 1);
}

/* Halve the shared effect rate byte. */
void halve_effect_rate(void)
{
    attack_count_input = (uint8_t)(attack_count_input >> 1);
}

/* Clear the target's remaining movement and zero the effect rate byte when override is active. */
void clear_movement_and_maybe_zero_rate(struct character *member)
{
    member->combat->movement_left = 0;
    if (attack_count_effect_flag != 0)
        attack_count_input = 0;
}

/* Double a character's clamped movement rate, dispatch the rate effect, and return the resulting rate. */
uint8_t double_adjusted_movement_rate(struct character *member)
{
    uint8_t rate = member->movement_rate;
    if (member->combat_side == 0)
        rate = (uint8_t)(rate + current_game.encounter.variables.unknown_g[51]);

    attack_count_effect_flag = 1;
    if (rate < 1 || rate > MAX_ADJUSTED_RATE)
        rate = 1;

    attack_count_input = (uint8_t)(rate << 1);
    dispatch_effect_sequence(member, RATE_DISPATCH_SELECTOR);
    attack_count_effect_flag = 0;
    return attack_count_input;
}

/* Filter spell targets by combat side and quota, then dispatch the rate effect to survivors. */
void filter_targets_and_dispatch_speed(const struct game_state *game, uint8_t required_side,
                                       uint8_t removal_effect_key, const char *text)
{
    spell_area_effect_active = 1;
    uint8_t remaining = select_spell_caster_level(game->current_spell);
    uint8_t count = spell_target_count;

    for (uint8_t i = 0; i < count; i++) {
        struct character *target = spell_target_list[i + 1];
        if ((uint8_t)target->combat_side != required_side || remaining == 0) {
            spell_target_list[i + 1] = NULL;
            continue;
        }
        remaining = (uint8_t)(remaining - 1);
        if (remove_effect_with_message(target, removal_effect_key))
            spell_target_list[i + 1] = NULL;
    }

    apply_spell_to_target_list(game->current_spell, 0, 0, 0, 0, text);

    count = spell_target_count;
    for (uint8_t i = 0; i < count; i++) {
        if (spell_target_list[i + 1] != NULL)
            dispatch_effect_sequence(spell_target_list[i + 1], RATE_DISPATCH_SELECTOR);
    }
}

/* Cast Haste on the active character's side. */
void spell_haste(const struct game_state *game)
{
    filter_targets_and_dispatch_speed(game, (uint8_t)game->party.active->combat_side,
                                        EFFECT_KEY_HASTE, game_text(TEXT_HASTE));
}

/* Cast Slow on the side opposing the active character. */
void spell_slow(const struct game_state *game)
{
    uint8_t opposing_side = (uint8_t)is_character_on_side_zero(game->party.active);
    filter_targets_and_dispatch_speed(game, opposing_side, EFFECT_KEY_SLOW, game_text(TEXT_SLOW));
}

/* Remove Haste if active; otherwise apply the current spell with the fallback notice. */
void request_key_2a_removal_or_cast(const struct game_state *game)
{
    if (remove_effect_with_message(spell_target_list[1], EFFECT_KEY_HASTE))
        return;

    apply_spell_to_target_list(game->current_spell, 0, 0, 0, 0, game_text(TEXT_HASTE_REMOVED_FALLBACK));
}
