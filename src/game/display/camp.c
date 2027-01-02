#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>

enum {
    COLOR_NORMAL = 10,
    COLOR_EFFECT_ALT = 11,
    COLOR_BRIGHT = 15,
    SPELL_SCHOOL_COUNT = 2,
    SPELL_LEVEL_COUNT = 3,
    TIME_COLUMN_COUNT = 7,
    REST_TIME_START_COL = 11,
    FIRST_REST_INDEX = 4,
    LAST_REST_INDEX = 3
};

/* Return true when effect_num is named via the spell effect key table. */
static bool is_table_effect_number(uint8_t effect_num)
{
    if (effect_num == 1 || effect_num == 2 || effect_num == 5)
        return true;
    if (effect_num >= 8 && effect_num <= 14)
        return true;
    if (effect_num == 16 || effect_num == 17)
        return true;
    if (effect_num >= 19 && effect_num <= 25)
        return true;
    if (effect_num == 28 || effect_num == 29)
        return true;
    if (effect_num >= 32 && effect_num <= 34)
        return true;
    if (effect_num >= 36 && effect_num <= 39)
        return true;
    if (effect_num == 41 || effect_num == 42 || effect_num == 45 ||
        effect_num == 46 || effect_num == 49)
        return true;
    return effect_num >= 51 && effect_num <= 53;
}

/* Copy the display label for effect_num into out, or return false if skipped. */
static bool resolve_effect_label(uint8_t effect_num, char *out, size_t out_size)
{
    static const struct {
        uint8_t number;
        enum text_id label;
    } special_labels[] = {
        { 0x04, TEXT_EFFECT_STUDYING_BODILY_HEALTH_LABEL }, { 0x07, TEXT_EFFECT_TRAINING_BODILY_HEALTH_LABEL }, { 0x1B, TEXT_EFFECT_FEATHER_FALL_LABEL },
        { 0x1F, TEXT_EFFECT_HELPLESS_LABEL }, { 0x23, TEXT_EFFECT_PRAYER_LABEL }, { 0x2C, TEXT_EFFECT_CAUSE_DISEASE_LABEL },
        { 0x32, TEXT_EFFECT_MUMMY_DISEASE_LABEL }, { 0x36, TEXT_EFFECT_REPULSED_LABEL }, { 0x37, TEXT_EFFECT_POISONED_LABEL },
        { 0x3B, TEXT_EFFECT_REGENERATION_LABEL }, { 0x3D, TEXT_EFFECT_FIRE_RESISTANCE_LABEL }, { 0x47, TEXT_EFFECT_INVISIBILITY_LABEL },
        { 0x48, TEXT_EFFECT_CAMOUFLAGE_LABEL }, { 0x59, TEXT_EFFECT_DISPLACEMENT_LABEL }
    };

    if (is_table_effect_number(effect_num)) {
        for (uint8_t idx = 1; idx <= 56; idx++) {
            if (spell_table[idx].effect_id == effect_num) {
                copy_bounded_string(out, out_size, spell_names[idx]);
                return true;
            }
        }
        char num[16];
        copy_bounded_string(out, out_size, game_text(TEXT_EFFECT_UNKNOWN_PREFIX));
        format_decimal(effect_num, false, num, sizeof(num));
        append_bounded_string(out, out_size, num);
        return true;
    }

    for (size_t i = 0; i < sizeof(special_labels) / sizeof(special_labels[0]); i++) {
        if (special_labels[i].number == effect_num) {
            copy_bounded_string(out, out_size, game_text(special_labels[i].label));
            return true;
        }
    }

    return false;
}

/* Display remaining memorization capacity by school and spell level for the active member. */
uint8_t display_memorization_capacity_by_spell_level(void)
{
    struct character *member = game_state_ptr->party.active;
    char cells[SPELL_SCHOOL_COUNT][SPELL_LEVEL_COUNT][3];
    bool has_row[SPELL_SCHOOL_COUNT] = { false, false };
    bool any = false;

    for (uint8_t school = 0; school < SPELL_SCHOOL_COUNT; school++) {
        for (uint8_t level = 1; level <= SPELL_LEVEL_COUNT; level++) {
            char count_text[16];
            uint8_t remaining = remaining_spell_capacity(&current_game, school, level);
            format_decimal(remaining, false, count_text, sizeof(count_text));
            copy_bounded_string(cells[school][level - 1], sizeof(cells[school][level - 1]), count_text);

            if (member->spell_capacity[school][level - 1] == 0) {
                copy_bounded_string(cells[school][level - 1],
                                    sizeof(cells[school][level - 1]),
                                    game_text(TEXT_MEMORIZE_EMPTY_CELL));
            } else {
                has_row[school] = true;
                any = true;
            }
        }
    }

    if (!any)
        return 0;

    show_character_message(member, game_text(TEXT_MEMORIZE_HEADER), 10, 0);
    uint8_t line_index = 3;

    for (uint8_t school = 0; school < SPELL_SCHOOL_COUNT; school++) {
        if (!has_row[school])
            continue;

        const char *title = (school == 0) ? game_text(TEXT_MEMORIZE_CLERIC_LABEL) : game_text(TEXT_MEMORIZE_MU_LABEL);
        uint8_t row = (uint8_t)(17u + line_index);
        print_text_at(1, row, COLOR_NORMAL, title);

        uint8_t col = 19;
        for (uint8_t level = 0; level < SPELL_LEVEL_COUNT; level++) {
            print_text_at((uint8_t)(col + 1u), row, COLOR_NORMAL, cells[school][level]);
            col = (uint8_t)(col + 3u);
        }
        line_index++;
    }

    return 1;
}

