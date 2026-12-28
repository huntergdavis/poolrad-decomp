#include "economy.h"
#include "../common/texts.h"
#include "outside.h"

#include <stdio.h>
#include <string.h>

enum {
    GAME_MODE_TEMPLE = 1,
    CONDITION_UNKNOWN_1 = 1, /* meaning not known yet */
    CONDITION_DEAD = 6,
    EFFECT_TEMPLE_UNKNOWN_15 = 15, /* meaning not known yet */
    EFFECT_POISON = 55,
    CON_HP_THRESHOLD = 14,
    CON_DOUBLE_BONUS_THRESHOLD = 16,
    CON_NONFIGHTER_IMMUNE_THRESHOLD = 17,
    CLASS_LEVEL_SLOTS = 8,
    SERVICE_COUNT = 10,
    PRICE_CURE_BLINDNESS = 1000,
    PRICE_CURE_DISEASE = 1000,
    PRICE_NEUTRALIZE_POISON = 1000,
    PRICE_STONE_TO_FLESH = 2000,
    PRICE_REMOVE_CURSE = 3500,
    PRICE_RAISE_DEAD = 5500,
    MENU_ATTR_HIGHLIGHT = 13,
    MENU_ATTR_DIM = 10,
    MENU_ATTR_TEXT = 15,
    BG_ATTR_DEFAULT = 0,
    BG_ATTR_PANEL = 1,
    HIDE_LIST_CURSOR = 0,
    SCREEN_LEFT = 0,
    SCREEN_TOP = 0,
    SCREEN_RIGHT = 39,
    SCREEN_BOTTOM = 24,
    STATUS_ROW = 24,
    FRAME_LEFT = 1,
    FRAME_TOP = 1,
    FRAME_RIGHT = 38,
    FRAME_BOTTOM = 22,
    PROMPT_TOP = 17,
    SERVICE_LIST_LEFT = 2,
    SERVICE_LIST_TOP = 4,
    SERVICE_LIST_RIGHT = 38,
    SERVICE_LIST_BOTTOM = 15,
    WOUND_DIE_SIDES = 8
};

struct wound_tier {
    int tier;
    uint16_t cost_gold;
    uint8_t dice;
    uint8_t bonus;
    enum text_id service_name;
};

static const struct wound_tier wound_tiers[] = {
    {1, 100, 1, 0, TEXT_TEMPLE_CURE_LIGHT_WOUNDS},
    {2, 350, 2, 1, TEXT_TEMPLE_CURE_SERIOUS_WOUNDS},
    {3, 600, 3, 3, TEXT_TEMPLE_CURE_CRITICAL_WOUNDS}
};

/* Display a cure-related status message for the active character and ask whether to proceed anyway. */
uint8_t confirm_temple_cure(struct character *member, const char *status_message)
{
    show_character_message_window(member, status_message, 0, 0);
    uint8_t answer = prompt_yes_no(game_text(TEXT_TEMPLE_CAST_ANYWAY),
                                   MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM, MENU_ATTR_TEXT);
    clear_mode_selected_text_rectangle();
    return answer;
}

/* Quote a temple service price, confirm payment, charge the purse or pool, and announce the cure. */
uint8_t pay_for_temple_cure(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                            const char *service_name, uint16_t cost_gold)
{
    struct character *active = game->party.active;
    char cost_text[32];
    char prompt[256];

    format_unsigned_word_as_decimal_string(cost_gold, cost_text, sizeof(cost_text));
    snprintf(prompt, sizeof(prompt), "%s%s%s%s",
             service_name, game_text(TEXT_TEMPLE_COST_PREFIX),
             cost_text, game_text(TEXT_TEMPLE_COST_SUFFIX));
    print_wrapped_text_in_window(FRAME_LEFT, PROMPT_TOP, FRAME_RIGHT, FRAME_BOTTOM,
                                 MENU_ATTR_DIM, BG_ATTR_PANEL, prompt);

    uint8_t answer = prompt_yes_no(game_text(TEXT_TEMPLE_PAY_PROMPT),
                                   MENU_ATTR_HIGHLIGHT, MENU_ATTR_TEXT, MENU_ATTR_DIM);
    if (answer == 'Y') {
        uint16_t purse_value = (uint16_t)coins_gold_value(&active->money, NULL, false);
        if (cost_gold <= purse_value) {
            split_coins_to_platinum_and_gold(&active->money, NULL,
                                             (uint16_t)(purse_value - cost_gold), false);
        } else {
            int32_t pool_value = coins_gold_value(NULL, pool, true);
            if ((int32_t)cost_gold <= pool_value) {
                split_coins_to_platinum_and_gold(NULL, pool,
                                                 (uint16_t)((uint32_t)pool_value - cost_gold),
                                                 true);
            } else {
                show_timed_status_line_message(game_text(TEXT_TEMPLE_NOT_ENOUGH_MONEY));
                answer = 'N';
            }
        }
    }

    if (answer == 'Y') {
        clear_mode_selected_text_rectangle();
        show_character_message_window(active, game_text(TEXT_TEMPLE_CURED), 0, 1);
    }

    return answer;
}

