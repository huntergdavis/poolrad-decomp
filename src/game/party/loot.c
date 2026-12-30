#include "../common/runtime.h"



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    RESOURCE_COUNT = 7,
    LAST_RESOURCE = 6,
    PRIME_REQUISITE_BONUS_THRESHOLD = 15,
    CONDITION_DEAD = 1,
    NPC_MORALE_HIGH_BIT = 128,
    POOL_ELIGIBLE_NPC_MARKER = 179,  /* meaning not known yet */
    NPC_SHARE_MASK = 7,
    CLASS_CODE_10 = 10,              /* cleric/ranger code not named in character.h */
    KEY_TAKE = 'T',
    KEY_ENTER = '\r',
    KEY_YES = 'Y',
    UI_BG = 10,
    UI_BORDER = 15,
    LOOT_WINDOW_LEFT = 1,
    LOOT_WINDOW_TOP = 1,
    LOOT_WINDOW_RIGHT = 38,
    LOOT_WINDOW_BOTTOM = 22,
    LOOT_TEXT_LEFT = 5,
    LOOT_TEXT_TOP = 5,
    LOOT_TEXT_RIGHT = 34,
    LOOT_ROW_STEP = 2
};

/* Access one of the seven money/treasure word fields on a character by index. */
static uint16_t *character_money_field(struct character *member, int index)
{
    switch (index) {
    case 0: return &member->money.copper;
    case 1: return &member->money.silver;
    case 2: return &member->money.electrum;
    case 3: return &member->money.gold;
    case 4: return &member->money.platinum;
    case 5: return &member->money.gems;
    case 6: return &member->money.jewelry;
    default: return &member->money.copper;
    }
}

/* Return whether this member gets half experience (multi-class pairs). */
static bool receives_half_experience(int8_t class_code)
{
    return class_code == CLASS_CLERIC_FIGHTER ||
           (class_code >= CLASS_CODE_10 && class_code <= CLASS_FIGHTER_THIEF) ||
           class_code == CLASS_MAGIC_USER_THIEF;
}

/* Compute a member's adjusted experience award from their class and prime requisite. */
static int32_t adjusted_experience_award(const struct character *member, int32_t base_award)
{
    switch (member->class_code) {
    case CLASS_CLERIC:
        return member->abilities.wisdom > PRIME_REQUISITE_BONUS_THRESHOLD
            ? base_award + base_award / 10 : base_award;
    case CLASS_FIGHTER:
        return member->abilities.strength > PRIME_REQUISITE_BONUS_THRESHOLD
            ? base_award + base_award / 10 : base_award;
    case CLASS_MAGIC_USER:
        return member->abilities.intelligence > PRIME_REQUISITE_BONUS_THRESHOLD
            ? base_award + base_award / 10 : base_award;
    case CLASS_THIEF:
        return member->abilities.dexterity > PRIME_REQUISITE_BONUS_THRESHOLD
            ? base_award + base_award / 10 : base_award;
    default:
        break;
    }

    if (receives_half_experience(member->class_code))
        return base_award / 2;
    if (member->class_code == CLASS_CLERIC_FIGHTER_MAGIC_USER ||
        member->class_code == CLASS_FIGHTER_MAGIC_USER_THIEF)
        return base_award / 3;
    return base_award;
}

/* Add a class- and prime-requisite-adjusted experience award to each eligible party member. */
void award_experience_to_party(const struct party *party, int32_t base_award)
{
    for (struct character *member = party->members; member; member = member->next) {
        if (member->active_in_combat == 0 || member->condition == CONDITION_DEAD)
            continue;

        int32_t award = adjusted_experience_award(member, base_award);
        member->experience = (uint32_t)((int32_t)member->experience + award);
    }
}

/* Remove target from the global loot item list without freeing it. */
static void unlink_loot_item(struct item *target)
{
    if (!current_vm.treasure_items || !target)
        return;

    if (current_vm.treasure_items == target) {
        current_vm.treasure_items = target->next;
    } else {
        struct item *current = current_vm.treasure_items;
        while (current->next && current->next != target)
            current = current->next;
        if (current->next == target)
            current->next = target->next;
    }
    target->next = NULL;
}

