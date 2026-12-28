/* Map operations used outside this area. Keep one declaration of each
 * existing interface, including its argument and result types. */
#ifndef POOLRAD_GAME_MAP_API_H
#define POOLRAD_GAME_MAP_API_H

#include "poolrad/recovered/overlay_u3bd_cell.h"
#include "poolrad/recovered/overlay_u3bd_nibble.h"
#include "poolrad/recovered/overlay_u3bd_field.h"
#include "poolrad/recovered/overlay_u25_move.h"
#include "poolrad/recovered/overlay_u68_up_preflight.h"

/* Map state, door state and party records do not overlap the active stack. */
#include <stddef.h>
#include <stdint.h>

typedef struct {
    int8_t x, y;
} MapPoint;

typedef enum {
    MAP_OK,
    MAP_ARGUMENT
} MapStatus;

/* Contiguous ordinary RAM, starting at the map, with four 256-byte pages.
 * A missing/short view fails only when the selected byte is needed. */
typedef struct {
    const uint8_t *bytes;
    size_t size;
    uint8_t gate;
} MapData;

typedef enum {
    MAP_FETCHED,
    MAP_GATED,
    MAP_MISSING,
    MAP_RESIDUE,
    MAP_DEFAULTED
} MapSource;

typedef struct {
    MapSource source;
    uint8_t cell;       /* normalized row * 16 + column, zero if gated */
    unsigned offset;    /* attempted byte, including page, zero if none */
    uint8_t value;      /* not valid for MAP_MISSING */
} MapSample;

MapSample map_lookup_geo_quarter2_cell_byte(MapData map, MapPoint point);

/* The residue byte is supplied by the caller; an unknown selector need
 * not yield zero. Preserve its origin even if the field defaults to one. */
typedef struct {
    MapSample wall;
    MapSample state;
} MapDoor;

MapSample map_wall_nibble(MapData map, MapPoint point, uint8_t selector, uint8_t residue);
MapDoor map_effective_door_state(MapData map, MapPoint point, uint8_t selector,
                                  uint8_t residue);

#endif
