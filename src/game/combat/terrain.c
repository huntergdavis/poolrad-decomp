#include "../common/runtime.h"


#include <stddef.h>
#include <string.h>

/* Generation flag bits; exact terrain meanings are not known yet. */
enum {
    GEN_FLAG_2 = 0x02,
    GEN_FLAG_4 = 0x04,
    GEN_FLAG_8 = 0x08,
    GEN_FLAG_16 = 0x10,
    GEN_FLAG_32 = 0x20,
    GEN_FLAG_64 = 0x40,
    GEN_FLAG_128 = 0x80
};

enum {
    TERRAIN_BASE_FILL = 23,
    TILE_PROPERTY_ELIGIBLE = 22,
    TILE_VARIANT_98 = 26,
    TILE_VARIANT_99 = 27,
    TILE_VARIANT_LOW = 28,
    TILE_VARIANT_HIGH = 29,
    EXCLUDED_MAP_ID = 10,
    H_PAIR_LEFT = 52,
    H_PAIR_RIGHT = 53,
    DIAG_LEFT = 50,
    DIAG_RIGHT = 51,
    DIAG_START_LIMIT = 34,
    DIAG_SPACING = 7,
    DIAG_ALIGNMENT = 2,
    DIAG_FALLBACK_LIMIT = 16,
    VPAIR_UPPER_BASE = 31,
    VPAIR_LOWER_BASE = 35,
    VPAIR_FIRST_SINGLE = 5,
    BAND_FIRST_BASE = 60,
    BAND_SECOND_BASE = 54,
    BAND_THIRD_BASE = 41,
    BAND_FOURTH_BASE = 56,
    BAND_FIFTH_BASE = 45,
    BAND_PAIR_TOP = 65,
    BAND_PAIR_BOTTOM = 64,
    PERCENTILE_SIDES = 100,
    TERRAIN_MODE_THREE = 3,
    TERRAIN_MODE_FOUR = 4,
    AREA_TERRAIN_X_INDEX = 195,
    AREA_TERRAIN_Y_INDEX = 196,
    AREA_CLASS_OVERRIDE_INDEX = 147,
    CLASS_OVERRIDE_SENTINEL = 0x00FF
};

struct terrain_bands {
    int first;
    int second;
    int third;
    int fourth;
    int fifth;
};

/* Return true if value is in the inclusive unsigned range [low, high]. */
static bool in_range(uint8_t value, uint8_t low, uint8_t high)
{
    return value >= low && value <= high;
}

