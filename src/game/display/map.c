#include "../common/runtime.h"


#include <stdbool.h>
#include <stdint.h>

enum {
    MAP_OVERLAY_MIN = 2,
    MAP_OVERLAY_MAX_X = 42,
    MAP_OVERLAY_EDGE_X = 43,
    MAP_OVERLAY_MAX_Y = 34,
    MAP_OVERLAY_EDGE_Y = 35,
    MAP_GRID_WIDTH = 44,
    EXPLORATION_VIEW_MAX_X = 39,
    EXPLORATION_VIEW_MAX_Y = 31,
    WINDOW_TILE_COUNT = 5,
    WINDOW_TILE_STEP = 3,
    OVERLAY_ENTRY_COUNT = 9
};

/* Map a raw coordinate into display band 0..4 (clamping interior values to 2). */
static uint8_t band_coordinate(int16_t coord, int16_t interior_limit, int16_t edge_limit)
{
    if (coord < MAP_OVERLAY_MIN)
        return (uint8_t)coord;
    if (coord < interior_limit)
        return 2;
    if (coord < edge_limit)
        return 3;
    return 4;
}

/* Draw the animated party position marker over the banded exploration map overlay. */
void draw_map_position_overlay(void)
{
    int16_t raw_x = (int8_t)((uint8_t)tile_column_offset[game_state_ptr->unknown_a] +
                             (uint8_t)(*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x186/2)));
    int16_t raw_y = (*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x188/2));

    uint8_t band_x = band_coordinate(raw_x, MAP_OVERLAY_MAX_X, MAP_OVERLAY_EDGE_X);
    uint8_t band_y = band_coordinate(raw_y, MAP_OVERLAY_MAX_Y, MAP_OVERLAY_EDGE_Y);

    uint8_t counter = map_marker_phase;
    draw_map_marker_tile(band_x, band_y, game_state_ptr->party.facing,
                         (uint8_t)(counter % 2), (uint8_t)(9 + counter / 2));
    map_marker_phase = (uint8_t)((counter + 1) % 6);
    flush_dirty_spans();
}

/* Map a sky or ground byte code to the corresponding view band color byte (slot 0..2). */
uint8_t map_view_parameter_byte(uint8_t slot, uint8_t value)
{
    switch (slot) {
    case 0:
        if (value == 0x08 || value == 0x41)
            return 0;
        return 15;
    case 1:
        if (value == 0x08)
            return 8;
        return 7;
    case 2:
        if (value == 0x0B)
            return 8;
        if (value == 0x06)
            return 1;
        return 6;
    default:
        return 0;
    }
}

/* Store all four view background color band bytes. */
void store_view_parameters(uint8_t sky, uint8_t horizon_top,
                           uint8_t horizon_bottom, uint8_t ground)
{
    view_band_colors[0] = sky;
    view_band_colors[1] = horizon_top;
    view_band_colors[2] = horizon_bottom;
    view_band_colors[3] = ground;
}