/* Offer one of three tiered wound-healing services and apply the rolled hit points on payment. */
void offer_wound_treatment(struct game_state *game, int32_t pool[COIN_KIND_COUNT], int tier)
{
    for (size_t i = 0; i < sizeof(wound_tiers) / sizeof(wound_tiers[0]); ++i) {
        if (wound_tiers[i].tier != tier)
            continue;

        if (pay_for_temple_cure(game, pool, game_text(wound_tiers[i].service_name),
                                wound_tiers[i].cost_gold) != 'Y')
            return;

        uint8_t amount = (uint8_t)(roll_dice(wound_tiers[i].dice, WOUND_DIE_SIDES) +
                                   wound_tiers[i].bonus);
        apply_healing(game->party.active, amount, false);
        return;
    }
}

/* Offer Cure Blindness at the temple and remove the blindness effect on payment. */
void temple_cure_blindness(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;
    uint8_t answer = 'Y';

    if (!effect_list_find(active, EFFECT_SLOT_BLINDNESS_PENALTY))
        answer = confirm_temple_cure(active, game_text(TEXT_TEMPLE_NOT_BLIND));

    if (answer != 'Y')
        return;

    if (pay_for_temple_cure(game, pool, game_text(TEXT_TEMPLE_SERVICE_CURE_BLINDNESS),
                            PRICE_CURE_BLINDNESS) != 'Y')
        return;

    effect_list_remove(active, EFFECT_SLOT_BLINDNESS_PENALTY, NULL);
}

/* Offer Cure Disease at the temple and remove all known disease effects on payment. */
void temple_cure_disease(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;
    bool diseased = false;

    for (size_t i = 0; i < sizeof(disease_effect_ids) / sizeof(disease_effect_ids[0]); ++i) {
        if (effect_list_find(active, disease_effect_ids[i]))
            diseased = true;
    }

    uint8_t answer = 'Y';
    if (!diseased)
        answer = confirm_temple_cure(active, game_text(TEXT_TEMPLE_NOT_DISEASED));

    if (answer != 'Y')
        return;

    if (pay_for_temple_cure(game, pool, game_text(TEXT_TEMPLE_SERVICE_CURE_DISEASE),
                            PRICE_CURE_DISEASE) != 'Y')
        return;

    spell_removal_mode_flag = true;
    for (size_t i = 0; i < sizeof(disease_effect_ids) / sizeof(disease_effect_ids[0]); ++i)
        effect_list_remove(active, disease_effect_ids[i], NULL);
    spell_removal_mode_flag = false;
}

/* Offer Neutralize Poison at the temple and remove poison, slow poison, and effect 15 on payment. */
void temple_neutralize_poison(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;
    uint8_t answer = 'Y';

    if (!effect_list_find(active, EFFECT_POISON))
        answer = confirm_temple_cure(active, game_text(TEXT_TEMPLE_NOT_POISONED));

    if (answer != 'Y')
        return;

    if (pay_for_temple_cure(game, pool, game_text(TEXT_TEMPLE_SERVICE_NEUTRALIZE_POISON),
                            PRICE_NEUTRALIZE_POISON) != 'Y')
        return;

    spell_removal_mode_flag = true;
    effect_list_remove(active, EFFECT_POISON, NULL);
    effect_list_remove(active, EFFECT_SLOT_SLOW_POISON, NULL);
    effect_list_remove(active, EFFECT_TEMPLE_UNKNOWN_15, NULL);
    spell_removal_mode_flag = false;
}

