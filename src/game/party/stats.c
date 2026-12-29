#include "../common/runtime.h"


enum {
    NUM_CLASS_SLOTS = 8,
    NUM_SAVING_THROWS = 5,
    NUM_SPELL_LEVELS = 3,
    NUM_SPELLS = 56,
    BASE_SAVING_THROW = 20,
    MIN_MAX_HP = 1,
    SCHOOL_CLERIC = 0,
    SCHOOL_MAGIC_USER = 1,
    FIGHTER_EXTRA_ATTACK_LEVEL = 6,
    FIGHTER_BASE_ATTACKS = 2,
    FIGHTER_HIGH_ATTACKS = 3,
    BONUS_HP_SLOT_A = 4,
    BONUS_HP_SLOT_B = 7,
    HIT_DIE_D4 = 4,
    HIT_DIE_D6 = 6,
    HIT_DIE_D8 = 8,
    HIT_DIE_D10 = 10,
    CLERIC_BONUS_FIRST_LEVEL_1 = 12,
    CLERIC_BONUS_FIRST_LEVEL_2 = 13,
    CLERIC_BONUS_SECOND_LEVEL_1 = 14,
    CLERIC_BONUS_SECOND_LEVEL_2 = 15,
    CLERIC_BONUS_THIRD_LEVEL = 16,
    CON_BONUS_FIGHTER_THRESHOLD_1 = 16,
    CON_BONUS_FIGHTER_THRESHOLD_2 = 17,
    DEX_ADJUSTED_SKILL_COUNT = 5,
    NUM_THIEF_SKILLS = 8
};

/* Sum a character's constitution HP bonus across all positive class levels. */
uint8_t constitution_hp_bonus(const struct character *character)
{
    uint8_t total = 0;
    uint8_t constitution = character->abilities.constitution;

    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        if (character->class_levels[slot] <= 0)
            continue;

        total = (uint8_t)(total + constitution_hp_bonus_table[constitution]);
        if (character->class_code == CLASS_FIGHTER) {
            if (constitution > CON_BONUS_FIGHTER_THRESHOLD_1)
                total++;
            if (constitution > CON_BONUS_FIGHTER_THRESHOLD_2)
                total++;
        }
    }
    return total;
}

/* Compute the minimum allowed maximum HP from positive class levels and constitution bonus. */
uint8_t min_allowed_max_hp(const struct character *character)
{
    uint8_t count = 0;
    uint8_t total = 0;

    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        if (character->class_levels[slot] <= 0)
            continue;
        total = (uint8_t)(total + character->class_levels[slot]);
        count++;
        if (slot == BONUS_HP_SLOT_A || slot == BONUS_HP_SLOT_B)
            total++;
    }

    int8_t adjustment = (int8_t)constitution_hp_bonus(character);
    if (adjustment < 0 && total <= (uint8_t)(count + (-adjustment)))
        return MIN_MAX_HP;

    /* Return 1 when no class level is positive to avoid dividing by zero. */
    if (count == 0)
        return MIN_MAX_HP;
    return (uint8_t)((int16_t)(total + adjustment) / count);
}

/* Return the hit-die maximum contribution for one class slot and level. */
static uint8_t max_hp_weight_for_slot(int slot, int8_t level)
{
    switch (slot) {
    case 0:
    case 1:
        return (uint8_t)(level * HIT_DIE_D8);
    case BONUS_HP_SLOT_A:
        return (uint8_t)((level + 1) * HIT_DIE_D8);
    case 2:
    case 3:
        return (uint8_t)(level * HIT_DIE_D10);
    case 5:
        return (uint8_t)(level * HIT_DIE_D4);
    case BONUS_HP_SLOT_B:
        return (uint8_t)((level + 1) * HIT_DIE_D4);
    case 6:
        return (uint8_t)(level * HIT_DIE_D6);
    default:
        return 0;
    }
}

/* Compute the maximum allowed maximum HP from weighted positive class levels and constitution bonus. */
uint8_t max_allowed_max_hp(const struct character *character)
{
    uint8_t count = 0;
    uint8_t total = 0;

    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        if (character->class_levels[slot] <= 0)
            continue;
        count++;
        total = (uint8_t)(total + max_hp_weight_for_slot(slot, character->class_levels[slot]));
    }

    int8_t adjustment = (int8_t)constitution_hp_bonus(character);
    if (adjustment < 0 && total <= (uint8_t)(count + (-adjustment)))
        return MIN_MAX_HP;

    /* Return 1 when no class level is positive to avoid dividing by zero. */
    if (count == 0)
        return MIN_MAX_HP;
    return (uint8_t)((int16_t)(total + adjustment) / count);
}

/* Roll level-up hit dice for positive classes matching class_mask with a level-one minimum floor. */
uint8_t roll_level_up_hp(const struct character *character, uint8_t class_mask)
{
    uint8_t total = 0;

    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        int8_t level = character->class_levels[slot];
        if (level <= 0 || (class_training_mask[slot] & class_mask) == 0)
            continue;

        uint8_t roll = roll_dice(level_up_hit_dice_count[slot], level_up_hit_die_sides[slot], &poolrad_random_seed);
        if (level == 1) {
            uint8_t floor = (uint8_t)((2 * level_up_hit_die_sides[slot]) / 3);
            if (roll < floor)
                roll = floor;
        }
        total = (uint8_t)(total + roll);
    }
    return total;
}

