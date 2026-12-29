#ifndef POOLRAD_MODEL_ITEM_H
#define POOLRAD_MODEL_ITEM_H

#include <stdint.h>

enum item_type {
    ITEM_SPIRITUAL_HAMMER_BASE = 20
};

struct item_text {
    uint8_t length;
    uint8_t text[40];
};

struct item {
    struct item_text display_text;
    uint8_t type;
    uint8_t name_parts[3];
    int8_t modifier;
    int8_t saving_throw_modifier;
    uint8_t readied;  /* Nonzero means equipped. */
    uint8_t name_suppression_mask;
    uint8_t curse_marker;  /* Checked before an item can be put away. */
    uint16_t unit_encumbrance;
    uint8_t stack_count;
    uint16_t base_value;
    /* Raw tagged selectors. Ready and unready use the last one only if
     * its high bit is set, passing the whole byte including that bit. */
    uint8_t effects[3];
    struct item *next;
    uint8_t unknown_a;  /* meaning not known yet */
};

#endif
