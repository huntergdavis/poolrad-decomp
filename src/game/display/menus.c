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

/* Lowercase non-hotkey uppercase letters and strip tilde markers while collecting hotkey letters. */
void strip_menu_tildes(char *menu_text, char *hotkeys_out, size_t hotkeys_size)
{
    if (!menu_text || !hotkeys_out || hotkeys_size == 0)
        return;

    size_t out_len = 0;
    size_t src_len = strlen(menu_text);

    for (size_t i = 0; i < src_len; i++) {
        char ch = menu_text[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch + ('a' - 'A'));
            menu_text[i] = ch;
        }
        if (ch == '~') {
            memmove(&menu_text[i], &menu_text[i + 1], src_len - i);
            src_len--;
            if (i < src_len) {
                char hotkey = uppercase_char(menu_text[i]);
                menu_text[i] = hotkey;
                if (out_len + 1 < hotkeys_size && out_len < PROMPT_CAPACITY) {
                    hotkeys_out[out_len++] = hotkey;
                }
            }
        }
    }

    hotkeys_out[out_len] = '\0';
}

/* Prompt for a menu hotkey choice and return its 0-based index, or 255 if unmatched. */
uint8_t prompt_menu_hotkey_index(const char *prompt, const char *options,
                                 uint8_t color_a, uint8_t color_b, uint8_t color_c,
                                 uint8_t allow_enter, uint8_t anim_flag)
{
    char prompt_buf[PROMPT_CAPACITY + 1];
    char options_buf[MAX_TEXT_LEN + 1];
    char hotkeys[PROMPT_CAPACITY + 1];
    uint8_t key;
    bool cancelled = false;

    copy_bounded_string(prompt_buf, sizeof(prompt_buf), prompt ? prompt : "");
    copy_bounded_string(options_buf, sizeof(options_buf), options ? options : "");
    strip_menu_tildes(options_buf, hotkeys, sizeof(hotkeys));

    for (;;) {
        key = run_key_menu(prompt_buf, options_buf, color_a, color_b, color_c,
                           color_b != 0 || color_c != 0, 1, anim_flag, &cancelled);
        if (cancelled) {
            select_active_party_member(&game_state_ptr->party, key);
            draw_party_status_list(game_state_ptr->party.active);
            key = 0;
        }
        if (char_in_menu_exit_set((char)key))
            break;
        if (key == KEY_ENTER && allow_enter)
            break;
    }

    if (key == KEY_ENTER)
        return 0;

    size_t hotkey_len = strlen(hotkeys);
    for (size_t i = 0; i < hotkey_len; i++) {
        if ((uint8_t)hotkeys[i] == key)
            return (uint8_t)i;
    }

    return 0xFFu;
}

/* Copy prompt and option strings, strip menu tildes, and forward to the extended list picker. */
uint8_t pick_menu_list_with_tildes(const char *prompt, const char *options,
                                   uint8_t attr_a, uint8_t attr_b, uint8_t attr_c,
                                   uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                                   struct menu_node *head, uint8_t flag,
                                   bool *dirty, uint16_t *selected_index,
                                   struct menu_node **selected_node)
{
    char prompt_buf[PROMPT_CAPACITY + 1];
    char options_buf[MAX_TEXT_LEN + 1];
    char hotkeys[PROMPT_CAPACITY + 1];

    copy_bounded_string(prompt_buf, sizeof(prompt_buf), prompt ? prompt : "");
    copy_bounded_string(options_buf, sizeof(options_buf), options ? options : "");
    strip_menu_tildes(options_buf, hotkeys, sizeof(hotkeys));

    return pick_linked_list_entry(prompt_buf, options_buf, attr_a, attr_b, attr_c,
                                  x1, y1, x2, y2, head, flag, dirty,
                                  selected_index, selected_node);
}

/* Ask a Yes/No question on row 24 and return the uppercase choice ('Y' or 'N'). */
char prompt_yes_no(const char *prompt, uint8_t other_color, uint8_t selected_color,
                   uint8_t prompt_color)
{
    char prompt_buf[PROMPT_CAPACITY + 1];
    char key;
    bool extended = false;

    copy_bounded_string(prompt_buf, sizeof(prompt_buf), prompt ? prompt : "");
    menu_selected_index = 2;

    do {
        key = (char)run_key_menu(prompt_buf, game_text(TEXT_YES_NO_OPTIONS),
                                 other_color, selected_color, prompt_color,
                                 0, 0, 0, &extended);
    } while (!char_in_yes_no_set(key));

    return key;
}

