#include "../common/runtime.h"



#include <stdbool.h>
#include <stdint.h>

enum {
    STAT_COUNT = 6,
    STAT_BASE_ROW = 7,
    STAT_COL = 5,
    STAT_CLEAR_RIGHT = 11,
    COLOR_NORMAL = 10,
    COLOR_HIGHLIGHT = 13,
    COLOR_BRIGHT = 15,
    AC_BASE = 60,
    EFFECT_HASTE = 42,
    EFFECT_SLOW = 39,
    NPC_MORALE_FLAG = 127
};

/* Return one ability score by stat row (0 = strength .. 5 = charisma). */
static uint8_t ability_score(const struct abilities *abilities, uint8_t stat_index)
{
    switch (stat_index) {
    case 1: return abilities->intelligence;
    case 2: return abilities->wisdom;
    case 3: return abilities->dexterity;
    case 4: return abilities->constitution;
    case 5: return abilities->charisma;
    default: return abilities->strength;
    }
}

/* Draw one stat row (0..5) for the active character, including exceptional strength. */
void draw_indexed_member_stat_row(uint8_t stat_index, uint8_t highlight)
{
    uint8_t color = highlight ? COLOR_HIGHLIGHT : COLOR_NORMAL;
    uint8_t row = (uint8_t)(STAT_BASE_ROW + (int8_t)stat_index);
    uint8_t col = STAT_COL;
    char text[MAX_TEXT_LEN + 1];

    clear_display_rectangle(col, row, STAT_CLEAR_RIGHT, row, CLEAR_LAYER_FRAME);

    const struct abilities *abilities = &game_state_ptr->party.active->abilities;
    uint8_t value = ability_score(abilities, stat_index);
    if (value < 10)
        col++;

    format_decimal(value, false, text, sizeof(text));
    print_text_at(col, row, color, text);

    if (stat_index == 0 && abilities->strength == 18 &&
        abilities->exceptional_strength != 0) {
        uint8_t exc = abilities->exceptional_strength;
        char exc_text[41];
        format_decimal(exc, false, exc_text, sizeof(exc_text));
        if (exc < 10) {
            char padded[41];
            copy_bounded_string(padded, sizeof(padded), game_text(TEXT_STAT_EXC_ZERO_PAD));
            append_bounded_string(padded, sizeof(padded), exc_text);
            copy_bounded_string(exc_text, sizeof(exc_text), padded);
        }
        if (exc == 100)
            copy_bounded_string(exc_text, sizeof(exc_text), game_text(TEXT_STAT_EXC_100));

        copy_bounded_string(text, sizeof(text), game_text(TEXT_STAT_EXC_PREFIX));
        append_bounded_string(text, sizeof(text), exc_text);
        append_bounded_string(text, sizeof(text), game_text(TEXT_STAT_EXC_SUFFIX));
        print_text_at(7, 7, color, text);
    }
}

/* Dispatch stat-editor row display between ability rows (0..5) and current HP (6+). */
void dispatch_stat_editor_row_display(uint8_t selector, bool highlight)
{
    if (selector < STAT_COUNT)
        draw_indexed_member_stat_row(selector, highlight ? 1 : 0);
    else
        display_current_hp(game_state_ptr->party.active, 4, 18, highlight);
}

/* Display each nonzero currency/treasure word for the active character. */
void display_nonzero_active_character_wealth(void)
{
    const struct money *purse = &game_state_ptr->party.active->money;
    uint8_t row = 7;

    clear_display_rectangle(12, 7, 26, 14, CLEAR_LAYER_FRAME);

    for (int8_t denom = 6; denom >= 0; denom--) {
        uint16_t amount = purse_get(purse, (enum coin_kind)denom);
        if (amount != 0) {
            char label[41];
            char amount_text[MAX_TEXT_LEN + 1];
            copy_bounded_string(label, sizeof(label), denomination_names[denom]);
            uint8_t label_col = (uint8_t)(20u - string_length(label));
            print_text_at(label_col, row, COLOR_NORMAL, label);

            format_decimal(amount, false, amount_text, sizeof(amount_text));
            print_text_at(21, row, COLOR_NORMAL, amount_text);
            row++;
        }
    }
}

