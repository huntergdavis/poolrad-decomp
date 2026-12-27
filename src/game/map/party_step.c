#include "internal.h"

MapAxisStep map_step_axis(int8_t coordinate, bool forward)
{
    if (forward && coordinate >= 15) return (MapAxisStep){0, true};
    if (!forward && coordinate <= 0) return (MapAxisStep){15, true};
    return (MapAxisStep){(uint8_t)(coordinate + (forward ? 1 : -1)), false};
}

/* 0025:19DB. Commit each effect before the next lookup. A missing map
 * does not undo a step. This portable view has no live stack or bus. */
pr_u25_move_status map_step_party_and_refresh_geo_cache(pr_u25_move_state *party)
{
    if (!party) return PR_U25_MOVE_ARGUMENT;
    uint8_t facing = party->facing;
    if (map_has_field(facing)) {
        uint8_t *axis = (facing & 2) ? &party->x : &party->y;
        *axis = map_step_axis((int8_t)*axis, facing == 2 || facing == 4).value;
    }
    MapPoint point = {(int8_t)party->x, (int8_t)party->y};
    MapData map = {party->map_buffer, 1024, party->map_id};
    MapSample cell = map_lookup_geo_quarter2_cell_byte(map, point);
    if (cell.source == MAP_MISSING) return PR_U25_MOVE_ARGUMENT;
    party->cell = cell.value;
    MapSample wall = map_wall_nibble(map, point, facing, party->nibble_frame_residue);
    if (wall.source == MAP_MISSING) return PR_U25_MOVE_ARGUMENT;
    party->nibble = wall.value;
    return wall.source == MAP_RESIDUE ? PR_U25_MOVE_UNSPECIFIED : PR_U25_MOVE_OK;
}