/* Add bonus cleric spell slots to nonzero capacities based on wisdom thresholds. */
void apply_wisdom_bonus_spells(struct character *character)
{
    uint8_t wisdom = character->abilities.wisdom;

    if (wisdom > CLERIC_BONUS_FIRST_LEVEL_1 && character->spell_capacity[SCHOOL_CLERIC][0] != 0)
        character->spell_capacity[SCHOOL_CLERIC][0]++;
    if (wisdom > CLERIC_BONUS_FIRST_LEVEL_2 && character->spell_capacity[SCHOOL_CLERIC][0] != 0)
        character->spell_capacity[SCHOOL_CLERIC][0]++;
    if (wisdom > CLERIC_BONUS_SECOND_LEVEL_1 && character->spell_capacity[SCHOOL_CLERIC][1] != 0)
        character->spell_capacity[SCHOOL_CLERIC][1]++;
    if (wisdom > CLERIC_BONUS_SECOND_LEVEL_2 && character->spell_capacity[SCHOOL_CLERIC][1] != 0)
        character->spell_capacity[SCHOOL_CLERIC][1]++;
    if (wisdom > CLERIC_BONUS_THIRD_LEVEL && character->spell_capacity[SCHOOL_CLERIC][2] != 0)
        character->spell_capacity[SCHOOL_CLERIC][2]++;
}

/* Reset saving throws to 20 and lower each to the best value across positive class levels. */
void recompute_saving_throws(struct character *character)
{
    for (int save = 0; save < NUM_SAVING_THROWS; save++) {
        character->saving_throws[save] = BASE_SAVING_THROW;
        for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
            int8_t level = character->class_levels[slot];
            if (level <= 0)
                continue;
            uint8_t candidate = saving_throw_table[slot][level][save];
            if (candidate < character->saving_throws[save])
                character->saving_throws[save] = candidate;
        }
    }
}

/* Recompute thief skills from base level table, racial modifiers and dexterity adjustments. */
void recompute_thief_skills(struct character *character)
{
    int8_t thief_level = character->class_levels[LEVEL_THIEF];

    for (int skill = 0; skill < NUM_THIEF_SKILLS; skill++) {
        uint8_t base = thief_skill_base_table[thief_level][skill];
        int8_t race_mod = thief_skill_race_modifiers[character->race][skill];

        if (race_mod < 0 && -race_mod > base) {
            character->thief_skills[skill] = 0;
            continue;
        }

        uint8_t value = (uint8_t)(base + race_mod);
        if (skill < DEX_ADJUSTED_SKILL_COUNT)
            value = (uint8_t)(value + thief_skill_dex_modifiers[character->abilities.dexterity][skill]);
        character->thief_skills[skill] = value;
    }
}

/* Rebuild base attack rating, highest level, attack rate, spell capacities, saves and thief skills. */
void update_character_from_class_tables(struct character *character)
{
    character->base_attack_rating = 0;

    for (int slot = 0; slot < NUM_CLASS_SLOTS; slot++) {
        int8_t level = character->class_levels[slot];
        uint8_t attack = class_level_attack_ratings[slot][level];

        if (attack > character->base_attack_rating)
            character->base_attack_rating = attack;
        if (character->highest_class_level < level)
            character->highest_class_level = level;

        if (slot == LEVEL_FIGHTER) {
            character->base_attacks[0].count = (level > FIGHTER_EXTRA_ATTACK_LEVEL)
                ? FIGHTER_HIGH_ATTACKS : FIGHTER_BASE_ATTACKS;
        } else if (slot == LEVEL_CLERIC && level > 1) {
            /* Spell capacities are only rebuilt above level 1 in the original. */
            for (int spell_level = 0; spell_level < NUM_SPELL_LEVELS; spell_level++)
                character->spell_capacity[SCHOOL_CLERIC][spell_level] = cleric_spell_capacity_table[level][spell_level];
            apply_wisdom_bonus_spells(character);
            for (int spell = 1; spell <= NUM_SPELLS; spell++) {
                const struct spell_row *desc = &spell_table[spell];
                if (desc->school == SCHOOL_CLERIC && character->spell_capacity[SCHOOL_CLERIC][desc->level - 1] != 0)
                    character->known_spells[spell - 1] = 1;
            }
        } else if (slot == LEVEL_MAGIC_USER && level > 1) {
            for (int spell_level = 0; spell_level < NUM_SPELL_LEVELS; spell_level++)
                character->spell_capacity[SCHOOL_MAGIC_USER][spell_level] = magic_user_spell_capacity_table[level][spell_level];
        }
    }

    recompute_saving_throws(character);
    if (character->class_levels[LEVEL_THIEF] > 0)
        recompute_thief_skills(character);
}
