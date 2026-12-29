#include "../common/runtime.h"


#include <stddef.h>

enum {
    COLUMN_RADIUS = 6,
    ROW_RADIUS = 2,
    ORIGIN_X = 21,
    ORIGIN_Y = 10,
    ROW_STEP = 5,
    COLUMN_STEP = 6,
    PLAIN_GLYPH = 22,
    SIDE_ONE = 1,
    SIDE_THREE = 3,
    DIAGONAL_LEFT = 4,
    DIAGONAL_MIDDLE = 3,
    DIAGONAL_RIGHT = 13,
    UPPER_CORNER = 8,
    LOWER_CORNER = 0,
    MIDDLE_TOP_GLYPH = 5,
    MIDDLE_BOTTOM_GLYPH = 10
};

/* One map square relative to the party, with its three sampled sides. */
struct stamp {
    int8_t x;
    int8_t y;
    uint8_t west;
    uint8_t north;
    uint8_t east;
};

enum corner_side {
    CORNER_NORTHWEST,
    CORNER_NORTHEAST
};

/* Find the combat drawing code for one side of a map square. */
uint8_t lookup_map_side_code(const struct game_state *game, int8_t x, int8_t y,
                             enum direction side)
{
    if (x < 0 || y < 0 || x >= MAP_SIZE || y >= MAP_SIZE) {
        /* Only east and west on the party's row continue beyond the map. */
        if (y == game->party.y && (side == EAST || side == WEST))
            return 0;
        return SIDE_ONE;
    }

    if (!map_door_state(&game->map, x, y, side))
        return SIDE_ONE;
    return map_wall(&game->map, x, y, side) ? SIDE_THREE : 0;
}

/* Combine the two views of the same edge, one from each adjacent square. */
uint8_t lookup_shared_side_code(const struct game_state *game, int8_t x, int8_t y,
                                enum direction side)
{
    uint8_t here = lookup_map_side_code(game, x, y, side);
    struct party position = { .x = x, .y = y, .facing = (uint8_t)side };
    int next_x = x;
    int next_y = y;
    square_beyond(&position, &next_x, &next_y);
    return (uint8_t)(here | lookup_map_side_code(game, (int8_t)next_x, (int8_t)next_y,
                                                 opposite_direction(side)));
}

/* Project a map square onto the battlefield and store its glyph plus one. */
void plot_terrain_glyph(struct grid *grid, int8_t square_x, int8_t square_y,
                        uint8_t column, uint8_t row, uint8_t glyph)
{
    int shift = ROW_STEP * square_y;
    /* Coordinates wrap to a byte before clipping, matching the original. */
    uint8_t x = (uint8_t)(ORIGIN_X + shift + COLUMN_STEP * square_x + column);
    uint8_t y = (uint8_t)(ORIGIN_Y + shift + row);
    if (x < GRID_WIDTH && y < GRID_HEIGHT)
        grid->terrain[y][x] = (uint8_t)(glyph + 1);
}

/* Fill the lower three rows, then draw the west diagonal or its corners. */
void stamp_west_block(struct grid *grid, int8_t square_x, int8_t square_y, uint8_t west)
{
    for (int y = 2; y <= 4; y++) {
        for (int x = 0; x <= 5; x++)
            plot_terrain_glyph(grid, square_x, square_y, (uint8_t)x, (uint8_t)y, PLAIN_GLYPH);
    }

    if (west == SIDE_ONE) {
        for (int y = 2; y <= 4; y++) {
            plot_terrain_glyph(grid, square_x, square_y, (uint8_t)(y - 1), (uint8_t)y, DIAGONAL_LEFT);
            plot_terrain_glyph(grid, square_x, square_y, (uint8_t)y, (uint8_t)y, DIAGONAL_MIDDLE);
            plot_terrain_glyph(grid, square_x, square_y, (uint8_t)(y + 1), (uint8_t)y, DIAGONAL_RIGHT);
        }
    } else if (west == SIDE_THREE) {
        plot_terrain_glyph(grid, square_x, square_y, 1, 2, UPPER_CORNER);
        plot_terrain_glyph(grid, square_x, square_y, 5, 4, LOWER_CORNER);
    }
}

/* Draw the middle two columns of the north side. */
void stamp_north_middle(struct grid *grid, int8_t square_x, int8_t square_y, uint8_t north)
{
    bool split = (north == SIDE_ONE);
    for (int x = 3; x <= 4; x++)
        plot_terrain_glyph(grid, square_x, square_y, (uint8_t)x, 0,
                           split ? MIDDLE_TOP_GLYPH : PLAIN_GLYPH);
    for (int x = 3; x <= 4; x++)
        plot_terrain_glyph(grid, square_x, square_y, (uint8_t)x, 1,
                           split ? MIDDLE_BOTTOM_GLYPH : PLAIN_GLYPH);
}

/* Pick the upper left glyph where the north and west sides meet. */
static uint8_t northwest_upper_glyph(const struct stamp *square, bool joined)
{
    if (!square->north) {
        if (!square->west)
            return PLAIN_GLYPH;
        return (square->west == SIDE_ONE && !joined) ? 0 : 13;
    }
    if (!square->west)
        return joined ? 5 : 15;
    return joined ? 2 : 18;
}

