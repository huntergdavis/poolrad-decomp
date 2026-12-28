#include "economy.h"
#include "../common/texts.h"
#include "outside.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    GAME_MODE_TREASURE = 6,
    ENEMY_COMBAT_SIDE = 1,
    EXCLUDED_ENEMY_CONDITION = 3, /* meaning not known yet */
    ZERO_VALUE_ITEM_CAP = 8,
    LOOT_ROLL_SIDES = 10,
    LOOT_ROLL_MAX = 3,
    GOLD_PER_PLATINUM = 5,
    MAX_INVENTORY_COUNT = 16,
    APPRAISAL_ITEM_TYPE = 70,
    GEM_NAME_PART = 101,
    JEWELRY_NAME_PART = 214,
    GEM_UNIT_WEIGHT = 1,
    SPELL_DETECT_MAGIC_ALT = 11,
    MEMORIZED_SPELL_SLOTS = 21,
    FIXED_AWARD_PER_LEVEL = 100,
    MODIFIED_ITEM_VALUE_STEP = 400,
    COPPER_PER_GOLD_RATIO = 200,
    SILVER_PER_GOLD_RATIO = 20,
    ELECTRUM_PER_GOLD_RATIO = 2,
    GOLD_PER_PLATINUM_RATIO = 5,
    GEM_VALUE_ESTIMATE = 250,
    JEWELRY_VALUE_ESTIMATE = 2200,
    TREASURE_BAND_DIE_SIDES = 20,
    APPRAISAL_DIE_SIDES = 100,
    TREASURE_BAND_LOW_MAX = 14,
    TREASURE_BAND_MID_MIN = 15,
    TREASURE_BAND_MID_MAX = 19,
    END_TEXT_UNKNOWN_FLAG = 128,
    MENU_ATTR_HIGHLIGHT = 13,
    MENU_ATTR_DIM = 10,
    MENU_ATTR_TEXT = 15,
    BG_ATTR_DEFAULT = 0,
    BG_ATTR_PANEL = 1,
    PANEL_LEFT = 1,
    PANEL_TOP = 1,
    PANEL_RIGHT = 38,
    PANEL_BOTTOM = 22,
    PROMPT_TOP = 17,
    DEFEAT_LEFT = 2,
    DEFEAT_TEXT_TOP = 5,
    DEFEAT_CURSOR_Y = 6,
    DEFEAT_RIGHT = 37,
    APPRAISE_HEADER_ROW = 1,
    APPRAISE_COLLECTION_ROW = 7,
    APPRAISE_GEM_ROW = 9,
    APPRAISE_JEWELRY_ROW = 10,
    APPRAISE_VALUE_ROW = 12
};

struct appraisal_band {
    uint8_t min_roll;
    uint8_t max_roll;
    uint16_t base;
    uint16_t span;
};

static const struct appraisal_band gem_bands[] = {
    {1, 25, 10, 0},
    {26, 50, 50, 0},
    {51, 70, 100, 0},
    {71, 90, 500, 0},
    {91, 99, 1000, 0},
    {100, 100, 5000, 0}
};

static const struct appraisal_band jewelry_bands[] = {
    {1, 10, 100, 900},
    {11, 20, 200, 1000},
    {21, 40, 300, 1500},
    {41, 50, 500, 2500},
    {51, 70, 1000, 5000},
    {71, 90, 2000, 6000},
    {91, 100, 2000, 10000}
};

/* Roll one d20 and return 1 for 1-14, 2 for 15-19, or 3 otherwise (20 on a d20). */
uint8_t roll_treasure_band(void)
{
    uint8_t roll = roll_dice(1, TREASURE_BAND_DIE_SIDES);
    if (roll >= 1 && roll <= TREASURE_BAND_LOW_MAX)
        return 1;
    if (roll >= TREASURE_BAND_MID_MIN && roll <= TREASURE_BAND_MID_MAX)
        return 2;
    return 3;
}

/* Clone an enemy item onto the front of *loot_list and clear its curse marker. */
static void clone_loot_item(const struct character *enemy, struct item *source,
                            struct item **loot_list)
{
    struct item *copy = malloc(sizeof(*copy));
    if (!copy)
        return;

    format_item_display_line(enemy, source, 0, 0, 0, 0);
    *copy = *source;
    copy->curse_marker = 0;
    copy->next = *loot_list;
    *loot_list = copy;
}

