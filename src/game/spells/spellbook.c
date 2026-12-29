#include "../common/runtime.h"
#include <assert.h>




enum {
    MEMORIZED_SLOT_COUNT = 21,
    SPELL_SLOT_MISS = 0xFF,
    SPELL_ID_MASK = 0x7F,
    PENDING_BIT = 0x80,
    ITEM_EFFECT_SLOTS = 3,
    ITEM_REMOVE_THRESHOLD = 0xD2, /* meaning not known yet */
    LIST_MODE_KNOWN_SPELLS = 1,
    LIST_MODE_ITEMS_ALL = 3,
    LIST_MODE_PENDING_MEMORIZE = 5,
    LIST_MODE_ITEMS_TAGGED = 6,
    CLASS_SLOT_COUNT = 8,
    MENU_FG = 14,
    MENU_BG = 10,
    MENU_BORDER = 15,
    CAMP_MENU_FG = 13,
    NOTICE_COLOR = 10,
    NOTICE_DELAY = 1,
    ANSWER_NO = 'N',
    SCHOOL_COUNT = 2,
    LEVEL_COUNT = 3
};

/* Return the index of the first matching memorized spell slot, or 0xFF if absent. */
uint8_t find_memorized_spell_index(const struct character *member, uint8_t spell_id)
{
    for (uint8_t i = 0; i < MEMORIZED_SLOT_COUNT; i++) {
        if (member->memorized_spells[i] == spell_id)
            return i;
    }
    return SPELL_SLOT_MISS;
}

/* Return the first party member with a matching memorized spell slot, or NULL if absent. */
struct character *find_party_member_with_spell(const struct game_state *game, uint8_t spell_id)
{
    for (struct character *member = game->party.members; member != NULL; member = member->next) {
        if (find_memorized_spell_index(member, spell_id) != SPELL_SLOT_MISS)
            return member;
    }
    return NULL;
}

/* Return remaining spell slots for the active character at the given school and level. */
uint8_t remaining_spell_capacity(const struct game_state *game, uint8_t school, uint8_t level)
{
    const struct character *active = game->party.active;
    uint8_t used = 0;

    for (uint8_t i = 0; i < MEMORIZED_SLOT_COUNT; i++) {
        uint8_t entry = active->memorized_spells[i];
        if (entry == 0)
            continue;
        const struct spell_row *info = &spell_table[entry & SPELL_ID_MASK];
        if (info->level == level && info->school == school)
            used = (uint8_t)(used + 1);
    }

    assert(school < SCHOOL_COUNT && level >= 1 && level <= LEVEL_COUNT);
    return (uint8_t)(active->spell_capacity[school][level - 1] - used);
}

/* Sort the active character's memorized spell list in ascending order of spell ID. */
void sort_active_memorized_spells(const struct game_state *game)
{
    uint8_t *slots = game->party.active->memorized_spells;
    for (uint8_t outer = 0; outer < MEMORIZED_SLOT_COUNT - 1; outer++) {
        for (uint8_t inner = outer; inner < MEMORIZED_SLOT_COUNT; inner++) {
            if ((slots[outer] & SPELL_ID_MASK) > (slots[inner] & SPELL_ID_MASK)) {
                uint8_t saved = slots[outer];
                slots[outer] = slots[inner];
                slots[inner] = saved;
            }
        }
    }
}

/* Queue one chosen spell ID into the active character's first empty slot and re-sort. */
static void queue_memorized_spell(const struct game_state *game, uint8_t spell_id)
{
    const struct spell_row *info = &spell_table[spell_id];
    if (remaining_spell_capacity(game, info->school, info->level) == 0)
        return;

    struct character *active = game->party.active;
    uint8_t index = 0;
    while (active->memorized_spells[index] != 0) {
        index = (uint8_t)(index + 1);
        assert(index < MEMORIZED_SLOT_COUNT);
    }

    active->memorized_spells[index] = (uint8_t)(spell_id + PENDING_BIT);
    sort_active_memorized_spells(game);
}

