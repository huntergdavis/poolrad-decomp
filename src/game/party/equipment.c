#include "../common/runtime.h"



#include <string.h>

enum {
    MAX_HANDS = 2,
    MAX_READIED_SLOTS = 13,
    SINGLE_SLOT_LIMIT = 8,
    SLOT_RING_CODE = 9,
    SLOT_RING_FIRST = 9,
    SLOT_RING_SECOND = 10,
    SLOT_SPECIAL_TYPE_A_INDEX = 11,
    SLOT_SPECIAL_TYPE_B_INDEX = 12,
    ITEM_TYPE_SPECIAL_A = 73,
    ITEM_TYPE_SPECIAL_B = 28,
    ARMOR_ENABLE_BIT = 128,
    ARMOR_BASE_MASK = 127,
    ARMOR_SLOT_SHIELD = 1,
    GAME_MODE_COMBAT = 5,
    NUM_ARMOR_TERMS = 5,
    TERM_DEX = 0,
    TERM_SHIELD = 1,
    TERM_SUM = 2,
    TERM_RING_MAX = 3,
    TERM_BEST = 4,
    LOAD_REDUCTION_CODE = 186,
    LOAD_REDUCTION_AMOUNT = 5000,
    ARMOR_WEIGHT_LIGHT_MAX = 150,
    ARMOR_WEIGHT_MEDIUM_MAX = 399,
    ARMOR_MOVE_MEDIUM = 9,
    ARMOR_MOVE_HEAVY = 6,
    ARMOR_MAGIC_MOVE_BONUS = 3,
    MODIFIER_NAME_BIAS = 161,
    NAME_SUPPRESS_ARMOR = 4,
    NAME_SUPPRESS_DEFAULT = 6,
    SCROLL_TYPE_A = 61,
    SCROLL_TYPE_B = 62,
    SCROLL_NAME_A = 209,
    SCROLL_NAME_B = 208,
    SCROLL_COUNT_NAME_BASE = 209,
    SCROLL_ENCUMBRANCE = 25,
    SCROLL_BAND_VALUE = 300,
    DEFAULT_STACK_WEIGHT = 40,
    DEFAULT_STACK_COUNT = 10,
    SPECIAL_MODIFIER_INDEX = 97,
    GENERATED_ITEM_STRIDE = 16
};

enum ready_block_reason {
    READY_OK = 0,
    READY_WRONG_CLASS = 1,
    READY_SLOT_OCCUPIED = 2,
    READY_TOO_MANY_HANDS = 3
};

/* Check hands, occupied slots and class mask for readying an item. */
static enum ready_block_reason check_ready_restrictions(const struct character *owner,
                                                        const struct item *item,
                                                        uint8_t *blocking_slot)
{
    enum ready_block_reason reason = READY_OK;
    const struct item_type_entry *info = &item_type_table[item->type];

    if ((int16_t)(owner->hands_in_use + info->hands_required) > MAX_HANDS)
        reason = READY_TOO_MANY_HANDS;

    uint8_t slot = info->slot_code;
    *blocking_slot = slot;

    if (slot <= SINGLE_SLOT_LIMIT) {
        if (owner->readied[slot] != NULL)
            reason = READY_SLOT_OCCUPIED;
    } else if (slot == SLOT_RING_CODE) {
        if (owner->readied[SLOT_RING_SECOND] != NULL)
            reason = READY_SLOT_OCCUPIED;
    }

    if (item->type == ITEM_TYPE_SPECIAL_A && owner->readied[SLOT_SPECIAL_TYPE_A_INDEX] != NULL) {
        reason = READY_SLOT_OCCUPIED;
        *blocking_slot = SLOT_SPECIAL_TYPE_A_INDEX;
    }
    if (item->type == ITEM_TYPE_SPECIAL_B && owner->readied[SLOT_SPECIAL_TYPE_B_INDEX] != NULL) {
        reason = READY_SLOT_OCCUPIED;
        *blocking_slot = SLOT_SPECIAL_TYPE_B_INDEX;
    }

    if ((info->ready_class_mask & owner->ready_mask) == 0)
        reason = READY_WRONG_CLASS;

    return reason;
}