/* Let the player take items from the treasure list into the active character's inventory. */
void take_selected_loot_items(struct party *party)
{
    uint16_t selected_index = 0;
    bool done = false;

    while (!done) {
        char action = 0;
        struct item *selected = NULL;
        show_loot_picker(&action, &selected, &selected_index);

        if (action != KEY_TAKE && action != KEY_ENTER)
            break;

        bool rejected = false;
        append_item_copy_to_active_inventory(party, selected, &rejected);
        if (rejected)
            continue;

        unlink_loot_item(selected);
        free(selected);
        if (!current_vm.treasure_items)
            done = true;
    }

    redraw_screen_for_game_mode();
}

/* Return whether an NPC keeps a hidden share from the pool. */
static bool is_npc_hiding_share(const struct character *member)
{
    return member->npc_morale >= NPC_MORALE_HIGH_BIT && member->condition == CONDITION_UP;
}

/* Subtract hidden shares taken by eligible NPCs from the shared treasure pool and report them. */
void subtract_npc_shares_from_pool(const struct party *party)
{
    uint8_t npc_shares = 0;
    uint8_t total_shares = 0;

    for (const struct character *member = party->members; member; member = member->next) {
        if (is_npc_hiding_share(member)) {
            uint8_t share = (uint8_t)(member->unknown_c[0] & NPC_SHARE_MASK);  /* meaning not known yet */
            npc_shares = (uint8_t)(npc_shares + share);
            total_shares = (uint8_t)(total_shares + share);
        } else {
            total_shares++;
        }
    }

    if (npc_shares == 0)
        return;

    bool changed = false;
    for (int i = 0; i < RESOURCE_COUNT; i++) {
        if (current_vm.treasure_totals[i] <= 0)
            continue;
        /* Original truncates each share quotient to a single byte before multiplying. */
        uint8_t per_share = (uint8_t)(current_vm.treasure_totals[i] / total_shares);
        current_vm.treasure_totals[i] -= (int32_t)per_share * npc_shares;
        changed = true;
    }

    if (!changed)
        return;

    draw_frame_with_caption(LOOT_WINDOW_LEFT, LOOT_WINDOW_TOP, LOOT_WINDOW_RIGHT, LOOT_WINDOW_BOTTOM, 0, UI_BORDER, "");
    uint8_t row = 0;
    for (const struct character *member = party->members; member; member = member->next) {
        if (is_npc_hiding_share(member) && member->unknown_c[0] > 0) {
            char line[256];  /* Pascal string payload plus a C terminator. */
            size_t name_length = member->name.length;
            if (name_length > sizeof member->name.text)
                name_length = sizeof member->name.text;
            snprintf(line, sizeof line, "%.*s%s", (int)name_length,
                     (const char *)member->name.text, game_text(TEXT_LOOT_HIDES_SUFFIX));
            print_wrapped_text(LOOT_TEXT_LEFT, (uint8_t)(row + LOOT_TEXT_TOP),
                                         LOOT_TEXT_RIGHT, LOOT_WINDOW_BOTTOM, UI_BG, 1,
                                         line);
            row = (uint8_t)(row + LOOT_ROW_STEP);
        }
    }
    bool extended = false;
    run_party_prompted_menu(game_text(TEXT_LOOT_PRESS_PROMPT), game_text(TEXT_LOOT_PRESS_KEY), UI_BORDER, UI_BORDER, UI_BORDER, true, false, &extended);
}

/* Return whether a character is eligible for pool collection (morale 0 or marker 179). */
static bool matches_pool_status(const struct character *member)
{
    return member->npc_morale == 0 || member->npc_morale == POOL_ELIGIBLE_NPC_MARKER;
}

/* Move all money and treasure from pool-eligible party members into the shared treasure pool. */
void pool_and_clear_eligible_party_money(struct party *party)
{
    pool_has_currency_flag = 1;

    for (struct character *member = party->members; member; member = member->next) {
        if (!matches_pool_status(member))
            continue;

        for (int i = 0; i < RESOURCE_COUNT; i++) {
            uint16_t *slot = character_money_field(member, i);
            current_vm.treasure_totals[i] += *slot;
            adjust_character_encumbrance(member, *slot, true);
        }
        memset(&member->money, 0, sizeof(member->money));
    }
}

