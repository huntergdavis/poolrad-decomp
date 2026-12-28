#include "poolrad/model/map.h"
#include "poolrad/model/party.h"

/* Turn halfway around the eight compass points. */
enum direction opposite_direction(enum direction direction)
{
    enum { HALF_TURN = 4, FULL_TURN = 8 };
    return (enum direction)((direction + HALF_TURN) % FULL_TURN);
}

/* A one-square step wraps at the limits of a signed coordinate, not at the map edge. */
static int step_coordinate(int coordinate, int change)
{
    int next = coordinate + change;
    if (next > INT8_MAX) return INT8_MIN;
    if (next < INT8_MIN) return INT8_MAX;
    return next;
}

/* Find the square ahead without moving the party. */
bool square_beyond(const struct party *party, int *x, int *y)
{
    enum { NORTH_EAST = 1, SOUTH_EAST = 3, SOUTH_WEST = 5, NORTH_WEST = 7, STAY = 8 };
    static const struct { int x, y; } steps[] = {
        [NORTH]      = { 0, -1},
        [NORTH_EAST] = { 1, -1},
        [EAST]       = { 1,  0},
        [SOUTH_EAST] = { 1,  1},
        [SOUTH]      = { 0,  1},
        [SOUTH_WEST] = {-1,  1},
        [WEST]       = {-1,  0},
        [NORTH_WEST] = {-1, -1},
        [STAY]       = { 0,  0}
    };

    uint8_t facing = party->facing;
    if (facing >= sizeof steps / sizeof steps[0])
        return false;

    *x = step_coordinate(party->x, steps[facing].x);
    *y = step_coordinate(party->y, steps[facing].y);
    return true;
}
