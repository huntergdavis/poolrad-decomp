#include "internal.h"

/* Out-of-grid values go to the opposite edge, not modulo 16. */
static unsigned column_or_row(int8_t coordinate)
{
    if (coordinate < 0) return 15;
    return coordinate > 15 ? 0 : (unsigned)coordinate;
}

bool map_locate(MapPoint point, uint8_t gate, uint8_t *cell)
{
    if (!map_is_in_map_grid(point) && (gate == 0 || gate == 10)) return false;
    *cell = (uint8_t)(16 * column_or_row(point.y) + column_or_row(point.x));
    return true;
}

static MapSample map_fetch(MapData map, uint8_t cell, unsigned page)
{
    unsigned offset = page * 256 + cell;
    if (!map.bytes || offset >= map.size)
        return (MapSample){MAP_MISSING, cell, offset, 0};
    return (MapSample){MAP_FETCHED, cell, offset, map.bytes[offset]};
}

/* 03BD:057A, portable entry 4. See U3BD_CELL_ENTRY4.md. */
MapSample map_lookup_geo_quarter2_cell_byte(MapData map, MapPoint point)
{
    uint8_t cell;
    if (!map_locate(point, map.gate, &cell))
        return (MapSample){.source = MAP_GATED};
    return map_fetch(map, cell, 2);
}

/* 03BD:047B, portable entry 2. Selectors 0/2 and 4/6 each share a page.
 * Only the recognized high halves (0 and 4) need a right shift. */
MapSample map_wall_nibble(MapData map, MapPoint point, uint8_t selector, uint8_t residue)
{
    uint8_t cell;
    if (!map_locate(point, map.gate, &cell))
        return (MapSample){.source = MAP_GATED};
    if (!map_has_field(selector))
        return (MapSample){MAP_RESIDUE, cell, 0, residue};

    MapSample wall = map_fetch(map, cell, selector / 4);
    if (wall.source == MAP_FETCHED) {
        const unsigned shift = selector % 4 == 0 ? 4 : 0;
        wall.value = (wall.value >> shift) & 15;
    }
    return wall;
}

/* 03BD:0350, portable entry 3. Applying the common gate once suffices:
 * 047B on already normalized coordinates cannot wrap or gate again. */
MapDoor map_effective_door_state(MapData map, MapPoint point, uint8_t selector,
                                  uint8_t residue)
{
    MapSample wall = map_wall_nibble(map, point, selector, residue);
    MapSample state = {.source = wall.source, .cell = wall.cell};
    if (wall.source == MAP_RESIDUE || (wall.source == MAP_FETCHED && !wall.value)) {
        state.source = MAP_DEFAULTED;
        state.value = 1;
    } else if (wall.source == MAP_FETCHED) {
        state = map_fetch(map, wall.cell, 3);
        if (state.source == MAP_FETCHED)
            state.value = (state.value >> selector) & 3;
    }
    return (MapDoor){wall, state};
}
