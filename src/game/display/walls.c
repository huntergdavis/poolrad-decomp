#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum {
    MAP_VIEW_SIZE = 11,
    MAP_VIEW_MAX_ORIGIN = 5,
    MAP_BASE_TILE = 260,
    MAP_MARKER_BASE = 256,
    SLICE_BYTES = 156,
    WALL_RECORD_SLICES = 5,
    WALL_RECORD_BYTES = WALL_RECORD_SLICES * SLICE_BYTES,
    WALL_SLOT_MIN = 1,
    WALL_SLOT_MAX = 3,
    WALL_MAX_SLOTS = 4,
    DIR_TURN_RIGHT = 2,
    DIR_REVERSE = 4,
    DIR_TURN_LEFT = 6,
    DIR_COUNT = 8
};

/* Clamp origin - 5 to [0, 5] and return the relative offset from the clamped origin. */
static int8_t clamp_map_origin(int8_t coord, int8_t *origin)
{
    int16_t clamped = (int16_t)coord - 5;
    if (clamped < 0)
        clamped = 0;
    if (clamped > MAP_VIEW_MAX_ORIGIN)
        clamped = MAP_VIEW_MAX_ORIGIN;
    *origin = (int8_t)clamped;
    return (int8_t)(coord - *origin);
}

/* Draw an 11x11 overhead dungeon map section around (center_x, center_y) with a facing arrow. */
void draw_dungeon_map_section(int8_t center_x, int8_t center_y, uint8_t facing)
{
    int8_t origin_x, origin_y;
    int8_t rel_x = clamp_map_origin(center_x, &origin_x);
    int8_t rel_y = clamp_map_origin(center_y, &origin_y);

    for (int8_t dy = 0; dy < MAP_VIEW_SIZE; dy++) {
        int8_t map_y = (int8_t)(origin_y + dy);
        for (int8_t dx = 0; dx < MAP_VIEW_SIZE; dx++) {
            int8_t map_x = (int8_t)(origin_x + dx);
            uint16_t tile = MAP_BASE_TILE;

            if (read_map_wall(map_x, map_y, 0) > 0)
                tile += 1;
            if (read_map_wall(map_x, map_y, 2) > 0)
                tile += 2;
            if (read_map_wall(map_x, map_y, 4) > 0)
                tile += 4;
            if (read_map_wall(map_x, map_y, 6) > 0)
                tile += 8;

            draw_symbol_tile((uint8_t)(dx + 2), (uint8_t)(dy + 2), tile, 1, 0);
        }
    }

    draw_symbol_tile((uint8_t)(rel_x + 2), (uint8_t)(rel_y + 2),
                     (uint16_t)(MAP_MARKER_BASE + (facing >> 1)), 1, 0);
    flush_view_display();
}

/* Draw the four horizontal background bands of the directional exploration view. */
void draw_view_background_bands(void)
{
    draw_clipped_pattern(offscreen_bitmap, view_band_pattern, view_band_colors[0], 43, 11, 16, 2);
    draw_clipped_pattern(offscreen_bitmap, view_band_pattern, view_band_colors[1], 1, 11, 59, 2);
    draw_clipped_pattern(offscreen_bitmap, view_band_pattern, view_band_colors[2], 2, 11, 60, 2);
    draw_clipped_pattern(offscreen_bitmap, view_band_pattern, view_band_colors[3], 42, 11, 62, 2);
}

/* Place nonzero tiles of one wall perspective piece inside the 11x11 dungeon viewport. */
void draw_view_piece(int8_t origin_x, int8_t origin_y, uint8_t slice, uint8_t view)
{
    uint8_t cursor = view_piece_starts[view];
    int16_t last_x = (int16_t)origin_x + view_piece_cols[view] - 1;
    int16_t last_y = (int16_t)origin_y + view_piece_rows[view] - 1;
    uint16_t slice_offset = (uint16_t)((slice - 1u) * SLICE_BYTES);

    for (int16_t y = origin_y; y <= last_y; y++) {
        for (int16_t x = origin_x; x <= last_x; x++) {
            if (x >= 0 && x < MAP_VIEW_SIZE && y >= 0 && y < MAP_VIEW_SIZE) {
                uint8_t tile = wall_piece_buffer[slice_offset + cursor];
                if (tile != 0)
                    draw_symbol_tile((uint8_t)(x + 2), (uint8_t)(y + 2), tile, 1, 1);
            }
            cursor++;
        }
    }
}

/* Flush the offscreen view buffer to the display. */
void flush_view_display(void)
{
    flush_dirty_spans();
}

