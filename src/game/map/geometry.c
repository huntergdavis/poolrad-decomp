#include "../common/runtime.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>




enum {
    NO_WALL = 0,
    WALL_BITS = 4,
    WALL_MASK = 15,
    GATED_MAP_FIRST = 0,
    GATED_MAP_SECOND = 10,
    MAP_PLANE_SIZE = MAP_SIZE * MAP_SIZE,
    MAP_HEADER_SIZE = 2,
    MAP_GEOMETRY_BLOCK_SIZE = MAP_HEADER_SIZE + 4 * MAP_PLANE_SIZE,
    MAX_CLEAR_STEPS = 2,
    MAP_OBJECT_RECORD_SIZE = 19,
    OBJECT_CELL_MARK = 30,
    TABLE_CELL_MARK = 31
};

/* True when (x, y) is a square on the map grid. */
bool is_in_map_grid(int x, int y)
{
    return x >= 0 && x < MAP_SIZE && y >= 0 && y < MAP_SIZE;
}

/* Check whether this map blocks lookups beyond its edges. */
static bool is_gated_map(uint8_t map_id)
{
    return map_id == GATED_MAP_FIRST || map_id == GATED_MAP_SECOND;
}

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

    if (is_gated_map(map->id))
        return is_in_map_grid(*x, *y);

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
enum door_state map_door_state(const struct map *map, int x, int y, enum direction side)
{
    if (!find_square(map, &x, &y))
        return 0;

    if (wall_at(map, x, y, side) == NO_WALL)
        return DOOR_OPEN;

    /* The meaning of packed state 0 is not known yet. */
    /* Each direction names the first of its two door bits. */
    return (map->doors[y][x] >> side) & DOOR_STATE_MASK;
}

/* Return the special value for a map square, or 0 when the square is outside a gated map. */
int map_special(const struct map *map, int x, int y)
{
    if (!is_in_map_grid(x, y) && is_gated_map(map->id))
        return 0;

    /* The meaning of the stored special byte is not known yet. */
    return map->special[wrap_coordinate(y)][wrap_coordinate(x)];
}

/* Load a numbered 3D map geometry block into the four map planes. */
void load_3d_map_geometry(struct game_state *game, uint8_t slot)
{
    char archive_name[64];
    uint16_t size = 0;
    uint8_t *buffer = NULL;

    snprintf(archive_name, sizeof archive_name, "%s%u",
             game_text(TEXT_MAP_GEOMETRY_PREFIX), (unsigned)game->resource_file);
    load_numbered_dax_block(archive_name, game_text(TEXT_MAP_GEOMETRY_EXT), slot, &size, &buffer);

    if (size == 0 || size != MAP_GEOMETRY_BLOCK_SIZE) {
        restore_video_mode();
        console_write_line(game_text(TEXT_MAP_GEOMETRY_BAD_SIZE));
        (void)read_key_with_hotkeys();
        restore_video_mode();
        restore_sound_and_video_then_quit();
        /* The original falls through and reads four planes even if quitting returns. */
        assert(size == MAP_GEOMETRY_BLOCK_SIZE && buffer != NULL);
    }

    const uint8_t *cursor = buffer + MAP_HEADER_SIZE;
    memcpy(game->map.walls_north_east, cursor, MAP_PLANE_SIZE);
    cursor += MAP_PLANE_SIZE;
    memcpy(game->map.walls_south_west, cursor, MAP_PLANE_SIZE);
    cursor += MAP_PLANE_SIZE;
    memcpy(game->map.special, cursor, MAP_PLANE_SIZE);
    cursor += MAP_PLANE_SIZE;
    memcpy(game->map.doors, cursor, MAP_PLANE_SIZE);

    void *to_free = buffer;
    free_aligned_block(&to_free, size);
    /* Meaning not known yet; distinct from area.map_number and map.id. */
    game->encounter.area.unknown_a[197] = slot;
}

