#include "../common/runtime.h"
#include <stdint.h>






enum {
    COMBAT_GAME_MODE = 5,
    PERIODIC_DAMAGE_EFFECT = 0x0F,
    PERIODIC_DAMAGE_DURATION = 10,
    DAMAGE_FLAGS_FIRE_COLD_A = 0x09,
    DAMAGE_FLAGS_LIGHTNING_A = 0x10,
    DAMAGE_FLAGS_MAGIC = 0x08,
    DAMAGE_FLAGS_ENERGY = 0x0C,
    DAMAGE_FLAGS_DEFAULT = 0x09
};

/* Apply periodic damage when unblocked and refresh party status outside combat. */
void apply_periodic_effect_damage(struct character *target, const struct effect *effect)
{
    if (!append_effect_if_unblocked(target, PERIODIC_DAMAGE_EFFECT,
                                    PERIODIC_DAMAGE_DURATION, effect->parameter))
        return;
    if (target->current_hp <= 1)
        return;

    current_game.damage_flags = 0;
    apply_effect_scaled_damage(&current_game, target, 1, 0, 0);
    if (current_game.mode != COMBAT_GAME_MODE)
        draw_party_status_list(current_game.party.active);
}

/* Reduce pending damage by one quarter for Ray of Enfeeblement. */
void ray_of_enfeeblement_damage_modifier(void)
{
    uint8_t quarter = (uint8_t)(current_game.pending_damage >> 2);
    current_game.pending_damage = (uint8_t)(current_game.pending_damage - quarter);
}

/* Record how many damage dice are rolled and return their total. */
uint8_t latch_dice_count_and_roll(uint8_t count, uint8_t sides)
{
    last_dice_count = count;
    return roll_dice(count, sides, &poolrad_random_seed);
}

/* Roll the selected damage dice against the attacker's current combat target. */
void apply_linked_dice_damage(const struct character *attacker, enum linked_dice_damage kind)
{
    uint8_t flags = (kind == LINKED_DAMAGE_FLAG_09)
        ? DAMAGE_FLAGS_FIRE_COLD_A
        : DAMAGE_FLAGS_LIGHTNING_A;
    uint8_t dice_count = (kind == LINKED_DAMAGE_FLAG_09) ? 2 : 1;
    uint8_t die_sides = (kind == LINKED_DAMAGE_FLAG_09) ? 10 : 4;

    current_game.damage_flags = flags;
    uint8_t damage = latch_dice_count_and_roll(dice_count, die_sides);
    apply_effect_scaled_damage(&current_game, attacker->combat->target, damage, 0, 0);
}

/* Deal 1d8 damage to the selected spell targets. */
void cast_1d8_damage_spell(void)
{
    uint8_t damage = latch_dice_count_and_roll(1, 8);
    apply_spell_to_target_list(current_game.current_spell, 0, 0, damage, DAMAGE_FLAGS_MAGIC, "");
}

/* Deal damage equal to the caster's level to the selected spell targets. */
void cast_level_damage_spell(void)
{
    uint8_t damage = select_spell_caster_level(current_game.current_spell);
    apply_spell_to_target_list(current_game.current_spell, 0, 0, damage, DAMAGE_FLAGS_DEFAULT, "");
}

/* Cast Magic Missile for 1d4 + 1 damage per two caster levels. */
void cast_magic_missile(void)
{
    uint8_t half_level = (uint8_t)(select_spell_caster_level(current_game.current_spell) >> 1);
    uint8_t damage = (uint8_t)(latch_dice_count_and_roll(half_level, 4) + half_level);
    apply_spell_to_target_list(current_game.current_spell, 0, 0, damage, DAMAGE_FLAGS_MAGIC, "");
}

/* Cast Shocking Grasp for 1d8 damage plus the caster's level. */
void cast_shocking_grasp(void)
{
    uint8_t level = select_spell_caster_level(current_game.current_spell);
    uint8_t damage = (uint8_t)(latch_dice_count_and_roll(1, 8) + level);
    apply_spell_to_target_list(current_game.current_spell, 0, 0, damage, DAMAGE_FLAGS_ENERGY, "");
}

/* Deal 2d4 + 2 damage to the selected spell targets. */
void cast_2d4_plus_two_damage_spell(void)
{
    uint8_t damage = (uint8_t)(latch_dice_count_and_roll(2, 4) + 2);
    apply_spell_to_target_list(current_game.current_spell, 0, 0, damage, DAMAGE_FLAGS_MAGIC, "");
}
