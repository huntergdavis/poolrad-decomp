/* Map operations used outside this area. Keep one declaration of each
 * existing interface, including its argument and result types. */
#ifndef POOLRAD_GAME_MAP_API_H
#define POOLRAD_GAME_MAP_API_H

#include "poolrad/recovered/overlay_u3bd_cell.h"
#include "poolrad/recovered/overlay_u3bd_nibble.h"
#include "poolrad/recovered/overlay_u3bd_field.h"
#include "poolrad/recovered/overlay_u25_move.h"
#include "poolrad/recovered/overlay_u68_up_preflight.h"

/* Shared value types for the additive typed comparisons. */
#include <stddef.h>
#include <stdint.h>

typedef struct {
    int8_t x, y;
} MapPoint;

typedef enum {
    MAP_OK,
    MAP_ARGUMENT
} MapStatus;

#endif
