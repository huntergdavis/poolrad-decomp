#ifndef POOLRAD_MODEL_GRID_H
#define POOLRAD_MODEL_GRID_H

#include <stdint.h>

#define GRID_WIDTH 50
#define GRID_HEIGHT 25

struct character;

/* A placement and its actor. Slot numbers start at one. */
struct combat_slot {
    struct character *actor;
    int8_t x;
    int8_t y;
    uint8_t number;
    uint8_t shape;
};

struct grid {
    uint8_t terrain[GRID_HEIGHT][GRID_WIDTH];
    uint8_t occupants[GRID_HEIGHT][GRID_WIDTH];  /* Slot number, or zero if empty. */
    /* When no slot matches, coordinate lookups return these values.
     * Mode 5 placement writes both on a miss, even if later refused. */
    int8_t miss_x;
    int8_t miss_y;
    /* Inclusive scan limit. On a miss this doubles as the shape, so a
     * refusal clears the limit. A zero limit lets actor search wrap to zero. */
    uint8_t slot_count;
    int8_t view_x;
    int8_t view_y;
    uint8_t show_marker;
    uint8_t draw_shape;
    uint8_t selecting_target;  /* Can bypass a candidate check during target selection. */
    uint8_t unknown_a[2];  /* meaning not known yet */
};

#endif
