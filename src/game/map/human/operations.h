#ifndef MAP_OPERATIONS_H
#define MAP_OPERATIONS_H
#include "poolrad/model/map.h"

/* Two bits store the door state on each side of a square. */
enum { DOOR_STATE_MASK = 3 };

bool is_in_map_grid(int x, int y);
int map_special(const struct map *map, int x, int y);
void open_door(struct map *map, int x, int y, enum direction side);

#endif