/* Toggle whether an item is readied by the active character, enforcing hands, slots and class mask. */
void toggle_item_readied(struct game_state *game, struct item *item)
{
    struct character *owner = game->party.active;
    bool has_ready_effect = item->effects[2] >= ARMOR_ENABLE_BIT;

    if (item->readied != 0) {
        if (item->curse_marker != 0) {
            show_timed_status_message(game_text(TEXT_ITEM_CURSED));
            return;
        }
        item->readied = 0;
        if (has_ready_effect)
            dispatch_equipment_effect(item->effects[2], owner, item, true);
        return;
    }

    uint8_t blocking_slot = 0;
    enum ready_block_reason reason = check_ready_restrictions(owner, item, &blocking_slot);

    switch (reason) {
    case READY_OK:
        item->readied = 1;
        if (has_ready_effect)
            dispatch_equipment_effect(item->effects[2], owner, item, false);
        break;
    case READY_WRONG_CLASS:
        show_timed_status_message(game_text(TEXT_ITEM_CANNOT_USE));
        break;
    case READY_SLOT_OCCUPIED:
        format_item_display_line(owner, owner->readied[blocking_slot], false, false, false, false);
        show_timed_status_message(game_text(TEXT_ITEM_SLOT_OCCUPIED));
        break;
    case READY_TOO_MANY_HANDS:
        /* In combat, automatic turns suppress the hands warning message. */
        if (game->mode == GAME_MODE_COMBAT && owner->automatic_turn != 0)
            break;
        show_timed_status_message(game_text(TEXT_ITEM_TOO_MANY_HANDS));
        break;
    }
}

/* Update a character's movement rate when the given item occupies the armor slot. */
void set_movement_rate_from_armor(const struct item *item, struct character *character)
{
    if (item_type_table[item->type].slot_code != SLOT_MOVEMENT_ITEM)
        return;

    if (item->unit_encumbrance <= ARMOR_WEIGHT_LIGHT_MAX)
        character->movement_rate = character->base_movement_rate;
    else if (item->unit_encumbrance <= ARMOR_WEIGHT_MEDIUM_MAX)
        character->movement_rate = ARMOR_MOVE_MEDIUM;
    else
        character->movement_rate = ARMOR_MOVE_HEAVY;

    if (item->modifier != 0 && character->movement_rate <= ARMOR_MOVE_MEDIUM)
        character->movement_rate = (uint8_t)(character->movement_rate + ARMOR_MAGIC_MOVE_BONUS);
}

/* Apply a readied item's armor and saving-throw contributions to the running rebuild terms. */
void apply_item_armor_and_save_modifiers(bool *suppress_slot_nine,
                                         uint8_t terms[],
                                         const struct item *item,
                                         struct character *character)
{
    uint8_t encoded = item_type_table[item->type].armor_info;
    if ((encoded & ARMOR_ENABLE_BIT) == 0)
        return;

    uint8_t base = (uint8_t)(encoded & ARMOR_BASE_MASK);
    uint8_t slot_code = item_type_table[item->type].slot_code;
    int8_t candidate = (int8_t)(base + item->modifier);

    if (slot_code == ARMOR_SLOT_SHIELD) {
        terms[TERM_SHIELD] = (uint8_t)candidate;
        return;
    }

    if (base != 0) {
        if (candidate > (int8_t)terms[TERM_BEST]) {
            terms[TERM_BEST] = (uint8_t)candidate;
            if (item->modifier > 0 && slot_code == SLOT_MOVEMENT_ITEM)
                *suppress_slot_nine = true;
        }
        return;
    }

    if (slot_code == SLOT_RING_CODE) {
        if (item->modifier > (int8_t)terms[TERM_RING_MAX])
            terms[TERM_RING_MAX] = (uint8_t)item->modifier;
    } else {
        terms[TERM_SUM] = (uint8_t)((int8_t)terms[TERM_SUM] + item->modifier);
    }
    character->saving_throw_modifier = (int8_t)(character->saving_throw_modifier + item->saving_throw_modifier);
}

