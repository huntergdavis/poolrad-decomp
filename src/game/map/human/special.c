#include "operations.h"

/* Check whether the square is inside the map before wrapping. */
static bool is_inside_map(int x, int y)
{
	return x >= 0 && x < MAP_SIZE && y >= 0 && y < MAP_SIZE;
}

/* Check whether this map blocks lookups beyond its edges. */
static bool is_gated_map(uint8_t map_id)
{
	return map_id == 0 || map_id == 10;
}

/* Move an out-of-range coordinate to the opposite edge, not modulo the map size. */
static int wrap_to_edge(int coordinate)
{
	if (coordinate < 0) {
		return MAP_SIZE - 1;
	}
	if (coordinate >= MAP_SIZE) {
		return 0;
	}
	return coordinate;
}

/* Return the special value for a map square, or 0 when the square is outside a gated map. */
int map_special(const struct map *map, int x, int y)
{
	if (!is_inside_map(x, y) && is_gated_map(map->id)) {
		return 0;
	}

	/* The meaning of the stored special byte is not known yet. */
	return map->special[wrap_to_edge(y)][wrap_to_edge(x)];
}
