#include "../common/runtime.h"



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    STACK_LIMIT = 255,
    EFFECT_HIGH_BIT = 128,
    HEAVY_ITEM_THRESHOLD = 255,
    MEDIUM_ITEM_THRESHOLD = 24,
    HEAVY_LOSS_REDUCTION = 90,
    MEDIUM_LOSS_REDUCTION = 50,
    IDENTIFY_COST = 200,
    GAME_MODE_EXPLORE = 1,
    GAME_MODE_CAMP = 2,
    GAME_MODE_ALT_A = 3,
    GAME_MODE_ALT_B = 4,
    GAME_MODE_COMBAT = 5,
    CONDITION_DEAD = 1,
    MAX_SPELLS = 56,
    EFFECT_ID_HIGH_OFFSET = 23,
    ITEM_PASS_COUNT = 7,
    PERCENT_DIE_SIDES = 100,
    JOIN_EFFECT_LIMIT = 2,
    MAX_INVENTORY_COUNT = 16,
    MENU_OPTION_CAPACITY = 41,
    ID_LINE_BUF_SIZE = 256,
    ITEM_SCREEN_LEFT = 1,
    ITEM_SCREEN_TOP = 1,
    ITEM_SCREEN_RIGHT = 38,
    ITEM_SCREEN_BOTTOM = 22,
    ITEM_FRAME_TOP = 3,
    ITEM_LIST_TOP = 5,
    ITEM_MSG_TOP = 21,
    ITEM_NAME_COL_OFFSET = 4,
    UI_FG = 13,
    UI_BG = 10,
    UI_BORDER = 15,
    PROMPT_COLOR = 14,
    KEY_YES = 'Y'
};

/* Allocate an unlinked copy of item. */
static struct item *copy_item_unlinked(const struct item *source)
{
    struct item *copy = (struct item *)malloc(sizeof(*copy));
    if (!copy)
        return NULL;
    memcpy(copy, source, sizeof(*copy));
    copy->next = NULL;
    return copy;
}

/* Copy an item onto the end of the active character's inventory if capacity allows. */
void append_item_copy_to_active_inventory(struct party *party, const struct item *item, bool *rejected)
{
    struct character *active = party->active;

    if (item_exceeds_capacity(active, item)) {
        show_timed_status_message(game_text(TEXT_INVENTORY_FULL));
        *rejected = true;
        return;
    }

    *rejected = false;
    struct item *copy = copy_item_unlinked(item);
    if (!copy)
        return;

    if (!active->inventory) {
        active->inventory = copy;
    } else {
        struct item *tail = active->inventory;
        while (tail->next)
            tail = tail->next;
        tail->next = copy;
    }

    rebuild_equipment_and_derived_fields(active);
}

/* Reduce loss chance without dropping below zero. */
static uint8_t reduce_loss_chance(uint8_t chance, uint8_t reduction)
{
    if (chance <= reduction)
        return 0;
    return (uint8_t)(chance - reduction);
}

/* Roll for losing each item in a character's inventory with cumulative reductions for heavier items. */
void roll_inventory_loss(struct character *character, uint8_t loss_chance)
{
    struct item *current = character->inventory;

    while (current) {
        if (current->unit_encumbrance > HEAVY_ITEM_THRESHOLD)
            loss_chance = reduce_loss_chance(loss_chance, HEAVY_LOSS_REDUCTION);
        else if (current->unit_encumbrance > MEDIUM_ITEM_THRESHOLD)
            loss_chance = reduce_loss_chance(loss_chance, MEDIUM_LOSS_REDUCTION);

        uint8_t roll = roll_dice(1, PERCENT_DIE_SIDES, &poolrad_random_seed);
        struct item *next = current->next;

        if (roll <= loss_chance)
            remove_item_from_character(character, current);
        current = next;
    }
}

/* In combat, pick and use an eligible readied item for the given character if allowed. */
bool select_and_use_eligible_item(struct character *character)
{
    struct item *chosen = NULL;
    uint8_t pass_limit = ITEM_PASS_COUNT;
    uint8_t passes = roll_dice(1, ITEM_PASS_COUNT, &poolrad_random_seed);

    if (!character->combat || character->combat->item_commands == 0)
        return false;

    uint8_t side_index = is_character_on_side_zero(character) ? 1 : 0;
    if (side_active_character_count[side_index] == 0)
        return false;

    for (uint8_t pass = 1; pass <= passes && !chosen; pass++) {
        for (struct item *node = character->inventory; node && !chosen; node = node->next) {
            if (is_item_table_byte_in_range(node))
                continue;
            if (node->effects[2] >= EFFECT_HIGH_BIT || node->readied == 0)
                continue;

            uint8_t effect_id = node->effects[1];
            if (effect_id == 0)
                continue;
            if (effect_id > MAX_SPELLS)
                effect_id = (uint8_t)(effect_id - EFFECT_ID_HIGH_OFFSET);

            if (test_target_row_eligibility(current_game.battlefield, character, effect_id, pass_limit))
                chosen = node;
        }
        pass_limit--;
    }

    if (!chosen)
        return false;

    bool ended_turn = false;
    dispatch_item_spell_and_consume(&current_game, chosen, &ended_turn);
    return true;
}