/* Compute the constitution-bonus divisor weight across all positive class levels. */
static uint8_t constitution_hp_weight(const struct character *member)
{
    uint8_t con = member->abilities.constitution;
    uint8_t total = 0;

    for (int cls = 0; cls < CLASS_LEVEL_SLOTS; ++cls) {
        int8_t level = member->class_levels[cls];
        if (level <= 0)
            continue;

        if (cls == LEVEL_FIGHTER) {
            total = (uint8_t)(total + (uint8_t)((uint16_t)(con - CON_HP_THRESHOLD) *
                                                (uint16_t)level));
        } else {
            uint16_t step = (con >= CON_DOUBLE_BONUS_THRESHOLD) ? 2u : 1u;
            total = (uint8_t)(total + (uint8_t)((uint16_t)level * step));
        }
    }

    return total;
}

/* Reduce constitution by 1 and lower maximum HP proportionally when losing a high-constitution bonus. */
static void apply_raise_dead_penalties(struct character *member)
{
    member->current_hp = 1;
    member->condition = CONDITION_UP;
    member->active_in_combat = 1;

    if (member->abilities.constitution > 0)
        member->abilities.constitution--;

    uint8_t excess_hp = 0;
    if (member->maximum_hp > member->hp_seed)
        excess_hp = (uint8_t)(member->maximum_hp - member->hp_seed);

    if (member->abilities.constitution < CON_HP_THRESHOLD)
        return;

    uint8_t weight = constitution_hp_weight(member);
    /* Original quirk: when weight is 0, skip division and subtract all excess HP. */
    uint8_t hp_loss = excess_hp;
    if (weight > 0)
        hp_loss = (uint8_t)((int16_t)excess_hp / (int16_t)weight);

    /* Non-fighters with constitution 17 or higher after the loss keep their maximum HP. */
    if (member->abilities.constitution >= CON_NONFIGHTER_IMMUNE_THRESHOLD &&
        member->class_levels[LEVEL_FIGHTER] <= 0)
        return;

    member->maximum_hp = (uint8_t)(member->maximum_hp - hp_loss);
}

/* Offer Raise Dead at the temple, removing death effects and lowering constitution and maximum HP. */
void temple_raise_dead(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;
    bool eligible = (active->condition == CONDITION_DEAD ||
                     active->condition == CONDITION_UNKNOWN_1);
    uint8_t answer = 'Y';

    if (!eligible)
        answer = confirm_temple_cure(active, game_text(TEXT_TEMPLE_NOT_DEAD));

    if (answer != 'Y')
        return;

    if (pay_for_temple_cure(game, pool, game_text(TEXT_TEMPLE_SERVICE_RAISE_DEAD),
                            PRICE_RAISE_DEAD) != 'Y')
        return;
    if (!eligible)
        return;

    spell_removal_mode_flag = true;
    effect_list_remove(active, EFFECT_SLOT_ANIMATE_DEAD, NULL);
    effect_list_remove(active, EFFECT_POISON, NULL);
    spell_removal_mode_flag = false;

    apply_raise_dead_penalties(active);
}

/* Return true if the character carries any item marked as cursed. */
static bool has_cursed_item(const struct character *member)
{
    for (const struct item *node = member->inventory; node; node = node->next) {
        if (node->curse_marker != 0)
            return true;
    }
    return false;
}

/* Offer Remove Curse at the temple and run the curse-removal spell effect on payment. */
void temple_remove_curse(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;
    uint8_t answer = 'Y';

    if (!has_cursed_item(active) && !effect_list_find(active, EFFECT_SLOT_BESTOW_CURSE))
        answer = confirm_temple_cure(active, game_text(TEXT_TEMPLE_NOT_CURSED));

    if (answer != 'Y')
        return;
    if (pay_for_temple_cure(game, pool, game_text(TEXT_TEMPLE_SERVICE_REMOVE_CURSE),
                            PRICE_REMOVE_CURSE) != 'Y')
        return;

    spell_target_character = active;
    remove_curse_spell_application();
}