/* Collect coins and eligible items from defeated enemies into the pool and loot list. */
static uint32_t collect_enemy_drops(const struct game_state *game,
                                    const struct post_combat_state *battle,
                                    int32_t pool[COIN_KIND_COUNT],
                                    struct item **loot_list)
{
    uint32_t total = 0;
    uint8_t taken_count = 0;

    for (const struct character *member = game->party.members; member; member = member->next) {
        if (member->combat_side != ENEMY_COMBAT_SIDE ||
            member->condition == EXCLUDED_ENEMY_CONDITION)
            continue;

        loot_found_flag = true;
        for (int kind = COIN_COPPER; kind < COIN_KIND_COUNT; ++kind)
            pool[kind] = (int32_t)((uint32_t)pool[kind] +
                                   (uint32_t)purse_get(&member->money, (enum coin_kind)kind));

        /* Meaning not known yet: combines unknown_e with hp_seed * unknown_f. */
        uint32_t enemy_bonus = (uint32_t)member->unknown_e +
                               (uint32_t)(uint16_t)((uint16_t)member->hp_seed *
                                                    (uint16_t)member->unknown_f);
        total += enemy_bonus;

        if (battle->skip_item_looting == 1)
            continue;

        for (struct item *item = member->inventory; item; item = item->next) {
            bool take = item->base_value > 0;
            if (!take && taken_count < ZERO_VALUE_ITEM_CAP)
                take = roll_dice(1, LOOT_ROLL_SIDES) <= LOOT_ROLL_MAX;

            if (take) {
                /* The original increments this cap counter for every taken item, not just zero-value ones. */
                taken_count++;
                clone_loot_item(member, item, loot_list);
            }
        }
    }

    return total;
}

/* Collect money and items from defeated enemies into the pool and loot list, computing the share value. */
uint32_t collect_post_combat_treasure(struct game_state *game,
                                      const struct post_combat_state *battle,
                                      int32_t pool[COIN_KIND_COUNT],
                                      struct item **loot_list)
{
    if (alternate_treasure_path_flag && battle->fixed_award_flag != 0) {
        int32_t award = (int32_t)game->party.active->highest_class_level * FIXED_AWARD_PER_LEVEL;
        return (uint32_t)award;
    }

    uint32_t total = collect_enemy_drops(game, battle, pool, loot_list);

    total += (uint32_t)(pool[COIN_COPPER] / COPPER_PER_GOLD_RATIO);
    total += (uint32_t)(pool[COIN_SILVER] / SILVER_PER_GOLD_RATIO);
    total += (uint32_t)(pool[COIN_ELECTRUM] / ELECTRUM_PER_GOLD_RATIO);
    total += (uint32_t)pool[COIN_GOLD];
    total += (uint32_t)(pool[COIN_PLATINUM] * GOLD_PER_PLATINUM_RATIO);
    total += (uint32_t)(pool[COIN_GEMS] * GEM_VALUE_ESTIMATE);
    total += (uint32_t)(pool[COIN_JEWELRY] * JEWELRY_VALUE_ESTIMATE);

    for (const struct item *node = *loot_list; node && node != loot_stop_marker; node = node->next) {
        if (node->modifier > 0)
            total += (uint32_t)((int32_t)node->modifier * MODIFIED_ITEM_VALUE_STEP);
    }

    int32_t divisor = (int32_t)(uint16_t)(battle->share_divisor - party_share_divisor_adjustment);
    return (uint32_t)((int32_t)total / divisor);
}

/* Run the treasure Take submenu for choosing between pooled money and looted items. */
void run_treasure_take_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                            bool *has_money, bool *has_items)
{
    if (!*has_money) {
        take_selected_loot_item();
        return;
    }
    if (!*has_items) {
        take_selected_pooled_currency(game, pool);
        redraw_screen_for_game_mode();
        return;
    }

    bool done = false;
    while (!done) {
        uint8_t cancelled = 0;
        uint8_t key = run_prompted_key_menu_with_wrapping_highlight(
            game_text(TEXT_TREASURE_TAKE_PROMPT),
            game_text(TEXT_TREASURE_TAKE_OPTIONS),
            MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
            MENU_ATTR_TEXT, 1, 1, &cancelled);
        switch (key) {
        case 'M':
            take_selected_pooled_currency(game, pool);
            redraw_screen_for_game_mode();
            break;
        case 'I':
            take_selected_loot_item();
            break;
        case 'E':
        case 0:
            done = true;
            break;
        case 'G':
        case 'O':
            select_active_party_member(key);
            break;
        default:
            break;
        }

        draw_party_status_list(game->party.active);
        write_pool_and_item_list_presence_flags(has_money, has_items);
        if (!*has_money || !*has_items)
            done = true;
    }
}

