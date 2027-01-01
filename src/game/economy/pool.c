#include "../common/runtime.h"
#include "../common/runtime.h"
static const char *coin_name(enum coin_kind kind)
{
    static const enum text_id names[COIN_KIND_COUNT]={
        TEXT_COIN_NAME_COPPER,TEXT_COIN_NAME_SILVER,TEXT_COIN_NAME_ELECTRUM,
        TEXT_COIN_NAME_GOLD,TEXT_COIN_NAME_PLATINUM,TEXT_COIN_NAME_GEMS,TEXT_COIN_NAME_JEWELRY
    };
    return game_text(names[kind]);
}



#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    GAME_MODE_SHOP_OR_TEMPLE = 1,
    GAME_MODE_TREASURE = 6,
    MENU_ATTR_HIGHLIGHT = 13,
    MENU_ATTR_DIM = 10,
    MENU_ATTR_TEXT = 15,
    FRAME_BG_ATTR = 0,
    SHOW_LIST_CURSOR = 1,
    PURSE_MENU_LEFT = 12,
    PURSE_MENU_TOP = 7,
    PURSE_MENU_RIGHT = 25,
    PURSE_MENU_BOTTOM = 13,
    POOL_FRAME_LEFT = 1,
    POOL_FRAME_TOP = 1,
    POOL_FRAME_RIGHT = 38,
    POOL_FRAME_BOTTOM = 22,
    POOL_MENU_LEFT = 2,
    POOL_MENU_TOP = 2,
    POOL_MENU_RIGHT = 15,
    POOL_MENU_BOTTOM = 8,
    LABEL_WIDTH = 40,
    NAME_COLUMN_WIDTH = 8,
    MAX_INPUT_WIDTH = 10
};

/* Return true if the character has a nonzero count in any coin or valuable slot. */
static bool purse_has_any_currency(const struct money *purse)
{
    for (int kind = COIN_COPPER; kind < COIN_KIND_COUNT; ++kind) {
        if (purse_get(purse, (enum coin_kind)kind) > 0)
            return true;
    }
    return false;
}

/* Prepend a newly allocated menu entry with the given text to *head. */
static struct menu_node *prepend_menu_entry(struct menu_node **head, const char *text)
{
    struct menu_node *entry = malloc(sizeof(*entry));
    if (!entry)
        return NULL;

    snprintf(entry->text, sizeof(entry->text), "%.*s", LABEL_WIDTH, text);
    entry->flags = 0;
    entry->next = *head;
    *head = entry;
    return entry;
}

/* Free all nodes in a menu list created by prepend_menu_entry. */
static void free_menu_list(struct menu_node *head)
{
    while (head) {
        struct menu_node *next = head->next;
        free(head);
        head = next;
    }
}

/* Build a right-aligned currency label matching the original wealth menu format. */
static void format_currency_entry(char *out, size_t out_size, enum coin_kind kind, uint32_t count)
{
    const char *name = coin_name(kind);
    size_t name_len = strlen(name);
    size_t pad = name_len < NAME_COLUMN_WIDTH ? NAME_COLUMN_WIDTH - name_len : 0;

    snprintf(out, out_size, "%*s%s: %lu", (int)pad, "", name, (unsigned long)count);
}

/* Build a menu list of nonzero currency entries from the active character's purse. */
static struct menu_node *build_purse_menu(const struct money *purse)
{
    struct menu_node *head = NULL;
    char label[LABEL_WIDTH + 1];

    /* Prepending from copper through jewelry displays jewelry down to copper. */
    for (int kind = COIN_COPPER; kind < COIN_KIND_COUNT; ++kind) {
        uint16_t count = purse_get(purse, (enum coin_kind)kind);
        if (count == 0)
            continue;
        format_currency_entry(label, sizeof(label), (enum coin_kind)kind, count);
        if (!prepend_menu_entry(&head, label))
            break;
    }

    return head;
}

/* Build a menu list of positive currency entries from the shared party pool. */
static struct menu_node *build_pool_menu(const int32_t pool[COIN_KIND_COUNT])
{
    struct menu_node *head = NULL;
    char label[LABEL_WIDTH + 1];