/* Print the damage dice string (NdS+M / NdS-M) for the active character's primary attack. */
static void format_primary_damage_text(const struct character *member, char *out, size_t out_size)
{
    char num[16];
    format_decimal(member->attacks[0].dice, false, out, out_size);
    append_bounded_string(out, out_size, game_text(TEXT_DAMAGE_DICE_SEP));
    format_decimal(member->attacks[0].sides, false, num, sizeof(num));
    append_bounded_string(out, out_size, num);

    int8_t mod = member->attacks[0].modifier;
    if (mod > 0) {
        append_bounded_string(out, out_size, game_text(TEXT_DAMAGE_PLUS));
        format_decimal((uint8_t)mod, false, num, sizeof(num));
        append_bounded_string(out, out_size, num);
    } else if (mod < 0) {
        uint16_t abs_mod = (uint16_t)(-(int16_t)mod);
        append_bounded_string(out, out_size, game_text(TEXT_DAMAGE_MINUS));
        format_decimal((uint8_t)abs_mod, false, num, sizeof(num));
        append_bounded_string(out, out_size, num);
    }
}

/* Display combat values (AC, HP, THAC0, damage, encumbrance, movement) for the active character. */
void display_active_character_combat_values(void)
{
    struct character *member = game_state_ptr->party.active;
    struct effect *unused_effect = NULL;
    char text[MAX_TEXT_LEN + 1];
    char damage[41];
    uint8_t row = 17;
    uint8_t col;

    rebuild_equipment_and_derived_fields(member);

    print_text_at(1, row, COLOR_BRIGHT, game_text(TEXT_SHEET_AC_LABEL));
    display_armor_class(member, 4, row);

    print_text_at(1, (uint8_t)(row + 1u), COLOR_BRIGHT, game_text(TEXT_SHEET_HP_LABEL));
    display_current_hp(member, 4, (uint8_t)(row + 1u), false);

    col = 8;
    print_text_at((uint8_t)(col + 1u), row, COLOR_BRIGHT, game_text(TEXT_SHEET_THAC0_LABEL));
    /* The original prints only the low byte, so a rating of 61 shows 255. */
    format_decimal((uint8_t)(AC_BASE - member->attack_rating), false, text, sizeof(text));
    print_text_at((uint8_t)(col + 7u), row, COLOR_NORMAL, text);

    format_primary_damage_text(member, damage, sizeof(damage));
    print_text_at(col, (uint8_t)(row + 1u), COLOR_BRIGHT, game_text(TEXT_SHEET_DAMAGE_LABEL));
    print_text_at((uint8_t)(col + 7u), (uint8_t)(row + 1u), COLOR_NORMAL, damage);

    col = 22;
    print_text_at(col, row, COLOR_BRIGHT, game_text(TEXT_SHEET_ENC_LABEL));
    format_decimal(member->encumbrance, false, text, sizeof(text));
    print_text_at((uint8_t)(col + 12u), row, COLOR_NORMAL, text);

    uint8_t move = member->movement_rate;
    if (effect_list_find(member, EFFECT_HASTE, &unused_effect))
        move = (uint8_t)(move << 1);
    if (effect_list_find(member, EFFECT_SLOW, &unused_effect))
        move = (uint8_t)(move >> 1);

    print_text_at((uint8_t)(col + 3u), (uint8_t)(row + 1u), COLOR_BRIGHT, game_text(TEXT_SHEET_MOVE_LABEL));
    format_decimal(move, false, text, sizeof(text));
    print_text_at((uint8_t)(col + 12u), (uint8_t)(row + 1u), COLOR_NORMAL, text);
}

/* Print a descriptor string at (*col, 3) and advance *col past it plus one space. */
static void print_header_token(const char *token, uint8_t *col)
{
    char buf[MAX_TEXT_LEN + 1];
    copy_bounded_string(buf, sizeof(buf), token);
    print_text_at(*col, 3, COLOR_BRIGHT, buf);
    *col = (uint8_t)(*col + string_length(buf) + 1u);
}