/* Draw one side sweep of the farthest wall depth layer (front walls and connecting corners). */
static void draw_far_layer_sweep(int16_t base_x, int16_t base_y, uint8_t facing,
                                 uint8_t step_dir, uint8_t other_dir, int8_t corner_adj,
                                 int16_t x_step, int16_t corner_x, uint8_t corner_y,
                                 int16_t wall_x, uint8_t wall_y)
{
    int16_t x = base_x;
    int16_t y = base_y;
    int16_t offset = 0;
    uint8_t prev_wall = 0;

    for (uint8_t i = 0; i < 4; i++) {
        uint8_t front_wall = read_map_wall((int8_t)x, (int8_t)y, facing);
        if (!is_in_map_grid((int8_t)x, (int8_t)y) &&
            read_map_wall((int8_t)x, (int8_t)y, other_dir) == 0) {
            prev_wall = 0;
        }

        if (front_wall != 0) {
            if (prev_wall > 0)
                draw_view_piece((int8_t)(corner_x + offset + corner_adj), (int8_t)corner_y, prev_wall, 9);
            prev_wall = front_wall;
            draw_view_piece((int8_t)(wall_x + offset), (int8_t)wall_y, front_wall, 0);
        } else {
            if (prev_wall > 0) {
                int8_t px = (int8_t)(x - direction_step_x[step_dir]);
                int8_t py = (int8_t)(y - direction_step_y[step_dir]);
                if (read_map_wall(px, py, step_dir) != 0)
                    draw_view_piece((int8_t)(corner_x + offset + corner_adj), (int8_t)corner_y, prev_wall, 9);
            }
            prev_wall = 0;
        }

        offset = (int16_t)(offset + x_step);
        x = (int16_t)(x + direction_step_x[step_dir]);
        y = (int16_t)(y + direction_step_y[step_dir]);
    }
}

/* Draw side walls along one edge of the farthest depth layer. */
static void draw_far_layer_edge(int16_t base_x, int16_t base_y, uint8_t side_dir,
                                int16_t origin_x, uint8_t origin_y, uint8_t view,
                                int8_t adj, int16_t x_step)
{
    int16_t x = base_x;
    int16_t y = base_y;
    int16_t offset = 0;

    for (uint8_t i = 0; i < 3; i++) {
        uint8_t wall = read_map_wall((int8_t)x, (int8_t)y, side_dir);
        if (wall != 0) {
            int8_t shift = (i == 0) ? 0 : adj;
            draw_view_piece((int8_t)(origin_x + offset + shift), (int8_t)origin_y, wall, view);
        }
        offset = (int16_t)(offset + x_step);
        x = (int16_t)(x + direction_step_x[side_dir]);
        y = (int16_t)(y + direction_step_y[side_dir]);
    }
}

/* Draw front and side walls for one depth band on the left or right side of the viewport. */
static void draw_depth_band_side(int16_t base_x, int16_t base_y, uint8_t facing,
                                 uint8_t start_dir, int step_count, int count,
                                 int16_t init_offset, int16_t x_step,
                                 uint8_t adv_dir, uint8_t side_dir,
                                 int16_t front_x, uint8_t front_y, uint8_t front_view,
                                 int16_t side_x, uint8_t side_y, uint8_t side_view)
{
    int16_t x = (int16_t)(base_x + step_count * direction_step_x[start_dir]);
    int16_t y = (int16_t)(base_y + step_count * direction_step_y[start_dir]);
    int16_t offset = init_offset;

    for (int i = 0; i < count; i++) {
        uint8_t front_wall = read_map_wall((int8_t)x, (int8_t)y, facing);
        if (front_wall != 0)
            draw_view_piece((int8_t)(front_x + offset), (int8_t)front_y, front_wall, front_view);

        uint8_t side_wall = read_map_wall((int8_t)x, (int8_t)y, side_dir);
        if (side_wall != 0)
            draw_view_piece((int8_t)(side_x + offset), (int8_t)side_y, side_wall, side_view);

        offset = (int16_t)(offset + x_step);
        x = (int16_t)(x + direction_step_x[adv_dir]);
        y = (int16_t)(y + direction_step_y[adv_dir]);
    }
}