    /* Prepending from jewelry down to copper displays copper through jewelry. */
    for (int kind = COIN_JEWELRY; kind >= COIN_COPPER; --kind) {
        if (pool[kind] <= 0)
            continue;
        snprintf(label, sizeof(label), "%s: %ld", coin_name(kind), (long)pool[kind]);
        if (!prepend_menu_entry(&head, label))
            break;
    }

    return head;
}

/* Add platinum to the active character, sending any amount over the encumbrance limit to the pool. */
void credit_platinum_and_pool_excess(struct character *member, int32_t pool[COIN_KIND_COUNT],
                                     uint16_t amount)
{
    uint16_t remaining = 0;

    if (!check_encumbrance_limit(member, amount, &remaining)) {
        member->money.platinum = (uint16_t)(member->money.platinum + amount);
        adjust_character_encumbrance(member, amount, false);
        return;
    }

    show_timed_status_message(game_text(TEXT_OVERLOADED_POOL_EXCESS));
    member->money.platinum = (uint16_t)(member->money.platinum + remaining);
    adjust_character_encumbrance(member, remaining, false);

    uint32_t excess = (uint32_t)amount - (uint32_t)remaining;
    pool[COIN_PLATINUM] = (int32_t)((uint32_t)pool[COIN_PLATINUM] + excess);
}

/* Transfer currency between two characters if the destination's encumbrance limit permits it. */
void transfer_currency_between_characters(struct character **destination,
                                          struct character **source,
                                          uint16_t amount, enum coin_kind kind)
{
    struct character *dst = *destination;
    struct character *src = *source;
    uint16_t limit = strength_encumbrance_limit(dst);
    uint16_t new_load = (uint16_t)(dst->encumbrance + amount);

    if (new_load > limit) {
        show_timed_status_message(game_text(TEXT_OVERLOADED));
        return;
    }

    uint16_t *src_slot = purse_slot(&src->money, kind);
    uint16_t *dst_slot = purse_slot(&dst->money, kind);
    if (!src_slot || !dst_slot)
        return;

    *src_slot = (uint16_t)(*src_slot - amount);
    adjust_character_encumbrance(src, amount, true);
    *dst_slot = (uint16_t)(*dst_slot + amount);
    /* Original bug: passes the source character instead of the destination to the encumbrance update. */
    adjust_character_encumbrance(src, amount, false);
}

/* Subtract currency from a character, adding it to the party pool in shop/temple or treasure mode. */
void drop_character_currency(struct game_state *game, struct character *member,
                             int32_t pool[COIN_KIND_COUNT], uint16_t amount,
                             enum coin_kind kind)
{
    uint16_t *slot = purse_slot(&member->money, kind);
    if (!slot)
        return;

    *slot = (uint16_t)(*slot - amount);
    adjust_character_encumbrance(member, amount, true);

    if (game->mode == GAME_MODE_TREASURE || game->mode == GAME_MODE_SHOP_OR_TEMPLE)
        pool[kind] = (int32_t)((uint32_t)pool[kind] + (uint32_t)amount);
}

/* Move up to the requested currency amount from the party pool to a character if load allows. */
void transfer_pooled_currency_to_character(struct character *member,
                                           int32_t pool[COIN_KIND_COUNT],
                                           uint16_t amount, enum coin_kind kind)
{
    uint16_t remaining = 0;

    /* The encumbrance limit is checked before clamping amount to what remains in the pool. */
    if (check_encumbrance_limit(member, amount, &remaining)) {
        show_timed_status_message(game_text(TEXT_OVERLOADED));
        return;
    }

    /* Even if the pool entry is negative, the original clamps amount to its low 16 bits. */
    if ((int32_t)amount > pool[kind])
        amount = (uint16_t)pool[kind];

    pool[kind] = (int32_t)((uint32_t)pool[kind] - (uint32_t)amount);

    uint16_t *slot = purse_slot(&member->money, kind);
    if (!slot)
        return;
    *slot = (uint16_t)(*slot + amount);
    adjust_character_encumbrance(member, amount, false);
}