/* Map the current terrain class byte to generation flags, keeping first-match order. */
uint8_t classify_terrain_generation_flags(const struct game_state *game)
{
    uint8_t cls = terrain_class_byte;
    uint8_t flags = 0;

    /* Overlapping ranges resolve by first match: 7C gets 08, F5 gets 20, 3..4/7 get 03. */
    if (in_range(cls, 0x01, 0x02) || in_range(cls, 0x28, 0x29) ||
        in_range(cls, 0x4F, 0x56) || in_range(cls, 0x5B, 0x5C) ||
        cls == 0x2B || cls == 0xF1) {
        flags = 0x01;
    } else if (in_range(cls, 0xA8, 0xB1)) {
        flags = 0x21;
    } else if (cls == 0xB9 || in_range(cls, 0xBC, 0xC0)) {
        flags = 0x11;
    } else if (in_range(cls, 0x03, 0x04) || in_range(cls, 0x06, 0x09) ||
               in_range(cls, 0x13, 0x15) || in_range(cls, 0x17, 0x19)) {
        flags = 0x03;
    } else if (in_range(cls, 0x0A, 0x12) || cls == 0x16 ||
               in_range(cls, 0x1A, 0x24) || in_range(cls, 0xC9, 0xD0)) {
        flags = 0x02;
    } else if (in_range(cls, 0xD1, 0xD5)) {
        flags = 0x12;
    } else if (cls == 0x25 || cls == 0x39 || cls == 0x40 ||
               in_range(cls, 0x9A, 0x9E) || in_range(cls, 0xA4, 0xA5) ||
               cls == 0xB4 || cls == 0xF3 || in_range(cls, 0xEF, 0xF0) ||
               cls == 0xFA || cls == 0xFC) {
        flags = 0x04;
    } else if (in_range(cls, 0x27, 0x2C) || cls == 0x99 || cls == 0x9F) {
        flags = 0x05;
    } else if (in_range(cls, 0x2D, 0x2E) || in_range(cls, 0x33, 0x38) ||
               in_range(cls, 0x43, 0x4D) || in_range(cls, 0x5D, 0x61)) {
        flags = 0x44;
    } else if (in_range(cls, 0xB5, 0xB8) || cls == 0xBA || in_range(cls, 0xC1, 0xC8)) {
        flags = 0x14;
    } else if (in_range(cls, 0x2F, 0x32) || in_range(cls, 0x62, 0x65) || cls == 0xF2) {
        flags = 0x40;
    } else if (cls == 0x26) {
        flags = 0x41;
    } else if (in_range(cls, 0xB2, 0xB3)) {
        flags = 0x60;
    } else if (in_range(cls, 0x3A, 0x3C) || in_range(cls, 0x41, 0x42)) {
        flags = 0x48;
    } else if (in_range(cls, 0x3D, 0x3F) || in_range(cls, 0x79, 0x7C) ||
               in_range(cls, 0x87, 0x89) || cls == 0x8B || cls == 0x8D ||
               in_range(cls, 0x90, 0x93) || cls == 0x95 || in_range(cls, 0x97, 0x98) ||
               in_range(cls, 0xA0, 0xA2) || in_range(cls, 0xA6, 0xA7) ||
               in_range(cls, 0xD6, 0xD8) || cls == 0xEE) {
        flags = 0x08;
    } else if (in_range(cls, 0x57, 0x5A) || cls == 0xA3 || cls == 0xE0) {
        flags = 0x88;
    } else if (cls == 0x7D || cls == 0x8A || cls == 0x8C ||
               cls == 0x8E || cls == 0x8F || cls == 0x94 || cls == 0x96) {
        flags = 0x09;
    } else if (in_range(cls, 0x7E, 0x85) || in_range(cls, 0xE5, 0xE7)) {
        flags = 0x28;
    } else if (in_range(cls, 0xD9, 0xDF)) {
        flags = 0x18;
    } else if (cls == 0x4E || cls == 0xF5 || in_range(cls, 0xE8, 0xE9)) {
        flags = 0x20;
    } else if (cls == 0x6D || in_range(cls, 0xF4, 0xF6)) {
        flags = 0x80;
    } else if (in_range(cls, 0x6E, 0x71) || in_range(cls, 0x73, 0x78)) {
        flags = 0x81;
    } else if (in_range(cls, 0x66, 0x6C) || cls == 0x72) {
        flags = 0x90;
    } else if (in_range(cls, 0xE1, 0xE4) || in_range(cls, 0xEA, 0xED)) {
        flags = 0xA0;
    }
    /* Original leaves an unmatched class byte at its uninitialized stack value; 0 here. */

    if ((flags & GEN_FLAG_128) != 0 &&
        game->encounter.area.unknown_h[AREA_CLASS_OVERRIDE_INDEX] == CLASS_OVERRIDE_SENTINEL) {
        flags = (uint8_t)((flags & (uint8_t)~GEN_FLAG_128) | 0x01);
    }
    return flags;
}

/* Roll for a replacement tile on an eligible square, including the rare double roll. */
static void vary_single_tile(uint8_t *tile, uint8_t map_id)
{
    int roll = roll_dice(1, PERCENTILE_SIDES, &poolrad_random_seed);
    if (roll == 98) {
        *tile = TILE_VARIANT_98;
    } else if (roll == 99) {
        *tile = TILE_VARIANT_99;
    } else if (roll == 100 && map_id != EXCLUDED_MAP_ID && roll_dice(1, PERCENTILE_SIDES, &poolrad_random_seed) == 1) {
        *tile = roll_dice(1, 10, &poolrad_random_seed) <= 6 ? TILE_VARIANT_LOW : TILE_VARIANT_HIGH;
    }
}

/* Vary every eligible battlefield terrain tile down each column in dice order. */
void vary_eligible_terrain(struct game_state *game)
{
    for (int x = 0; x < GRID_WIDTH; x++) {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            uint8_t *tile = &game->battlefield->terrain[y][x];
            if (tile_info_table[*tile].property == TILE_PROPERTY_ELIGIBLE)
                vary_single_tile(tile, game->map.id);
        }
    }
}

/* Write a horizontal pair's right tile for an in-range row y, wrapping explicitly
 * from the last column to [y + 1][0] when a next row exists. */
