#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>

enum {
    AC_BASE = 60,
    COLOR_NORMAL = 10,
    COLOR_HOSTILE = 11,
    COLOR_INACTIVE = 12,
    COLOR_HIGHLIGHT = 13,
    COLOR_WOUNDED = 14,
    COLOR_BRIGHT = 15,
    STATUS_COMBAT_COL = 17,
    STATUS_EXPLORE_COL = 1,
    STATUS_RIGHT_COL = 38,
    BOX_LEFT = 23,
    BOX_TOP = 1,
    BOX_RIGHT = 38,
    BOX_BOTTOM = 21
};

/* Return the horizontal column offset used to right-align AC values around 60. */
static uint8_t armor_class_align_offset(uint8_t armor_rating)
{
    if (armor_rating <= 50)
        return 1;
    if (armor_rating <= 60)
        return 2;
    if (armor_rating <= 69)
        return 1;
    return 0;
}

/* Return the horizontal column offset used to right-align HP values up to 3 digits. */
static uint8_t hit_points_align_offset(uint8_t current_hp)
{
    if (current_hp <= 9)
        return 2;
    if (current_hp <= 99)
        return 1;
    return 0;
}

/* Print a character's armor class relative to 60 at (col, row), prefixing values above 60. */
void display_armor_class(const struct character *character, uint8_t col, uint8_t row)
{
    char text[MAX_TEXT_LEN + 1];
    char num[MAX_TEXT_LEN + 1];
    int16_t delta = (int16_t)character->armor_rating - AC_BASE;
    uint16_t abs_delta = (delta < 0) ? (uint16_t)(-delta) : (uint16_t)delta;

    format_decimal((uint8_t)abs_delta, false, num, sizeof(num));
    if (character->armor_rating > AC_BASE) {
        copy_bounded_string(text, sizeof(text), game_text(TEXT_ARMOR_CLASS_PREFIX));
        append_bounded_string(text, sizeof(text), num);
    } else {
        copy_bounded_string(text, sizeof(text), num);
    }

    print_text_at(col, row, COLOR_NORMAL, text);
}

/* Print a character's current HP at (col, row), colored by injury or override highlight. */
void display_current_hp(const struct character *character, uint8_t col, uint8_t row,
                        bool highlight_override)
{
    char text[MAX_TEXT_LEN + 1];
    uint8_t color = (character->current_hp < character->maximum_hp)
                    ? COLOR_WOUNDED
                    : COLOR_NORMAL;
    if (highlight_override)
        color = COLOR_HIGHLIGHT;

    format_decimal(character->current_hp, false, text, sizeof(text));
    print_text_at(col, row, color, text);
}

/* Print a character's name colored by active combat participation and side, with optional suffix. */
void print_character_name(const struct character *character, uint8_t col, uint8_t row,
                          uint8_t append_suffix)
{
    uint8_t color;

    if (!character->active_in_combat)
        color = COLOR_INACTIVE;
    else if (character->combat_side == 1)
        color = COLOR_WOUNDED;
    else
        color = COLOR_HOSTILE;

    print_text_at(col, row, color, (const char *)character->name.text);

    if (append_suffix) {
        uint8_t name_len = character->name.length;
        print_text_at((uint8_t)(col + name_len), row, color, game_text(TEXT_NAME_SUFFIX));
    }
}

/* Draw the party status summary list (name, AC, HP) highlighting the active member. */
void draw_party_status_list(const struct character *active)
{
    uint8_t start_col = (game_state_ptr->mode == 0) ? STATUS_EXPLORE_COL : STATUS_COMBAT_COL;
    uint8_t row = 2;

    print_text_at(start_col, row, COLOR_BRIGHT, game_text(TEXT_PARTY_STATUS_NAME));
    print_text_at(33, row, COLOR_BRIGHT, game_text(TEXT_PARTY_STATUS_AC_HP));
    row = (uint8_t)(row + 2u);

    for (const struct character *member = game_state_ptr->party.members;
         member != NULL;
         member = member->next) {
        clear_display_rectangle(start_col, row, STATUS_RIGHT_COL, row, CLEAR_LAYER_FRAME);

        if (member == active)
            print_text_at(start_col, row, COLOR_BRIGHT, (const char *)member->name.text);
        else
            print_character_name(member, start_col, row, 0);

        uint8_t ac_col = (uint8_t)(32u + armor_class_align_offset(member->armor_rating));
        display_armor_class(member, ac_col, row);

        uint8_t hp_col = (uint8_t)(36u + hit_points_align_offset(member->current_hp));
        display_current_hp(member, hp_col, row, false);

        row++;
    }

    clear_display_rectangle(start_col, row, STATUS_RIGHT_COL, row, CLEAR_LAYER_FRAME);
}

/* Draw the combatant status box with name, HP, AC, readied weapon, and condition or status tag. */
void draw_combatant_status_box(const struct character *combatant)
{
    clear_display_rectangle(BOX_LEFT, BOX_TOP, BOX_RIGHT, BOX_BOTTOM, CLEAR_LAYER_FRAME);

    uint8_t row = 1;
    show_character_message(combatant, game_text(TEXT_COMBATANT_NAME_SPACE), row, 0);
    row++;

    print_text_at(BOX_LEFT, (uint8_t)(row + 1u), COLOR_NORMAL, game_text(TEXT_COMBATANT_HP_LABEL));
    display_current_hp(combatant, 33, (uint8_t)(row + 1u), false);
    row = (uint8_t)(row + 2u);

    print_text_at(BOX_LEFT, (uint8_t)(row + 1u), COLOR_NORMAL, game_text(TEXT_COMBATANT_AC_LABEL));
    display_armor_class(combatant, 26, (uint8_t)(row + 1u));

    uint8_t status_row = (uint8_t)(row + 1u);

    if (combatant->readied[SLOT_WEAPON] != NULL) {
        row = (uint8_t)(row + 2u);
        format_item_display_line(combatant, combatant->readied[SLOT_WEAPON], 0, 0, false, false);
        print_wrapped_text(BOX_LEFT, (uint8_t)(row + 1u), BOX_RIGHT, (uint8_t)(row + 3u),
                           COLOR_NORMAL, 1, (const char *)combatant->readied[SLOT_WEAPON]->display_text.text);
    }

    row = (uint8_t)(status_row + 1u);
    if (!combatant->active_in_combat) {
        print_text_at(BOX_LEFT, (uint8_t)(row + 1u), COLOR_BRIGHT,
                      condition_names[combatant->condition]);
    } else if (is_character_helpless(combatant)) {
        print_text_at(BOX_LEFT, (uint8_t)(row + 1u), COLOR_BRIGHT, game_text(TEXT_COMBATANT_ACTIVE_TAG));
    }
}
