#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    COLOR_NORMAL = 10,
    COLOR_BRIGHT = 15,
    COLOR_ALT = 13,
    COMBAT_MODE = 5,
    MAX_ITEM_LINE = 40,
    ITEM_NAME_PARTS = 3
};

/* Return true when the active party has any member matching effect key 5. */
static bool party_has_identify_effect(void)
{
    struct effect *found = NULL;
    for (const struct character *member = game_state_ptr->party.members;
         member != NULL;
         member = member->next) {
        if (effect_list_find(member, 5, &found))
            return true;
    }
    return false;
}

/* Compute the 3-bit mask of visible item name parts based on suppression flags. */
static uint8_t compute_item_part_mask(const struct item *item)
{
    uint8_t mask = 0;

    for (uint8_t i = 0; i < ITEM_NAME_PARTS; i++) {
        uint8_t suppress_bit = (uint8_t)(2u - i);
        if (item->name_parts[i] != 0 &&
            ((item->name_suppression_mask >> suppress_bit) & 1u) == 0) {
            mask = (uint8_t)(mask | (1u << i));
        }
    }

    return mask;
}

/* Decide whether to insert the alternate separator after a name part. */
static bool use_alt_item_separator(const struct item *item, uint8_t mask, uint8_t part_one_based)
{
    uint8_t bit = (uint8_t)(1u << (part_one_based - 1u));
    if (bit == mask)
        return true;

    if (part_one_based == 1 && mask > 4 && item->type != 0x56)
        return true;
    if (part_one_based == 2 && (mask & 1u) == 0)
        return true;
    if (part_one_based == 3 && item->type == 0x56)
        return true;

    if ((item->type == 0x49 || item->type == 0x1C) &&
        item->name_parts[2] != 0xB1) {
        /* The original checks name_parts[2] against 0xB1 only for these two item types. */
        return true;
    }

    return false;
}

/* Format an item's display_text buffer from its flags, stack count, and name parts; optionally print it. */
void format_item_display_line(const struct character *owner, struct item *item,
                              uint8_t col, uint8_t row, bool show_readied, bool print_line)
{
    char text[MAX_TEXT_LEN + 1];
    char num[16];
    (void)owner;

    text[0] = '\0';

    if (show_readied) {
        copy_bounded_string(text, sizeof(text),
                            item->readied ? game_text(TEXT_ITEM_READIED_PREFIX) : game_text(TEXT_ITEM_UNREADIED_PREFIX));
    }

    if (party_has_identify_effect() &&
        (item->modifier > 0 || item->saving_throw_modifier > 0 || item->curse_marker != 0)) {
        append_bounded_string(text, sizeof(text), game_text(TEXT_ITEM_MAGIC_MARKER));
        append_bounded_string(text, sizeof(text), game_text(TEXT_ITEM_SPACE));
    }

    if (item->stack_count > 0) {
        format_decimal(item->stack_count, false, num, sizeof(num));
        append_bounded_string(text, sizeof(text), num);
        append_bounded_string(text, sizeof(text), game_text(TEXT_ITEM_SPACE));
    }

    uint8_t mask = compute_item_part_mask(item);
    bool alt_used = false;

    for (uint8_t part = ITEM_NAME_PARTS; part >= 1; part--) {
        if (((mask >> (part - 1u)) & 1u) != 0) {
            append_bounded_string(text, sizeof(text), item_name_part_table[item->name_parts[part - 1u]]);

            if (item->stack_count < 2 || alt_used) {
                append_bounded_string(text, sizeof(text), game_text(TEXT_ITEM_SPACE));
            } else if (use_alt_item_separator(item, mask, part)) {
                append_bounded_string(text, sizeof(text), game_text(TEXT_ITEM_ALT_SEPARATOR));
                alt_used = true;
            } else {
                append_bounded_string(text, sizeof(text), game_text(TEXT_ITEM_SPACE));
            }
        }
    }

    /* Clamp to the 40-byte text buffer so we never overwrite item->type. */
    size_t len = string_length(text);
    if (len > MAX_ITEM_LINE)
        len = MAX_ITEM_LINE;
    text[len] = '\0';
    memcpy(item->display_text.text, text, len);
    if (len < MAX_ITEM_LINE)
        item->display_text.text[len] = '\0';
    item->display_text.length = (uint8_t)len;

    if (print_line)
        print_text_at(col, row, COLOR_NORMAL, text);  /* a full 40-character item text has no end mark */
}