static void write_right_terrain_tile(struct grid *grid, int x, int y, uint8_t tile)
{
    if (x >= -1 && x < GRID_WIDTH - 1)
        grid->terrain[y][x + 1] = tile;
    else if (x == GRID_WIDTH - 1 && y + 1 < GRID_HEIGHT)
        grid->terrain[y + 1][0] = tile;
}

/* Place a horizontal two-tile feature within the grid, wrapping the right tile
 * to the next row when valid, and count the pair once. */
void place_horizontal_terrain_pair(struct grid *grid, int8_t x, int8_t y, uint8_t *pairs)
{
    if (y >= 0 && y < GRID_HEIGHT) {
        if (x >= 0 && x < GRID_WIDTH)
            grid->terrain[y][x] = H_PAIR_LEFT;
        write_right_terrain_tile(grid, x, y, H_PAIR_RIGHT);
    }
    *pairs = (uint8_t)(*pairs + 1);
}

/* Round the random starting column down to the next diagonal alignment. */
static int diagonal_start_column(void)
{
    int x = DIAG_START_LIMIT - roll_dice(5, 4, &poolrad_random_seed);
    return x - (x + DIAG_ALIGNMENT) % DIAG_SPACING;
}

/* Stamp a diagonal terrain strip, placing two fallback pairs if none were rolled. */
void stamp_diagonal_terrain(struct game_state *game)
{
    uint8_t flags = classify_terrain_generation_flags(game);
    int chance = 0;
    if ((flags & GEN_FLAG_32) != 0) chance = 35;
    if ((flags & GEN_FLAG_16) != 0) chance = 75;
    if (roll_dice(1, PERCENTILE_SIDES, &poolrad_random_seed) > chance)
        return;

    struct grid *grid = game->battlefield;
    uint8_t pairs = 0;
    int start = diagonal_start_column();

    for (int y = 0; y < GRID_HEIGHT && start + y < GRID_WIDTH; y++) {
        int x = start + y;
        grid->terrain[y][x] = DIAG_LEFT;
        /* Wrap to the next row's first column when valid, matching the original flat write. */
        write_right_terrain_tile(grid, x, y, DIAG_RIGHT);

        if (roll_dice(1, 20, &poolrad_random_seed) == 1 || (pairs % 2) != 0)
            place_horizontal_terrain_pair(grid, (int8_t)x, (int8_t)y, &pairs);
    }

    if (pairs == 0) {
        int y = DIAG_FALLBACK_LIMIT - roll_dice(1, 9, &poolrad_random_seed);
        place_horizontal_terrain_pair(grid, (int8_t)(start + y), (int8_t)y, &pairs);
        place_horizontal_terrain_pair(grid, (int8_t)(start + y + 1), (int8_t)(y + 1), &pairs);
    }
}

/* Compute vertical pair rewrite probability in increasing precedence order. */
static int vertical_pair_chance(uint8_t flags)
{
    int chance = 1;
    if ((flags & GEN_FLAG_2) != 0) chance = 1;
    if ((flags & GEN_FLAG_4) != 0) chance = 3;
    if ((flags & GEN_FLAG_64) != 0) chance = 4;
    if ((flags & GEN_FLAG_8) != 0) chance = 7;
    if ((flags & GEN_FLAG_128) != 0) chance = 0;
    return chance;
}

/* Pick a vertical pair variant, preserving the original's overridden roll. */
static int vertical_pair_variant(uint8_t flags)
{
    int roll = roll_dice(1, 10, &poolrad_random_seed);
    int variant = roll > 8 ? 4 + roll_dice(1, 2, &poolrad_random_seed) : (roll + 1) / 2;
    if ((flags & GEN_FLAG_64) != 0)
        variant = 3 + roll_dice(1, 3, &poolrad_random_seed);
    return variant;
}

/* Rewrite eligible vertical pairs across the battlefield grid. */
void vary_vertical_terrain_pairs(struct game_state *game)
{
    struct grid *grid = game->battlefield;
    uint8_t flags = classify_terrain_generation_flags(game);
    int chance = vertical_pair_chance(flags);

    for (int x = 0; x < GRID_WIDTH; x++) {
        for (int y = 1; y < GRID_HEIGHT; y++) {
            if (tile_info_table[grid->terrain[y][x]].property != TILE_PROPERTY_ELIGIBLE ||
                tile_info_table[grid->terrain[y - 1][x]].property != TILE_PROPERTY_ELIGIBLE) {
                continue;
            }
            if (roll_dice(1, PERCENTILE_SIDES, &poolrad_random_seed) > chance)
                continue;

            int variant = vertical_pair_variant(flags);
            grid->terrain[y][x] = (uint8_t)(VPAIR_LOWER_BASE + variant);
            if (variant < VPAIR_FIRST_SINGLE)
                grid->terrain[y - 1][x] = (uint8_t)(VPAIR_UPPER_BASE + variant);
        }
    }
}