/* Offer Stone to Flesh at the temple and restore a petrified character to 1 HP on payment. */
void temple_stone_to_flesh(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    struct character *active = game->party.active;
    uint8_t answer = 'Y';

    if (active->condition != CONDITION_PETRIFIED)
        answer = confirm_temple_cure(active, game_text(TEXT_TEMPLE_NOT_PETRIFIED));

    if (answer != 'Y')
        return;

    if (pay_for_temple_cure(game, pool, game_text(TEXT_TEMPLE_SERVICE_STONE_TO_FLESH),
                            PRICE_STONE_TO_FLESH) != 'Y')
        return;

    if (active->condition == CONDITION_PETRIFIED) {
        active->condition = CONDITION_UP;
        active->active_in_combat = 1;
        active->current_hp = 1;
    }
}

/* Run the temple healing service selected by menu index; return true to leave the picker. */
static bool run_temple_service(struct game_state *game, int32_t pool[COIN_KIND_COUNT],
                               uint16_t index)
{
    switch (index) {
    case 0:
        temple_cure_blindness(game, pool);
        return false;
    case 1:
        temple_cure_disease(game, pool);
        return false;
    case 2:
        offer_wound_treatment(game, pool, 1);
        return false;
    case 3:
        offer_wound_treatment(game, pool, 2);
        return false;
    case 4:
        offer_wound_treatment(game, pool, 3);
        return false;
    case 5:
        temple_neutralize_poison(game, pool);
        return false;
    case 6:
        temple_raise_dead(game, pool);
        return false;
    case 7:
        temple_remove_curse(game, pool);
        return false;
    case 8:
        temple_stone_to_flesh(game, pool);
        return false;
    case 9:
        return true;
    default:
        return false;
    }
}

/* Run the ten-entry temple healing service picker loop for the active character. */
void run_temple_service_picker(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    static const enum text_id services[SERVICE_COUNT] = {
        TEXT_TEMPLE_SERVICE_CURE_BLINDNESS, TEXT_TEMPLE_SERVICE_CURE_DISEASE,
        TEXT_TEMPLE_CURE_LIGHT_WOUNDS, TEXT_TEMPLE_CURE_SERIOUS_WOUNDS,
        TEXT_TEMPLE_CURE_CRITICAL_WOUNDS, TEXT_TEMPLE_SERVICE_NEUTRALIZE_POISON,
        TEXT_TEMPLE_SERVICE_RAISE_DEAD, TEXT_TEMPLE_SERVICE_REMOVE_CURSE,
        TEXT_TEMPLE_SERVICE_STONE_TO_FLESH, TEXT_TEMPLE_SERVICE_EXIT
    };
    struct menu_entry *head = allocate_menu_list(SERVICE_COUNT);
    struct menu_entry *entry = head;
    for (int i = 0; i < SERVICE_COUNT && entry; ++i, entry = entry->next)
        snprintf(entry->label, sizeof(entry->label), "%s", game_text(services[i]));

    clear_display_rectangle_0709(SCREEN_LEFT, STATUS_ROW, SCREEN_RIGHT, STATUS_ROW);
    draw_frame_with_optional_centered_caption(FRAME_LEFT, FRAME_TOP, FRAME_RIGHT, FRAME_BOTTOM,
                                              BG_ATTR_DEFAULT, MENU_ATTR_TEXT, "");
    draw_frame_with_optional_centered_caption(FRAME_LEFT, FRAME_TOP, FRAME_RIGHT, FRAME_TOP,
                                              BG_ATTR_DEFAULT, MENU_ATTR_TEXT, "");

    uint8_t allow_flag = 1;
    uint16_t selected_index = 0;
    struct menu_entry *selected_node = NULL;

    bool done = false;
    while (!done) {
        struct character *active = game->party.active;
        char header[41];

        snprintf(header, sizeof(header), "%.*s%s",
                 (int)active->name.length, (const char *)active->name.text,
                 game_text(TEXT_TEMPLE_SERVICE_GREETING));
        print_pascal_string_at(FRAME_LEFT, FRAME_TOP, MENU_ATTR_TEXT, header);
        draw_frame_with_optional_centered_caption(FRAME_LEFT, PROMPT_TOP,
                                                  FRAME_RIGHT, FRAME_BOTTOM,
                                                  BG_ATTR_DEFAULT, MENU_ATTR_TEXT, "");

        uint8_t key = pick_linked_list_entry("", game_text(TEXT_TEMPLE_HEAL_EXIT_OPTIONS),
                                             MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM, MENU_ATTR_TEXT,
                                             SERVICE_LIST_LEFT, SERVICE_LIST_TOP,
                                             SERVICE_LIST_RIGHT, SERVICE_LIST_BOTTOM,
                                             head, HIDE_LIST_CURSOR, &allow_flag,
                                             &selected_index, &selected_node);
        if (key == 'H' || key == '\r')
            done = run_temple_service(game, pool, selected_index);
        else if (key == 0)
            done = true;
    }

    release_menu_list_nodes_without_clearing_head_cell(&head);
    clear_display_rectangle_0709(SCREEN_LEFT, SCREEN_TOP, SCREEN_RIGHT, SCREEN_BOTTOM);
    redraw_screen_for_game_mode();
    draw_party_status_list(game->party.active);
}

