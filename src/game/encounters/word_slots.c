#include "../common/runtime.h"
#include <stddef.h>
enum {
    AREA_INDEX_SPELL_BLOCKED = 229,
    AREA_INDEX_PICTURE_MODE = 230,
    AREA_INDEX_PARTY_X = 240,
    AREA_INDEX_PARTY_Y = 241,
    AREA_INDEX_MAP_NUMBER = 242,
    AREA_INDEX_UNKNOWN_D = 252,
    AREA_INDEX_UNKNOWN_E = 253,
    AREA_INDEX_UNKNOWN_F = 255,
    AREA_INDEX_UNKNOWN_G = 256,
    AREA_INDEX_UNKNOWN_H = 288,
    VARS_INDEX_APPROACH_LIMIT = 704,
    VARS_INDEX_APPROACH_REMAINING = 705,
    VARS_INDEX_UNKNOWN_B = 706,
    VARS_INDEX_UNKNOWN_C = 722,
    VARS_INDEX_UNKNOWN_D = 724,
    VARS_INDEX_PICTURE_SLOT = 737,
    VARS_INDEX_UNKNOWN_E = 738,
    VARS_INDEX_SCRIPT_FILE = 786,
    VARS_INDEX_UNKNOWN_F = 787,
    VARS_INDEX_PARTY_SIZE = 830,
    VARS_INDEX_UNKNOWN_G = 831,
    VARS_INDEX_UNKNOWN_H = 889,
    VARS_INDEX_UNKNOWN_I = 899,
};
/* Return a pointer to a word slot inside area_variables, or NULL if out of range. */
uint16_t *ecl_area_word_slot(struct area_variables *area, uint16_t index)
{
    if (!area || index >= ECL_AREA_WORDS)
        return NULL;
    if (index < AREA_INDEX_SPELL_BLOCKED)
        return &area->unknown_a[index];
    if (index == AREA_INDEX_SPELL_BLOCKED)
        return &area->spellcasting_blocked;
    if (index == AREA_INDEX_PICTURE_MODE)
        return &area->picture_mode;
    if (index < AREA_INDEX_PARTY_X)
        return &area->unknown_b[index - (AREA_INDEX_PICTURE_MODE + 1)];
    if (index == AREA_INDEX_PARTY_X)
        return (uint16_t *)&area->party_x;
    if (index == AREA_INDEX_PARTY_Y)
        return (uint16_t *)&area->party_y;
    if (index == AREA_INDEX_MAP_NUMBER)
        return &area->map_number;
    if (index < AREA_INDEX_UNKNOWN_D)
        return &area->unknown_c[index - (AREA_INDEX_MAP_NUMBER + 1)];
    if (index == AREA_INDEX_UNKNOWN_D)
        return &area->unknown_d;
    if (index < AREA_INDEX_UNKNOWN_F)
        return &area->unknown_e[index - AREA_INDEX_UNKNOWN_E];
    if (index == AREA_INDEX_UNKNOWN_F)
        return &area->unknown_f;
    if (index < AREA_INDEX_UNKNOWN_H)
        return &area->unknown_g[index - AREA_INDEX_UNKNOWN_G];
    return &area->unknown_h[index - AREA_INDEX_UNKNOWN_H];
}

/* Return a pointer to a word slot inside encounter_variables (or party.size), or NULL. */
uint16_t *ecl_vars_word_slot(struct game_state *game, uint16_t index)
{
    if (!game || index >= ECL_VARS_WORDS)
        return NULL;
    struct encounter_variables *vars = &game->encounter.variables;
    if (index < VARS_INDEX_APPROACH_LIMIT)
        return &vars->unknown_a[index];
    if (index == VARS_INDEX_APPROACH_LIMIT)
        return &vars->approach_limit;
    if (index == VARS_INDEX_APPROACH_REMAINING)
        return &vars->approach_remaining;
    if (index < VARS_INDEX_UNKNOWN_C)
        return &vars->unknown_b[index - VARS_INDEX_UNKNOWN_B];
    if (index < VARS_INDEX_UNKNOWN_D)
        return &vars->unknown_c[index - VARS_INDEX_UNKNOWN_C];
    if (index < VARS_INDEX_PICTURE_SLOT)
        return &vars->unknown_d[index - VARS_INDEX_UNKNOWN_D];
    if (index == VARS_INDEX_PICTURE_SLOT)
        return &vars->picture_slot;
    if (index < VARS_INDEX_SCRIPT_FILE)
        return &vars->unknown_e[index - VARS_INDEX_UNKNOWN_E];
    if (index == VARS_INDEX_SCRIPT_FILE)
        return &vars->script_file;
    if (index < VARS_INDEX_PARTY_SIZE)
        return &vars->unknown_f[index - VARS_INDEX_UNKNOWN_F];
    if (index == VARS_INDEX_PARTY_SIZE)
        return &game->party.size;
    if (index < VARS_INDEX_UNKNOWN_H)
        return &vars->unknown_g[index - VARS_INDEX_UNKNOWN_G];
    if (index < VARS_INDEX_UNKNOWN_I)
        return &vars->unknown_h[index - VARS_INDEX_UNKNOWN_H];
    return &vars->unknown_i[index - VARS_INDEX_UNKNOWN_I];
}

