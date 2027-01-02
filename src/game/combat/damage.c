#include "../common/runtime.h"
#include <stdio.h>



#include <stddef.h>

enum {
    MODE_COMBAT = 5,
    AVOIDANCE_DIE_SIDES = 100,
    CHECK_DIE_SIDES = 20,
    CHECK_CRITICAL_VALUE = 100,
    OVERKILL_THRESHOLD = 9,
    COND_DEAD = 6,
    COND_UNCONSCIOUS = 5,
    COND_DYING_ALT = 4,
    COND_SLEEP_OR_ONE = 1,
    DMG_FLAG_A = 0x01,
    DMG_FLAG_B = 0x02,
    DMG_FLAG_C = 0x04,
    DMG_FLAG_SPECIAL = 0x08,
    DMG_FLAG_D = 0x10,
    DMG_FLAG_NON_SPECIAL_MASK = 0xF7,
    VAR_G_THACO_SIDE_A = 49,
    VAR_G_THACO_SIDE_B = 50
};

/* Return true if condition belongs to the given bitmap set (32 bytes / 256 bits). */
static bool condition_in_set(uint8_t condition, const uint8_t bitmap[32])
{
    return (bitmap[condition >> 3] & (1u << (condition & 7))) != 0;
}

/* Roll for avoidance against chance percent, clearing pending damage on success. */
void roll_avoid_pending_damage(struct game_state *game, struct character *target,
                               uint8_t chance_percent)
{
    struct character *attacker = current_attacker;
    if (attacker->readied[SLOT_WEAPON] == NULL)
        return;
    if (read_halved_candidate_distance(game->battlefield, attacker, target) <= 1)
        return;
    if (roll_dice(1, AVOIDANCE_DIE_SIDES, &poolrad_random_seed) > chance_percent)
        return;

    show_character_message(target, game_text(TEXT_AVOIDED_ATTACK), 10, 1);
    game->pending_damage = 0;
    modified_check_roll = 0xFF;
    attack_hit_counts[1] = (uint8_t)(attack_hit_counts[1] - 1);
}

/* Roll weapon damage, apply directional multiplier, and dispatch damage effect hooks. */
void roll_and_dispatch_attack_damage(struct game_state *game,
                                     struct character *attacker,
                                     struct character *target,
                                     uint8_t attack_index)
{
    const struct attack *atk = &attacker->attacks[attack_index - 1];
    last_dice_count = atk->dice;
    uint8_t rolled = roll_dice_sum(atk->dice, atk->sides);
    game->pending_damage = (uint8_t)(rolled + atk->modifier);

    if (test_gated_direction_match(game->battlefield, attacker, target)) {
        int mult = (attacker->class_levels[LEVEL_THIEF] >> 2) + 2;
        game->pending_damage = (uint8_t)(game->pending_damage * mult);
    }

    game->damage_flags = 0;
    dispatch_effect_sequence(attacker, 4);
    dispatch_effect_sequence(target, 5);
}

/* Roll a modified d20 check plus bonus against the target's armor rating. */
bool test_roll_against_armor(struct character *target, uint8_t bonus)
{
    modified_check_roll = roll_d20_for_check(1, CHECK_DIE_SIDES);
    if ((int8_t)modified_check_roll <= 1)
        return false;
    if (modified_check_roll == CHECK_DIE_SIDES)
        modified_check_roll = CHECK_CRITICAL_VALUE;

    dispatch_effect_sequence(target, 16);
    if ((int8_t)modified_check_roll < 0)
        return false;

    int total = (int8_t)modified_check_roll + (int)bonus;
    return total > (int)target->armor_rating;
}

/* Roll a modified d20 attack check against the provided threshold. */
bool test_attack_roll_against_threshold(struct game_state *game,
                                        struct character *attacker,
                                        struct character *target,
                                        uint8_t threshold)
{
    remove_all_effects_with_key_25(attacker);
    modified_check_roll = roll_d20_for_check(1, CHECK_DIE_SIDES);
    if ((int8_t)modified_check_roll <= 1)
        return false;
    if (modified_check_roll == CHECK_DIE_SIDES)
        modified_check_roll = CHECK_CRITICAL_VALUE;

    dispatch_effect_sequence(attacker, 10);
    dispatch_effect_sequence(target, 16);

    int side_index = (attacker->combat_side != 0) ? VAR_G_THACO_SIDE_A : VAR_G_THACO_SIDE_B;
    int8_t side_mod = (int8_t)game->encounter.variables.unknown_g[side_index];

    if ((int8_t)modified_check_roll < 0)
        return false;

    int total = (int8_t)modified_check_roll + (int)attacker->attack_rating + (int)side_mod;
    return total >= (int)threshold;
}

/* Roll a saving throw in the given category with modifier and test against the threshold. */
bool roll_saving_throw(struct character *target, uint8_t category,
                       int8_t modifier, struct character *source)
{
    saving_throw_roll = roll_d20_for_check(1, CHECK_DIE_SIDES);
    if (saving_throw_roll == 1)
        return false;
    if (saving_throw_roll == CHECK_DIE_SIDES)
        return true;

    saving_throw_roll = (uint8_t)(saving_throw_roll + target->saving_throw_modifier + modifier);
    saving_throw_category = category;
    dispatch_effect_sequence(target, 12);
    (void)source;

    return target->saving_throws[category] <= saving_throw_roll;
}