/* Check whether an item can be removed, prompting if it carries high-bit spell effects. */
bool gate_item_removal_with_spell_loss_prompt(struct party *party, const struct item *item)
{
    bool allowed = false;

    if (item->readied != 0) {
        show_timed_status_message(game_text(TEXT_ITEM_CURSED));
    } else if (!is_item_table_byte_in_range(item)) {
        allowed = true;
    } else {
        bool has_high_effect = item->effects[0] >= EFFECT_HIGH_BIT ||
                               item->effects[1] >= EFFECT_HIGH_BIT ||
                               item->effects[2] >= EFFECT_HIGH_BIT;
        if (!has_high_effect) {
            allowed = true;
        } else {
            struct character *active = party->active;
            print_character_name(active, ITEM_SCREEN_LEFT, ITEM_MSG_TOP, 0);
            text_cursor_x = (uint8_t)(active->name.length + 2);
            text_cursor_y = ITEM_MSG_TOP;
            print_wrapped_text(ITEM_SCREEN_LEFT, ITEM_MSG_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM,
                                         PROMPT_COLOR, 0, game_text(TEXT_ITEM_SPELL_LOSS_WARNING));
            if (prompt_yes_no(game_text(TEXT_ITEM_SPELL_LOSS_CONFIRM), UI_FG, UI_BG, UI_BORDER) == KEY_YES)
                allowed = true;
        }
    }

    clear_display_rectangle(ITEM_SCREEN_LEFT, ITEM_MSG_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM, CLEAR_LAYER_WINDOW);
    return allowed;
}

/* Split a stack of two or more items into two linked nodes with the new copy unequipped. */
void split_inventory_stack(struct item *source)
{
    uint8_t half = (uint8_t)(source->stack_count >> 1);
    if (half == 0) {
        show_timed_status_message(game_text(TEXT_CANNOT_SPLIT));
        return;
    }

    uint8_t remainder = (uint8_t)(source->stack_count - half);
    struct item *copy = (struct item *)malloc(sizeof(*copy));
    if (!copy)
        return;

    memcpy(copy, source, sizeof(*copy));
    copy->stack_count = half;
    copy->readied = 0;
    copy->next = source->next;

    source->stack_count = remainder;
    source->next = copy;
}

/* Return whether two items match on the fields compared by stack joining. */
static bool items_match_for_join(const struct item *current, const struct item *target)
{
    if (current->name_parts[0] != target->name_parts[0] ||
        current->name_parts[1] != target->name_parts[1] ||
        current->name_parts[2] != target->name_parts[2] ||
        current->type != target->type ||
        current->modifier != target->modifier ||
        current->saving_throw_modifier != target->saving_throw_modifier ||
        current->curse_marker != target->curse_marker ||
        current->unit_encumbrance != target->unit_encumbrance) {
        return false;
    }

    /* Original compares effects[0] against itself (always equal) and requires effects[0] < 2. */
    return current->effects[0] < JOIN_EFFECT_LIMIT;
}

/* Merge matching stacks in the character's inventory into target, up to 255 per stack. */
void join_matching_inventory_stacks(struct character *owner, struct item *target)
{
    uint8_t target_count = target->stack_count;
    struct item *current = owner->inventory;

    while (current) {
        struct item *next = current->next;

        if (current != target && current->stack_count != 0 && items_match_for_join(current, target)) {
            uint16_t combined = (uint16_t)(target_count + current->stack_count);
            if (combined > STACK_LIMIT) {
                target->stack_count = STACK_LIMIT;
                uint8_t space = (uint8_t)(STACK_LIMIT - target_count);
                current->stack_count = (uint8_t)(current->stack_count - space);
                target_count = current->stack_count;
                target = current;
            } else {
                target_count = (uint8_t)combined;
                remove_item_from_character(owner, current);
            }
        }
        current = next;
    }

    target->stack_count = target_count;
}

/* Print an item identification message line prefixed by the given text ID. */
static void show_item_identification_line(enum text_id lead, const struct item *item)
{
    char line[ID_LINE_BUF_SIZE];
    snprintf(line, sizeof line, "%s%.*s", game_text(lead),
             (int)item->display_text.length, (const char *)item->display_text.text);
    print_wrapped_text(ITEM_SCREEN_LEFT, ITEM_MSG_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM,
                                 PROMPT_COLOR, 1, line);
}

