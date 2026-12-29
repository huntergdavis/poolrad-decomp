#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    SCREEN_MAX_COL = 39,
    SCREEN_MAX_ROW = 24,
    GLYPH_ROWS = 8,
    GLYPH_COLS = 8,
    GLYPH_DELAY_FACTOR = 10,
    PLANE_COUNT = 4,
    HIGH_BIT_MASK = 0x80
};

/* Load the EGA bitmap font resource into the global font buffer. */
void load_font(void)
{
    uint8_t *data = NULL;
    uint16_t size = 0;

    load_archive_entry(game_text(TEXT_FONT_ENTRY_NAME), game_text(TEXT_FONT_ARCHIVE_SUFFIX), 201, &data, &size);
    if (size != 0 && data) {
        memcpy(font_bitmap_buffer, data, size);
        free_bytes(data, size);
    }
}

/* Render one 8x8 glyph into packed word pairs (layout mode zero). */
static void render_glyph_mode_zero(uint8_t glyph, uint8_t x, uint8_t y, uint8_t *color)
{
    /* Original mutates the caller's color via the remap table before drawing each copy. */
    *color = glyph_mode_zero_color_remap[*color];
    uint16_t base_row = (uint16_t)(y << 2);
    uint8_t font_row = 0;

    for (uint8_t pair = 0; pair < 4; pair++) {
        for (uint8_t bank = 0; bank < 2; bank++) {
            uint8_t bits = font_bitmap_buffer[(uint16_t)(glyph * GLYPH_ROWS + font_row)];
            uint16_t packed = 0;
            uint8_t mask = HIGH_BIT_MASK;

            for (uint8_t px = 0; px < GLYPH_COLS; px++) {
                if ((bits & mask) != 0)
                    packed |= (uint16_t)(two_bit_group_masks[px] & glyph_mode_zero_color_words[*color]);
                mask >>= 1;
            }
            packed = (uint16_t)((packed >> 8) | (packed << 8));
            video_write_cga_glyph_word(bank, (uint16_t)(base_row + pair), (uint16_t)(x << 1), packed);
            font_row++;
        }
    }
}

/* Render one 8x8 glyph across the four EGA planes on both display pages (layout mode one). */
static void render_glyph_mode_one(uint8_t glyph, uint8_t x, uint8_t y, uint8_t color)
{
    uint16_t page_offset = (uint16_t)((uint16_t)(y << 3) * 40u + x);

    video_begin_planar_write();
    for (uint8_t scan = 0; scan < GLYPH_ROWS; scan++) {
        uint8_t bits = font_bitmap_buffer[(uint16_t)(glyph * GLYPH_ROWS + scan)];
        for (uint8_t plane = 0; plane < PLANE_COUNT; plane++) {
            uint8_t plane_mask = plane_bit_masks[plane];
            uint8_t value = ((plane_mask & color) != 0) ? bits : 0;
            video_write_ega_glyph_plane(plane_mask, page_offset, value);
        }
        page_offset = (uint16_t)(page_offset + 40u);
    }
    video_end_planar_write();
}

/* Render one 8x8 glyph as four-bit pixel pairs across four scanline banks (layout mode two). */
static void render_glyph_mode_two(uint8_t glyph, uint8_t x, uint8_t y, uint8_t color)
{
    uint16_t base_row = (uint16_t)(y << 1);
    uint16_t left_byte = (uint16_t)(x << 2);
    uint8_t font_row = 0;

    for (uint8_t group = 0; group < 2; group++) {
        for (uint8_t bank = 0; bank < 4; bank++) {
            uint8_t bits = font_bitmap_buffer[(uint16_t)(glyph * GLYPH_ROWS + font_row)];
            uint8_t mask = HIGH_BIT_MASK;

            for (uint8_t col = 0; col < 4; col++) {
                uint8_t packed = ((bits & mask) != 0) ? (uint8_t)(color << 4) : 0;
                mask >>= 1;
                if ((bits & mask) != 0)
                    packed = (uint8_t)(packed | color);
                mask >>= 1;
                video_write_tandy_glyph_byte(bank, (uint16_t)(base_row + group),
                                             (uint16_t)(left_byte + col), packed);
            }
            font_row++;
        }
    }
}

/* Render a glyph repeats times starting at (x, y); transform reduces uppercase code modulo 64. */
void render_repeated_glyph(uint8_t x, uint8_t y, uint8_t color, uint8_t repeats,
                           uint8_t ch, uint8_t transform)
{
    if (x > SCREEN_MAX_COL || y > SCREEN_MAX_ROW || !font_bitmap_loaded())
        return;

    uint8_t glyph = transform ? (uint8_t)(uppercase_char((char)ch) % 64) : ch;

    for (uint8_t copy = 1; copy <= repeats; copy++) {
        switch ((enum display_layout)display_layout_mode) {
        case LAYOUT_TWO_BYTE_UNITS:
            render_glyph_mode_zero(glyph, x, y, &color);
            break;
        case LAYOUT_FOUR_BYTE_GROUPS:
            render_glyph_mode_one(glyph, x, y, color);
            break;
        case LAYOUT_FOUR_SEPARATE_BYTES:
            render_glyph_mode_two(glyph, x, y, color);
            break;
        default:
            break;
        }
        x++;
    }
}

