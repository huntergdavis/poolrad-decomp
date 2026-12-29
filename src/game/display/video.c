#include "../common/runtime.h"


#include <stdbool.h>
#include <stdint.h>

enum {
    PALETTE_INDEX_THRESHOLD = 8,
    PALETTE_HIGH_OFFSET = 8,
    PALETTE_COMMAND_COUNT = 16,
    CELL_SCANLINES = 8,
    EGA_ROW_BYTES = 40
};

/* Apply either crossed (0->8, 8->0) or matching (0->0, 8->8) palette pairs in layout mode one. */
void apply_mode_one_palette_pairs(bool crossed)
{
    if (display_layout_mode != LAYOUT_FOUR_BYTE_GROUPS)
        return;

    if (crossed) {
        update_palette_register(8, 0);
        update_palette_register(0, 8);
    } else {
        update_palette_register(0, 0);
        update_palette_register(8, 8);
    }
}

/* Stage a single palette register update entry and submit it to the video driver. */
void update_palette_register(uint8_t color_index, uint8_t target_value)
{
    uint8_t mapped_index = (color_index >= PALETTE_INDEX_THRESHOLD)
                         ? (uint8_t)(color_index + PALETTE_HIGH_OFFSET)
                         : color_index;

    staged_palette_command.mode = 0;
    staged_palette_command.count = PALETTE_COMMAND_COUNT;
    staged_palette_command.value = target_value;
    staged_palette_command.index = mapped_index;
    video_apply_palette_command(&staged_palette_command, PALETTE_COMMAND_COUNT);
}

/* Reset EGA graphics controller and sequencer registers to their default write state. */
void reset_ega_registers(void)
{
    video_reset_ega_defaults();
}

/* Select the active EGA drawing page. */
void set_ega_draw_page(uint8_t page)
{
    video_select_draw_page(page);
}

/* Fill an inclusive character-cell rectangle on the requested EGA page and restore the previous page. */
void fill_ega_cell_rect(int8_t left, int8_t top, int8_t right, int8_t bottom,
                        uint8_t page, uint8_t color)
{
    uint8_t saved_page = active_ega_page;
    uint16_t row_offset = (uint16_t)((int32_t)top * EGA_ROW_BYTES * CELL_SCANLINES + left);
    /* Unsigned count matches original: if bottom < top, last_row wraps to a large number. */
    uint16_t last_row = (uint16_t)(((int16_t)bottom - (int16_t)top + 1) * CELL_SCANLINES - 1);
    uint16_t width = (uint16_t)((int16_t)right - (int16_t)left + 1);

    set_ega_draw_page(page);
    reset_ega_registers();
    video_set_ega_write_mode(2);

    for (uint16_t row = 0; ; row++) {
        video_fill_ega_span(row_offset, width, color);
        row_offset = (uint16_t)(row_offset + EGA_ROW_BYTES);
        if (row == last_row)
            break;
    }

    video_set_ega_write_mode(0);
    active_ega_page = saved_page;
    set_ega_draw_page(active_ega_page);
}
