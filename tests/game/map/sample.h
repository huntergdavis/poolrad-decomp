#ifndef TEST_MAP_SAMPLE_H
#define TEST_MAP_SAMPLE_H

#include "internal.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Translate only public portable outputs. Never read a caller's potentially
 * uninitialized output: use independent sentinels and copy on success. */
static inline MapPoint point(uint8_t x, uint8_t y)
{
    return (MapPoint){(int8_t)x, (int8_t)y};
}

static inline MapData data(const uint8_t *bytes, uint8_t gate)
{
    return (MapData){bytes, 1024, gate};
}

static inline bool same_value(int ref, int got, uint8_t expected, uint8_t actual)
{
    return ref == got && expected == actual;
}

/* These report fields have the same meaning for all three portable APIs. */
#define LOCATION(r, q, x, y) do {                              \
    (r).in_range = map_is_in_map_grid(point(x, y));                   \
    (r).returned_zero = (q).source == MAP_GATED;               \
    if (!(r).returned_zero) {                                  \
        (r).x_used = (q).cell % 16;                            \
        (r).y_used = (q).cell / 16;                            \
        (r).wrapped_x = (r).x_used != (x);                     \
        (r).wrapped_y = (r).y_used != (y);                     \
    }                                                          \
} while (0)

#define SAME_LOCATION(a, b)                                   \
    ((a).in_range == (b).in_range && (a).returned_zero == (b).returned_zero && \
     (a).wrapped_x == (b).wrapped_x && (a).wrapped_y == (b).wrapped_y && \
     (a).x_used == (b).x_used && (a).y_used == (b).y_used)

#endif