/* Assign a readied item to its equipment slot pointer(s) on the character. */
static void assign_readied_slot(struct character *character, struct item *item, bool *saw_load_reduction)
{
    uint8_t slot_code = item_type_table[item->type].slot_code;

    if (slot_code <= SINGLE_SLOT_LIMIT) {
        character->readied[slot_code] = item;
    } else if (slot_code == SLOT_RING_CODE) {
        if (!character->readied[SLOT_RING_FIRST])
            character->readied[SLOT_RING_FIRST] = item;
        else if (!character->readied[SLOT_RING_SECOND])
            character->readied[SLOT_RING_SECOND] = item;
    }

    if (item->type == ITEM_TYPE_SPECIAL_A)
        character->readied[SLOT_SPECIAL_TYPE_A_INDEX] = item;
    if (item->type == ITEM_TYPE_SPECIAL_B)
        character->readied[SLOT_SPECIAL_TYPE_B_INDEX] = item;
    if (item->name_parts[0] == LOAD_REDUCTION_CODE)
        *saw_load_reduction = true;

    character->hands_in_use = (uint8_t)(character->hands_in_use + item_type_table[item->type].hands_required);
}

/* Walk the inventory to count nodes, total encumbrance, and populate readied slots. */
static uint16_t index_inventory_and_readied(struct character *character, bool *saw_load_reduction)
{
    memset(character->readied, 0, sizeof(character->readied));
    *saw_load_reduction = false;
    character->inventory_count = 0;
    character->hands_in_use = 0;
    character->encumbrance = 0;
    uint16_t readied_item_weight_subtotal = 0;

    for (struct item *node = character->inventory; node; node = node->next) {
        character->inventory_count++;

        uint16_t weight = node->unit_encumbrance;
        if (node->stack_count != 0)
            weight = (uint16_t)(weight * node->stack_count);
        character->encumbrance = (uint16_t)(character->encumbrance + weight);

        if (node->readied != 0) {
            readied_item_weight_subtotal = (uint16_t)(readied_item_weight_subtotal + weight);
            assign_readied_slot(character, node, saw_load_reduction);
        }
    }

    character->encumbrance = (uint16_t)(character->encumbrance + character->money.copper);
    character->encumbrance = (uint16_t)(character->encumbrance + character->money.silver);
    character->encumbrance = (uint16_t)(character->encumbrance + character->money.electrum);
    character->encumbrance = (uint16_t)(character->encumbrance + character->money.gold);
    character->encumbrance = (uint16_t)(character->encumbrance + character->money.platinum);
    character->encumbrance = (uint16_t)(character->encumbrance + character->money.gems);
    character->encumbrance = (uint16_t)(character->encumbrance + character->money.jewelry);
    return readied_item_weight_subtotal;
}

/* Reduce total encumbrance when a load-reducing item is readied, floored at readied subtotal. */
static void apply_load_reduction_if_present(struct character *character, uint16_t readied_item_weight_subtotal, bool saw_load_reduction)
{
    if (!saw_load_reduction)
        return;

    if (character->encumbrance < LOAD_REDUCTION_AMOUNT)
        character->encumbrance = 0;
    else
        character->encumbrance = (uint16_t)(character->encumbrance - LOAD_REDUCTION_AMOUNT);
    if (character->encumbrance < readied_item_weight_subtotal)
        character->encumbrance = readied_item_weight_subtotal;
}

/* Combine accumulated armor terms into armor_rating and alternate_armor_rating. */
static void finalize_armor_ratings(struct character *character, uint8_t terms[NUM_ARMOR_TERMS])
{
    if ((int8_t)terms[TERM_BEST] < (int8_t)character->armor_rating)
        terms[TERM_BEST] = character->armor_rating;
    character->armor_rating = 0;
    for (int i = 0; i < NUM_ARMOR_TERMS; i++)
        character->armor_rating = (uint8_t)(character->armor_rating + (int8_t)terms[i]);

    character->alternate_armor_rating = (uint8_t)((int8_t)terms[TERM_BEST] + (int8_t)terms[TERM_SUM] + (int8_t)terms[TERM_RING_MAX] - 2);
}