/* Display the battle outcome box with victory/defeat message and awarded XP/value. */
void display_battle_outcome(uint32_t amount)
{
    char text[MAX_TEXT_LEN + 1];
    char num[11];  /* ten characters, as in the original: -1000000000 and below lose the last digit */
    bool dummy = false;

    draw_frame_with_caption(1, 1, 38, 22, 0, COLOR_BRIGHT, game_text(TEXT_BATTLE_OUTCOME_FRAME));

    if (loot_found_flag || current_vm.force_combat_flag) {
        if (current_vm.force_combat_flag) {
            if (!post_combat_awards_due) {
                print_text_at(1, 3, COLOR_NORMAL, game_text(TEXT_BATTLE_OUTCOME_SPECIAL_PENDING));
                amount = 0;
            } else {
                print_text_at(1, 3, COLOR_NORMAL, game_text(TEXT_BATTLE_OUTCOME_SPECIAL_DONE));
            }
        } else {
            print_text_at(1, 3, COLOR_NORMAL, game_text(TEXT_BATTLE_OUTCOME_VICTORY));
        }
    } else if (party_fled_flag) {
        print_text_at(1, 3, COLOR_NORMAL, game_text(TEXT_BATTLE_OUTCOME_FLED));
        amount = 0;
    } else {
        print_text_at(1, 3, COLOR_NORMAL, game_text(TEXT_BATTLE_OUTCOME_DEFAULT));
    }

    format_decimal(amount, true, num, sizeof(num));
    copy_bounded_string(text, sizeof(text),
                        current_vm.force_combat_flag
                            ? game_text(TEXT_BATTLE_VALUE_SPECIAL_PREFIX)
                            : game_text(TEXT_BATTLE_VALUE_NORMAL_PREFIX));
    append_bounded_string(text, sizeof(text), num);
    print_text_at(1, 5, COLOR_NORMAL, text);

    print_text_at(1, 7, COLOR_NORMAL, game_text(TEXT_BATTLE_OUTCOME_FOOTER));
    run_key_menu("", game_text(TEXT_BATTLE_OUTCOME_KEY_PROMPT),
                 COLOR_BRIGHT, COLOR_BRIGHT, COLOR_BRIGHT, 1, 1, 0, &dummy);
}

/* Format every loot item, show the loot picker window, and return the chosen action and item. */
void show_loot_picker(char *action_out, struct item **selected_out,
                      struct item *owner_unused, uint16_t start_index)
{
    bool dirty = true;
    uint16_t chosen_index = start_index;
    struct item *chosen_item = NULL;
    (void)owner_unused;

    draw_frame_with_caption(1, 1, 38, 22, 0, COLOR_BRIGHT, game_text(TEXT_LOOT_WINDOW_TITLE));

    for (struct item *item = current_vm.treasure_items; item != NULL; item = item->next)
        format_item_display_line(NULL, item, 0, 0, false, false);

    *action_out = (char)pick_linked_list_entry(
        game_text(TEXT_LOOT_PROMPT_A), game_text(TEXT_LOOT_PROMPT_B),
        COLOR_ALT, COLOR_NORMAL, COLOR_BRIGHT,
        1, 4, 38, 22, (struct menu_node *)current_vm.treasure_items, 1,
        &dirty, &chosen_index, (struct menu_node **)&chosen_item);
    *selected_out = chosen_item;
}

/* Show the combat speed menu and increment or decrement the speed byte in response to 'S'/'F'. */
void show_combat_speed_menu(void)
{
    uint8_t key = ' ';

    while (key != 0 && key != 'E') {
        char prompt[41];
        char options[41];
        char num[16];
        bool dummy = false;

        copy_bounded_string(prompt, sizeof(prompt), game_text(TEXT_COMBAT_SPEED_PREFIX));
        format_decimal(game_speed_setting, false, num, sizeof(num));
        append_bounded_string(prompt, sizeof(prompt), num);
        append_bounded_string(prompt, sizeof(prompt), game_text(TEXT_COMBAT_SPEED_SUFFIX));

        copy_bounded_string(options, sizeof(options), game_text(TEXT_COMBAT_SPEED_BASE_OPT));
        if (game_speed_setting < 9)
            append_bounded_string(options, sizeof(options), game_text(TEXT_COMBAT_SPEED_SLOWER_OPT));
        if (game_speed_setting > 0)
            append_bounded_string(options, sizeof(options), game_text(TEXT_COMBAT_SPEED_FASTER_OPT));
        append_bounded_string(options, sizeof(options), game_text(TEXT_COMBAT_SPEED_EXIT_OPT));

        key = run_key_menu(prompt, options, COLOR_ALT, COLOR_NORMAL, COLOR_BRIGHT,
                           1, 0, 0, &dummy);  /* Enter only shows the menu again */
        if (key == 'S')
            game_speed_setting++;
        else if (key == 'F')
            game_speed_setting--;
    }
}

/* Display a cast spell's name and caster according to whether combat mode is active. */
void display_spell_name_by_game_mode(const struct character *caster, const char *action_text,
                                     uint8_t spell_index)
{
    char action_buf[41];
    char line[MAX_TEXT_LEN + 1];

    copy_bounded_string(action_buf, sizeof(action_buf), action_text ? action_text : "");

    if (game_state_ptr->mode == COMBAT_MODE) {
        show_character_message(caster, game_text(TEXT_SPELL_CAST_ACTION), 10, 1);
        clear_display_rectangle(0, 23, 39, 23, CLEAR_LAYER_FRAME);
        copy_bounded_string(line, sizeof(line), game_text(TEXT_SPELL_CAST_PREFIX));
        append_bounded_string(line, sizeof(line), spell_names[spell_index]);
        print_text_at(0, 23, COLOR_NORMAL, line);
    } else {
        clear_display_rectangle(1, 18, 38, 22, CLEAR_LAYER_FRAME);
        print_character_name(caster, 1, 19, 0);
        print_text_at((uint8_t)(caster->name.length + 2u), 19, COLOR_NORMAL, action_buf);
        print_text_at(1, 20, COLOR_NORMAL, spell_names[spell_index]);
        display_pause();
        clear_mode_text_rectangle();
    }
}