/* Render the 3D directional dungeon view from (party_x, party_y, facing), or fall back to the 11x11 map. */
void draw_directional_wall_view(int8_t party_x, int8_t party_y, uint8_t facing)
{
    if (map_fallback_flag) {
        draw_dungeon_map_section(party_x, party_y, facing);
        return;
    }

    draw_view_background_bands();

    uint8_t left_dir = (uint8_t)((facing + DIR_TURN_LEFT) % DIR_COUNT);
    uint8_t back_dir = (uint8_t)((facing + DIR_REVERSE) % DIR_COUNT);
    uint8_t right_dir = (uint8_t)((facing + DIR_TURN_RIGHT) % DIR_COUNT);
    int16_t step_x = direction_step_x[facing];
    int16_t step_y = direction_step_y[facing];
    int16_t x = (int16_t)(party_x + 2 * step_x);
    int16_t y = (int16_t)(party_y + 2 * step_y);

    for (int layer = 2; layer >= 0; layer--) {
        if (layer == 2) {
            draw_far_layer_sweep(x, y, facing, left_dir, right_dir, 1, -2,
                                 view_corner_x, view_corner_y, view_far_wall_x, view_far_wall_y);
            draw_far_layer_sweep(x, y, facing, right_dir, left_dir, -1, 2,
                                 view_corner_x, view_corner_y, view_far_wall_x, view_far_wall_y);
            draw_far_layer_edge(x, y, left_dir, view_far_left_x, view_far_left_y, 1, -1, -2);
            draw_far_layer_edge(x, y, right_dir, view_far_right_x, view_far_right_y, 2, 1, 2);
        } else if (layer == 1) {
            draw_depth_band_side(x, y, facing, left_dir, 2, 3, -6, 3, right_dir, left_dir,
                                 view_mid_front_x, view_mid_front_y, 3,
                                 view_mid_left_x, view_mid_left_y, 4);
            draw_depth_band_side(x, y, facing, right_dir, 2, 3, 6, -3, left_dir, right_dir,
                                 view_mid_front_x, view_mid_front_y, 3,
                                 view_mid_right_x, view_mid_right_y, 5);
        } else {
            draw_depth_band_side(x, y, facing, left_dir, 1, 2, -7, 7, right_dir, left_dir,
                                 view_near_front_x, view_near_front_y, 6,
                                 view_near_left_x, view_near_left_y, 7);
            draw_depth_band_side(x, y, facing, right_dir, 1, 2, 7, -7, left_dir, right_dir,
                                 view_near_front_x, view_near_front_y, 6,
                                 view_near_right_x, view_near_right_y, 8);
        }

        x = (int16_t)(x + direction_step_x[back_dir]);
        y = (int16_t)(y + direction_step_y[back_dir]);
    }

    flush_view_display();
}

/* Load a wall definition block into consecutive wall slots (1..3) and adjust piece indices. */
void load_wall_set(uint8_t block_id, uint8_t first_slot)
{
    if (first_slot < WALL_SLOT_MIN || first_slot > WALL_SLOT_MAX)
        return;

    char name[MAX_TEXT_LEN + 1];
    uint8_t *raw = NULL;
    uint16_t size = 0;

    snprintf(name, sizeof(name), "%s%u", game_text(TEXT_WALLDEF_PREFIX), (unsigned)game_state_ptr->resource_file);
    load_archive_entry(name, game_text(TEXT_WALLDEF_SUFFIX), block_id, &raw, &size);

    if (size == 0 || !raw || (first_slot + size / WALL_RECORD_BYTES) > WALL_MAX_SLOTS) {
        restore_video_mode();
        report_console_line(game_text(TEXT_WALLDEF_LOAD_ERROR));
        (void)read_key();
        restore_video_mode();
        quit_game();
        return;
    }

    uint8_t piece_delta = (uint8_t)(symbol_band_bases[first_slot] - symbol_band_bases[1]);
    uint16_t src_off = 0;
    uint16_t record_count = 0;

    while (src_off < size) {
        uint8_t slot = (uint8_t)(first_slot + record_count);
        memcpy(&wall_piece_buffer[(slot - 1u) * WALL_RECORD_BYTES], &raw[src_off], WALL_RECORD_BYTES);
        src_off = (uint16_t)(src_off + WALL_RECORD_BYTES);
        record_count++;
    }
    free_bytes(raw, size);

    for (uint16_t rec = 1; rec <= record_count; rec++) {
        uint8_t slot = (uint8_t)(first_slot + rec - 1u);
        if (slot < WALL_SLOT_MIN || slot > WALL_SLOT_MAX)
            continue;

        loaded_wall_pairs[slot][0] = 0xFFFFu;
        loaded_wall_pairs[slot][1] = 0xFFFFu;

        uint16_t base = (uint16_t)((slot - 1u) * WALL_RECORD_BYTES);
        for (uint8_t row = 0; row < WALL_RECORD_SLICES; row++) {
            uint16_t row_off = (uint16_t)(base + row * SLICE_BYTES);
            for (uint16_t col = 0; col < SLICE_BYTES; col++) {
                if (wall_piece_buffer[row_off + col] >= wall_piece_adjust_threshold)
                    wall_piece_buffer[row_off + col] = (uint8_t)(wall_piece_buffer[row_off + col] + piece_delta);
            }
        }

        uint8_t disk_id = block_id;
        if (record_count > 1) {
            if (disk_id == 0)
                disk_id = 10;
            disk_id = (uint8_t)(disk_id * 10u + rec);
        }
        load_symbol_set(slot, disk_id);
    }

    if (block_id == 10)
        block_id = 0;
    loaded_wall_pairs[first_slot][0] = block_id;
    loaded_wall_pairs[first_slot][1] = first_slot;
}
