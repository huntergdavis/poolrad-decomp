#include "map.h"

enum {
    NO_WALL = 0,
    DOOR_OPEN = 1,
    WALL_BITS = 4,
    WALL_MASK = 15,
    DOOR_STATE_MASK = 3
};

/* Bring an out-of-bounds row or column to the opposite edge. */
static int wrap_coordinate(int coordinate)
{
    /* Even a position several squares beyond the edge lands on the edge. */
    if (coordinate < 0)
        return MAP_SIZE - 1;
    if (coordinate >= MAP_SIZE)
        return 0;
    return coordinate;
}

/* Find the square at the given position, wrapping where the map allows it. */
static bool find_square(const struct map *map, int *x, int *y)
{
    if (!map)
        return false;

    if (map->id == 0 || map->id == 10)
        return *x >= 0 && *x < MAP_SIZE && *y >= 0 && *y < MAP_SIZE;

    *x = wrap_coordinate(*x);
    *y = wrap_coordinate(*y);
    return true;
}

/* Read the wall picture on one side of a square within the map. */
static int wall_at(const struct map *map, int x, int y, enum direction side)
{
    switch (side) {
    case NORTH:
        return map->walls_north_east[y][x] >> WALL_BITS;
    case EAST:
        return map->walls_north_east[y][x] & WALL_MASK;
    case SOUTH:
        return map->walls_south_west[y][x] >> WALL_BITS;
    case WEST:
        return map->walls_south_west[y][x] & WALL_MASK;
    }

    return NO_WALL;
}

/* Return the wall picture on this side of the square, or zero if absent. */
int map_wall(const struct map *map, int x, int y, enum direction side)
{
    if (!find_square(map, &x, &y))
        return NO_WALL;

    return wall_at(map, x, y, side);
}

/* Return the door state, treating a side without a wall as open. */
int map_door_state(const struct map *map, int x, int y, enum direction side)
{
    if (!find_square(map, &x, &y))
        return 0;

    if (wall_at(map, x, y, side) == NO_WALL)
        return DOOR_OPEN;

    /* The meanings of packed door states 0, 2 and 3 are not known yet. */
    /* Each direction names the first of its two door bits. */
    return (map->doors[y][x] >> side) & DOOR_STATE_MASK;
}
