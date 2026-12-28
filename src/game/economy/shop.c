#include "economy.h"
#include "../common/texts.h"
#include "outside.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    GAME_MODE_SHOP = 1,
    GOLD_PER_PLATINUM = 5,
    SHOP_LABEL_WIDTH = 30,
    STACK_SALE_DIVISOR = 20,
    SPECIAL_STACK_TYPE_A = 73,
    SPECIAL_STACK_TYPE_B = 28,
    MENU_ATTR_HIGHLIGHT = 13,
    MENU_ATTR_DIM = 10,
    MENU_ATTR_TEXT = 15,
    BG_ATTR_DEFAULT = 0,
    BG_ATTR_PANEL = 1,
    SELL_OFFER_FG_ATTR = 14,
    SHOW_LIST_CURSOR = 1,
    SHOP_FRAME_LEFT = 1,
    SHOP_FRAME_TOP = 1,
    SHOP_FRAME_RIGHT = 38,
    SHOP_FRAME_BOTTOM = 22,
    SHOP_LIST_TOP = 4,
    SHOP_PROMPT_TOP = 17,
    SELL_OFFER_TOP = 21
};

/* Right-align each shop item's base price into its display text before opening the picker. */
static void format_shop_item_prices(struct item *items)
{
    for (struct item *node = items; node; node = node->next) {
        /* Original quirk: zero-priced shop items are permanently raised to 1 gold. */
        if (node->base_value == 0)
            node->base_value = 1;

        char price_text[17];
        format_unsigned_word_as_decimal_string(node->base_value, price_text, sizeof(price_text));

        size_t price_len = strlen(price_text);
        if (price_len > SHOP_LABEL_WIDTH)
            price_len = SHOP_LABEL_WIDTH;

        char label[SHOP_LABEL_WIDTH];
        memset(label, ' ', sizeof(label));

        size_t name_len = node->display_text.length;
        if (name_len > SHOP_LABEL_WIDTH)
            name_len = SHOP_LABEL_WIDTH;
        memcpy(label, node->display_text.text, name_len);

        memcpy(label + (SHOP_LABEL_WIDTH - price_len), price_text, price_len);

        node->display_text.length = SHOP_LABEL_WIDTH;
        memcpy(node->display_text.text, label, SHOP_LABEL_WIDTH);
    }
}

/* Rebuild the default display text for every item in the shop list. */
static void restore_shop_item_labels(struct item *items)
{
    for (struct item *node = items; node; node = node->next)
        format_item_display_line(NULL, node, 0, 0, 0, 0);
}

/* Calculate the shop's offer price for selling an item. */
static uint16_t item_sale_price(const struct item *item)
{
    uint16_t price = 0;
    if (item->base_value > 0)
        price = (uint16_t)(item->base_value / 2);

    if (item->stack_count <= 1)
        return price;

    /* Original bug: tests item->type against two different constants with AND instead of OR,
     * so the unscaled branch can never trigger and stack sales always divide by 20. */
    bool direct_multiply = (item->type == SPECIAL_STACK_TYPE_A &&
                            item->type == SPECIAL_STACK_TYPE_B);
    uint16_t scaled = (uint16_t)((uint32_t)item->stack_count * (uint32_t)price);
    if (!direct_multiply)
        scaled = (uint16_t)(scaled / STACK_SALE_DIVISOR);
    return scaled;
}

/* Build a temporary menu_entry list mirroring the formatted shop item labels. */
static struct menu_entry *build_shop_menu_entries(const struct item *items)
{
    struct menu_entry *head = NULL;
    struct menu_entry **tail = &head;

    for (const struct item *node = items; node; node = node->next) {
        struct menu_entry *entry = calloc(1, sizeof(*entry));
        if (!entry)
            break;

        size_t len = node->display_text.length;
        if (len > sizeof(entry->label) - 1)
            len = sizeof(entry->label) - 1;
        memcpy(entry->label, node->display_text.text, len);

        *tail = entry;
        tail = &entry->next;
    }

    return head;
}

/* Return the item at the given zero-based index in items, or NULL if absent. */
static struct item *item_at_index(struct item *items, uint16_t index)
{
    for (struct item *node = items; node; node = node->next) {
        if (index == 0)
            return node;
        index--;
    }
    return NULL;
}

/* Free all nodes in a temporary menu_entry list. */
static void free_shop_menu_entries(struct menu_entry *head)
{
    while (head) {
        struct menu_entry *next = head->next;
        free(head);
        head = next;
    }
}

