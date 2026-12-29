#include "../common/runtime.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>







enum {
    CHOICE_MODE_MEMORIZED = 0,
    CHOICE_MODE_KNOWN = 1,
    CHOICE_MODE_ITEM = 2,
    CHOICE_MODE_ITEMS_ALL = 3,
    CHOICE_MODE_SCRIBABLE = 4,
    CHOICE_MODE_PENDING = 5,
    CHOICE_MODE_ITEMS_TAGGED = 6,

    CHOICE_BOX_LEFT = 1,
    CHOICE_BOX_TOP = 3,
    CHOICE_BOX_RIGHT = 38,
    CHOICE_BOX_BOTTOM_SHORT = 15,
    CHOICE_BOX_BOTTOM_TALL = 22,

    CHOICE_LIST_LEFT = 1,
    CHOICE_LIST_TOP = 5,
    CHOICE_LIST_ATTR_A = 13,
    CHOICE_LIST_ATTR_B = 10,
    CHOICE_LIST_ATTR_C = 15,

    ITEM_SLOTS_UNFILTERED = 0,
    ITEM_SLOTS_TAGGED_ONLY = 1,

    CHOICE_TEXT_MAX = 40,
    CHOICE_LABEL_BUFFER_SIZE = 256,
    CHOICE_TAG_BIT = 0x80,
    CHOICE_INDEX_MASK = 0x7F,
    CHOICE_MEMORIZED_COUNT = 21,
    CHOICE_KNOWN_SPELL_LIMIT = 55,
    CHOICE_SPELL_COUNT = 56,
    CHOICE_ITEM_SLOTS = 3,
    CHOICE_ITEM_TABLE_LIMIT = 49,
    CHOICE_HISTORY_SIZE = 56,

    ITEM_CATEGORY_CLERIC_SCROLL = 0x0C,
    EFFECT_CLERIC_ITEM_UNLOCK = 0x10
};

static struct menu_node *spell_choice_list_head;
static struct item *spell_choice_items[CHOICE_ITEM_TABLE_LIMIT];
static uint8_t spell_choice_item_count, spell_choice_history[CHOICE_HISTORY_SIZE];
static const enum text_id heading[] = {
    TEXT_SPELL_CHOICE_GROUP_HEADING_0,
    TEXT_SPELL_CHOICE_GROUP_HEADING_1,
    TEXT_SPELL_CHOICE_GROUP_HEADING_2,
    TEXT_SPELL_CHOICE_GROUP_HEADING_3,
    TEXT_SPELL_CHOICE_GROUP_HEADING_4,
    TEXT_SPELL_CHOICE_GROUP_HEADING_5,
    TEXT_SPELL_CHOICE_GROUP_HEADING_6,
    TEXT_SPELL_CHOICE_GROUP_HEADING_7,
    TEXT_SPELL_CHOICE_GROUP_HEADING_8,
    TEXT_SPELL_CHOICE_GROUP_HEADING_9
};

/* Find the last choice node and return the preceding spell's group. */
static uint8_t find_choice_tail_and_previous_group(struct menu_node **tail_out)
{
    struct menu_node *node = spell_choice_list_head;
    uint8_t count = 1;

    while (node->next != NULL) {
        if (node->flags == 0)
            count = (uint8_t)(count + 1);
        node = node->next;
    }
    *tail_out = node;

    /* Interpret the wrapped count as signed before stepping back one entry. */
    int index = (int)(int8_t)count - 1;
    uint8_t previous_spell = spell_choice_history[index];
    return spell_table[previous_spell].group;
}

/* Allocate an empty spell choice node. */
static struct menu_node *allocate_choice_node(void)
{
    struct menu_node *node = malloc(sizeof(*node));
    assert(node != NULL);
    node->flags = 0;
    node->text[0] = '\0';
    node->next = NULL;
    return node;
}

/* Copy text into a choice node, clamped to CHOICE_TEXT_MAX characters. */
static void set_choice_node_text(struct menu_node *node, const char *text)
{
    size_t len = strlen(text);
    if (len > CHOICE_TEXT_MAX)
        len = CHOICE_TEXT_MAX;
    memcpy(node->text, text, len);
    node->text[len] = '\0';
}

