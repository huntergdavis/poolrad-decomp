#include "platform.h"

#include <string.h>

enum {
    BIOS_FN_SET_VIDEO_MODE = 0,
    BIOS_FN_SET_CURSOR_POS = 2,
    BIOS_FN_SET_ACTIVE_PAGE = 5,
    BIOS_FN_WRITE_CHAR_ATTR = 9,

    CLEAR_MODE_CGA = 0,
    CLEAR_MODE_EGA = 1,
    CLEAR_MODE_TANDY = 2,

    VIDEO_PLANE_BYTES = 8000,
    EGA_SCREEN_RIGHT = 39,
    EGA_SCREEN_BOTTOM = 24,
    EGA_PAGE_BASE_UNITS = 40960u,
    EGA_PAGE_STRIDE_SHIFT = 9,

    MAX_MESSAGE_LENGTH = 255
};

enum video_plane_index {
    VIDEO_PLANE_0 = 0,
    VIDEO_PLANE_1 = 1,
    VIDEO_PLANE_2 = 2,
    VIDEO_PLANE_3 = 3
};

/* Move the BIOS cursor on the given page to column, row. */
static void position_bios_cursor(uint8_t page, uint8_t column, uint8_t row)
{
    bios_video_regs.ah = BIOS_FN_SET_CURSOR_POS;
    bios_video_regs.bh = page;
    bios_video_regs.dh = row;
    bios_video_regs.dl = column;
    bios_video_call(&bios_video_regs);
}

/* Write a run of characters with the chosen attribute on one page. */
static void write_bios_run(uint8_t page, bool translate_cga, uint8_t column, uint8_t row,
                           uint8_t attr, uint8_t count, uint8_t ch)
{
    position_bios_cursor(page, column, row);

    /* Only the primary page consults the CGA attribute map. */
    uint8_t effective_attr = attr;
    if (translate_cga && screen_clear_mode == CLEAR_MODE_CGA) {
        effective_attr = cga_attribute_map[attr];
    }

    bios_video_regs.ah = BIOS_FN_WRITE_CHAR_ATTR;
    bios_video_regs.al = ch;
    bios_video_regs.bh = page;
    bios_video_regs.bl = effective_attr;
    bios_video_regs.cx = count;
    bios_video_call(&bios_video_regs);
}

/* Remember the current video mode and switch BIOS video output to the requested mode. */
void set_video_mode(uint8_t mode)
{
    previous_video_mode = current_video_mode;
    bios_video_regs.ah = BIOS_FN_SET_VIDEO_MODE;
    bios_video_regs.al = mode;
    bios_video_call(&bios_video_regs);
    current_video_mode = mode;
}

/* Restore the previously saved video mode. */
void restore_video_mode(void)
{
    set_video_mode(previous_video_mode);
}

/* Select the active BIOS video page and update the cached video page base. */
void select_video_page(uint8_t page)
{
    bios_video_regs.ah = BIOS_FN_SET_ACTIVE_PAGE;
    bios_video_regs.al = page;
    bios_video_call(&bios_video_regs);
    video_page_base = (uint16_t)(EGA_PAGE_BASE_UNITS + ((uint16_t)page << EGA_PAGE_STRIDE_SHIFT));
}

/* Clear video screen memory using the method selected by the current screen clear mode. */
void clear_video_screen(void)
{
    if (screen_clear_mode == CLEAR_MODE_CGA) {
        clear_video_plane(VIDEO_PLANE_1, VIDEO_PLANE_BYTES, 0);
        clear_video_plane(VIDEO_PLANE_0, VIDEO_PLANE_BYTES, 0);
    } else if (screen_clear_mode == CLEAR_MODE_EGA) {
        fill_ega_rectangle_on_page(0, 0, EGA_SCREEN_RIGHT, EGA_SCREEN_BOTTOM, 0, 0);
        fill_ega_rectangle_on_page(0, 0, EGA_SCREEN_RIGHT, EGA_SCREEN_BOTTOM, 1, 0);
    } else if (screen_clear_mode == CLEAR_MODE_TANDY) {
        clear_video_plane(VIDEO_PLANE_0, VIDEO_PLANE_BYTES, 0);
        clear_video_plane(VIDEO_PLANE_1, VIDEO_PLANE_BYTES, 0);
        clear_video_plane(VIDEO_PLANE_2, VIDEO_PLANE_BYTES, 0);
        clear_video_plane(VIDEO_PLANE_3, VIDEO_PLANE_BYTES, 0);
    }
}

/* Write a repeated character run with attribute at column/row across the selected video pages. */
void write_character_run(uint8_t column, uint8_t row, uint8_t attr, uint8_t count, uint8_t ch)
{
    write_bios_run(active_video_page, true, column, row, attr, count, ch);
    if (screen_clear_mode == CLEAR_MODE_EGA) {
        write_bios_run(secondary_video_page, false, column, row, attr, count, ch);
    }
}

/* Write a string one character per column starting at column/row with the given attribute. */
void write_message_across_columns(uint8_t column, uint8_t row, uint8_t attr, const char *message)
{
    char local[MAX_MESSAGE_LENGTH + 1];
    size_t len = strlen(message);
    if (len > MAX_MESSAGE_LENGTH) {
        len = MAX_MESSAGE_LENGTH;
    }
    memcpy(local, message, len);
    local[len] = '\0';

    for (size_t i = 0; i < len; i++) {
        write_character_run(column, row, attr, 1, (uint8_t)local[i]);
        /* Original wraps column as an 8-bit unsigned byte without checking screen width. */
        column++;
    }
}
