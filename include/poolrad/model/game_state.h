#ifndef POOLRAD_MODEL_GAME_STATE_H
#define POOLRAD_MODEL_GAME_STATE_H

#include <stdint.h>
#include "encounter.h"
#include "map.h"
#include "party.h"

struct grid;

struct character_file {
    uint8_t length;
    uint8_t name[40];
};

struct game_state {
    struct party party;
    struct map map;
    struct encounter encounter;
    struct grid *battlefield;

    uint8_t mode;
    uint8_t bash_menu_enabled;  /* Nonzero offers Bash, regardless of the last attempt's result. */
    uint8_t resource_file;
    uint8_t current_spell;
    uint8_t pending_effect;
    uint8_t pending_damage;
    uint8_t damage_flags;

    /* The saved roster is not the live party list. */
    uint8_t saved_character_count;
    struct character_file character_files[8];
    uint8_t unknown_a;  /* meaning not known yet */
};

#endif