/* Run the interactive menu to select and queue spells for memorization. */
void select_and_queue_spells_for_memorization(const struct game_state *game)
{
    if (!check_spell_action_allowed(2))
        return;

    bool done = false;
    int16_t slot = -1;
    bool confirm = false;
    (void)show_spell_list_and_select(LIST_MODE_PENDING_MEMORIZE, 0, &slot, &confirm);
    bool dirty = true;

    if (confirm != 0) {
        if (prompt_yes_no(game_text(TEXT_MEMORIZE_CLEAR_PROMPT), MENU_FG, MENU_BG, MENU_BORDER) == ANSWER_NO)
            clear_pending_memorized_spells(game->party.active);
        else
            done = true;
    } else {
        dirty = false;
    }

    slot = -1;
    while (!done) {
        done = !display_memorization_capacity_by_spell_level();
        if (done) {
            show_character_message(game->party.active, game_text(TEXT_MEMORIZE_FULL),
                                          NOTICE_COLOR, NOTICE_DELAY);
            continue;
        }

        uint8_t selected = show_spell_list_and_select(LIST_MODE_KNOWN_SPELLS, 2, &slot, &confirm);
        dirty = true;
        if (selected == 0) {
            done = true;
            continue;
        }
        queue_memorized_spell(game, selected);
    }

    if (slot != -1) {
        slot = -1;
        (void)show_spell_list_and_select(LIST_MODE_PENDING_MEMORIZE, 0, &slot, &confirm);
        if (confirm != 0 &&
            prompt_yes_no(game_text(TEXT_MEMORIZE_EXIT_PROMPT), MENU_FG, MENU_BG, MENU_BORDER) == ANSWER_NO) {
            clear_pending_memorized_spells(game->party.active);
        }
    }

    if (dirty)
        redraw_screen_for_game_mode();
}

/* Check whether a scroll spell is already marked for scribing in the active inventory. */
static bool is_spell_already_marked_for_scribing(const struct character *active, uint8_t spell_id)
{
    for (struct item *item = active->inventory; item != NULL; item = item->next) {
        if (!is_item_table_byte_in_range(item))
            continue;
        for (int i = 0; i < ITEM_EFFECT_SLOTS; i++) {
            if (item->effects[i] >= PENDING_BIT &&
                (item->effects[i] & SPELL_ID_MASK) == spell_id) {
                show_timed_status_message(game_text(TEXT_SCRIBE_ALREADY_MARKED));
                return true;
            }
        }
    }
    return false;
}

/* Mark the first matching unflagged scroll spell slot if the character has capacity. */
static void mark_scroll_spell_for_scribing(const struct character *active, uint8_t spell_id)
{
    const struct spell_row *info = &spell_table[spell_id];
    assert(info->school < SCHOOL_COUNT && info->level >= 1 && info->level <= LEVEL_COUNT);
    if (active->spell_capacity[info->school][info->level - 1] == 0) {
        show_timed_status_message(game_text(TEXT_SCRIBE_NO_CAPACITY));
        return;
    }

    bool marked = false;
    for (struct item *item = active->inventory; item != NULL && !marked; item = item->next) {
        for (int i = 0; i < ITEM_EFFECT_SLOTS && !marked; i++) {
            if (item->effects[i] == spell_id) {
                item->effects[i] = (uint8_t)(item->effects[i] | PENDING_BIT);
                marked = true;
            }
        }
    }
}

/* Run the interactive menu to select and mark scroll spells for scribing. */
void select_and_mark_scroll_spells_for_scribing(const struct game_state *game)
{
    if (!check_spell_action_allowed(3))
        return;

    bool done = false;
    int16_t slot = -1;
    bool confirm = false;
    (void)show_spell_list_and_select(LIST_MODE_ITEMS_TAGGED, 0, &slot, &confirm);
    bool dirty = true;

    if (confirm != 0) {
        if (prompt_yes_no(game_text(TEXT_SCRIBE_CLEAR_PROMPT), MENU_FG, MENU_BG, MENU_BORDER) == ANSWER_NO)
            clear_pending_scribing_flags(game->party.active);
        else
            done = true;
    } else {
        dirty = false;
    }

    slot = -1;
    while (!done) {
        uint8_t selected = show_spell_list_and_select(LIST_MODE_ITEMS_ALL, 3, &slot, &confirm);
        if (selected == 0) {
            done = true;
            if (confirm == 0)
                show_character_message(game->party.active, game_text(TEXT_SCRIBE_DONE),
                                              NOTICE_COLOR, NOTICE_DELAY);
            else
                dirty = true;
            continue;
        }

        dirty = true;
        if (game->party.active->known_spells[selected - 1] != 0) {
            show_timed_status_message(game_text(TEXT_SCRIBE_ALREADY_KNOWN));
            continue;
        }

        if (is_spell_already_marked_for_scribing(game->party.active, selected))
            continue;
        mark_scroll_spell_for_scribing(game->party.active, selected);
    }

    if (slot != -1) {
        slot = -1;
        (void)show_spell_list_and_select(LIST_MODE_ITEMS_TAGGED, 0, &slot, &confirm);
        if (confirm != 0 &&
            prompt_yes_no(game_text(TEXT_SCRIBE_EXIT_PROMPT), MENU_FG, MENU_BG, MENU_BORDER) == ANSWER_NO) {
            clear_pending_scribing_flags(game->party.active);
        }
    }

    if (dirty)
        redraw_screen_for_game_mode();
}