/* Confirm exiting the temple if the party still has coins left in the shared pool. */
static bool confirm_temple_exit(void)
{
    bool has_money = false;
    bool has_items = false;
    write_pool_and_item_list_presence_flags(&has_money, &has_items);
    if (!has_money)
        return true;

    print_wrapped_text_in_window(FRAME_LEFT, PROMPT_TOP, FRAME_RIGHT, FRAME_BOTTOM,
                                 MENU_ATTR_DIM, BG_ATTR_PANEL,
                                 game_text(TEXT_TEMPLE_POOL_WARNING));
    print_wrapped_text_in_window(FRAME_LEFT, PROMPT_TOP, FRAME_RIGHT, FRAME_BOTTOM,
                                 MENU_ATTR_TEXT, BG_ATTR_DEFAULT,
                                 game_text(TEXT_TEMPLE_POOL_EXIT_QUESTION));

    uint8_t choice = prompt_for_menu_hotkey_index("", game_text(TEXT_CONFIRM_EXIT_OPTIONS),
                                                  MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
                                                  MENU_ATTR_TEXT, 0, 0);
    if (choice == 1)
        return true;

    clear_display_rectangle_0709(FRAME_LEFT, PROMPT_TOP, FRAME_RIGHT, FRAME_BOTTOM);
    return false;
}

/* Run the top-level temple menu loop for healing, viewing, taking, pooling, sharing, appraising, and exiting. */
void run_temple_menu(struct game_state *game, int32_t pool[COIN_KIND_COUNT])
{
    game->mode = GAME_MODE_TEMPLE;
    redraw_screen_for_game_mode();
    draw_party_status_list(game->party.active);

    memset(pool, 0, COIN_KIND_COUNT * sizeof(pool[0]));
    pool_has_currency_flag = false;

    bool done = false;
    while (!done) {
        bool has_money = false;
        bool has_items = false;
        write_pool_and_item_list_presence_flags(&has_money, &has_items);

        const char *options = has_money
            ? game_text(TEXT_TEMPLE_MENU_WITH_POOL)
            : game_text(TEXT_TEMPLE_MENU_WITHOUT_POOL);

        uint8_t not_selectable = 0;
        uint8_t key = run_key_menu_with_wrapping_highlight(options,
                                                           MENU_ATTR_HIGHLIGHT, MENU_ATTR_DIM,
                                                           MENU_ATTR_TEXT, 1, 0, &not_selectable);
        bool did_appraise = false;
        switch (key) {
        case 'H':
            if (not_selectable == 0)
                run_temple_service_picker(game, pool);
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
            done = confirm_temple_exit();
            break;
        case 'G':
        case 'O':
            select_active_party_member(key);
            break;
        default:
            break;
        }

        /* Original oddity: checks 'B' instead of 'H' when deciding whether to redraw the screen. */
        if (key == 'B' || key == 'T' || (key == 'A' && did_appraise))
            redraw_screen_for_game_mode();
        draw_party_status_list(game->party.active);
    }
}