/* Find Detect Magic among the active character's memorized spells, or return 0 if absent. */
static uint8_t find_detect_magic_spell(const struct character *member)
{
    for (int slot = 0; slot < MEMORIZED_SPELL_SLOTS; ++slot) {
        uint8_t spell = member->memorized_spells[slot];
        if (spell == SPELL_DETECT_MAGIC || spell == SPELL_DETECT_MAGIC_ALT)
            return spell;
    }
    return 0;
}

/* Confirm leaving the treasure screen if pooled money or looted items remain. */
static bool confirm_treasure_exit(void)
{
    bool has_money = false;
    bool has_items = false;
    write_pool_and_item_list_presence_flags(&has_money, &has_items);
    if (!has_money && !has_items)
        return true;

    print_wrapped_text_in_window(PANEL_LEFT, PROMPT_TOP, PANEL_RIGHT, PANEL_BOTTOM,
                                 MENU_ATTR_DIM, BG_ATTR_PANEL,
                                 game_text(TEXT_TREASURE_REMAINING_WARNING));
    print_wrapped_text_in_window(PANEL_LEFT, PROMPT_TOP, PANEL_RIGHT, PANEL_BOTTOM,
                                 MENU_ATTR_TEXT, BG_ATTR_DEFAULT,
                                 game_text(TEXT_TREASURE_RETURN_QUESTION));

    uint8_t choice = prompt_for_menu_hotkey_index("", game_text(TEXT_CONFIRM_EXIT_OPTIONS),
                                                  MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
                                                  MENU_ATTR_TEXT, 0, 0);
    if (choice == 1)
        return true;

    clear_display_rectangle_0709(PANEL_LEFT, PROMPT_TOP, PANEL_RIGHT, PANEL_BOTTOM);
    return false;
}

/* Run the top-level post-combat treasure menu loop for looting, dividing, detecting magic, and exiting. */
void run_treasure_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    redraw_screen_for_game_mode();
    bool done = false;
    while (!done) {
        bool has_money = false;
        bool has_items = false;
        write_pool_and_item_list_presence_flags(&has_money, &has_items);

        uint8_t detect_spell = has_items ? find_detect_magic_spell(game->party.active) : 0;
        char menu[64];
        const char *options = game_text(TEXT_TREASURE_EMPTY_MENU);
        if (has_money || has_items) {
            snprintf(menu, sizeof menu, "%s%s",
                     has_money ? game_text(TEXT_TREASURE_MONEY_MENU_PREFIX)
                               : game_text(TEXT_TREASURE_ITEMS_MENU_PREFIX),
                     detect_spell ? game_text(TEXT_TREASURE_DETECT_EXIT_OPTIONS)
                                  : game_text(TEXT_TREASURE_EXIT_OPTION));
            options = menu;
        }

        uint8_t not_selectable = 0;
        uint8_t key = run_key_menu_with_wrapping_highlight(options,
                                                           MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
                                                           MENU_ATTR_TEXT, 1, 1, &not_selectable);
        switch (key) {
        case 'V':
            dispatch_character_view_menu(&not_selectable);
            break;
        case 'T':
            run_treasure_take_menu(game, pool, &has_money, &has_items);
            break;
        case 'P':
            if (not_selectable == 0)
                pool_and_clear_eligible_party_resources();
            break;
        case 'S':
            distribute_pool_to_party();
            break;
        case 'D':
            dispatch_selected_spell(detect_spell, false, 0, &not_selectable);
            break;
        case 'E':
        case 0:
            done = confirm_treasure_exit();
            break;
        case 'G':
        case 'O':
            select_active_party_member(key);
            draw_party_status_list(game->party.active);
            break;
        default:
            break;
        }
    }
}

/* Free every node in the post-combat loot list and clear *loot_list. */
static void free_loot_list(struct item **loot_list)
{
    struct item *node = *loot_list;
    while (node) {
        struct item *next = node->next;
        free(node);
        node = next;
    }
    *loot_list = NULL;
}