/* Parse a leading coin-type label, copy its canonical name to output, and report the coin kind. */
enum coin_kind parse_coin_type_label(const char *input, char *output, size_t output_size,
                                     enum coin_kind previous_kind)
{
    /* The original skipped spaces with an unbounded byte index; stop at the terminator here. */
    const char *p = input;
    while (*p == ' ')
        p++;

    enum coin_kind kind = previous_kind;
    switch (*p) {
    case 'G':
        /* Only the second character of the word (right after 'G') is uppercased. */
        kind = (toupper((unsigned char)p[1]) == 'E') ? COIN_GEMS : COIN_GOLD;
        break;
    case 'P':
        kind = COIN_PLATINUM;
        break;
    case 'E':
        kind = COIN_ELECTRUM;
        break;
    case 'S':
        kind = COIN_SILVER;
        break;
    case 'C':
        kind = COIN_COPPER;
        break;
    case 'J':
        kind = COIN_JEWELRY;
        break;
    default:
        /* On an unrecognized prefix, leave output unchanged and keep the caller's previous kind. */
        return previous_kind;
    }

    if (output && output_size > 0) {
        static const enum text_id labels[] = {
            [COIN_COPPER] = TEXT_COIN_LABEL_COPPER,
            [COIN_SILVER] = TEXT_COIN_LABEL_SILVER,
            [COIN_ELECTRUM] = TEXT_COIN_LABEL_ELECTRUM,
            [COIN_GOLD] = TEXT_COIN_LABEL_GOLD,
            [COIN_PLATINUM] = TEXT_COIN_LABEL_PLATINUM,
            [COIN_GEMS] = TEXT_COIN_LABEL_GEMS,
            [COIN_JEWELRY] = TEXT_COIN_LABEL_JEWELRY
        };
        snprintf(output, output_size, "%s", game_text(labels[kind]));
    }
    return kind;
}

/* Repeat coin selection and transfers to target until cancelled or the purse is empty. */
static bool trade_coins_to_target(struct character **active, struct character *target)
{
    for (;;) {
        display_nonzero_active_character_wealth();
        trade_target_character = target;

        struct menu_node *menu = build_purse_menu(&(*active)->money);
        struct menu_node *selected = NULL;
        uint16_t selected_index = 0;
        bool allow_flag = 1;

        pick_linked_list_entry(game_text(TEXT_SELECT_COIN_PROMPT), "",
                               MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM, MENU_ATTR_TEXT,
                               PURSE_MENU_LEFT, PURSE_MENU_TOP,
                               PURSE_MENU_RIGHT, PURSE_MENU_BOTTOM,
                               menu, SHOW_LIST_CURSOR, &allow_flag,
                               &selected_index, &selected);

        bool continue_outer = true;
        bool done_inner = true;
        if (selected) {
            char coin_label[LABEL_WIDTH + 1] = "";
            enum coin_kind kind = parse_coin_type_label(selected->text, coin_label,
                                                        sizeof(coin_label), COIN_COPPER);
            char prompt[64];
            snprintf(prompt, sizeof(prompt), "%s%s%s",
                     game_text(TEXT_COIN_QUANTITY_PREFIX), coin_label,
                     game_text(TEXT_TRADE_COIN_QUANTITY_SUFFIX));
            uint16_t available = purse_get(&(*active)->money, kind);
            uint16_t amount = edit_numeric_input(available, prompt, MAX_INPUT_WIDTH);

            transfer_currency_between_characters(&trade_target_character, active,
                                                 amount, kind);
            if (purse_has_any_currency(&(*active)->money))
                done_inner = false;
            else
                continue_outer = false;
        }

        free_menu_list(menu);
        if (done_inner)
            return continue_outer;
    }
}

/* Let the active character interactively trade coins or valuables to another party member. */
void trade_character_coins(struct game_state *game)
{
    struct character *active = game->party.active;

    for (;;) {
        struct character *target = trade_target_character;
        redraw_screen_for_game_mode();

        select_party_member_with_wrapping_pointer_navigation(
            game_text(TEXT_TRADE_COINS_TARGET_PROMPT), &target, true);
        if (!target)
            return;

        display_active_character_sheet();
        if (!trade_coins_to_target(&active, target))
            return;
    }
}