/* Draw repeated space glyphs at (col, row) if within the 40x25 character grid. */
void draw_space_glyphs(uint8_t col, uint8_t row, uint8_t color, uint8_t repeats)
{
    if (col > SCREEN_MAX_COL || row > SCREEN_MAX_ROW)
        return;

    render_repeated_glyph(col, row, color, repeats, ' ', 1);
}

/* Print a text string horizontally starting at (col, row) in the given color. */
void print_text_at(uint8_t col, uint8_t row, uint8_t color, const char *text)
{
    /* Original checks row against 39 rather than 24. */
    if (!text || col > SCREEN_MAX_COL || row > SCREEN_MAX_COL)
        return;

    size_t len = strlen(text);
    if (len > 255)
        len = 255;

    for (uint8_t i = 0; i < (uint8_t)len; i++) {
        render_repeated_glyph(col, row, color, 1, (uint8_t)text[i], 1);
        col++;
    }
}

/* Draw characters text[index..word_end] at the text cursor with optional per-character delay. */
void draw_text_span(const char *text, uint8_t color, uint8_t *index, uint8_t word_end)
{
    while (*index <= word_end) {
        render_repeated_glyph(text_cursor_x, text_cursor_y, color, 1, (uint8_t)text[*index - 1], 1);
        if (glyph_delay_enabled)
            delay_milliseconds((uint16_t)(delay_scale * GLYPH_DELAY_FACTOR));
        (*index)++;
        text_cursor_x++;
    }
}

/* Advance *index past spaces while leaving at least the final character at length. */
void skip_leading_spaces(const char *text, uint8_t length, uint8_t *index)
{
    while (*index < length && text[*index - 1] == ' ')
        (*index)++;
}

/* Find the inclusive 1-based end index of the next word or space run for window wrapping. */
static uint8_t find_wrap_word_end(const char *text, uint8_t start, uint8_t length)
{
    uint8_t end = start;

    while (end < length && !is_wrap_break_char(text[end - 1]))
        end++;
    while (end < length && is_wrap_break_char(text[end - 1]) && text[end - 1] != ' ')
        end++;
    if (text[end - 1] != ' ') {
        while (end + 1 < length && !is_wrap_break_char(text[end]))
            end++;
    }
    return end;
}

/* Print word-wrapped text inside a character-cell window, paging on overflow. */
void print_wrapped_text(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom,
                        uint8_t color, uint8_t clear_first, const char *text)
{
    /* Original checks only top against 24; bottom is checked against 39. */
    if (!text || left > SCREEN_MAX_COL || top > SCREEN_MAX_ROW ||
        right > SCREEN_MAX_COL || bottom > SCREEN_MAX_COL)
        return;

    bool inside = text_cursor_x >= left && text_cursor_x <= right &&
                  text_cursor_y >= top && text_cursor_y <= bottom;
    if (!inside) {
        text_cursor_x = left;
        text_cursor_y = top;
    }

    if (clear_first) {
        clear_display_rectangle(left, top, right, bottom, CLEAR_LAYER_WINDOW);
        text_cursor_x = left;
        text_cursor_y = top;
    }

    size_t raw_len = strlen(text);
    uint8_t length = (raw_len > 255) ? 255u : (uint8_t)raw_len;
    if (length == 0)
        return;

    uint8_t index = 1;
    do {
        uint8_t word_end = find_wrap_word_end(text, index, length);
        int16_t last_col = (int16_t)text_cursor_x + (int16_t)word_end - (int16_t)index;

        if (last_col <= (int16_t)right) {
            draw_text_span(text, color, &index, word_end);
        } else {
            text_cursor_x = left;
            text_cursor_y++;
            skip_leading_spaces(text, length, &index);
            if (text_cursor_y > bottom && index < length) {
                text_cursor_x = left;
                text_cursor_y = top;
                prompt_on_status_line(0x0D, game_text(TEXT_WINDOW_FULL_PROMPT));
                poll_system_events();
                clear_display_rectangle(left, top, right, bottom, CLEAR_LAYER_WINDOW);
                draw_text_span(text, color, &index, word_end);
            }
        }
    } while (index <= length);

    if (text_cursor_x > right) {
        text_cursor_x = left;
        text_cursor_y++;
    }
}