/* Run post-combat processing and either open the treasure menu or show the battle-end screen. */
void run_treasure_or_show_end_text(struct game_state *game, struct post_combat_state *battle,
                                   int32_t pool[COIN_KIND_COUNT], struct item **loot_list)
{
    battle->unknown_a = 0;
    loot_found_flag = false;
    game->mode = GAME_MODE_TREASURE;

    process_post_combat_party_state_and_conditional_awards();
    count_combat_records_and_dispatch_removal_or_sidecar_release();

    if (!end_text_flag || alternate_treasure_path_flag) {
        subtract_party_shares_from_pool();
        display_battle_outcome(battle_outcome_param);
        run_treasure_menu(game, pool);
        free_loot_list(loot_list);
    } else {
        battle->unknown_a = END_TEXT_UNKNOWN_FLAG;
        draw_frame_with_optional_centered_caption(PANEL_LEFT, PANEL_TOP,
                                                  PANEL_RIGHT, PANEL_BOTTOM,
                                                  BG_ATTR_DEFAULT, MENU_ATTR_TEXT,
                                                  game_text(TEXT_DEFEAT_TITLE));
        text_cursor_x = DEFEAT_LEFT;
        text_cursor_y = DEFEAT_CURSOR_Y;
        print_wrapped_text_in_window(DEFEAT_LEFT, DEFEAT_TEXT_TOP, DEFEAT_RIGHT, PANEL_BOTTOM,
                                     MENU_ATTR_DIM, BG_ATTR_PANEL,
                                     game_text(TEXT_DEFEAT_MESSAGE));
        prompt_on_status_line_for_key(MENU_ATTR_HIGHLIGHT,
                                      game_text(TEXT_DEFEAT_CONTINUE_PROMPT));
    }

    glyph_delay_enabled = true;
    battle->unknown_b = 0;
    battle->unknown_c = 0;
    battle->unknown_d = 0;
    battle->skip_item_looting = 0;
    battle->fixed_award_flag = 0;
}

/* Roll a gem or jewelry value from the corresponding d100 table. */
static uint16_t roll_appraisal_value(const struct appraisal_band *bands, size_t count)
{
    uint8_t roll = roll_dice(1, APPRAISAL_DIE_SIDES);
    for (size_t i = 0; i < count; ++i) {
        if (roll < bands[i].min_roll || roll > bands[i].max_roll)
            continue;
        if (bands[i].span == 0)
            return bands[i].base;
        return (uint16_t)(random_below(bands[i].span) + bands[i].base);
    }
    return 0;
}

/* Format a count line for gems or jewelry, returning an empty string when count is zero. */
static void format_valuable_count(char *out, size_t out_size, uint16_t count,
                                  const char *singular, const char *plural)
{
    if (count == 0) {
        out[0] = '\0';
        return;
    }
    snprintf(out, out_size, "%u%s", (unsigned)count, count == 1 ? singular : plural);
}

/* Offer to keep or sell one appraised gem or piece of jewelry. */
static void keep_or_sell_valuable(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                                  uint16_t value, uint8_t name_part)
{
    struct character *active = game->party.active;
    uint16_t remaining = 0;
    bool full = check_encumbrance_limit_and_output_remainder(active, GEM_UNIT_WEIGHT, &remaining) ||
                active->inventory_count >= MAX_INVENTORY_COUNT;

    const char *options = full ? game_text(TEXT_APPRAISE_SELL_OPTION)
                               : game_text(TEXT_APPRAISE_SELL_KEEP_OPTIONS);
    uint8_t cancelled = 0;
    uint8_t key = run_prompted_key_menu_with_wrapping_highlight(
        game_text(TEXT_APPRAISE_SELL_PROMPT), options,
        MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
        MENU_ATTR_TEXT, 1, 0, &cancelled);

    if (key == 'K' && !full) {
        struct item *item = calloc(1, sizeof(*item));
        if (!item)
            return;

        item->type = APPRAISAL_ITEM_TYPE;
        item->name_parts[2] = name_part;
        item->base_value = value;
        item->unit_encumbrance = GEM_UNIT_WEIGHT;

        struct item *tail = active->inventory;
        if (!tail) {
            /* Original bug: writes only to the local tail variable, never linking into
             * active->inventory, and never increments inventory_count. */
            free(item);
        } else {
            while (tail->next)
                tail = tail->next;
            tail->next = item;
        }
        return;
    }

    /* Selling drops the gold remainder (value % 5). */
    credit_platinum_and_pool_excess(active, pool, (uint16_t)(value / GOLD_PER_PLATINUM));
}