/* Build the pending-damage description line with active flag suffixes. */
static void build_damage_text(char *message, size_t size, uint8_t pending_damage,
                              uint8_t flags)
{
    const char *suffix = "";
    uint8_t masked = (uint8_t)(flags & DMG_FLAG_NON_SPECIAL_MASK);
    if ((flags & DMG_FLAG_SPECIAL) == flags)
        suffix = game_text(TEXT_TAKES_DAMAGE_SPECIAL);
    else if (masked == DMG_FLAG_A) suffix = game_text(TEXT_TAKES_DAMAGE_FLAG_A);
    else if (masked == DMG_FLAG_B) suffix = game_text(TEXT_TAKES_DAMAGE_FLAG_B);
    else if (masked == DMG_FLAG_C) suffix = game_text(TEXT_TAKES_DAMAGE_FLAG_C);
    else if (masked == DMG_FLAG_D) suffix = game_text(TEXT_TAKES_DAMAGE_FLAG_D);
    if (pending_damage == 1)
        snprintf(message, size, "%s%s", game_text(TEXT_TAKES_ONE_DAMAGE), suffix);
    else
        snprintf(message, size, "%s%u%s%s", game_text(TEXT_TAKES_DAMAGE), (unsigned)pending_damage,
                 game_text(TEXT_DAMAGE_POINTS_SUFFIX), suffix);
}

/* Report death status and handle combat-mode post-death effects and slot cleanup. */
static void handle_damage_death(struct game_state *game, struct character *target)
{
    char msg[MAX_TEXT_LEN + 1];
    snprintf(msg, sizeof msg, "%s%s", game_text(TEXT_COMBAT_DAMAGE_DOWN),
             target->condition == COND_UNCONSCIOUS ? game_text(TEXT_COMBAT_DAMAGE_DYING) : "");
    if (condition_in_set(target->condition, death_slain_conditions))
        snprintf(msg, sizeof msg, "%s", game_text(TEXT_IS_DEAD));

    show_character_message(target, msg, (uint8_t)(text_cursor_y + 1), 0);

    if (game->mode != MODE_COMBAT) {
        delay_by_calibration();
        return;
    }

    remove_effect_key_set(target, EFFECT_REMOVE_SET_SIXTEEN);
    dispatch_effect_sequence(target, 13);
    if (target->active_in_combat == 0)
        clear_combat_slot_and_rebuild(game->battlefield, target);
    else
        delay_by_calibration();
}

/* Scale pending damage by save outcome, report it, apply it, and handle death. */
void apply_effect_scaled_damage(struct game_state *game, struct character *target,
                                uint8_t amount, uint8_t save_mode, bool saved)
{
    game->pending_damage = amount;
    dispatch_effect_sequence(target, 6);

    if (saved) {
        if (save_mode == 1)
            game->pending_damage = 0;
        else if (save_mode == 2)
            game->pending_damage = (uint8_t)(game->pending_damage >> 1);
    }

    if (game->pending_damage == 0)
        return;

    char msg[64];
    build_damage_text(msg, sizeof msg, game->pending_damage, game->damage_flags);
    display_message(target, msg, false);
    apply_character_damage(game, target, game->pending_damage);

    if (game->mode == MODE_COMBAT) {
        target->combat->count_spells = 0;
        if (target->combat->pending_spell_index > 0) {
            show_character_message(target, game_text(TEXT_SPELL_INTERRUPTED), 12, 1);
            clear_first_matching_memorized_spell(&current_game, target->combat->pending_spell_index);
            target->combat->pending_spell_index = 0;
        }
    }

    if (target->active_in_combat == 0)
        handle_damage_death(game, target);
    clear_mode_text_rectangle();
}

/* Subtract damage from target HP, update condition, and deactivate if defeated. */
void apply_character_damage(const struct game_state *game, struct character *target,
                            uint8_t damage)
{
    uint8_t remaining = 0;
    uint8_t shortfall = 0;

    if (target->current_hp >= damage)
        remaining = (uint8_t)(target->current_hp - damage);
    else
        shortfall = (uint8_t)(damage - target->current_hp);

    if (shortfall > OVERKILL_THRESHOLD) {
        target->condition = COND_DEAD;
    } else if (remaining == 0 && target->condition == COND_SLEEP_OR_ONE) {
        target->condition = COND_DEAD;
    } else if (shortfall > 0) {
        target->condition = COND_UNCONSCIOUS;
        if (game->mode == MODE_COMBAT)
            target->combat->condition_progress = shortfall;
    } else if (remaining == 0) {
        target->condition = COND_DYING_ALT;
    }

    /* The active condition set contains the two conditions that remain active. */
    if (!condition_in_set(target->condition, active_combat_conditions)) {
        target->active_in_combat = 0;
        target->current_hp = 0;
        if (game->mode == MODE_COMBAT) {
            side_active_character_count[target->combat_side] =
                (uint8_t)(side_active_character_count[target->combat_side] - 1);
            target->combat->turn_rank = 0;
        }
    } else {
        target->current_hp = remaining;
    }
}