/* Set the five terrain band widths in order of increasing precedence. */
static struct terrain_bands select_band_widths(uint8_t flags)
{
    struct terrain_bands widths = { 0, 6, 15, 0, 40 };
    if ((flags & GEN_FLAG_2) != 0) {
        widths.third = 45;
        widths.fifth = 10;
    }
    if ((flags & GEN_FLAG_4) != 0)
        widths.third = 25;
    if ((flags & GEN_FLAG_64) != 0) {
        widths.fifth = 5;
        widths.fourth = 30;
    }
    if ((flags & GEN_FLAG_128) != 0) {
        widths.first = 15;
        widths.fifth = 25;
        widths.third = 10;
    }
    return widths;
}

/* Rewrite one eligible cell using the five weighted dice bands. */
static void vary_cell_by_band(struct game_state *game, int x, int y,
                              struct terrain_bands widths)
{
    uint8_t *tile = &game->battlefield->terrain[y][x];
    int roll = roll_dice(1, 255, &poolrad_random_seed);

    if (roll <= widths.first) {
        int sub = roll_dice(1, 4, &poolrad_random_seed);
        if (sub < 4) {
            *tile = (uint8_t)(BAND_FIRST_BASE + sub);
        } else if (y > 0 && tile_info_table[game->battlefield->terrain[y - 1][x]].property ==
                                TILE_PROPERTY_ELIGIBLE) {
            game->battlefield->terrain[y - 1][x] = BAND_PAIR_TOP;
            *tile = BAND_PAIR_BOTTOM;
        }
        return;
    }

    roll -= widths.first;
    if (roll <= widths.second) {
        *tile = (uint8_t)(BAND_SECOND_BASE + roll_dice(1, 3, &poolrad_random_seed));
        return;
    }

    roll -= widths.second;
    if (roll <= widths.third) {
        *tile = (uint8_t)(BAND_THIRD_BASE + roll_dice(1, 4, &poolrad_random_seed));
        return;
    }

    roll -= widths.third;
    if (roll <= widths.fourth) {
        *tile = (uint8_t)(BAND_FOURTH_BASE + 1 + (roll_dice(1, 10, &poolrad_random_seed) - 1) / 3);
        return;
    }

    if (roll - widths.fourth <= widths.fifth) {
        int variant = roll_dice(1, 4, &poolrad_random_seed);
        if (variant == 4 && (classify_terrain_generation_flags(game) & GEN_FLAG_64) == 0)
            variant = roll_dice(1, 3, &poolrad_random_seed);
        *tile = (uint8_t)(BAND_FIFTH_BASE + variant);
    }
}

/* Apply weighted dice bands to all eligible tiles in column order. */
void vary_terrain_by_bands(struct game_state *game)
{
    uint8_t flags = classify_terrain_generation_flags(game);
    struct terrain_bands widths = select_band_widths(flags);

    for (int x = 0; x < GRID_WIDTH; x++) {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            if (tile_info_table[game->battlefield->terrain[y][x]].property == TILE_PROPERTY_ELIGIBLE)
                vary_cell_by_band(game, x, y, widths);
        }
    }
}

/* Fill the battlefield with base terrain, select its class, and run all dice passes. */
void fill_battlefield_terrain(struct game_state *game)
{
    memset(game->battlefield->terrain, TERRAIN_BASE_FILL, sizeof(game->battlefield->terrain));

    int8_t tx = (int8_t)game->encounter.area.unknown_a[AREA_TERRAIN_X_INDEX];
    int8_t ty = (int8_t)game->encounter.area.unknown_a[AREA_TERRAIN_Y_INDEX];

    if (current_game.unknown_a == TERRAIN_MODE_THREE)
        tx = (int8_t)(tx + 13);
    if (current_game.unknown_a == TERRAIN_MODE_FOUR)
        tx = (int8_t)(tx + 26);

    terrain_class_byte = overland_tile_map[ty][tx];

    stamp_diagonal_terrain(game);
    vary_vertical_terrain_pairs(game);
    vary_terrain_by_bands(game);
    vary_eligible_terrain(game);
}