/* Offer to identify an item for 200 coins, clearing its name suppression mask on success. */
void offer_paid_item_identification(struct party *party, struct item *item, bool *identified)
{
    bool paid = false;

    format_item_display_line(viewed_character, item, false, false, false, false);
    show_item_identification_line(TEXT_ITEM_ID_PREFIX, item);

    if (prompt_yes_no(game_text(TEXT_ITEM_IDENTIFY_PROMPT), UI_FG, UI_BG, UI_BORDER) == KEY_YES) {
        int32_t personal_coins = coins_gold_value(&party->active->money, NULL, false);
        if (personal_coins >= IDENTIFY_COST) {
            paid = true;
            split_coins_to_platinum_and_gold(&party->active->money, NULL, (uint16_t)(personal_coins - IDENTIFY_COST), false);
        } else {
            int32_t pooled_coins = coins_gold_value(NULL, current_vm.treasure_totals, true);
            if (pooled_coins >= IDENTIFY_COST) {
                paid = true;
                split_coins_to_platinum_and_gold(NULL, current_vm.treasure_totals, (uint16_t)(pooled_coins - IDENTIFY_COST), true);
            } else {
                show_timed_status_message(game_text(TEXT_ITEM_ID_CANNOT_AFFORD));
            }
        }
    }

    if (paid) {
        if (item->name_suppression_mask != 0) {
            item->name_suppression_mask = 0;
            format_item_display_line(viewed_character, item, false, false, false, false);
            show_item_identification_line(TEXT_ITEM_ID_RESULT, item);
            *identified = true;
        } else {
            show_item_identification_line(TEXT_ITEM_ID_NOT_MAGICAL, item);
        }
        delay_by_calibration();
    }

    clear_display_rectangle(ITEM_SCREEN_LEFT, ITEM_MSG_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM, CLEAR_LAYER_WINDOW);
}

/* Return whether using items is allowed in the current game mode for the owner. */
static bool can_use_items_now(const struct game_state *game, const struct character *owner)
{
    if (owner->active_in_combat == 0)
        return false;
    if (game->mode == GAME_MODE_CAMP || game->mode == GAME_MODE_ALT_A || game->mode == GAME_MODE_ALT_B)
        return true;
    return game->mode == GAME_MODE_COMBAT && owner->combat && owner->combat->item_commands != 0;
}

/* Return whether trade/sell commands are offered for this character. */
static bool can_trade_or_sell(const struct character *owner)
{
    return owner->npc_morale < EFFECT_HIGH_BIT || owner->active_in_combat == 0 || owner->condition == CONDITION_DEAD;
}

/* Handle dropping a selected item after spell-loss and yes/no confirmation. */
static void handle_drop_item(struct game_state *game, struct character *owner, struct item *selected, bool *dirty)
{
    if (!gate_item_removal_with_spell_loss_prompt(&game->party, selected))
        return;

    format_item_display_line(owner, selected, false, false, false, false);
    print_wrapped_text(ITEM_SCREEN_LEFT, ITEM_MSG_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM,
                                 PROMPT_COLOR, 1, game_text(TEXT_ITEM_DROP_PREFIX));
    if (prompt_yes_no(game_text(TEXT_ITEM_DROP_CONFIRM), UI_FG, UI_BG, UI_BORDER) == KEY_YES) {
        remove_item_from_character(owner, selected);
        *dirty = true;
    }
    clear_display_rectangle(ITEM_SCREEN_LEFT, ITEM_MSG_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM, CLEAR_LAYER_WINDOW);
}

/* Handle using a selected item in camp or combat. */
static void handle_use_item(struct game_state *game, struct item *selected, bool *done, bool *redraw)
{
    if (selected->readied == 0) {
        show_timed_status_message(game_text(TEXT_ITEM_NOT_READIED));
        return;
    }
    if (!is_item_table_byte_in_range(selected)) {
        if (selected->effects[1] == 0 || selected->effects[2] >= EFFECT_HIGH_BIT)
            return;
    }

    dispatch_item_spell_and_consume(game, selected, done);
    if (game->mode != GAME_MODE_COMBAT)
        *done = false;
    if (!*done)
        *redraw = true;
}

/* Draw the inventory header and character frame. */
static void redraw_item_screen(struct character *owner, bool *dirty, bool *redraw)
{
    clear_video_screen();
    draw_tile_border(ITEM_SCREEN_LEFT, ITEM_SCREEN_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM, 0);
    print_character_name(owner, ITEM_SCREEN_LEFT, ITEM_SCREEN_TOP, 1);
    print_text_at((uint8_t)(owner->name.length + ITEM_NAME_COL_OFFSET), ITEM_SCREEN_TOP, UI_BG,
                           game_text(TEXT_ITEM_LABEL));
    draw_frame_with_caption(ITEM_SCREEN_LEFT, ITEM_FRAME_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM,
                            0, 0, game_text(TEXT_ITEM_MENU_TITLE));
    print_text_at(ITEM_SCREEN_LEFT, ITEM_FRAME_TOP, UI_BORDER, game_text(TEXT_ITEM_HEADER));
    *dirty = true;
    *redraw = false;
    character_view_redraw_pending = 0;
}

