#ifndef POOLRAD_MODEL_COMBATANT_H
#define POOLRAD_MODEL_COMBATANT_H

#include <stdint.h>

struct character;

/* Monsters and party members both use a character with this battle state. */
struct combat_state {
    struct character *target;
    int8_t turn_rank;
    uint8_t guarding;
    uint8_t direction;
    uint8_t direction_updates;  /* Counts updates even when the direction is unchanged. */
    uint8_t folded_direction_total;  /* Adds each folded difference modulo eight. */
    uint8_t movement_left;
    uint8_t movement_pattern;
    uint8_t alternate_movement;  /* Morale can switch movement away from pursuit. */

    uint8_t pending_spell_index;
    uint8_t count_spells;  /* Enables the initial count during spell selection. */
    uint8_t item_commands;
    /* One-based, not an array index: 1 primary, 2 secondary. Starts at 2.
     * Special targets: decrement on zero counts. At 0, check alternate armor
     * rating instead; if that too is zero, the selector wraps to 255. */
    uint8_t attack_selector;
    uint8_t sweep_target_limit;
    uint8_t attack_started;
    /* In condition 5, incrementing past 9 advances the condition to 6.
     * Successful bandaging changes 5 to 4 and resets this count. */
    uint8_t condition_progress;
    uint8_t turned;  /* Set on the target of a successful turn. */
    uint8_t attempted_turning;  /* Set on the character doing the turning. */
    uint8_t beyond_party;  /* Listed after the initial party members. */
};

#endif
