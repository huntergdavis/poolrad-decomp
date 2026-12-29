#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    STATUS_ROW = 24,
    PROMPT_CAPACITY = 40,
    DIGIT_CAPACITY = 6,
    KEY_BACKSPACE = 8,
    KEY_ENTER = 13,
    KEY_ESCAPE = 27
};

/* Wait for a key after displaying up to 40 characters of prompt on the bottom status row. */
void prompt_on_status_line(uint8_t color, const char *prompt)
{
    char buf[PROMPT_CAPACITY + 1];
    copy_bounded_string(buf, sizeof(buf), prompt ? prompt : "");

    draw_space_glyphs(0, STATUS_ROW, 0, PROMPT_CAPACITY);
    print_text_at(0, STATUS_ROW, color, buf);
    (void)read_key();
}

/* Fill an inclusive character-cell block with the solid-block prompt glyph. */
void fill_text_prompt_block(uint8_t left, uint8_t top, uint8_t right, uint8_t bottom)
{
    draw_prompt_block_glyph(left, top, right, bottom, 0xDB);
}

/* Show a status prompt on row 24, wait for a key press, and clear the row. */
void show_status_prompt_and_clear(uint8_t color, const char *message)
{
    char buf[PROMPT_CAPACITY + 1];
    copy_bounded_string(buf, sizeof(buf), message ? message : "");

    fill_text_prompt_block(0, STATUS_ROW, 0, PROMPT_CAPACITY);
    print_prompt_text_at(0, STATUS_ROW, color, buf);
    (void)read_key();
    fill_text_prompt_block(0, STATUS_ROW, 0, PROMPT_CAPACITY);
}

/* Parse a decimal string into a signed 32-bit value, returning 0 on success or nonzero on error. */
static int parse_decimal_long(const char *text, int32_t *out_value)
{
    if (!text || text[0] == '\0') {
        *out_value = 0;
        return 1;
    }

    char *end = NULL;
    long parsed = strtol(text, &end, 10);
    if (!end || *end != '\0') {
        *out_value = 0;
        return 1;
    }

    *out_value = (int32_t)parsed;
    return 0;
}

/* Let the user edit a non-negative integer up to max_value on row 24; Esc returns 0. */
uint16_t edit_numeric_input(uint16_t max_value, const char *prompt, uint8_t color)
{
    char prompt_buf[PROMPT_CAPACITY + 1];
    char max_text[DIGIT_CAPACITY + 1];
    char digits[DIGIT_CAPACITY + 1];
    uint8_t start_col;
    uint8_t col;
    uint8_t key;

    copy_bounded_string(prompt_buf, sizeof(prompt_buf), prompt ? prompt : "");
    draw_space_glyphs(0, STATUS_ROW, 0, PROMPT_CAPACITY);
    print_text_at(0, STATUS_ROW, color, prompt_buf);

    start_col = (uint8_t)strlen(prompt_buf);
    col = start_col;
    snprintf(max_text, sizeof(max_text), "%u", (unsigned)max_value);
    digits[0] = '\0';

    do {
        key = read_key();
        if (key >= '0' && key <= '9') {
            size_t len = strlen(digits);
            if (len < DIGIT_CAPACITY) {
                digits[len] = (char)key;
                digits[len + 1] = '\0';
            }
            int32_t parsed = 0;
            (void)parse_decimal_long(digits, &parsed);
            if (parsed > (int32_t)max_value) {
                copy_bounded_string(digits, sizeof(digits), max_text);
                col = (uint8_t)(start_col + strlen(max_text));
            } else {
                col++;
            }
            print_text_at(start_col, STATUS_ROW, 15, digits);
        } else if (key == KEY_BACKSPACE && digits[0] != '\0') {
            size_t len = strlen(digits);
            digits[len - 1] = '\0';
            draw_space_glyphs(col, STATUS_ROW, 0, 1);
            col--;
        }
    } while (key != KEY_ENTER && key != KEY_ESCAPE);

    draw_space_glyphs(0, STATUS_ROW, 0, PROMPT_CAPACITY);
    if (key == KEY_ESCAPE)
        return 0;

    int32_t result = 0;
    (void)parse_decimal_long(digits, &result);
    return (uint16_t)result;
}

/* Edit up to max_len printable characters on row 24 and return the uppercased result. */
void edit_bottom_row_text(char *out, size_t out_size, const char *prompt,
                          uint8_t color, uint8_t max_len)
{
    char prompt_buf[PROMPT_CAPACITY + 1];
    char text[MAX_TEXT_LEN + 1];
    uint8_t col;
    uint8_t key;

    copy_bounded_string(prompt_buf, sizeof(prompt_buf), prompt ? prompt : "");
    draw_space_glyphs(0, STATUS_ROW, 0, PROMPT_CAPACITY);
    print_text_at(0, STATUS_ROW, color, prompt_buf);

    col = (uint8_t)strlen(prompt_buf);
    text[0] = '\0';

    do {
        key = read_key();
        if (key >= ' ' && key <= 'z') {
            size_t len = strlen(text);
            if (len < max_len && len < MAX_TEXT_LEN) {
                char single[2] = { (char)key, '\0' };
                text[len] = (char)key;
                text[len + 1] = '\0';
                col++;
                print_text_at(col, STATUS_ROW, 15, single);
            }
        } else if (key == KEY_BACKSPACE && text[0] != '\0') {
            size_t len = strlen(text);
            text[len - 1] = '\0';
            draw_space_glyphs(col, STATUS_ROW, 0, 1);
            col--;
        }
    } while (key != KEY_ENTER && key != KEY_ESCAPE);

    draw_space_glyphs(0, STATUS_ROW, 0, PROMPT_CAPACITY);

    size_t len = strlen(text);
    for (size_t i = 0; i < len; i++)
        text[i] = uppercase_char(text[i]);

    if (out_size > PROMPT_CAPACITY + 1)
        out_size = PROMPT_CAPACITY + 1;
    copy_bounded_string(out, out_size, text);
}

/* Repeatedly read a numeric string on row 24 until it parses as an integer in 0..65535. */
uint16_t read_bounded_number(const char *prompt, uint8_t color)
{
    char text[PROMPT_CAPACITY + 1];
    int32_t value = 0;
    int error;

    do {
        edit_bottom_row_text(text, sizeof(text), prompt, color, 6);
        error = parse_decimal_long(text, &value);
        if (error == 0 && (value < 0 || value > 65535))
            error = 1;
    } while (error != 0);

    return (uint16_t)value;
}

/* When the debug prompt flag is enabled, display three byte values on row 0 and wait for a key. */
void show_debug_triple(const char *prompt, uint8_t first, uint8_t second, uint8_t third)
{
    char prompt_buf[PROMPT_CAPACITY + 1];
    char line[MAX_TEXT_LEN + 1];

    copy_bounded_string(prompt_buf, sizeof(prompt_buf), prompt ? prompt : "");
    if (!debug_prompt_enabled)
        return;

    clear_display_rectangle(0, 0, 39, 0, CLEAR_LAYER_WINDOW);
    snprintf(line, sizeof(line), "%u%s%u%s%u",
             (unsigned)first, game_text(TEXT_DEBUG_SEPARATOR),
             (unsigned)second, game_text(TEXT_DEBUG_SEPARATOR),
             (unsigned)third);
    print_text_at(0, 0, 14, line);
    prompt_on_status_line(14, prompt_buf);
    clear_display_rectangle(0, 0, 39, 0, CLEAR_LAYER_WINDOW);
}