/* Append a spell entry (with optional group heading) and record its index in history. */
void append_spell_choice_entry(uint8_t item_code)
{
    struct menu_node *node = NULL;
    uint8_t previous_group = 0;
    uint8_t count = 0;

    if (spell_choice_list_head == NULL) {
        node = allocate_choice_node();
        spell_choice_list_head = node;
    } else {
        struct menu_node *tail = NULL;
        previous_group = find_choice_tail_and_previous_group(&tail);
        node = allocate_choice_node();
        tail->next = node;

        /* Count the existing entries for the new spell's history slot. */
        struct menu_node *walk = spell_choice_list_head;
        count = 1;
        while (walk->next != node) {
            if (walk->flags == 0)
                count = (uint8_t)(count + 1);
            walk = walk->next;
        }
    }

    uint8_t spell_index = item_code & CHOICE_INDEX_MASK;
    assert(count < CHOICE_HISTORY_SIZE && spell_index < 60);
    uint8_t group = spell_table[spell_index].group;
    assert(group < sizeof heading / sizeof *heading);
    if (group != previous_group) {
        /* Group names are indexed by the signed group number. */
        set_choice_node_text(node, game_text(heading[group]));
        node->flags = 1;
        struct menu_node *entry = allocate_choice_node();
        node->next = entry;
        node = entry;
    }

    const char *prefix = (item_code > CHOICE_INDEX_MASK)
        ? game_text(TEXT_SPELL_PREFIX_TAGGED)
        : game_text(TEXT_SPELL_PREFIX_UNTAGGED);

    char combined[CHOICE_LABEL_BUFFER_SIZE];
    size_t prefix_len = strlen(prefix);
    size_t name_len = strlen(spell_names[spell_index]);
    if (prefix_len >= sizeof(combined))
        prefix_len = sizeof(combined) - 1;
    memcpy(combined, prefix, prefix_len);
    size_t remain = sizeof(combined) - 1 - prefix_len;
    if (name_len > remain)
        name_len = remain;
    memcpy(combined + prefix_len, spell_names[spell_index], name_len);
    combined[prefix_len + name_len] = '\0';

    set_choice_node_text(node, combined);
    node->flags = 0;
    spell_choice_history[(int8_t)count] = spell_index;
}

/* Check whether this item slot contains a spell eligible for the list. */
static bool item_slot_eligible(const struct item *item, uint8_t slot_index, uint8_t mode)
{
    uint8_t code = item->effects[slot_index];
    if (mode != ITEM_SLOTS_UNFILTERED && code > CHOICE_TAG_BIT)
        return true;
    return mode == ITEM_SLOTS_UNFILTERED && code > 0;
}

/* Reveal the current item's spells if the active character qualifies. */
static void reveal_current_item_spells_if_eligible(void)
{
    struct effect *cursor = NULL;
    if (effect_list_find(current_game.party.active, EFFECT_CLERIC_ITEM_UNLOCK, &cursor)) {
        current_spell_item->name_suppression_mask = 0;
        return;
    }

    if (current_game.party.active->class_levels[LEVEL_CLERIC] > 0 &&
        item_type_table[current_spell_item->type].slot_code == ITEM_CATEGORY_CLERIC_SCROLL) {
        current_spell_item->name_suppression_mask = 0;
    }
}

/* Append eligible spell slots from current_spell_item and record the owning item pointer. */
void list_eligible_spell_slots_for_current_object(uint8_t mode)
{
    reveal_current_item_spells_if_eligible();
    if (current_spell_item->name_suppression_mask != 0)
        return;

    for (uint8_t slot = 0; slot < CHOICE_ITEM_SLOTS; ++slot) {
        if (!item_slot_eligible(current_spell_item, slot, mode))
            continue;
        append_spell_choice_entry(current_spell_item->effects[slot]);
        /* Each listed item spell needs a slot in the item lookup table. */
        assert(spell_choice_item_count < CHOICE_ITEM_TABLE_LIMIT);
        spell_choice_items[spell_choice_item_count] = current_spell_item;
        spell_choice_item_count = (uint8_t)(spell_choice_item_count + 1);
    }
}

/* Rebuild the spell-to-item lookup table across the active character's inventory. */
void scan_character_items_for_spell_choices(uint8_t mode)
{
    for (uint8_t i = 0; i < CHOICE_ITEM_TABLE_LIMIT; ++i)
        spell_choice_items[i] = NULL;
    spell_choice_item_count = 0;

    current_spell_item = current_game.party.active->inventory;
    while (current_spell_item != NULL) {
        if (is_item_table_byte_in_range(current_spell_item))
            list_eligible_spell_slots_for_current_object(mode);
        current_spell_item = current_spell_item->next;
    }
}

