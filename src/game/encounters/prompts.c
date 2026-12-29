#include "../common/runtime.h"



#include <stdio.h>
#include <string.h>

enum {
    TEXT_WIN_LEFT = 1,
    TEXT_WIN_TOP = 17,
    TEXT_WIN_RIGHT = 38,
    TEXT_WIN_BOTTOM = 22,
    STATUS_ROW = 24,
    SCREEN_RIGHT = 39,
    TEXT_COLOR_GREEN = 10,
    TEXT_COLOR_WHITE = 15,
    MENU_ATTR_HIGHLIGHT = 13,
    STRING_INPUT_MAX = 40,
    MENU_OPTION_MAX = 40,
    MENU_COMBINED_MAX = 50
};

/* Prompt the player for a numeric value and store it at the destination operand. */
void ecl_prompt_for_number_and_store(struct ecl_vm *vm)
{
    char number_prompt[1] = {0};

    load_tagged_ecl_operands(vm, 2);
    uint16_t destination = ecl_pack_word(vm->operand_low[2], vm->operand_high[2]);
    uint16_t value = read_bounded_number(number_prompt, TEXT_COLOR_GREEN);
    store_classified_ecl_value(vm, destination, value);
}

/* Prompt the player for an uppercased text string and store it at the destination operand. */
void read_ecl_string_input_and_store_destination(struct ecl_vm *vm)
{
    char input[ECL_STRING_CAPACITY + 1];

    load_tagged_ecl_operands(vm, 2);
    uint16_t destination = ecl_pack_word(vm->operand_low[2], vm->operand_high[2]);
    edit_bottom_row_text(input, sizeof input, "", TEXT_COLOR_GREEN, STRING_INPUT_MAX);

    if (input[0] == '\0')
        snprintf(input, sizeof input, "%s", game_text(TEXT_ECL_EMPTY_INPUT_DEFAULT));
    store_ecl_string_by_address_class(vm, destination, input);
}

/* Display a prompt and a list of vertical menu options, storing the chosen index at operand 1. */
void ecl_run_vertical_menu_and_store_result(struct ecl_vm *vm)
{
    char prompt[ECL_STRING_CAPACITY + 1];
    uint16_t selected_index = 0;
    char list_prompt[1] = {0};
    struct menu_node *selection = NULL;
    bool dirty = true;

    vm->message_area_cleared = 0;
    load_tagged_ecl_operands(vm, 3);
    uint16_t destination = ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);
    strncpy(prompt, vm->strings[1], ECL_STRING_CAPACITY);
    prompt[ECL_STRING_CAPACITY] = '\0';

    uint8_t count = (uint8_t)read_tagged_ecl_operand_value(vm, 3);
    vm->game->encounter.next_instruction--;
    load_tagged_ecl_operands(vm, count);

    struct menu_node *head = allocate_menu_list(count);
    vm->text_cursor_x = TEXT_WIN_LEFT;
    vm->text_cursor_y = TEXT_WIN_TOP;
    print_wrapped_text(
        TEXT_WIN_LEFT, TEXT_WIN_TOP, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM,
        TEXT_COLOR_GREEN, 1, prompt);

    uint8_t slot = 1;
    for (struct menu_node *node = head; node; node = node->next) {
        if (slot < ECL_MAX_STRING_SLOTS) {
            strncpy(node->text, vm->strings[slot], MENU_OPTION_MAX);
            node->text[MENU_OPTION_MAX] = '\0';
        } else {
            node->text[0] = '\0';
        }
        node->flags = 0;
        slot++;
    }

    selection = head;
    pick_menu_list_with_tildes(list_prompt, list_prompt, MENU_ATTR_HIGHLIGHT,
        TEXT_COLOR_GREEN, TEXT_COLOR_WHITE, 1, (uint8_t)(vm->text_cursor_y + 1),
        TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM, head, 0, &dirty, &selected_index, &selection);

    store_classified_ecl_value(vm, destination, selected_index);
    release_menu_list_nodes(&head);
    clear_display_rectangle(TEXT_WIN_LEFT, TEXT_WIN_TOP, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM, CLEAR_LAYER_WINDOW);
}

/* Join the loaded menu option strings into the combined horizontal menu prompt. */
static void build_horizontal_menu_string(const struct ecl_vm *vm, uint8_t count,
                                         char *out, size_t out_size)
{
    out[0] = '\0';
    if (count == 0)
        return;

    size_t used = 0;
    for (uint8_t i = 1; i < count && i < ECL_MAX_STRING_SLOTS; ++i) {
        int written = snprintf(out + used, out_size - used, "%s%s%s",
                               game_text(TEXT_ECL_MENU_HOTKEY_MARKER), vm->strings[i], game_text(TEXT_ECL_MENU_OPTION_SEPARATOR));
        if (written < 0 || (size_t)written >= out_size - used)
            return;
        used += (size_t)written;
    }

    if (count < ECL_MAX_STRING_SLOTS) {
        snprintf(out + used, out_size - used, "%s%s",
                 game_text(TEXT_ECL_MENU_HOTKEY_MARKER), vm->strings[count]);
    }
}

/* Build a horizontal hotkey menu from trailing string operands and store the selected index. */
void ecl_run_horizontal_menu_and_store_choice(struct ecl_vm *vm)
{
    char menu_text[MENU_COMBINED_MAX + 1];
    char menu_prompt[1] = {0};

    load_tagged_ecl_operands(vm, 2);
    uint16_t destination = ecl_pack_word(vm->operand_low[1], vm->operand_high[1]);
    uint8_t count = (uint8_t)read_tagged_ecl_operand_value(vm, 2);
    vm->game->encounter.next_instruction--;
    load_tagged_ecl_operands(vm, count);

    uint8_t flag_a = 0;
    uint8_t attr_b = TEXT_COLOR_WHITE;
    uint8_t attr_c = TEXT_COLOR_GREEN;
    if (count == 1) {
        flag_a = 1;
        attr_b = TEXT_COLOR_WHITE;
        attr_c = TEXT_COLOR_WHITE;
        if (strcmp(vm->strings[1], game_text(TEXT_ECL_ENTER_MENU_LEGACY_PROMPT)) == 0) {
            strncpy(vm->strings[1], game_text(TEXT_ECL_ENTER_MENU_PROMPT), ECL_STRING_CAPACITY);
            vm->strings[1][ECL_STRING_CAPACITY] = '\0';
        }
    }

    uint8_t flag_b = (vm->picture_request_active && vm->picture_loaded) ? 1 : 0;
    build_horizontal_menu_string(vm, count, menu_text, sizeof menu_text);

    uint8_t choice = prompt_menu_hotkey_index(menu_prompt,
        menu_text, MENU_ATTR_HIGHLIGHT, attr_c, attr_b, flag_a, flag_b);
    store_classified_ecl_value(vm, destination, choice);
    clear_display_rectangle(0, STATUS_ROW, SCREEN_RIGHT, STATUS_ROW, CLEAR_LAYER_WINDOW);
}

/* Let the player select a party member using the operand prompt string. */
void run_ecl_who_party_selection(struct ecl_vm *vm)
{
    load_tagged_ecl_operands(vm, 1);
    clear_display_rectangle(TEXT_WIN_LEFT, TEXT_WIN_TOP, TEXT_WIN_RIGHT, TEXT_WIN_BOTTOM, CLEAR_LAYER_WINDOW);
    select_party_member_with_wrapping_pointer_navigation(vm->strings[1], &vm->game->party.active, false);
}