/* Rebuild a character's readied slots, inventory count, encumbrance, armor, attacks and sweep limit. */
void rebuild_equipment_and_derived_fields(struct character *character)
{
    bool saw_load_reduction = false;
    uint16_t subtotal=index_inventory_and_readied(character, &saw_load_reduction);

    character->attacks[0].dice = character->base_attacks[0].dice;
    character->attacks[0].sides = character->base_attacks[0].sides;
    character->attacks[0].modifier = character->base_attacks[0].modifier;
    character->attacks[1].dice = character->base_attacks[1].dice;
    character->attacks[1].sides = character->base_attacks[1].sides;
    character->attacks[1].modifier = character->base_attacks[1].modifier;

    uint8_t terms[NUM_ARMOR_TERMS] = {0};
    bool suppress_slot_nine = false;
    character->saving_throw_modifier = 0;
    character->armor_rating = character->base_armor_rating;
    character->movement_rate = character->base_movement_rate;
    character->attack_rating = character->base_attack_rating;

    terms[TERM_DEX] = map_dexterity_modifier(character, DEX_MOD_ARMOR);
    if (!character->readied[SLOT_WEAPON]) {
        character->attack_rating = (uint8_t)(character->attack_rating + map_strength_modifier(character, STR_MOD_ATTACK));
        character->attacks[0].modifier = (int8_t)(character->attacks[0].modifier + map_strength_modifier(character, STR_MOD_DAMAGE));
    }
    update_attack_and_damage_from_weapon(character);

    for (struct item *node = character->inventory; node; node = node->next) {
        if (node->readied == 0)
            continue;
        set_movement_rate_from_armor(node, character);
        apply_item_armor_and_save_modifiers(&suppress_slot_nine, terms, node, character);
    }

    if (suppress_slot_nine)
        terms[TERM_RING_MAX] = 0;

    apply_load_reduction_if_present(character, subtotal, saw_load_reduction);
    cap_movement_rate_by_encumbrance(character);
    finalize_armor_ratings(character, terms);

    if (character->class_levels[LEVEL_FIGHTER] > 0 && character->race > 0)
        character->sweep_target_limit = (uint8_t)character->class_levels[LEVEL_FIGHTER];
    else
        character->sweep_target_limit = 1;
}

/* Return the base unit encumbrance (and optional stack count) for a rolled item type. */
static void set_rolled_item_weight_and_stack(struct item *item)
{
    static const struct {
        uint8_t type;
        uint16_t weight;
    } weights[] = {
        {1, 75}, {13, 75}, {14, 75}, {35, 75},
        {2, 50}, {20, 50}, {29, 50}, {31, 50}, {32, 50}, {33, 50},
        {39, 50}, {42, 50}, {44, 50}, {46, 50}, {59, 50},
        {3, 125}, {24, 125}, {40, 125},
        {4, 100}, {15, 100}, {23, 100}, {34, 100},
        {43, 100}, {45, 100}, {51, 100},
        {5, 150}, {12, 150}, {17, 150}, {19, 150}, {50, 150},
        {6, 15}, {7, 30}, {8, 10}, {77, 10}, {9, 25},
        {10, 60}, {26, 60}, {36, 60},
        {11, 80}, {16, 80}, {25, 80}, {27, 80}, {41, 80}, {47, 80},
        {18, 175}, {21, 20}, {22, 40}, {30, 40}, {37, 35},
        {38, 250}, {53, 250}, {52, 200}, {54, 400}, {56, 400},
        {55, 300}, {57, 350}, {58, 450}, {47, 1}, {93, 1}  /* Type 47 appears earlier (80); {47, 1} is unreachable in the original. */
    };

    item->saving_throw_modifier = 0;
    item->stack_count = 0;
    for (unsigned i = 0; i < sizeof(weights) / sizeof(weights[0]); i++) {
        if (item->type != weights[i].type)
            continue;
        item->unit_encumbrance = weights[i].weight;
        if (item->type == 9)
            item->stack_count = 5;
        return;
    }
    item->unit_encumbrance = DEFAULT_STACK_WEIGHT;
    item->stack_count = DEFAULT_STACK_COUNT;
}

