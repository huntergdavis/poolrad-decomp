#include "map_fields.h"
#include "map_services.h"
#include "map_text.h"

enum {
    ARCHIVE_PREFIX_LENGTH = 3,
    ARCHIVE_EXTENSION_LENGTH = 4,
    BAD_SIZE_NOTICE_LENGTH = 32,
    GEOMETRY_HEADER_SIZE = 2,
    GEOMETRY_PLANE_COUNT = 4,
    PLANE_SIZE = MAP_SIZE * MAP_SIZE,
    GEOMETRY_SIZE = GEOMETRY_HEADER_SIZE + GEOMETRY_PLANE_COUNT * PLANE_SIZE,
    MAX_CLEAR_STEPS = 2,
    OBJECT_MARK = 30,
    ACTOR_MARK = 31,
    STATUS_ROW = 24,
    STATUS_ATTRIBUTE = 10
};

/* Show the fatal map-size notice, wait for a game key, then quit. */
static void report_bad_geometry(void)
{
    struct map_bytes message;
    if (!map_restore_video() ||
        !map_text(TEXT_MAP_GEOMETRY_BAD_SIZE, &message) ||
        message.length != BAD_SIZE_NOTICE_LENGTH ||
        !map_write_output(message, 0) ||
        !map_finish_output_line() ||
        !map_read_and_discard_game_key() ||
        !map_restore_video())
        return;
    map_restore_and_quit();
}

/* Read a map block using the first decimal digit of the resource file number. */
static bool read_geometry(uint8_t file_number, uint8_t slot, struct geometry_block *block)
{
    struct map_bytes prefix, extension;
    if (!map_text(TEXT_MAP_GEOMETRY_PREFIX, &prefix) ||
        prefix.length != ARCHIVE_PREFIX_LENGTH)
        return false;
    struct map_line base = {0};
    append_to_line(&base, prefix);
    append_file_number(&base, file_number);
    if (!map_text(TEXT_MAP_GEOMETRY_EXT, &extension) ||
        extension.length != ARCHIVE_EXTENSION_LENGTH)
        return false;
    return map_read_geometry(line_bytes(&base), extension, slot, block);
}

/* Load four planes in file order, then remember the block for saved games. */
bool load_3d_map_geometry(struct game_state *game, uint8_t slot)
{
    struct geometry_block block;
    if (!read_geometry(game->resource_file, slot, &block))
        return false;
    if (block.reported_size != GEOMETRY_SIZE) {
        report_bad_geometry();
        return false;  /* Even a returning quit service must not reach the copies. */
    }
    if (!block.data || block.readable < GEOMETRY_SIZE)
        return false;

    const uint8_t *plane = block.data + GEOMETRY_HEADER_SIZE;
    memcpy(game->map.walls_north_east, plane, PLANE_SIZE);
    plane += PLANE_SIZE;
    memcpy(game->map.walls_south_west, plane, PLANE_SIZE);
    plane += PLANE_SIZE;
    memcpy(game->map.special, plane, PLANE_SIZE);
    plane += PLANE_SIZE;
    memcpy(game->map.doors, plane, PLANE_SIZE);

    if (!map_release_geometry(&block))
        return false;
    *last_geometry_block(game) = slot;
    return true;
}

/* Probe at most two walls without moving the party. Only no-picture mode
 * changes the saved approach count; it needs no direction at all. */
bool probe_clear_steps(struct game_state *game, int8_t x, int8_t y,
                       uint8_t facing, int *steps)
{
    if (!game->encounter.area.picture_mode) {
        game->encounter.variables.approach_remaining = MAX_CLEAR_STEPS;
        *steps = MAX_CLEAR_STEPS;
        return true;
    }
    if (!cardinal_side(facing))
        return false;

    struct party cursor = {.x = x, .y = y, .facing = facing};
    int count = 0;
    while (count < MAX_CLEAR_STEPS && !map_wall(&game->map, cursor.x, cursor.y, facing)) {
        ++count;
        int next_x, next_y;
        if (!square_beyond(&cursor, &next_x, &next_y))
            return false;
        cursor.x = (int8_t)next_x;
        cursor.y = (int8_t)next_y;
    }
    *steps = count;
    return true;
}

/* Display the removal notice for one timed interval on the status line. */
static bool show_removal(void)
{
    struct map_bytes message;
    if (!map_text(TEXT_MAP_OBJECT_REMOVED, &message))
        return false;
    struct map_line line = {0};
    append_to_line(&line, message);
    return map_clear_text(0, STATUS_ROW, MAP_LINE_LENGTH - 1, STATUS_ROW) &&
           map_draw_text(0, STATUS_ROW, STATUS_ATTRIBUTE, line_bytes(&line)) &&
           map_wait_for_message() &&
           map_clear_text(0, STATUS_ROW, MAP_LINE_LENGTH - 1, STATUS_ROW);
}

/* Check for an actor at the square, scanning the full marker list. */
static bool actor_at_square(const struct battle_objects *objects, uint8_t x, uint8_t y)
{
    bool found = false;
    for (size_t i = 0; i < objects->marker_count; ++i) {
        const struct footprint_marker *marker = &objects->markers[i];
        if (marker->actor && marker->x == x && marker->y == y)
            found = true;
    }
    return found;
}

/* Set the battle terrain only if the square is inside the grid. */
static void place_terrain(struct grid *grid, int x, int y, uint8_t value)
{
    if (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT)
        grid->terrain[y][x] = value;
}

/* Restore saved terrain at byte coordinates or stamp the object at full coordinates. */
static bool update_footprint(struct grid *grid, const struct battle_objects *objects,
                             const struct map_object *object, bool restore)
{
    for (size_t i = 0; i < FOOTPRINT_CELLS; ++i) {
        if (!object->cell_used[i])
            continue;
        int dx, dy;
        if (!map_delta(objects->cell_direction[i], &dx, &dy))
            return false;
        int x = object->x + dx;
        int y = object->y + dy;
        if (!restore) {
            place_terrain(grid, x, y, OBJECT_MARK);
            continue;
        }

        if (objects->marker_count > objects->marker_capacity ||
            (objects->marker_count && !objects->markers))
            return false;
        uint8_t column = (uint8_t)x;
        uint8_t row = (uint8_t)y;
        uint8_t value = actor_at_square(objects, column, row)
                        ? ACTOR_MARK : object->saved_terrain[i];
        place_terrain(grid, column, row, value);
    }
    return true;
}

/* Remove the first matching object and stamp survivors after its release. */
bool remove_keyed_map_object_and_restamp_remaining_cells(
    struct grid *grid, struct battle_objects *objects, uint8_t type_byte, uint32_t key)
{
    uint8_t type = type_byte >> 4;
    struct map_object **link = &objects->head;
    while (*link && ((*link)->key != key || (*link)->type != type))
        link = &(*link)->next;
    struct map_object *matched = *link;
    if (!matched)
        return true;

    if (!show_removal() || !update_footprint(grid, objects, matched, true))
        return false;
    *link = matched->next;
    if (!map_destroy_object(matched))
        return false;
    for (const struct map_object *node = objects->head; node; node = node->next) {
        if (!update_footprint(grid, objects, node, false))
            return false;
    }
    return true;
}