/* Format shop item prices into labels and let the player pick an item from the shop list. */
void select_shop_item(struct item *items, struct item **selected, uint16_t *selected_cost,
                      uint8_t *result_key)
{
    format_shop_item_prices(items);

    draw_frame_with_optional_centered_caption(SHOP_FRAME_LEFT, SHOP_FRAME_TOP,
                                              SHOP_FRAME_RIGHT, SHOP_FRAME_BOTTOM,
                                              BG_ATTR_DEFAULT, MENU_ATTR_TEXT,
                                              game_text(TEXT_SHOP_TITLE));

    struct menu_entry *entries = build_shop_menu_entries(items);
    struct menu_entry *chosen = NULL;
    uint8_t allow_flag = 1;
    *result_key = pick_linked_list_entry(game_text(TEXT_SHOP_ITEMS_PROMPT),
                                         game_text(TEXT_BUY_ITEM_OPTION),
                                         MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM, MENU_ATTR_TEXT,
                                         SHOP_FRAME_LEFT, SHOP_LIST_TOP,
                                         SHOP_FRAME_RIGHT, SHOP_FRAME_BOTTOM,
                                         entries, SHOW_LIST_CURSOR, &allow_flag,
                                         selected_cost, &chosen);
    *selected = chosen ? item_at_index(items, *selected_cost) : NULL;
    free_shop_menu_entries(entries);

    restore_shop_item_labels(items);
}

/* Repeatedly let the player buy items from the shop list, paying from the active purse or pool. */
void run_shop_purchase_loop(struct game_state *game, struct item *shop_items,
                            int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;
    struct item *selected = NULL;
    uint16_t selected_cost = 1;

    for (;;) {
        uint8_t result_key = 0;
        select_shop_item(shop_items, &selected, &selected_cost, &result_key);
        if (result_key != 'B' && result_key != '\r')
            break;
        if (!selected)
            continue;

        uint16_t cost = selected->base_value;
        uint16_t purse_value = (uint16_t)coins_gold_value(&active->money, NULL, false);
        if (cost <= purse_value) {
            if (append_item_copy_to_active_inventory(selected) == 0) {
                split_coins_to_platinum_and_gold(&active->money, NULL,
                                                 (uint16_t)(purse_value - cost), false);
            }
            continue;
        }

        int32_t pool_value = coins_gold_value(NULL, pool, true);
        if ((int32_t)cost <= pool_value) {
            if (append_item_copy_to_active_inventory(selected) == 0) {
                split_coins_to_platinum_and_gold(NULL, pool,
                                                 (uint16_t)((uint32_t)pool_value - (uint32_t)cost),
                                                 true);
            }
            continue;
        }

        show_timed_status_line_message(game_text(TEXT_SHOP_NOT_ENOUGH_MONEY));
    }
}

/* Confirm exiting the shop if the party still has coins left in the shared pool. */
static bool confirm_shop_exit(void)
{
    bool has_money = false;
    bool has_items = false;
    write_pool_and_item_list_presence_flags(&has_money, &has_items);
    if (!has_money)
        return true;

    print_wrapped_text_in_window(SHOP_FRAME_LEFT, SHOP_PROMPT_TOP,
                                 SHOP_FRAME_RIGHT, SHOP_FRAME_BOTTOM,
                                 MENU_ATTR_DIM, BG_ATTR_PANEL,
                                 game_text(TEXT_SHOP_POOL_WARNING));
    print_wrapped_text_in_window(SHOP_FRAME_LEFT, SHOP_PROMPT_TOP,
                                 SHOP_FRAME_RIGHT, SHOP_FRAME_BOTTOM,
                                 MENU_ATTR_TEXT, BG_ATTR_DEFAULT,
                                 game_text(TEXT_SHOP_POOL_EXIT_QUESTION));

    uint8_t choice = prompt_for_menu_hotkey_index("", game_text(TEXT_CONFIRM_EXIT_OPTIONS),
                                                  MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
                                                  MENU_ATTR_TEXT, 0, 0);
    if (choice == 1)
        return true;

    clear_display_rectangle_0709(SHOP_FRAME_LEFT, SHOP_PROMPT_TOP,
                                 SHOP_FRAME_RIGHT, SHOP_FRAME_BOTTOM);
    return false;
}