/* Return the base value multiplier per modifier step for a rolled item type. */
static uint16_t price_multiplier_for_type(uint8_t type)
{
    if (type == 59) return 2500;
    if (type == 73 || type == 28) return 150;
    if (type == 53 || type == 54) return 3000;
    if (type == 55 || type == 56) return 3500;
    if (type == 57) return 4000;
    if (type == 58) return 5000;
    if (type == 77) return 3000;
    return 2000;
}

/* Populate name parts, suppression mask, and modifier overrides for a rolled item type. */
static uint8_t assign_rolled_item_name_parts(struct item *item, uint8_t biased)
{
    uint8_t table_index = 0;

    if (item->type == 21) {
        if (roll_dice(1, 5, &poolrad_random_seed) == 5)
            table_index = 144;
        item->name_parts[2] = 21;
        item->name_parts[1] = biased;
    } else if (item->type == 28) {
        item->name_parts[2] = 28;
        item->name_parts[1] = biased;
    } else if (item->type == 50 || item->type == 51) {
        item->name_parts[2] = item->type;
        item->name_parts[1] = 49;
        item->name_parts[0] = biased;
        item->name_suppression_mask = NAME_SUPPRESS_ARMOR;
    } else if (item->type == 52) {
        item->name_parts[2] = item->type;
        item->name_parts[1] = 50;
        item->name_parts[0] = biased;
        item->name_suppression_mask = NAME_SUPPRESS_ARMOR;
    } else if (item->type >= 53 && item->type <= 58) {
        item->name_parts[2] = item->type;
        item->name_parts[1] = 48;
        item->name_parts[0] = biased;
        item->name_suppression_mask = NAME_SUPPRESS_ARMOR;
    } else if (item->type == 73) {
        item->name_parts[2] = 61;
        item->name_parts[1] = biased;
    } else if (item->type == 77) {
        item->name_parts[2] = 79;
        item->name_parts[1] = 167;
        item->modifier = (int8_t)(item->modifier * 2 + 2);
        if (item->modifier == 4) item->name_parts[0] = 221;
        else if (item->modifier == 6) item->name_parts[0] = 222;
        else if (item->modifier == 8) item->name_parts[0] = 220;
    } else if (item->type == 93) {
        item->name_parts[2] = 66;
        item->name_parts[1] = 224;
        item->name_parts[0] = biased;
    } else {
        item->name_parts[2] = item->type;
        item->name_parts[1] = biased;
    }

    return table_index;
}

/* Initialize a rolled weapon/armor item and return an optional table override index. */
static uint8_t init_rolled_item(struct item *item)
{
    item->modifier = (int8_t)roll_treasure_band();
    uint8_t biased = (uint8_t)(item->modifier + MODIFIER_NAME_BIAS);
    uint8_t table_index = assign_rolled_item_name_parts(item, biased);

    set_rolled_item_weight_and_stack(item);
    item->base_value = (uint16_t)((uint16_t)item->modifier * price_multiplier_for_type(item->type));
    return table_index;
}

