#ifndef POOLRAD_MODEL_ENCOUNTER_H
#define POOLRAD_MODEL_ENCOUNTER_H

#include <stdint.h>

/* Known commands. Keep other command bytes unchanged. */
enum script_command {
    SCRIPT_EXIT = 0,
    SCRIPT_GOTO = 1,
    SCRIPT_GOSUB = 2,
    SCRIPT_COMPARE = 3,
    SCRIPT_PICTURE = 14,
    SCRIPT_RETURN = 19,
    SCRIPT_IF_EQUAL = 22,
    SCRIPT_IF_UNEQUAL = 23,
    SCRIPT_IF_LESS = 24,
    SCRIPT_IF_GREATER = 25,
    SCRIPT_IF_LESS_OR_EQUAL = 26,
    SCRIPT_IF_GREATER_OR_EQUAL = 27
};

struct script_call {
    uint16_t resume_at;
    struct script_call *next;
};

struct script_entries {
    uint16_t run;
    uint16_t search;
    uint16_t camp;
    uint16_t after_camp;
    uint16_t initial;
};

struct script_comparison {
    uint8_t equal;
    uint8_t unequal;
    uint8_t less;
    uint8_t greater;
    uint8_t less_or_equal;
    uint8_t greater_or_equal;
};

/* The script can remember a different position from the party's current one. */
struct area_variables {
    int16_t party_x;
    int16_t party_y;
    uint16_t map_number;
    uint16_t spellcasting_blocked;  /* Checked for casting, not every spell action. */
    uint16_t picture_mode;
    uint16_t unknown_a[229];  /* meaning not known yet */
    uint16_t unknown_b[9];  /* meaning not known yet */
    uint16_t unknown_c[9];  /* meaning not known yet */
    uint16_t unknown_d;  /* meaning not known yet */
    uint16_t unknown_e[2];  /* meaning not known yet */
    uint16_t unknown_f;  /* meaning not known yet */
    uint16_t unknown_g[32];  /* meaning not known yet */
    uint16_t unknown_h[736];  /* meaning not known yet */
};

struct encounter_variables {
    uint16_t approach_limit;
    uint16_t approach_remaining;
    /* Picture operand 255 means clear. For a requested picture, a slot
     * word of exactly 255 bypasses slots; otherwise use its low byte. */
    uint16_t picture_slot;
    uint16_t script_file;
    uint16_t unknown_a[704];  /* meaning not known yet */
    uint16_t unknown_b[16];  /* meaning not known yet */
    uint16_t unknown_c[2];  /* meaning not known yet */
    uint16_t unknown_d[13];  /* meaning not known yet */
    uint16_t unknown_e[48];  /* meaning not known yet */
    uint16_t unknown_f[43];  /* meaning not known yet */
    uint16_t unknown_g[58];  /* meaning not known yet */
    uint16_t unknown_h[10];  /* meaning not known yet */
    uint16_t unknown_i[125];  /* meaning not known yet */
};

struct encounter {
    struct script_entries entries;
    uint16_t next_instruction;
    struct script_call *calls;
    struct script_comparison comparison;
    uint8_t previous_command;
    uint8_t command;
    uint8_t exit_requested;
    uint8_t interrupted;

    struct area_variables area;
    struct encounter_variables variables;
    uint16_t unknown_a[512];  /* meaning not known yet */
    uint8_t script[7680];
};

#endif
