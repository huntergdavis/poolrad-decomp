#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    PROMPT_ROW = 24,
    LAST_COLUMN = 39,
    PROMPT_CAPACITY = 40,
    MAX_MENU_ITEMS = 20,
    KEY_ENTER = 13,
    KEY_ESCAPE = 27,
    KEY_SPACE = ' ',
    KEY_PREV_OPTION = ',',
    KEY_NEXT_OPTION = '.',
    KEY_BACKSLASH = '\\',
    KEY_SEVEN = '7',
    ANIM_FRAME_DIVISOR = 10
};

struct menu_item_span {
    uint8_t start;
    uint8_t end;
};

struct key_menu_state {
    char prompt[PROMPT_CAPACITY + 1];
    char keys[PROMPT_CAPACITY + 1];
    struct menu_item_span items[MAX_MENU_ITEMS + 1];
    uint8_t item_count;
    uint8_t start_col;
    uint8_t selected_color;
    uint8_t other_color;
    uint8_t allow_enter;
    uint8_t extended_flag;
    uint8_t anim_flag;
    uint32_t anim_timer;
};

/* Return true if ch is a digit or uppercase ASCII letter that begins a menu item. */
static bool is_menu_marker_char(uint8_t ch)
{
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z');
}

/* Split menu text into 1-based start/end spans at digit or uppercase-letter hotkey positions. */
static uint8_t split_menu_markers(const char *text, struct menu_item_span items[MAX_MENU_ITEMS + 1])
{
    char copy[PROMPT_CAPACITY + 1];
    uint8_t item = 1;

    copy_bounded_string(copy, sizeof(copy), text ? text : "");
    memset(items, 0, sizeof(struct menu_item_span) * (MAX_MENU_ITEMS + 1));

    size_t len = strlen(copy);
    for (uint8_t pos = 1; pos <= (uint8_t)len; pos++) {
        if (is_menu_marker_char((uint8_t)copy[pos - 1])) {
            if (item <= MAX_MENU_ITEMS && items[item].start != 0) {
                items[item].end = (uint8_t)(pos - 2u);
                item++;
            }
            if (item <= MAX_MENU_ITEMS)
                items[item].start = pos;
        }
    }

    if (item <= MAX_MENU_ITEMS)
        items[item].end = (uint8_t)len;
    return item;
}

/* Draw the prompt option row on row 24 with the selected span highlighted and trailing spaces cleared. */
static void draw_menu_prompt_row(const struct key_menu_state *state, uint8_t selection)
{
    size_t len = strlen(state->keys);
    if (len == 0)
        return;

    const struct menu_item_span *sel = (selection <= MAX_MENU_ITEMS) ? &state->items[selection] : NULL;

    for (uint8_t pos = 1; pos <= (uint8_t)len; pos++) {
        char ch = state->keys[pos - 1];
        uint8_t color;

        if (sel && pos >= sel->start && pos <= sel->end && state->selected_color != 0)
            color = state->selected_color;
        else if (is_menu_marker_char((uint8_t)ch))
            color = state->selected_color;
        else
            color = state->other_color;

        render_repeated_glyph((uint8_t)(state->start_col + pos - 1u),
                              PROMPT_ROW, color, 1, (uint8_t)ch, 1);
    }

    int16_t tail_col = (int16_t)state->start_col + (int16_t)len;
    if (tail_col < LAST_COLUMN) {
        uint8_t count = (uint8_t)(LAST_COLUMN - tail_col + 1);
        render_repeated_glyph((uint8_t)tail_col, PROMPT_ROW, 0, count, ' ', 1);
    }
}

/* Advance the idle portrait/view animation while waiting for menu input. */
static void step_menu_animation(struct key_menu_state *state)
{
    if (!(current_game.encounter.area.unknown_h[223] != 0) && !state->anim_flag)
        return;
    if (picture_scratch.frame == 0 || picture_scratch.frame > picture_scratch.count || picture_scratch.frame > 8)
        return;

    if (picture_scratch.frame <= picture_scratch.count &&
        picture_scratch.frame <= sizeof picture_scratch.slots / sizeof picture_scratch.slots[0])
        draw_bitmap(picture_scratch.slots[picture_scratch.frame - 1], 3, 3, state->anim_flag);

    uint32_t interval = picture_scratch.delay[picture_scratch.frame - 1] / ANIM_FRAME_DIVISOR;
    uint32_t now = get_tick_count();
    if (now - state->anim_timer < interval && !(current_game.encounter.area.unknown_h[223] != 0))
        return;

    picture_scratch.frame++;
    if (picture_scratch.frame > picture_scratch.count)
        picture_scratch.frame = 1;
    state->anim_timer = get_tick_count();
}

