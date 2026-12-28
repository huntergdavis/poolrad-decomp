#ifndef POOLRAD_MAP_FIELDS_H
#define POOLRAD_MAP_FIELDS_H

#include "map.h"

/* Named views into existing saved words; no change to serialization. */

/* The last geometry block is replayed on restore, distinct from the map gate. */
static inline uint16_t *last_geometry_block(struct game_state *game)
{
    return &game->encounter.area.unknown_a[197];
}

/* Overland positions are words even though a step examines their low bytes. */
static inline uint16_t *overland_x(struct game_state *game)
{
    return &game->encounter.area.unknown_a[195];
}

/* The overland row is independent of the party's position in the 3D view. */
static inline uint16_t *overland_y(struct game_state *game)
{
    return &game->encounter.area.unknown_a[196];
}

/* Only the zero test is understood for these tiles. */
static inline bool water_step_allowed(const struct game_state *game)
{
    return game->encounter.area.unknown_h[130] != 0;
}

/* A nonzero word prevents toggling the area view. */
static inline bool area_view_blocked(const struct game_state *game)
{
    return game->encounter.area.unknown_c[8] != 0;
}

/* This saved selector is distinct from the game's mode byte. */
static inline uint8_t map_view(const struct game_state *game)
{
    return game->unknown_a;
}

/* This word suppresses a step at the limit; other uses are unknown. */
static inline uint16_t *movement_counter(struct game_state *game)
{
    return &game->encounter.variables.unknown_b[7];
}

/* Search and the step clock share this word. Other bits are not interpreted. */
static inline uint16_t *search_flags(struct game_state *game)
{
    return &game->encounter.variables.unknown_b[8];
}

/* Forward preflight sets this word when either axis needs correcting. */
static inline uint16_t *forward_edge(struct game_state *game)
{
    return &game->encounter.variables.unknown_d[1];
}

/* Only these four directions have defined wall readings. */
static inline bool cardinal_side(unsigned facing)
{
    return facing == NORTH || facing == EAST || facing == SOUTH || facing == WEST;
}

/* A step from the origin gives the shared direction's full signed delta. */
static inline bool map_delta(uint8_t facing, int *dx, int *dy)
{
    const struct party origin = {.facing = facing};
    return square_beyond(&origin, dx, dy);
}

#endif