/* Update the directional dungeon view or scrolled overhead map for the active exploration mode. */
void refresh_selected_exploration_view(void)
{
    uint8_t mode = game_state_ptr->unknown_a;
    if (game_state_ptr->encounter.area.picture_mode != 0)
        mode = 1;

    if (mode == 1) {
        game_state_ptr->party.cell = map_special(&game_state_ptr->map, game_state_ptr->party.x,
                                                   game_state_ptr->party.y);
        uint8_t color_index = (game_state_ptr->party.cell > 0x7F)
                            ? (*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x1fc/2))
                            : (*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x1fa/2));
        view_band_colors[0] = view_backdrop_colors[color_index];

        if (current_vm.dirty_tint) {
            view_band_colors[1] = map_view_parameter_byte(0, current_vm.wall_tint_b);
            view_band_colors[2] = map_view_parameter_byte(1, current_vm.wall_tint_b);
            view_band_colors[3] = map_view_parameter_byte(2, current_vm.wall_tint_a);
        }

        store_view_parameters(view_band_colors[0], view_band_colors[1],
                              view_band_colors[2], view_band_colors[3]);
        if (game_state_ptr->encounter.area.unknown_c[8] != 0)
            map_fallback_flag = 0;

        draw_directional_wall_view(game_state_ptr->party.x,
                                   game_state_ptr->party.y,
                                   game_state_ptr->party.facing);
        return;
    }

    if (mode < 2 || mode > 4)
        return;

    int8_t view_x = (int8_t)((uint8_t)tile_column_offset[mode] +
                             (uint8_t)(*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x186/2)) - 2);
    if (view_x < 0)
        view_x = 0;
    if (view_x > EXPLORATION_VIEW_MAX_X)
        view_x = EXPLORATION_VIEW_MAX_X;

    int8_t view_y = (int8_t)((uint8_t)(*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x188/2)) - 2);
    if (view_y < 0)
        view_y = 0;
    if (view_y > EXPLORATION_VIEW_MAX_Y)
        view_y = EXPLORATION_VIEW_MAX_Y;

    draw_five_by_five_map_window(view_x, view_y);
    draw_map_position_overlay();
}

/* Return true when map overlay entry k should replace the base tile at its coordinates. */
static bool overlay_entry_visible(uint8_t k)
{
    switch (k) {
    case 3:
        return (*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x318/2)) != 0xFF;
    case 4:
        return (*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x3a4/2)) != 0 ||
               ((*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x2f8/2)) & 8) != 0 ||
               (*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x33e/2)) == 0;
    case 5:
        return ((*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x340/2)) & 2) == 0;
    case 6:
        return true;
    case 7:
        return ((*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x340/2)) & 1) == 0;
    case 8:
    case 9:
        return (*ecl_area_word_slot(&game_state_ptr->encounter.area, 0x366/2)) > 0xFD;
    default:
        return false;
    }
}

/* Draw a 5x5 grid of exploration map tiles starting at (origin_x, origin_y). */
void draw_five_by_five_map_window(int16_t origin_x, int16_t origin_y)
{
    uint8_t screen_y = 0;
    for (uint8_t row = 0; row < WINDOW_TILE_COUNT; row++) {
        uint8_t screen_x = 0;
        for (uint8_t col = 0; col < WINDOW_TILE_COUNT; col++) {
            int8_t map_x = (int8_t)(origin_x + col);
            int8_t map_y = (int8_t)(origin_y + row);
            uint8_t tile = (uint8_t)(overland_tile_map[map_y][map_x] - 1u);

            for (uint8_t k = 1; k <= OVERLAY_ENTRY_COUNT; k++) {
                const struct map_overlay_entry *entry = &area_overlay_entries[k];
                if ((int32_t)map_x == (int32_t)entry->x &&
                    (int32_t)map_y == (int32_t)entry->y &&
                    overlay_entry_visible(k)) {
                    tile = (uint8_t)(entry->tile_id - 1u);
                }
            }

            draw_map_window_tile((int8_t)screen_x, (int8_t)screen_y, tile, 1);
            screen_x = (uint8_t)(screen_x + WINDOW_TILE_STEP);
        }
        screen_y = (uint8_t)(screen_y + WINDOW_TILE_STEP);
    }
}

/* Draw the fixed three-box exploration map layout. */
void draw_map_screen_layout(void)
{
    draw_frame_with_caption(1, 1, 15, 15, 0, 0, "");
    draw_frame_with_caption(17, 1, 38, 15, 0, 0, "");
    draw_frame_with_caption(1, 17, 38, 22, 0, 0, "");
}

/* Switch the game into mode three and redraw the map, status line, and party panel. */
void enter_map_mode_and_redraw(void)
{
    game_state_ptr->mode = 3;
    draw_map_screen_layout();
    refresh_selected_exploration_view();
    draw_map_position_overlay();
    display_status_line();
    draw_party_status_list(game_state_ptr->party.active);
}