/* Appraise one gem or piece of jewelry and ask whether to keep or sell it. */
static void appraise_one_valuable(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                                  bool is_jewelry)
{
    struct character *active = game->party.active;
    uint16_t *count = is_jewelry ? &active->money.jewelry : &active->money.gems;
    if (*count == 0)
        return;

    (*count)--;
    uint16_t value = is_jewelry
        ? roll_appraisal_value(jewelry_bands, sizeof(jewelry_bands) / sizeof(jewelry_bands[0]))
        : roll_appraisal_value(gem_bands, sizeof(gem_bands) / sizeof(gem_bands[0]));

    char line[64];
    snprintf(line, sizeof(line), "%s%u%s",
             is_jewelry ? game_text(TEXT_JEWEL_VALUE_PREFIX) : game_text(TEXT_GEM_VALUE_PREFIX),
             (unsigned)value, game_text(TEXT_VALUE_GOLD_SUFFIX));
    print_pascal_string_at(PANEL_LEFT, APPRAISE_VALUE_ROW, MENU_ATTR_TEXT, line);

    keep_or_sell_valuable(game, pool, value, is_jewelry ? JEWELRY_NAME_PART : GEM_NAME_PART);
}

/* Run the interactive gem and jewelry appraisal loop allowing the character to keep or sell each. */
void appraise_gems_and_jewelry(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                               bool *had_valuables)
{
    struct character *active = game->party.active;
    *had_valuables = true;

    if (active->money.gems == 0 && active->money.jewelry == 0) {
        show_timed_status_line_message(game_text(TEXT_APPRAISE_NO_VALUABLES));
        *had_valuables = false;
        return;
    }

    for (;;) {
        if (active->money.gems == 0 && active->money.jewelry == 0)
            break;

        char gem_line[41];
        char jewelry_line[41];
        format_valuable_count(gem_line, sizeof(gem_line), active->money.gems,
                              game_text(TEXT_APPRAISE_ONE_GEM),
                              game_text(TEXT_APPRAISE_MANY_GEMS));
        format_valuable_count(jewelry_line, sizeof(jewelry_line), active->money.jewelry,
                              game_text(TEXT_APPRAISE_ONE_JEWEL),
                              game_text(TEXT_APPRAISE_MANY_JEWELS));

        clear_display_rectangle_0709(PANEL_LEFT, PANEL_TOP, PANEL_RIGHT, PANEL_BOTTOM);
        print_node_text_with_optional_suffix(active, PANEL_LEFT, APPRAISE_HEADER_ROW, 0);
        print_pascal_string_at(PANEL_LEFT, APPRAISE_COLLECTION_ROW, MENU_ATTR_TEXT,
                               game_text(TEXT_APPRAISE_COLLECTION));
        print_pascal_string_at(PANEL_LEFT, APPRAISE_GEM_ROW, MENU_ATTR_TEXT, gem_line);
        print_pascal_string_at(PANEL_LEFT, APPRAISE_JEWELRY_ROW, MENU_ATTR_TEXT, jewelry_line);

        char options[41] = "";
        if (active->money.gems > 0)
            strcat(options, game_text(TEXT_APPRAISE_GEMS_OPTION));
        if (active->money.jewelry > 0)
            strcat(options, game_text(TEXT_APPRAISE_JEWELRY_OPTION));
        strcat(options, game_text(TEXT_APPRAISE_EXIT_OPTION));

        uint8_t cancelled = 0;
        uint8_t key = run_prompted_key_menu_with_wrapping_highlight(
            game_text(TEXT_APPRAISE_PROMPT), options,
            MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
            MENU_ATTR_TEXT, 1, 0, &cancelled);
        bool done = false;
        if (key == 'G')
            appraise_one_valuable(game, pool, false);
        else if (key == 'J')
            appraise_one_valuable(game, pool, true);
        else if (key == 'E' || key == 0)
            done = true;

        rebuild_equipment_slots_and_derived_character_fields(active);
        if (done)
            break;
    }
}