/* Print the six stat labels and values down the left column of the character sheet. */
static void draw_stat_rows(void)
{
    static const enum text_id labels[STAT_COUNT] = {
        TEXT_STAT_STR, TEXT_STAT_INT, TEXT_STAT_WIS,
        TEXT_STAT_DEX, TEXT_STAT_CON, TEXT_STAT_CHA
    };

    for (uint8_t i = 0; i < STAT_COUNT; i++) {
        print_text_at(1, (uint8_t)(STAT_BASE_ROW + i), COLOR_NORMAL, game_text(labels[i]));
        draw_indexed_member_stat_row(i, 0);
    }
}

/* Print positive class levels joined by the separator string at (7, 15). */
static void draw_level_list(const struct character *member)
{
    char line[MAX_TEXT_LEN + 1];
    char num[16];
    bool has_prev = false;

    line[0] = '\0';
    for (uint8_t i = 0; i < 8; i++) {
        if (member->class_levels[i] > 0) {
            if (has_prev)
                append_bounded_string(line, sizeof(line), game_text(TEXT_SHEET_LEVEL_SEP));
            format_decimal((uint8_t)member->class_levels[i], false, num, sizeof(num));
            append_bounded_string(line, sizeof(line), num);
            has_prev = true;
        }
    }
    print_text_at(7, 15, COLOR_BRIGHT, line);
}

/* Draw one readied equipment row if occupied. */
static void draw_equipment_slot(struct character *member, struct item *item,
                                uint8_t label_col, uint8_t row, const char *label)
{
    if (item == NULL)
        return;
    print_text_at(label_col, row, COLOR_BRIGHT, label);
    format_item_display_line(member, item, 8, row, false, true);
}

/* Draw the full character sheet for the active party member. */
void display_active_character_sheet(void)
{
    struct character *member = game_state_ptr->party.active;
    char text[MAX_TEXT_LEN + 1];
    char num[16];
    uint8_t col = 1;
    uint8_t row = 20;

    viewed_character = member;
    clear_display_screen();
    draw_tile_border(1, 1, 38, 22, 0);
    print_character_name(member, 1, 1, 0);

    if (member->npc_morale > NPC_MORALE_FLAG) {
        print_text_at((uint8_t)(member->name.length + 3u), 1, COLOR_NORMAL, game_text(TEXT_SHEET_NPC_TAG));
    }

    print_header_token(gender_names[member->gender], &col);
    print_header_token(race_names[member->race], &col);

    copy_bounded_string(text, sizeof(text), game_text(TEXT_SHEET_AGE_LABEL));
    format_decimal(member->age, false, num, sizeof(num));
    append_bounded_string(text, sizeof(text), num);
    print_text_at(col, 3, COLOR_BRIGHT, text);

    print_text_at(1, 4, COLOR_BRIGHT, alignment_names[member->alignment]);
    print_text_at(1, 5, COLOR_BRIGHT, class_names[member->class_code]);

    draw_stat_rows();
    display_nonzero_active_character_wealth();

    print_text_at(1, 15, COLOR_BRIGHT, game_text(TEXT_SHEET_LEVEL_LABEL));
    draw_level_list(member);

    copy_bounded_string(text, sizeof(text), game_text(TEXT_SHEET_XP_LABEL));
    format_decimal(member->experience, false, num, sizeof(num));
    append_bounded_string(text, sizeof(text), num);
    print_text_at(17, 15, COLOR_BRIGHT, text);

    display_active_character_combat_values();

    draw_equipment_slot(member, member->readied[SLOT_WEAPON], 1, row, game_text(TEXT_SHEET_WEAPON_LABEL));
    row++;
    draw_equipment_slot(member, member->readied[SLOT_MOVEMENT_ITEM], 2, row, game_text(TEXT_SHEET_ARMOR_LABEL));
    row++;

    print_text_at(1, row, COLOR_BRIGHT, game_text(TEXT_SHEET_STATUS_LABEL));
    print_text_at(8, row, COLOR_NORMAL, condition_names[member->condition]);

    if (picture_enabled != 0 && game_state_ptr->resource_file == 3)
        prepare_member_bitmaps_and_draw();
}
