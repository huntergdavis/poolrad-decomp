/* Typed companions to clear_door_direction_field.c and set_door_state_to_one.c.
 * See U68_FIELD_CLEAR_0000.md and U68_MAP_UPDATE_0109.md. */
#include "internal.h"

static MapDoorChange replace_field(MapSegment map, uint16_t offset,
                                   uint8_t selector, unsigned value)
{
    const uint8_t before = map.bytes[offset];
    const unsigned mask = 3u << selector;
    const uint8_t after = (uint8_t)((before & ~mask) | (value << selector));
    map.bytes[offset] = after;
    return (MapDoorChange){true, offset, before, after};
}

static uint16_t door_offset(MapSegment map, MapPoint point)
{
    /* Convert the signed displacement sum modulo 65536, not modulo 256. */
    return (uint16_t)(map.base + 0x300 + 16 * point.y + point.x);
}

/* 0068:0000 checks even an unused view, but never clips coordinates. */
MapStatus map_clear_door_direction_field(MapSegment map, MapPoint point, uint8_t selector,
                                         MapDoorChange *change)
{
    if (change) *change = (MapDoorChange){0};
    if (!map.bytes || map.size > 65536u) return MAP_ARGUMENT;
    if (!map_has_field(selector)) return MAP_OK;

    const uint16_t offset = door_offset(map, point);
    if (offset >= map.size) return MAP_ARGUMENT;
    const MapDoorChange written = replace_field(map, offset, selector, 0);
    if (change) *change = written;
    return MAP_OK;
}

/* 0068:0109 requires a full segment only when a field is selected. */
MapStatus map_set_door_state_to_one(MapSegment map, MapPoint point, uint8_t selector)
{
    if (!map_is_in_map_grid(point) || !map_has_field(selector))
        return MAP_OK;
    if (!map.bytes || map.size < 65536u) return MAP_ARGUMENT;
    replace_field(map, door_offset(map, point), selector, 1);
    return MAP_OK;
}
