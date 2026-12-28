#include "operations.h"

/* True when (x, y) is a square on the map grid. */
bool is_in_map_grid(int x, int y)
{
    return x >= 0 && x < MAP_SIZE && y >= 0 && y < MAP_SIZE;
}