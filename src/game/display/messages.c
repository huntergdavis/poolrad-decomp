#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum {
    STATUS_ROW = 24,
    STATUS_WIDTH = 40,
    LINE_MAX_LEN = 40,
    MSG_COLOR = 10,
    DELAY_MS = 70,
    COMBAT_MODE = 5,
    CAMP_MODE = 2
};

/* Clear the bottom status row by drawing 40 blank spaces. */
void clear_status_row(void)
{
    draw_space_glyphs(0, STATUS_ROW, 0, STATUS_WIDTH);
}

/* Show a short message on the bottom status row, pause briefly, and clear it. */
void show_timed_status_message(const char *message)
{
    char buf[LINE_MAX_LEN + 1];
    copy_bounded_string(buf, sizeof(buf), message ? message : "");

    clear_display_rectangle(0, STATUS_ROW, 39, STATUS_ROW, CLEAR_LAYER_FRAME);
    print_text_at(0, STATUS_ROW, MSG_COLOR, buf);
    display_pause();
    clear_display_rectangle(0, STATUS_ROW, 39, STATUS_ROW, CLEAR_LAYER_FRAME);
}

/* Show a timed status-line message in the requested color using space glyphs to clear. */
void display_timed_message(const char *message, uint8_t color)
{
    char buf[LINE_MAX_LEN + 1];
    copy_bounded_string(buf, sizeof(buf), message ? message : "");

    draw_space_glyphs(0, STATUS_ROW, 0, STATUS_WIDTH);
    print_text_at(0, STATUS_ROW, color, buf);
    display_pause();
    draw_space_glyphs(0, STATUS_ROW, 0, STATUS_WIDTH);
}

/* Clear the text window corresponding to the active game mode. */
void clear_mode_text_rectangle(void)
{
    if (game_state_ptr->mode == COMBAT_MODE)
        clear_display_rectangle(23, 10, 38, 21, CLEAR_LAYER_FRAME);
    else
        clear_display_rectangle(1, 18, 38, 22, CLEAR_LAYER_FRAME);
}

/* Display a character's name followed by a wrapped message, optionally waiting and clearing. */
void show_character_message(const struct character *member, const char *message,
                            uint8_t top_row, uint8_t pause_and_clear)
{
    char buf[MAX_TEXT_LEN + 1];
    copy_bounded_string(buf, sizeof(buf), message ? message : "");

    if (game_state_ptr->mode == COMBAT_MODE) {
        clear_display_rectangle(23, top_row, 38, 21, CLEAR_LAYER_FRAME);
        print_character_name(member, 23, top_row, 0);
        print_wrapped_text(23, (uint8_t)(top_row + 1u), 38, 21, MSG_COLOR, 1, buf);
    } else {
        uint8_t box_top;
        if (alternate_message_window_flag) {
            box_top = 18;
        } else {
            box_top = 17;
            draw_tile_border(1, box_top, 38, 22, 0);
        }
        clear_display_rectangle(1, box_top, 38, 22, CLEAR_LAYER_FRAME);
        print_character_name(member, 1, (uint8_t)(box_top + 1u), 0);
        print_wrapped_text(1, (uint8_t)(box_top + 2u), 38, 22, MSG_COLOR, 1, buf);
    }

    if (pause_and_clear) {
        display_pause();
        clear_mode_text_rectangle();
    }
}

/* Animate an attack or effect sprite over a combatant while displaying a message. */
static void animate_combat_message_sprite(const struct character *actor, bool is_cast_effect)
{
    uint8_t repeats = is_cast_effect ? delay_scale : 0;
    uint8_t col_unit = combatant_screen_col(actor);
    uint8_t row_unit = combatant_screen_row(actor);
    int16_t x = (int8_t)(col_unit * 3);
    int16_t y = (int8_t)(row_unit * 3);

    for (uint8_t cycle = 0; ; cycle++) {
        for (uint8_t frame = 0; frame <= 3; frame++) {
            composite_sprite(offscreen_bitmap, combat_bitmap_handle, 5, frame, y, x);
            flush_dirty_spans();
            delay_milliseconds(DELAY_MS);
            composite_sprite(offscreen_bitmap, aux_background_bitmap, 0, 0, y, x);
        }
        if (cycle == repeats)
            break;
    }

    sound_effect_stop(10);
    flush_dirty_spans();
    if (repeats == 0)
        display_pause();
}