/* Initialize a scroll item (type 61 or 62) with 1 to 3 randomly rolled spells. */
static void init_scroll_item(struct item *item)
{
    bool is_type_61 = (item->type == SCROLL_TYPE_A);
    uint8_t count = roll_dice(1, 3, &poolrad_random_seed);

    item->name_parts[2] = is_type_61 ? SCROLL_NAME_A : SCROLL_NAME_B;
    item->name_parts[1] = (uint8_t)(count + SCROLL_COUNT_NAME_BASE);
    item->name_parts[0] = 0;
    item->modifier = 1;
    item->unit_encumbrance = SCROLL_ENCUMBRANCE;
    item->stack_count = 0;
    item->base_value = 0;

    for (uint8_t i = 0; i < count; i++) {
        uint8_t band = roll_dice(1, 3, &poolrad_random_seed);
        uint8_t effect = 0;
        if (is_type_61) {
            if (band == 1) effect = (uint8_t)(roll_dice(1, 13, &poolrad_random_seed) + 8);
            else if (band == 2) effect = (uint8_t)(roll_dice(1, 7, &poolrad_random_seed) + 28);
            else if (band == 3) effect = (uint8_t)(roll_dice(1, 11, &poolrad_random_seed) + 44);
        } else {
            if (band == 1) effect = roll_dice(1, 8, &poolrad_random_seed);
            else if (band == 2) effect = (uint8_t)(roll_dice(1, 7, &poolrad_random_seed) + 21);
            else if (band == 3) effect = (uint8_t)(roll_dice(1, 9, &poolrad_random_seed) + 35);
        }
        item->effects[i] = effect;
        item->base_value = (uint16_t)(item->base_value + (uint16_t)band * SCROLL_BAND_VALUE);
    }
}

/* Pick a fixed-table index for non-rolled special item types. */
static uint8_t choose_item_table_index(uint8_t type)
{
    if (type == 63) return 73;
    if (type == 67) return 145;
    if (type == 79) return 57;
    if (type == 84) return 9;
    if (type == 92) return 97;

    if (type == 69) {
        uint8_t r = roll_dice(1, 10, &poolrad_random_seed);
        if (r == 1) return 41;
        if (r <= 6) return 121;
        return 129;
    }
    if (type == 78) {
        /* Original rolls 1d3+1 (2..4), so case 1 is unreachable and 4 leaves index 0. */
        uint8_t r = (uint8_t)(roll_dice(1, 3, &poolrad_random_seed) + 1);
        if (r == 1) return 49;
        if (r == 2) return 65;
        if (r == 3) return 113;
        return 0;
    }
    if (type == 71) {
        /* Original rolls 1d11; rolling 11 falls through and returns 0. */
        uint8_t r = roll_dice(1, 11, &poolrad_random_seed);
        if (r >= 1 && r <= 5) return 17;
        if (r <= 8) return 1;
        if (r == 9) return 25;
        if (r == 10) return 81;
        return 0;
    }
    if (type == 70) {
        uint8_t r = roll_dice(1, 10, &poolrad_random_seed);
        if (r >= 1 && r <= 7) return 89;
        if (r <= 10) return 137;
    }
    return 0;
}

/* Apply a row from the generated item table to the item record. */
static void apply_generated_item_table(struct item *item, uint8_t table_index)
{
    if (table_index == 0)
        return;

    const uint16_t *row = &generated_item_table[table_index];
    item->name_parts[0] = (uint8_t)row[0];
    item->name_parts[1] = (uint8_t)row[1];
    item->name_parts[2] = (uint8_t)row[2];
    item->modifier = (table_index == SPECIAL_MODIFIER_INDEX) ? 2 : 1;
    item->saving_throw_modifier = (table_index == SPECIAL_MODIFIER_INDEX) ? 2 : 1;
    item->unit_encumbrance = row[3];
    item->stack_count = 0;
    item->base_value = row[4];
    item->effects[0] = (uint8_t)row[5];
    item->effects[1] = (uint8_t)row[6];
    item->effects[2] = (uint8_t)row[7];
}

/* Initialize a fresh item record from its type code, random rolls and the item table. */
void initialize_item_record(struct item *item, uint8_t type)
{
    memset(item, 0, sizeof(*item));
    item->next = NULL;
    item->readied = 0;
    item->name_suppression_mask = NAME_SUPPRESS_DEFAULT;
    item->curse_marker = 0;
    item->type = type;

    uint8_t table_index = 0;
    if ((type >= 1 && type <= 59) || type == 73 || type == 77 || type == 93)
        table_index = init_rolled_item(item);
    else if (type == SCROLL_TYPE_A || type == SCROLL_TYPE_B)
        init_scroll_item(item);
    else
        table_index = choose_item_table_index(type);

    apply_generated_item_table(item, table_index);
}