/* Pick the lower left glyph from the west side and adjoining edges. */
static uint8_t northwest_lower_glyph(const struct stamp *square, bool joined)
{
    if (square->west == SIDE_ONE)
        return joined ? 3 : 1;
    if (square->west == SIDE_THREE)
        return joined ? 7 : 20;
    if (!square->north)
        return PLAIN_GLYPH;
    return joined ? 10 : 16;
}

/* Pick the upper right glyph using the two edges beyond this corner. */
static uint8_t northeast_upper_glyph(const struct stamp *square, uint8_t above, uint8_t right)
{
    if (!square->north) {
        if (!above)
            return PLAIN_GLYPH;
        bool alternate = (!square->east && right);
        if (above == SIDE_THREE)
            return alternate ? 24 : 1;
        return alternate ? 11 : 3;
    }
    if (square->east)
        return 9;
    if (right)
        return 5;
    return above ? 19 : 17;
}

/* Pick the lower right glyph where the north and east sides meet. */
static uint8_t northeast_lower_glyph(const struct stamp *square, uint8_t above, uint8_t right)
{
    if (!square->north && !above)
        return PLAIN_GLYPH;
    if (square->east)
        return square->north ? 14 : 4;
    if (!right)
        return square->north ? 23 : 8;
    return square->north ? 10 : 12;
}

/* Draw one four-glyph corner stencil (northwest or northeast) for a map square. */
static void stamp_corner(struct game_state *game, const struct stamp *square,
                         int8_t map_x, int8_t map_y, enum corner_side side)
{
    struct grid *grid = game->battlefield;
    if (side == CORNER_NORTHWEST) {
        bool joined = lookup_shared_side_code(game, map_x, (int8_t)(map_y - 1), WEST) ||
                      lookup_shared_side_code(game, (int8_t)(map_x - 1), map_y, NORTH);
        uint8_t top = PLAIN_GLYPH;
        uint8_t bottom = PLAIN_GLYPH;
        if (square->north == SIDE_ONE) {
            top = 5;
            bottom = (square->west == SIDE_ONE) ? 6 : 10;
        } else if (square->north == SIDE_THREE) {
            top = 17;
            bottom = (square->west == SIDE_ONE) ? 21 : 23;
        } else if (square->west == SIDE_ONE) {
            bottom = 13;
        }

        plot_terrain_glyph(grid, square->x, square->y, 1, 0,
                           northwest_upper_glyph(square, joined));
        plot_terrain_glyph(grid, square->x, square->y, 2, 0, top);
        plot_terrain_glyph(grid, square->x, square->y, 1, 1,
                           northwest_lower_glyph(square, joined));
        plot_terrain_glyph(grid, square->x, square->y, 2, 1, bottom);
        return;
    }

    uint8_t above = lookup_shared_side_code(game, map_x, (int8_t)(map_y - 1), EAST);
    uint8_t right = lookup_shared_side_code(game, (int8_t)(map_x + 1), map_y, NORTH);
    uint8_t top = (above == SIDE_ONE) ? 4 : PLAIN_GLYPH;
    uint8_t bottom = PLAIN_GLYPH;
    if (square->north == SIDE_ONE) {
        top = 5;
        bottom = 10;
    } else if (square->north == SIDE_THREE) {
        top = 15;
        bottom = 16;
    }

    plot_terrain_glyph(grid, square->x, square->y, 5, 0, top);
    plot_terrain_glyph(grid, square->x, square->y, 6, 0,
                       northeast_upper_glyph(square, above, right));
    plot_terrain_glyph(grid, square->x, square->y, 5, 1, bottom);
    plot_terrain_glyph(grid, square->x, square->y, 6, 1,
                       northeast_lower_glyph(square, above, right));
}

/* Draw the surrounding dungeon map onto the battlefield grid and vary open tiles. */
void stamp_party_neighbourhood(struct game_state *game)
{
    for (int dy = -ROW_RADIUS; dy <= ROW_RADIUS; dy++) {
        for (int dx = -COLUMN_RADIUS; dx <= COLUMN_RADIUS; dx++) {
            int8_t map_x = (int8_t)(game->party.x + dx);
            int8_t map_y = (int8_t)(game->party.y + dy);
            struct stamp square = {
                .x = (int8_t)dx,
                .y = (int8_t)dy,
                .west = lookup_shared_side_code(game, map_x, map_y, WEST),
                .north = lookup_shared_side_code(game, map_x, map_y, NORTH),
                .east = lookup_shared_side_code(game, map_x, map_y, EAST)
            };

            stamp_west_block(game->battlefield, square.x, square.y, square.west);
            stamp_north_middle(game->battlefield, square.x, square.y, square.north);
            stamp_corner(game, &square, map_x, map_y, CORNER_NORTHWEST);
            stamp_corner(game, &square, map_x, map_y, CORNER_NORTHEAST);
        }
    }
    vary_eligible_terrain(game);
}