/* Display a character action message, playing combat sound and animation in combat mode. */
void display_message(const struct character *actor, const char *message, bool is_cast_effect)
{
    char buf[LINE_MAX_LEN + 1];
    copy_bounded_string(buf, sizeof(buf), message ? message : "");

    if (game_state_ptr->mode != COMBAT_MODE) {
        show_character_message(actor, buf, 10, 1);
        return;
    }

    sound_effect_stop(0);
    populate_projectile_sprites(is_cast_effect ? 22 : 23);

    if (!combat_actor_visible(actor, 1)) {
        int16_t target_x = combatant_grid_x(actor);
        int16_t target_y = combatant_grid_y(actor);
        redraw_combat_viewport(target_x, target_y, 3, 8);
    }

    play_sound_effect(is_cast_effect ? sound_cast_id : blocked_sound_command);
    show_character_message(actor, buf, 10, 0);
    animate_combat_message_sprite(actor, is_cast_effect);
}

/* Format a non-negative integer as a two-digit zero-padded string. */
static void format_two_digits(uint16_t value, char out[3])
{
    char raw[12];
    format_decimal(value, false, raw, sizeof(raw));
    size_t len = strlen(raw);
    if (len < 2) {
        out[0] = '0';
        out[1] = len == 1 ? raw[0] : '0';
        out[2] = '\0';
    } else {
        out[0] = raw[0];
        out[1] = raw[1];
        out[2] = '\0';
    }
}

/* Build and draw the exploration status line with optional coordinates, facing, time, and mode tag. */
void display_status_line(void)
{
    char line[LINE_MAX_LEN + 1];
    char hour_text[3];
    char minute_text[3];
    uint8_t pos_x = (uint8_t)game_state_ptr->party.x;
    uint8_t pos_y = (uint8_t)game_state_ptr->party.y;

    line[0] = '\0';

    if (game_state_ptr->unknown_a > 1) {
        pos_x = game_state_ptr->encounter.area.unknown_a[195];
        pos_y = game_state_ptr->encounter.area.unknown_a[196];
        if (game_state_ptr->unknown_a == 3)
            pos_x = (uint8_t)(pos_x + 13u);
        if (game_state_ptr->unknown_a == 4)
            pos_x = (uint8_t)(pos_x + 26u);
    }

    format_two_digits(calendar_time_columns[3], hour_text);
    format_two_digits((uint16_t)(calendar_time_columns[2]*10u + calendar_time_columns[1]), minute_text);

    if (game_state_ptr->encounter.area.unknown_c[8] == 0) {
        char num_a[8];
        char num_b[8];
        format_decimal(pos_x, false, num_a, sizeof(num_a));
        format_decimal(pos_y, false, num_b, sizeof(num_b));
        snprintf(line, sizeof(line), "%s,%s ", num_a, num_b);
    }

    size_t used = strlen(line);
    snprintf(line + used, sizeof(line) - used, "%s %s:%s",
             facing_abbrev_table[game_state_ptr->party.facing], hour_text, minute_text);

    if (game_state_ptr->mode == CAMP_MODE) {
        used = strlen(line);
        snprintf(line + used, sizeof(line) - used, "%s", game_text(TEXT_STATUS_CAMPING));
    } else if (game_state_ptr->encounter.variables.unknown_b[8] & 1u) {
        used = strlen(line);
        snprintf(line + used, sizeof(line) - used, "%s", game_text(TEXT_STATUS_SEARCH));
    }

    clear_display_rectangle(17, 15, 38, 15, CLEAR_LAYER_FRAME);
    print_text_at(17, 15, MSG_COLOR, line);
}