/* Count up to two unobstructed steps without moving the party. */
int probe_clear_steps(struct game_state *game, int8_t x, int8_t y, uint8_t facing)
{
    if (game->encounter.area.picture_mode == 0) {
        game->encounter.variables.approach_remaining = MAX_CLEAR_STEPS;
        return MAX_CLEAR_STEPS;
    }

    int cur_x = x;
    int cur_y = y;
    int steps = 0;
    bool blocked = false;
    while (steps < MAX_CLEAR_STEPS && !blocked) {
        if (map_wall(&game->map, cur_x, cur_y, (enum direction)facing) != NO_WALL) {
            blocked = true;
        } else {
            steps++;
            if (facing == NORTH || facing == EAST || facing == SOUTH || facing == WEST) {
                struct party cursor = {.x = (int8_t)cur_x, .y = (int8_t)cur_y, .facing = facing};
                square_beyond(&cursor, &cur_x, &cur_y);
            }
        }
    }
    return steps;
}

/* Return true if the object matches the requested key and type. */
static bool object_matches(const struct map_object *node, const struct character *key, uint8_t wanted_type)
{
    return node->key == key && node->type == wanted_type;
}

/* Compute one footprint cell coordinate from the object's origin and cell index. */
static int cell_coordinate(int origin, int cell_index, const int8_t deltas[])
{
    uint8_t direction_index = cell_delta_index[cell_index];
    return origin + deltas[direction_index];
}

/* Check whether any active combat marker occupies the given byte coordinates. */
static bool marker_occupies_cell(uint8_t cell_x, uint8_t cell_y)
{
    bool occupied = false;
    for (unsigned i = 1; i <= combat_marker_count; i++) {
        const struct combat_marker *marker = &combat_markers[i];
        if (marker->actor != NULL && marker->x == (int)cell_x && marker->y == (int)cell_y)
            occupied = true;
    }
    return occupied;
}

/* Restore each used cell of the removed object from markers or saved terrain. */
static void restore_object_cells(struct grid *grid, const struct map_object *node)
{
    for (int i = 0; i < MAP_OBJECT_CELLS; i++) {
        if (!node->cell_used[i])
            continue;

        /* Restoration compares narrowed unsigned coordinates against signed marker bytes. */
        uint8_t cell_x = (uint8_t)cell_coordinate(node->x, i, step_delta_x);
        uint8_t cell_y = (uint8_t)cell_coordinate(node->y, i, step_delta_y);
        bool occupied = marker_occupies_cell(cell_x, cell_y);

        assert(cell_x < GRID_WIDTH && cell_y < GRID_HEIGHT);
        grid->terrain[cell_y][cell_x] = occupied ? TABLE_CELL_MARK : node->saved_terrain[i];
    }
}

/* Unlink the matched object from the singly linked map object list. */
static void unlink_map_object(struct map_object *matched)
{
    if (map_object_list == matched) {
        map_object_list = matched->next;
        return;
    }

    struct map_object *cursor = map_object_list;
    while (cursor && cursor->next != matched)
        cursor = cursor->next;

    assert(cursor != NULL);
    cursor->next = matched->next;
}

/* Re-stamp every used cell of every remaining object on the battlefield grid. */
static void restamp_remaining_objects(struct grid *grid)
{
    for (const struct map_object *node = map_object_list; node; node = node->next) {
        for (int i = 0; i < MAP_OBJECT_CELLS; i++) {
            if (!node->cell_used[i])
                continue;

            int cell_x = cell_coordinate(node->x, i, step_delta_x);
            int cell_y = cell_coordinate(node->y, i, step_delta_y);
            assert(cell_x >= 0 && cell_x < GRID_WIDTH && cell_y >= 0 && cell_y < GRID_HEIGHT);
            grid->terrain[cell_y][cell_x] = OBJECT_CELL_MARK;
        }
    }
}

/* Remove a keyed map object, restore its cells, and re-stamp the remaining objects. */
void remove_keyed_map_object_and_restamp_remaining_cells(struct grid *grid,
                                                         uint8_t object_type_byte,
                                                         const struct character *key)
{
    uint8_t wanted_type = (uint8_t)(object_type_byte >> 4);
    struct map_object *matched = map_object_list;
    while (matched && !object_matches(matched, key, wanted_type))
        matched = matched->next;

    if (!matched)
        return;

    show_timed_status_message(game_text(TEXT_MAP_OBJECT_REMOVED));
    restore_object_cells(grid, matched);
    unlink_map_object(matched);

    void *to_free = matched;
    free_aligned_block(&to_free, MAP_OBJECT_RECORD_SIZE);
    restamp_remaining_objects(grid);
}
