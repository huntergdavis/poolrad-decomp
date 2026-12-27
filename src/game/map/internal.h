/* Private to the map handlers. Machine state and shared far bindings
 * still belong to the common implementation; near aliases stay local. */
#ifndef POOLRAD_GAME_MAP_INTERNAL_H
#define POOLRAD_GAME_MAP_INTERNAL_H

#include "dos16.h"
#include "ds_names.h"
#include "door_map_names.h"
#include "poolrad/readable/dos_helpers.h"

/* Typed comparisons only; no machine callers are redirected. */
#include "poolrad/game/map.h"
#include <stdbool.h>

/* Ordinary host RAM starting at segment offset zero, not a 1 KiB page
 * snapshot: clearing can address bytes outside the four map pages. */
typedef struct {
    uint8_t *bytes;
    size_t size;
    uint16_t base;
} MapSegment;

typedef struct {
    bool touched;
    uint16_t offset;
    uint8_t before, after;
} MapDoorChange;

static inline bool map_has_field(uint8_t selector)
{
    return selector <= 6 && selector % 2 == 0;
}

/* A change report, if requested, is separate from the segment. */
MapStatus map_clear_door_direction_field(MapSegment map, MapPoint point, uint8_t selector,
                                         MapDoorChange *change);
MapStatus map_set_door_state_to_one(MapSegment map, MapPoint point, uint8_t selector);

bool map_is_in_map_grid(MapPoint point);
bool map_locate(MapPoint point, uint8_t gate, uint8_t *cell);

#endif