/* Build a linked list of active effects across the party and display it in a scrollable box. */
void build_and_show_party_effects_list(void)
{
    struct menu_node *head = allocate_single_menu_node();
    struct menu_node *tail = head;
    bool dirty = true;
    uint16_t selected_index = 0;
    void *selected_node = NULL;

    tail->flags = 0;
    copy_bounded_string(tail->text, sizeof(tail->text), "");
    tail->next = NULL;

    for (const struct character *member = game_state_ptr->party.members;
         member != NULL;
         member = member->next) {
        uint8_t count = 0;
        append_menu_node(&tail, (const char *)member->name.text, 1);

        for (const struct effect *eff = member->effects; eff != NULL; eff = eff->next) {
            char label[41];
            if (resolve_effect_label(eff->number, label, sizeof(label))) {
                count++;
                append_menu_node(&tail, label, 0);
            }
        }

        if (count == 0)
            append_menu_node(&tail, game_text(TEXT_EFFECT_NONE), 0);
        append_menu_node(&tail, "", 0);
    }

    draw_frame_with_caption(1, 1, 38, 22, 0, COLOR_BRIGHT, game_text(TEXT_EFFECTS_WINDOW_TITLE));
    pick_linked_list_entry("", game_text(TEXT_EFFECTS_PICKER_PROMPT),
                           COLOR_EFFECT_ALT, COLOR_NORMAL, COLOR_BRIGHT,
                           1, 4, 38, 22, head, 1,
                           &dirty, &selected_index, (struct menu_node **)&selected_node);

    release_menu_nodes(&head);
    redraw_screen_for_game_mode();
}

/* Show a spell list picker with an optional active-character header and return the choice. */
uint8_t show_spell_list_and_select(uint8_t list_kind, uint8_t selector_mode,
                                   int16_t *selected_slot, bool *has_spells)
{
    static const enum text_id headers[7] = {
        TEXT_SPELL_LIST_KIND_0, TEXT_SPELL_LIST_KIND_1, TEXT_SPELL_LIST_KIND_2,
        TEXT_SPELL_LIST_KIND_3, TEXT_SPELL_LIST_KIND_4, TEXT_SPELL_LIST_KIND_5,
        TEXT_SPELL_LIST_KIND_6
    };
    char header[41];

    if (list_kind < 7)
        copy_bounded_string(header, sizeof(header), game_text(headers[list_kind]));
    else
        header[0] = '\0';

    *has_spells = build_spell_choice_list_for_mode(list_kind);
    if (!*has_spells)
        return 0;

    if (*selected_slot < 0) {
        struct character *active = game_state_ptr->party.active;
        char title[MAX_TEXT_LEN + 1];

        draw_frame_with_caption(1, 1, 38, 1, 0, 0, game_text(TEXT_SPELL_LIST_FRAME));
        print_character_name(active, 1, 1, 1);

        copy_bounded_string(title, sizeof(title), game_text(TEXT_SPELL_LIST_TITLE_PREFIX));
        append_bounded_string(title, sizeof(title), header);
        print_text_at((uint8_t)(active->name.length + 4u), 1, COLOR_NORMAL, title);
    }

    return run_spell_choice_selector(selected_slot, selector_mode);
}

/* Format an unsigned byte as two zero-padded decimal digits (keeping the first two characters). */
void format_byte_as_two_digits(uint8_t value, char *out, size_t out_size)
{
    char digits[41];
    format_decimal(value, false, digits, sizeof(digits));
    if (value < 10) {
        char padded[41];
        copy_bounded_string(padded, sizeof(padded), game_text(TEXT_TIME_ZERO_PAD));
        append_bounded_string(padded, sizeof(padded), digits);
        copy_bounded_string(digits, sizeof(digits), padded);
    }
    copy_substring(digits, 1, 2, out, out_size);
}

/* Draw the rest duration fields (hours and minutes) highlighting the selected field. */
void draw_rest_time_with_highlight(uint8_t selected_field)
{
    uint8_t colors[TIME_COLUMN_COUNT];
    char text[41];
    uint8_t col = REST_TIME_START_COL;

    for (uint8_t i = 0; i < TIME_COLUMN_COUNT; i++)
        colors[i] = COLOR_NORMAL;
    if (selected_field < TIME_COLUMN_COUNT)
        colors[selected_field] = COLOR_BRIGHT;

    print_text_at(1, 17, COLOR_NORMAL, game_text(TEXT_REST_TIME_LABEL));

    for (int8_t idx = FIRST_REST_INDEX; idx >= LAST_REST_INDEX; idx--) {
        format_byte_as_two_digits((uint8_t)rest_time_columns[idx], text, sizeof(text));
        print_text_at((uint8_t)(col + 1u), 17, colors[idx], text);
        print_text_at((uint8_t)(col + 3u), 17, COLOR_NORMAL, game_text(TEXT_REST_TIME_SEP));
        col = (uint8_t)(col + 3u);
    }

    uint16_t minutes = (uint16_t)(10u * rest_time_columns[2] + rest_time_columns[1]);
    format_byte_as_two_digits((uint8_t)minutes, text, sizeof(text));
    print_text_at((uint8_t)(col + 1u), 17, colors[2], text);
}
