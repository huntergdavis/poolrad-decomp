#include "../common/runtime.h"


#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    BORDER_TILE_BASE = 276,
    BORDER_CORNER_OFFSET = 0,
    BORDER_VERTICAL_OFFSET = 1,
    BORDER_HORIZONTAL_OFFSET = 2,
    CAPTION_MAX_LEN = 40
};

/* Draw three standard playfield boxes and optionally the inner left viewport box. */
void draw_standard_ui_boxes(bool include_inner_box)
{
    draw_frame_with_caption(1, 1, 38, 22, 0, 15, game_text(TEXT_REDRAW_FRAME_TITLE));
    draw_frame_with_caption(1, 17, 38, 22, 0, 15, game_text(TEXT_REDRAW_FRAME_TITLE));
    draw_frame_with_caption(1, 1, 15, 15, 0, 15, "");
    if (include_inner_box)
        draw_frame_with_caption(3, 3, 13, 13, 0, 15, "");
}

/* Redraw the screen layout, view content, and status panels for the current game mode. */
void redraw_screen_for_game_mode(void)
{
    switch (game_state_ptr->mode) {
    case 0:
        draw_frame_with_caption(1, 1, 38, 22, 0, 15, game_text(TEXT_REDRAW_FRAME_TITLE));
        break;
    case 1:
        draw_standard_ui_boxes(true);
        refresh_portrait_cache_slots(picture_slot_a, picture_slot_b);
        draw_portrait_pair(3, 3, true);
        break;
    case 2:
        draw_standard_ui_boxes(true);
        load_picture_bitmap_set(game_text(TEXT_REDRAW_PICTURE_ARCHIVE), 29, 0, &picture_scratch);
        draw_party_status_list(game_state_ptr->party.active);
        display_status_line();
        break;
    case 3:
        draw_standard_ui_boxes(false);
        refresh_selected_exploration_view();
        draw_party_status_list(game_state_ptr->party.active);
        display_status_line();
        break;
    case 4:
        draw_standard_ui_boxes(true);
        refresh_selected_exploration_view();
        draw_party_status_list(game_state_ptr->party.active);
        display_status_line();
        break;
    case 6:
        draw_standard_ui_boxes(true);
        load_picture_bitmap_set(game_text(TEXT_REDRAW_PICTURE_ARCHIVE), 1, 0, &picture_scratch);
        draw_party_status_list(game_state_ptr->party.active);
        break;
    default:
        break;
    }
}

/* Draw the combat view frames, clear the footer rows, and redraw the combat map centered on the viewport. */
void draw_combat_view_layout(void)
{
    clear_video_screen();
    draw_frame_with_caption(1, 1, 21, 21, 0, 0, "");
    draw_frame_with_caption(23, 1, 38, 21, 0, 0, "");
    clear_display_rectangle(0, 23, 39, 24, CLEAR_LAYER_FRAME);
    redraw_combat_viewport((int16_t)game_state_ptr->battlefield->view_x + 3,
                           (int16_t)game_state_ptr->battlefield->view_y + 3,
                           0xFF, 8);
}

/* Draw a tile border one cell outside the given inclusive rectangle using corner_style. */
void draw_tile_border(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                      uint8_t corner_style)
{
    uint8_t outer_left = (uint8_t)(left - 1u);
    uint8_t outer_top = (uint8_t)(top - 1u);
    uint8_t outer_right = (uint8_t)(right + 1u);
    uint8_t outer_bottom = (uint8_t)(bottom + 1u);
    uint16_t base = (uint16_t)(BORDER_TILE_BASE + corner_style * 3u);

    draw_symbol_tile(outer_left, outer_top, base + BORDER_CORNER_OFFSET, 0, 0);
    draw_symbol_tile(outer_right, outer_top, base + BORDER_CORNER_OFFSET, 0, 0);
    draw_symbol_tile(outer_left, outer_bottom, base + BORDER_CORNER_OFFSET, 0, 0);
    draw_symbol_tile(outer_right, outer_bottom, base + BORDER_CORNER_OFFSET, 0, 0);

    for (int8_t x = (int8_t)(outer_left + 1); x <= (int8_t)(outer_right - 1); x++) {
        draw_symbol_tile((uint8_t)x, outer_top, base + BORDER_HORIZONTAL_OFFSET, 0, 0);
        draw_symbol_tile((uint8_t)x, outer_bottom, base + BORDER_HORIZONTAL_OFFSET, 0, 0);
    }

    for (int8_t y = (int8_t)(outer_top + 1); y <= (int8_t)(outer_bottom - 1); y++) {
        draw_symbol_tile(outer_left, (uint8_t)y, base + BORDER_VERTICAL_OFFSET, 0, 0);
        draw_symbol_tile(outer_right, (uint8_t)y, base + BORDER_VERTICAL_OFFSET, 0, 0);
    }
}

/* Clear an inclusive character-cell rectangle on the requested frame or window layer. */
void clear_display_rectangle(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                             enum clear_layer layer)
{
    (void)layer;
    int16_t x1 = (int8_t)left;
    int16_t y1 = (int8_t)top;
    int16_t x2 = (int8_t)right;
    int16_t y2 = (int8_t)bottom;
    enum display_layout layout = (enum display_layout)display_layout_mode;

    if (layout == LAYOUT_FOUR_BYTE_GROUPS) {
        fill_ega_cell_rect((int8_t)left, (int8_t)top, (int8_t)right, (int8_t)bottom, 0, 0);
        fill_ega_cell_rect((int8_t)left, (int8_t)top, (int8_t)right, (int8_t)bottom, 1, 0);
        return;
    }

    if (layout == LAYOUT_TWO_BYTE_UNITS) {
        uint16_t first_row = (uint16_t)(y1 << 2);
        uint16_t last_row = (uint16_t)((y2 << 2) + 3);
        uint16_t span_bytes = (uint16_t)((x2 - x1 + 1) << 1);
        uint16_t left_byte = (uint16_t)(x1 << 1);

        for (uint16_t row = first_row; row <= last_row; row++) {
            video_clear_packed_span(0, row, left_byte, span_bytes);
            video_clear_packed_span(1, row, left_byte, span_bytes);
        }
        return;
    }

    if (layout == LAYOUT_FOUR_SEPARATE_BYTES) {
        uint16_t first_row = (uint16_t)(y1 << 1);
        uint16_t last_row = (uint16_t)((y2 << 1) + 1);
        uint16_t left_byte = (uint16_t)(x1 << 2);
        uint16_t span_bytes = (uint16_t)((x2 - x1 + 1) << 2);

        for (uint16_t row = first_row; row <= last_row; row++) {
            for (uint8_t bank = 0; bank < 4; bank++)
                video_clear_packed_span(bank, row, left_byte, span_bytes);
        }
    }
}

/* Clear the interior, draw a tile border, and optionally print a centered caption on the top edge. */
void draw_frame_with_caption(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                             uint8_t corner_style, uint8_t caption_color, const char *caption)
{
    char text[CAPTION_MAX_LEN + 1];
    copy_bounded_string(text, sizeof(text), caption ? caption : "");

    clear_display_rectangle(left, top, right, bottom, CLEAR_LAYER_FRAME);
    draw_tile_border(left, top, right, bottom, corner_style);

    size_t len = strlen(text);
    if (len != 0) {
        int16_t center_x = ((int16_t)(int8_t)left + (int16_t)(int8_t)right - (int16_t)len) / 2;
        print_text_at((uint8_t)center_x, top, caption_color, text);
    }
}