/* Build the spell choice list for the requested mode; return true if any entry was added. */
bool build_spell_choice_list_for_mode(uint8_t mode)
{
    spell_choice_list_head = NULL;
    memset(spell_choice_history, 0, CHOICE_HISTORY_SIZE);

    switch (mode) {
    case CHOICE_MODE_MEMORIZED:
        for (uint8_t i = 0; i < CHOICE_MEMORIZED_COUNT; ++i) {
            uint8_t spell = current_game.party.active->memorized_spells[i];
            if (spell > 0 && spell < CHOICE_TAG_BIT)
                append_spell_choice_entry(spell);
        }
        break;
    case CHOICE_MODE_PENDING:
        for (uint8_t i = 0; i < CHOICE_MEMORIZED_COUNT; ++i) {
            uint8_t spell = current_game.party.active->memorized_spells[i];
            if (spell > CHOICE_INDEX_MASK)
                append_spell_choice_entry(spell);
        }
        break;
    case CHOICE_MODE_KNOWN:
        /* The known-spell list excludes the last spell in the table. */
        for (uint8_t spell = 1; spell <= CHOICE_KNOWN_SPELL_LIMIT; ++spell) {
            if (current_game.party.active->known_spells[spell - 1] != 0)
                append_spell_choice_entry(spell);
        }
        break;
    case CHOICE_MODE_ITEM:
        list_eligible_spell_slots_for_current_object(ITEM_SLOTS_UNFILTERED);
        break;
    case CHOICE_MODE_ITEMS_ALL:
        scan_character_items_for_spell_choices(ITEM_SLOTS_UNFILTERED);
        break;
    case CHOICE_MODE_ITEMS_TAGGED:
        scan_character_items_for_spell_choices(ITEM_SLOTS_TAGGED_ONLY);
        break;
    case CHOICE_MODE_SCRIBABLE:
        for (uint8_t spell = 1; spell <= CHOICE_SPELL_COUNT; ++spell) {
            uint8_t school = spell_table[spell].school;
            uint8_t level = spell_table[spell].level;
            /* 0086:06xx reads B1+3*school+level. Group 7 aliases B8. */
            uint8_t cap = school == 0 && level == 7 ? (uint8_t)current_game.party.active->unknown_e :
                school < 2 && level >= 1 && level <= 3 ? current_game.party.active->spell_capacity[school][level-1] : 0;
            if (cap > 0 &&
                current_game.party.active->known_spells[spell - 1] == 0) {
                append_spell_choice_entry(spell);
            }
        }
        break;
    default:
        break;
    }

    return spell_choice_list_head != NULL;
}

/* Return the prompt label matching the choice selector mode. */
static const char *primary_text_for_mode(uint8_t mode)
{
    switch (mode) {
    case 1: return game_text(TEXT_SPELL_CHOICE_MODE_1);
    case 2: return game_text(TEXT_SPELL_CHOICE_MODE_2);
    case 3: return game_text(TEXT_SPELL_CHOICE_MODE_3);
    case 4: return game_text(TEXT_SPELL_CHOICE_MODE_4);
    default: return "";
    }
}

/* Count spells before the selected node, wrapping at 256. */
static uint8_t count_non_heading_before(const struct menu_node *target)
{
    uint8_t count = 0;
    const struct menu_node *node = spell_choice_list_head;
    while (node != target) {
        if (node->flags == 0)
            count = (uint8_t)(count + 1);
        node = node->next;
    }
    return count;
}

/* Present the spell choice list, return the chosen spell ID (or 0 on cancel), and free the list. */
uint8_t run_spell_choice_selector(int16_t *start_index, uint8_t mode)
{
    const char *primary_text = primary_text_for_mode(mode);
    const char *subtitle = (mode < 1 || mode > 4)
        ? ""
        : game_text(TEXT_SPELL_CHOICE_SUBTITLE);
    uint8_t bottom = (mode == 2) ? CHOICE_BOX_BOTTOM_SHORT : CHOICE_BOX_BOTTOM_TALL;
    bool show_option = (mode != 4);
    bool redraw = false;

    if (*start_index < 0) {
        draw_frame_with_caption(
            CHOICE_BOX_LEFT, CHOICE_BOX_TOP, CHOICE_BOX_RIGHT, bottom,
            0, 0, game_text(TEXT_SPELL_CHOICE_FRAME_TITLE));
        redraw = true;
        *start_index = 0;
    }
    if (mode == 4 || mode == 1)
        redraw = true;

    struct menu_node *selected = NULL;
    uint8_t key = 0;
    do {
        uint16_t index = *start_index;
        key = pick_linked_list_entry(
            subtitle, primary_text, CHOICE_LIST_ATTR_A, CHOICE_LIST_ATTR_B,
            CHOICE_LIST_ATTR_C, CHOICE_LIST_LEFT, CHOICE_LIST_TOP, CHOICE_BOX_RIGHT, bottom,
            spell_choice_list_head, show_option, &redraw, &index, &selected);
        *start_index = index;
    } while (key && key != 13 && key != 'C' && key != 'E' && key != 'L' && key != 'M' && key != 'S');

    uint8_t count = count_non_heading_before(selected);
    uint8_t result = (key && key != 'E' && selected && count < CHOICE_HISTORY_SIZE)
        ? spell_choice_history[count]
        : 0;

    if (mode == 3 && count < CHOICE_ITEM_TABLE_LIMIT)
        current_spell_item = spell_choice_items[count];

    release_menu_list_nodes(&spell_choice_list_head);
    return result;
}