/* Dispatch one selected inventory menu command. */
static void dispatch_item_command(struct game_state *game, struct character *owner, struct item *selected,
                                  char key, bool *done, bool *dirty, bool *redraw)
{
    switch (key) {
    case 'R':
        toggle_item_readied(game, selected);
        break;
    case 'U':
        handle_use_item(game, selected, done, redraw);
        break;
    case 'T':
        if (gate_item_removal_with_spell_loss_prompt(&game->party, selected))
            trade_character_item(game, selected);
        *redraw = true;
        break;
    case 'D':
        handle_drop_item(game, owner, selected, dirty);
        break;
    case 'H':
        split_inventory_stack(selected);
        break;
    case 'J':
        join_matching_inventory_stacks(owner, selected);
        break;
    case 'S':
        if (gate_item_removal_with_spell_loss_prompt(&game->party, selected))
            sell_character_item(game, selected, current_vm.treasure_totals);
        break;
    case 'I':
        offer_paid_item_identification(&game->party, selected, dirty);
        break;
    default:
        break;
    }
}

/* Append text to a bounded menu string buffer. */
static void append_menu_option(char *menu, size_t cap, const char *option)
{
    size_t used = strlen(menu);
    if (used + 1 >= cap)
        return;
    strncat(menu, option, cap - used - 1);
}

/* Build the context-sensitive item command menu string. */
static void build_item_command_menu(const struct game_state *game,
                                    const struct character *owner,
                                    char menu[MENU_OPTION_CAPACITY])
{
    menu[0] = '\0';
    append_menu_option(menu, MENU_OPTION_CAPACITY, game_text(TEXT_ITEM_MENU_BASE));
    if (can_use_items_now(game, owner))
        append_menu_option(menu, MENU_OPTION_CAPACITY, game_text(TEXT_ITEM_MENU_USE));
    if (can_trade_or_sell(owner) && game->mode != GAME_MODE_COMBAT)
        append_menu_option(menu, MENU_OPTION_CAPACITY, game_text(TEXT_ITEM_MENU_TRADE));
    append_menu_option(menu, MENU_OPTION_CAPACITY, game_text(TEXT_ITEM_MENU_DROP));
    if (owner->inventory_count < MAX_INVENTORY_COUNT)
        append_menu_option(menu, MENU_OPTION_CAPACITY, game_text(TEXT_ITEM_MENU_HALVE));
    append_menu_option(menu, MENU_OPTION_CAPACITY, game_text(TEXT_ITEM_MENU_JOIN));
    if (can_trade_or_sell(owner) && game->mode == GAME_MODE_EXPLORE)
        append_menu_option(menu, MENU_OPTION_CAPACITY, game_text(TEXT_ITEM_MENU_SELL));
    if (game->mode == GAME_MODE_EXPLORE)
        append_menu_option(menu, MENU_OPTION_CAPACITY, game_text(TEXT_ITEM_MENU_ID));
}

/* Run the active character's inventory command menu loop. */
void run_item_commands_menu(struct game_state *game, bool *done)
{
    struct character *owner = game->party.active;
    struct item *selected = owner->inventory;
    uint16_t selected_index = 0;
    bool dirty = true;
    bool redraw = true;
    char key = ' ';
    char menu[MENU_OPTION_CAPACITY];

    /* Exit when the key belongs to the Pascal stop set. */
    while (!party_set_contains(key, msg_item_menu_exit_keys) && !*done && owner->inventory_count > 0) {
        uint8_t saved_count = owner->inventory_count;
        if (!owner->inventory)
            continue;

        for (struct item *node = owner->inventory; node; node = node->next)
            format_item_display_line(owner, node, false, false, true, false);

        if (redraw || character_view_redraw_pending != 0)
            redraw_item_screen(owner, &dirty, &redraw);

        build_item_command_menu(game, owner, menu);

        key = (char)pick_inventory_entry(menu, UI_FG, UI_BG, UI_BORDER,
                                           ITEM_SCREEN_LEFT, ITEM_LIST_TOP, ITEM_SCREEN_RIGHT, ITEM_SCREEN_BOTTOM,
                                           owner->inventory, 1, &dirty, &selected_index, &selected);
        if (selected) {
            dispatch_item_command(game, owner, selected, key, done, &dirty, &redraw);
            rebuild_equipment_and_derived_fields(owner);
        }
        if (owner->inventory_count != saved_count)
            dirty = true;
    }
}
