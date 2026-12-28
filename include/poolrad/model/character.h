#ifndef POOLRAD_MODEL_CHARACTER_H
#define POOLRAD_MODEL_CHARACTER_H

#include <stdint.h>

struct combat_state;
struct effect;
struct item;

/* Only the known choices are named. */
enum class_index {
    LEVEL_CLERIC = 0,
    LEVEL_FIGHTER = 2,
    LEVEL_MAGIC_USER = 5,
    LEVEL_THIEF = 6
};

enum character_class {
    CLASS_CLERIC = LEVEL_CLERIC,
    CLASS_FIGHTER = LEVEL_FIGHTER,
    CLASS_MAGIC_USER = LEVEL_MAGIC_USER,
    CLASS_THIEF = LEVEL_THIEF,
    CLASS_CLERIC_FIGHTER = 8,
    CLASS_CLERIC_FIGHTER_MAGIC_USER = 9,
    CLASS_CLERIC_MAGIC_USER = 11,
    CLASS_CLERIC_THIEF = 12,
    CLASS_FIGHTER_MAGIC_USER = 13,
    CLASS_FIGHTER_THIEF = 14,
    CLASS_FIGHTER_MAGIC_USER_THIEF = 15,
    CLASS_MAGIC_USER_THIEF = 16
};

enum condition {
    CONDITION_UP = 0,
    CONDITION_PETRIFIED = 7
};

enum readied_slot {
    SLOT_WEAPON = 0,
    SLOT_MOVEMENT_ITEM = 2
};

struct short_text {
    uint8_t length;
    uint8_t text[15];
};

struct abilities {
    uint8_t strength;
    uint8_t intelligence;
    uint8_t wisdom;
    uint8_t dexterity;
    uint8_t constitution;
    uint8_t charisma;
    uint8_t exceptional_strength;
};

struct money {
    uint16_t copper;
    uint16_t silver;
    uint16_t electrum;
    uint16_t gold;
    uint16_t platinum;
    uint16_t gems;
    uint16_t jewelry;
};

struct attack {
    uint8_t count;
    uint8_t dice;
    uint8_t sides;
    int8_t modifier;
};

struct character {
    struct short_text name;
    struct abilities abilities;
    /* The names for individual race, gender and alignment codes are not yet known. */
    int8_t race;
    int8_t gender;
    int8_t alignment;
    uint16_t age;
    uint8_t portrait;
    uint8_t class_portrait;
    uint8_t creature_type;
    uint8_t npc_morale;  /* High bit enables the check; the low seven supply the value. */

    int8_t class_code;
    int8_t class_levels[8];
    int8_t highest_class_level;
    uint32_t experience;
    uint8_t thief_skills[8];
    uint8_t saving_throws[5];
    int8_t saving_throw_modifier;

    uint8_t condition;
    uint8_t current_hp;
    uint8_t maximum_hp;
    uint8_t hp_seed;  /* Starts maximum HP before adjustments at creation. */
    uint8_t level_drains;
    uint8_t drained_hp;

    uint8_t known_spells[56];  /* The mark for spell n is known_spells[n - 1], n = 1..56. */
    uint8_t memorized_spells[21];  /* A set high bit means memorization is pending. */
    uint8_t spell_capacity[2][3];  /* Cleric, then magic-user; levels 1 through 3. */
    uint8_t tagged_spell_tier;  /* Scores marked spells and item effects together. */
    struct effect *effects;

    struct money money;
    struct item *inventory;
    uint8_t inventory_count;
    struct item *readied[13];
    uint8_t ready_mask;  /* Must share a bit with the item's class mask. */
    uint8_t hands_in_use;
    uint16_t encumbrance;

    uint8_t base_attack_rating;
    uint8_t base_armor_rating;
    uint8_t base_movement_rate;
    struct attack base_attacks[2];  /* Counts in half-attacks, primary then secondary. */
    uint8_t use_strength_adjustment;  /* Nonzero enables the bonus or penalty. */

    uint8_t attack_rating;
    uint8_t armor_rating;
    uint8_t alternate_armor_rating;
    uint8_t movement_rate;
    /* Use both counts as stored. If the adjustment is rejected, the primary
     * keeps its base half-rate. The secondary starts with the halved count. */
    struct attack attacks[2];
    uint8_t sweep_target_limit;  /* Caps the number of sweep targets. */
    uint8_t combat_shape_flags;  /* Placement ignores the high bit. */
    uint8_t active_in_combat;  /* Nonzero means participating. */
    uint8_t automatic_turn;  /* Nonzero selects automatic control. */
    int8_t combat_side;
    struct combat_state *combat;

    uint8_t party_slot;
    struct character *next;

    uint8_t unknown_a;  /* meaning not known yet */
    uint8_t unknown_b;  /* meaning not known yet */
    uint8_t unknown_c[3];  /* meaning not known yet */
    uint8_t unknown_d;  /* meaning not known yet */
    uint16_t unknown_e;  /* meaning not known yet */
    uint8_t unknown_f;  /* meaning not known yet */
    uint8_t unknown_g[2];  /* meaning not known yet */
    uint8_t unknown_h[7];  /* meaning not known yet */
};

#endif