/* Give one member their scheduled share (plus up to one remainder unit) of resource index. */
static void give_member_resource_share(struct character *member, int index,
                                       const uint16_t shares[RESOURCE_COUNT],
                                       uint16_t remaining[RESOURCE_COUNT])
{
    uint16_t *slot = character_money_field(member, index);
    uint16_t room = 0;

    if (check_encumbrance_limit(member, shares[index], &room)) {
        *slot = (uint16_t)(*slot + room);
        remaining[index] = (uint16_t)(remaining[index] + shares[index] - room);
        adjust_character_encumbrance(member, room, false);
        return;
    }

    *slot = (uint16_t)(*slot + shares[index]);
    adjust_character_encumbrance(member, shares[index], false);
    if (remaining[index] == 0)
        return;

    /* Original checks whether the entire remaining count fits before awarding one extra unit. */
    if (!check_encumbrance_limit(member, remaining[index], &room)) {
        (*slot)++;
        adjust_character_encumbrance(member, 1, false);
        remaining[index]--;
    }
}

/* Give leftover units of resource index to one member up to their wrapping remaining capacity. */
static void give_member_resource_remainder(struct character *member, int index,
                                           uint16_t remaining[RESOURCE_COUNT])
{
    /* Wrapping subtraction matches the original remainder pass. */
    uint16_t room = (uint16_t)(strength_encumbrance_limit(member) - member->encumbrance);
    if (room == 0)
        return;

    uint16_t *slot = character_money_field(member, index);
    if (remaining[index] <= room) {
        *slot = (uint16_t)(*slot + remaining[index]);
        adjust_character_encumbrance(member, remaining[index], false);
        remaining[index] = 0;
        return;
    }

    *slot = (uint16_t)(*slot + room);
    adjust_character_encumbrance(member, room, false);
    remaining[index] = (uint16_t)(remaining[index] - room);
}

/* Divide the shared treasure pool among party members respecting encumbrance limits. */
void distribute_pool_to_party(struct party *party)
{
    uint8_t count = count_pool_eligible_members(party);
    uint16_t shares[RESOURCE_COUNT] = {0};
    uint16_t remaining[RESOURCE_COUNT] = {0};

    for (int i = 0; i < RESOURCE_COUNT; i++) {
        if (current_vm.treasure_totals[i] > 0) {
            shares[i] = (uint16_t)(current_vm.treasure_totals[i] / count);
            remaining[i] = (uint16_t)(current_vm.treasure_totals[i] % count);
        }
    }

    /* Share pass excludes NPCs with the morale high bit set, unlike count_pool_eligible_members. */
    for (struct character *member = party->members; member; member = member->next) {
        if (member->npc_morale >= NPC_MORALE_HIGH_BIT)
            continue;
        for (int i = LAST_RESOURCE; i >= 0; i--)
            give_member_resource_share(member, i, shares, remaining);
    }

    for (int i = LAST_RESOURCE; i >= 0; i--) {
        if (remaining[i] == 0)
            continue;
        for (struct character *member = party->members; member; member = member->next)
            give_member_resource_remainder(member, i, remaining);
    }

    pool_has_currency_flag = 0;
    for (int i = 0; i < RESOURCE_COUNT; i++) {
        current_vm.treasure_totals[i] = remaining[i];
        if (current_vm.treasure_totals[i] != 0)
            pool_has_currency_flag = 1;
    }
}

/* Report whether any money remains in the treasure pool or any items remain in the loot list. */
void check_loot_presence(bool *has_money, bool *has_items)
{
    *has_money = false;
    *has_items = false;

    for (int i = 0; i < RESOURCE_COUNT; i++) {
        if (current_vm.treasure_totals[i] != 0)
            *has_money = true;
    }
    if (current_vm.treasure_items != NULL)
        *has_items = true;
}
