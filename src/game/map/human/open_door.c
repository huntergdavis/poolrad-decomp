#include "map.h"

enum {
    DOOR_STATE_MASK = 0x03,
    DOOR_OPEN = 1
};

/* Opens the door on one side of a map square. */
void open_door(struct map *map, int x, int y, enum direction side)
{
    unsigned shift;
    uint8_t side_mask;

    if (x < 0 || x >= MAP_SIZE || y < 0 || y >= MAP_SIZE) {
        return;
    }

    if (side != NORTH && side != EAST && side != SOUTH && side != WEST) {
        return;
    }

    shift = (unsigned)side;
    side_mask = (uint8_t)(DOOR_STATE_MASK << shift);
    map->doors[y][x] = (uint8_t)((map->doors[y][x] & (uint8_t)~side_mask) |
                                 ((unsigned)DOOR_OPEN << shift));
}