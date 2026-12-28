#ifndef MAP_H
#define MAP_H
#include <stdbool.h>
#include <stdint.h>

#define MAP_SIZE 16

struct party;

/* A side of a square, or the way the party faces. */
enum direction { NORTH = 0, EAST = 2, SOUTH = 4, WEST = 6 };

/* State 0 has no known meaning. */
enum door_state {
    DOOR_OPEN = 1,
    DOOR_LOCKED = 2,
    DOOR_HELD_FAST = 3  /* A pick does nothing here; Knock or great strength opens it. */
};

/* One level: 16 by 16 squares. Two sides share a byte in the wall tables. */
struct map {
    uint8_t id;
    uint8_t walls_north_east[MAP_SIZE][MAP_SIZE]; /* high four bits: north wall, low four: east wall */
    uint8_t walls_south_west[MAP_SIZE][MAP_SIZE]; /* high four bits: south wall, low four: west wall */
    uint8_t special[MAP_SIZE][MAP_SIZE];
    uint8_t doors[MAP_SIZE][MAP_SIZE];            /* two bits per side: north lowest, then east, south, west */
};

/* Which wall picture stands on this side of the square, 0 if there is no wall. */
int map_wall(const struct map *map, int x, int y, enum direction side);

/* The state (0 to 3) of the door on this side of the square. */
enum door_state map_door_state(const struct map *map, int x, int y, enum direction side);

/* Which way faces back towards the party? */
enum direction opposite_direction(enum direction direction);

/* Find the square ahead, leaving both coordinates unchanged if the step is unknown. */
bool square_beyond(const struct party *party, int *x, int *y);

#endif