/* Process one pressed key inside the wrapping horizontal key menu; return true when done. */
static bool handle_menu_key(struct key_menu_state *state, uint8_t *out_key, bool *extended)
{
    uint8_t key = read_key();
    if (key == 0) {
        *out_key = read_key();
        if (state->extended_flag) {
            *extended = true;
            return true;
        }
        return false;
    }

    if (key == KEY_ESCAPE) {
        *out_key = 0;
        return true;
    }

    if (key == KEY_ENTER) {
        if (state->allow_enter) {
            *out_key = KEY_ENTER;
            return true;
        }
        return false;
    }

    if (key == KEY_PREV_OPTION) {
        if (menu_selected_index == 1)
            menu_selected_index = state->item_count;
        else
            menu_selected_index--;
        draw_menu_prompt_row(state, menu_selected_index);
        return false;
    }

    if (key == KEY_NEXT_OPTION) {
        if (menu_selected_index == state->item_count)
            menu_selected_index = 1;
        else
            menu_selected_index++;
        draw_menu_prompt_row(state, menu_selected_index);
        return false;
    }

    key = (uint8_t)uppercase_char((char)key);
    *out_key = key;

    if (key==' ' || (key>='0' && key<='9') || (key>='A' && key<='Z')) {
        if (key == KEY_SPACE)
            return true;

        size_t len = strlen(state->keys);
        for (uint8_t idx = 1; idx <= (uint8_t)len; idx++) {
            if ((uint8_t)state->keys[idx - 1] == key) {
                for (uint8_t scan = 1; scan <= state->item_count; scan++) {
                    if (state->items[scan].start == idx) {
                        menu_selected_index = scan;
                        break;
                    }
                }
                draw_menu_prompt_row(state, menu_selected_index);
                return true;
            }
        }
    }

    if (state->extended_flag && ((key>='1' && key<='9') || key==KEY_BACKSLASH)) {
        if (key == KEY_BACKSLASH)
            *out_key = KEY_SEVEN;
        else
            *out_key = area_display_data.extended_hotkey_map[key - '1'];
        *extended = true;
        return true;
    }

    return false;
}

/* Run a single-key horizontal menu on row 24 with wrapping highlight, animation, and optional timeout. */
uint8_t run_key_menu(const char *prompt, const char *options,
                     uint8_t prompt_color, uint8_t other_color, uint8_t selected_color,
                     uint8_t allow_enter, uint8_t extended_flag, uint8_t anim_flag,
                     bool *out_extended)
{
    struct key_menu_state state;
    uint8_t key = 0;
    bool done = false;

    memset(&state, 0, sizeof(state));
    copy_bounded_string(state.prompt, sizeof(state.prompt), prompt ? prompt : "");
    copy_bounded_string(state.keys, sizeof(state.keys), options ? options : "");
    menu_last_extended = 0;
    state.selected_color = selected_color;
    state.other_color = other_color;
    state.allow_enter = allow_enter;
    state.extended_flag = extended_flag;
    state.anim_flag = anim_flag;

    state.item_count = split_menu_markers(state.keys, state.items);
    if (menu_selected_index > state.item_count)
        menu_selected_index = 1;

    *out_extended = false;
    state.anim_timer = get_tick_count();

    if (state.prompt[0] != '\0')
        print_text_at(0, PROMPT_ROW, prompt_color, state.prompt);

    state.start_col = (uint8_t)strlen(state.prompt);
    draw_menu_prompt_row(&state, menu_selected_index);

    while (!done) {
        step_menu_animation(&state);

        if (menu_timeout_ticks > 0 &&
            (int32_t)(get_tick_count() - state.anim_timer) >= menu_timeout_ticks) {
            key = menu_timeout_default_key;
            break;
        }

        if (key_pressed())
            done = handle_menu_key(&state, &key, out_extended);
    }

    current_game.encounter.area.unknown_h[223] = 0;
    menu_last_extended = *out_extended ? 1 : 0;
    return key;
}

uint8_t run_prompted_key_menu_with_wrapping_highlight(const char *prompt, const char *options,
    uint8_t other_color, uint8_t selected_color, uint8_t prompt_color,
    uint8_t extended_flag, uint8_t anim_flag, uint8_t *out_extended)
{
    bool extended = false;
    uint8_t key = run_key_menu(prompt, options, other_color, selected_color, prompt_color,
                               selected_color != 0 || prompt_color != 0, extended_flag, anim_flag, &extended);
    *out_extended = extended ? 1 : 0;
    return key;
}