/* Let the active character interactively drop coins or valuables, pooling them when mode allows. */
void drop_character_coins(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;

    for (;;) {
        display_nonzero_active_character_wealth();

        struct menu_node *menu = build_purse_menu(&active->money);
        struct menu_node *selected = NULL;
        uint16_t selected_index = 0;
        bool allow_flag = 1;

        pick_linked_list_entry(game_text(TEXT_SELECT_COIN_PROMPT), "",
                               MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM, MENU_ATTR_TEXT,
                               PURSE_MENU_LEFT, PURSE_MENU_TOP,
                               PURSE_MENU_RIGHT, PURSE_MENU_BOTTOM,
                               menu, SHOW_LIST_CURSOR, &allow_flag,
                               &selected_index, &selected);

        bool done = true;
        if (selected) {
            char coin_label[LABEL_WIDTH + 1] = "";
            enum coin_kind kind = parse_coin_type_label(selected->text, coin_label,
                                                        sizeof(coin_label), COIN_COPPER);
            char prompt[64];
            snprintf(prompt, sizeof(prompt), "%s%s%s",
                     game_text(TEXT_COIN_QUANTITY_PREFIX), coin_label,
                     game_text(TEXT_DROP_COIN_QUANTITY_SUFFIX));
            uint16_t available = purse_get(&active->money, kind);
            uint16_t amount = edit_numeric_input(available, prompt, MAX_INPUT_WIDTH);

            drop_character_currency(game, active, pool, amount, kind);
            if (purse_has_any_currency(&active->money))
                done = false;
        }

        free_menu_list(menu);
        if (done)
            break;
    }
}

/* Run the interactive menu allowing the active character to take currency from the party pool. */
void take_selected_pooled_currency(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    draw_frame_with_caption(POOL_FRAME_LEFT, POOL_FRAME_TOP,
                                              POOL_FRAME_RIGHT, POOL_FRAME_BOTTOM,
                                              FRAME_BG_ATTR, MENU_ATTR_DIM, "");

    uint16_t selected_index = 0;
    for (;;) {
        struct menu_node *menu = build_pool_menu(pool);
        struct menu_node *selected = NULL;
        bool redraw_list = true;  /* cleared by the picker; says nothing about the choice */

        uint8_t key = pick_linked_list_entry(game_text(TEXT_SELECT_COIN_PROMPT), "",
                                             MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM, MENU_ATTR_TEXT,
                                             POOL_MENU_LEFT, POOL_MENU_TOP,
                                             POOL_MENU_RIGHT, POOL_MENU_BOTTOM,
                                             menu, SHOW_LIST_CURSOR, &redraw_list,
                                             &selected_index, &selected);
        if (!selected || key == 0) {
            free_menu_list(menu);
            break;
        }

        char coin_label[LABEL_WIDTH + 1] = "";
        enum coin_kind kind = parse_coin_type_label(selected->text, coin_label,
                                                    sizeof(coin_label), COIN_COPPER);
        char prompt[64];
        snprintf(prompt, sizeof(prompt), "%s%s%s",
                 game_text(TEXT_COIN_QUANTITY_PREFIX), coin_label,
                 game_text(TEXT_TAKE_COIN_QUANTITY_SUFFIX));

        /* Original passes only the low 16 bits of the pool entry as the prompt maximum. */
        uint16_t max_prompt = (uint16_t)pool[kind];
        uint16_t amount = edit_numeric_input(max_prompt, prompt, MAX_INPUT_WIDTH);

        transfer_pooled_currency_to_character(game->party.active, pool, amount, kind);
        free_menu_list(menu);

        pool_has_currency_flag = false;
        for (int kind_index = COIN_COPPER; kind_index < COIN_KIND_COUNT; ++kind_index) {
            if (pool[kind_index] > 0)
                pool_has_currency_flag = true;
        }
        if (!pool_has_currency_flag)
            break;
    }
}