/* Run the camp magic command menu loop until exited or *done becomes nonzero. */
void run_camp_magic_command_menu(struct game_state *game, bool *done)
{
    char key = ' ';
    while (!*done && key != 0 && key != 'E') {
        bool extended = false;
        key = run_party_prompted_menu(game_text(TEXT_CAMP_MAGIC_PROMPT), game_text(TEXT_CAMP_MAGIC_OPTIONS), CAMP_MENU_FG, MENU_BG, MENU_BORDER,
                           true, true, &extended);
        if (extended) {
            select_active_party_member(&game->party, key);
            draw_party_status_list(game->party.active);
            continue;
        }

        switch (key) {
        case 'C':
            select_and_dispatch_memorized_spell();
            break;
        case 'M':
            select_and_queue_spells_for_memorization(game);
            break;
        case 'S':
            select_and_mark_scroll_spells_for_scribing(game);
            break;
        case 'D':
            build_and_show_party_effects_list();
            break;
        case 'R':
            seed_rest_time_from_party(&current_game, done);
            break;
        default:
            break;
        }
    }
}

/* Clear the last matching spell slot on an item and remove the item when its count drops below 0xD2. */
void clear_last_matching_item_spell_slot(struct character *owner, struct item *item,
                                         uint8_t spell_id)
{
    uint8_t target = (uint8_t)(spell_id & SPELL_ID_MASK);
    int matched_index = -1;

    for (int i = 0; i < ITEM_EFFECT_SLOTS; i++) {
        if ((item->effects[i] & SPELL_ID_MASK) == target)
            matched_index = i;
    }

    if (matched_index < 0)
        return;

    item->effects[matched_index] = 0;
    item->name_parts[1] = (uint8_t)(item->name_parts[1] - 1);
    if (item->name_parts[1] < ITEM_REMOVE_THRESHOLD)
        remove_item_from_character(owner, item);
}

/* Clear the first exact-matching memorized spell slot on the active character. */
void clear_first_matching_memorized_spell(const struct game_state *game, uint8_t spell_id)
{
    uint8_t index = find_memorized_spell_index(game->party.active, spell_id);
    if (index != SPELL_SLOT_MISS)
        game->party.active->memorized_spells[index] = 0;
}

/* Match a level pair where Strength 17 allows the higher level and below 17 allows the lower. */
static bool matches_strength_gated_pair(uint8_t strength, int8_t level,
                                        int8_t higher, int8_t lower)
{
    if (level == higher && strength == 17)
        return true;
    return level == lower && strength < 17;
}

/* Check whether a character meets the race, level-index, and Strength rule for spell selection. */
bool matches_spell_level_rule(const struct character *member, int8_t level_index)
{
    assert(level_index >= 0 && level_index < CLASS_SLOT_COUNT);
    int8_t level = member->class_levels[level_index];
    if (level <= 0)
        return false;

    uint8_t strength = member->abilities.strength;
    switch (member->race) {
    case 1:
        return level_index == 2 && matches_strength_gated_pair(strength, level, 8, 7);
    case 2:
        return level_index == 2 &&
               (level == 7 || matches_strength_gated_pair(strength, level, 6, 5));
    case 3:
        return level_index == 2 &&
               (level == 6 || (level == 5 && strength < 18));
    case 4:
        if (level_index == 0 && level == 5)
            return true;
        return level_index == 2 &&
               (level == 8 || matches_strength_gated_pair(strength, level, 7, 6));
    case 5:
        return level_index == 2 &&
               (level == 6 || matches_strength_gated_pair(strength, level, 5, 4));
    default:
        return false;
    }
}