/* Run the top-level shop menu loop for buying, viewing, taking, pooling, sharing, appraising, and exiting. */
void run_shop_menu(struct game_state *game, struct item *shop_items,
                   int32_t pool[COIN_KIND_COUNT])
{
    game->mode = GAME_MODE_SHOP;
    redraw_screen_for_game_mode();
    draw_party_status_list(game->party.active);

    memset(pool, 0, COIN_KIND_COUNT * sizeof(pool[0]));
    pool_has_currency_flag = false;
    restore_shop_item_labels(shop_items);

    bool done = false;
    while (!done) {
        bool has_money = false;
        bool has_items = false;
        write_pool_and_item_list_presence_flags(&has_money, &has_items);

        const char *options = has_money
            ? game_text(TEXT_SHOP_MENU_WITH_POOL)
            : game_text(TEXT_SHOP_MENU_WITHOUT_POOL);

        uint8_t not_selectable = 0;
        uint8_t key = run_key_menu_with_wrapping_highlight(options,
                                                           MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
                                                           MENU_ATTR_TEXT, 1, 0, &not_selectable);
        bool did_appraise = false;
        switch (key) {
        case 'B':
            run_shop_purchase_loop(game, shop_items, pool);
            break;
        case 'V':
            dispatch_character_view_menu(&not_selectable);
            break;
        case 'T':
            take_selected_pooled_currency(game, pool);
            break;
        case 'P':
            if (not_selectable == 0)
                pool_and_clear_eligible_party_resources();
            break;
        case 'S':
            distribute_pool_to_party();
            break;
        case 'A':
            appraise_gems_and_jewelry(game, pool, &did_appraise);
            break;
        case 'E':
            done = confirm_shop_exit();
            break;
        case 'G':
        case 'O':
            select_active_party_member(key);
            break;
        default:
            break;
        }

        if (key == 'B' || key == 'T' || (key == 'A' && did_appraise))
            redraw_screen_for_game_mode();
        draw_party_status_list(game->party.active);
    }
}

/* Let the active character trade an item to another chosen party member if load allows. */
void trade_character_item(struct game_state *game, struct item *item)
{
    struct character *target = trade_target_character;
    redraw_screen_for_game_mode();

    select_party_member_with_wrapping_pointer_navigation(
        game_text(TEXT_TRADE_ITEM_TARGET_PROMPT), &target, true);
    if (!target)
        return;

    trade_target_character = target;
    if (test_item_contribution_against_record_capacity(target, item)) {
        show_timed_status_line_message(game_text(TEXT_OVERLOADED));
        return;
    }

    append_copied_character_sidecar_node(target, item);
    unlink_and_release_character_sidecar_node(game->party.active, item);
    rebuild_equipment_slots_and_derived_character_fields(target);
}

/* Credit platinum and gold from a sold item, pooling excess platinum when overloaded. */
static void credit_item_sale_proceeds(struct character *active, int32_t pool[COIN_KIND_COUNT],
                                      uint16_t price)
{
    uint16_t platinum = (uint16_t)(price / GOLD_PER_PLATINUM);
    uint16_t gold = (uint16_t)(price % GOLD_PER_PLATINUM);
    uint16_t remaining = 0;

    if (check_encumbrance_limit_and_output_remainder(active,
                                                     (uint16_t)(gold + platinum),
                                                     &remaining)) {
        show_timed_status_line_message(game_text(TEXT_SELL_OVERLOADED_POOL_EXCESS));
        if (remaining > platinum) {
            active->money.platinum = (uint16_t)(active->money.platinum + platinum);
        } else {
            active->money.platinum = (uint16_t)(active->money.platinum + remaining);
            uint32_t excess = (uint32_t)platinum - (uint32_t)remaining;
            pool[COIN_PLATINUM] = (int32_t)((uint32_t)pool[COIN_PLATINUM] + excess);
        }
        /* Original always adds the gold remainder to the character even when overloaded. */
        active->money.gold = (uint16_t)(active->money.gold + gold);
    } else {
        active->money.platinum = (uint16_t)(active->money.platinum + platinum);
        active->money.gold = (uint16_t)(active->money.gold + gold);
    }
}

/* Offer half an item's base value, confirm the sale, remove the item, and credit platinum and gold. */
void sell_character_item(struct game_state *game, struct item *item,
                         int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;
    uint16_t price = item_sale_price(item);

    format_item_display_line(NULL, item, 0, 0, 0, 0);

    char price_text[32];
    format_unsigned_word_as_decimal_string(price, price_text, sizeof(price_text));

    char offer[256];
    snprintf(offer, sizeof(offer), "%s%s%s%.*s",
             game_text(TEXT_SELL_OFFER_PREFIX), price_text,
             game_text(TEXT_SELL_OFFER_ITEM_PREFIX),
             (int)item->display_text.length, (const char *)item->display_text.text);
    print_wrapped_text_in_window(SHOP_FRAME_LEFT, SELL_OFFER_TOP,
                                 SHOP_FRAME_RIGHT, SHOP_FRAME_BOTTOM,
                                 SELL_OFFER_FG_ATTR, BG_ATTR_PANEL, offer);

    uint8_t answer = prompt_yes_no(game_text(TEXT_SELL_PROMPT),
                                   MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM, MENU_ATTR_TEXT);
    if (answer == 'Y') {
        show_timed_status_line_message(game_text(TEXT_ITEM_SOLD));
        unlink_and_release_character_sidecar_node(active, item);
        credit_item_sale_proceeds(active, pool, price);
    }

    clear_display_rectangle_03f1(SHOP_FRAME_LEFT, SELL_OFFER_TOP,
                                 SHOP_FRAME_RIGHT, SHOP_FRAME_BOTTOM);
}
