/* RES_00BA_0BB8: rebuild a character's node slots and derived fields.
 * BP+6 points to the character (far). The first list walk counts nodes,
 * totals their values and indexes selected nodes. The second applies the
 * selected nodes to the character and five local terms. Results in memory. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:4846 - selected nodes' word subtotal, a floor for the reduction */
/* DS:5583 - byte column added to character +100h */

DOS16_CALL_NEAR(10E6)
DOS16_CALL_NEAR(1282)
DOS16_CALL_NEAR(1325)
DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(01FB)
DOS16_CALL_NEAR(0282)
DOS16_CALL_NEAR(03A0)

enum {
    CHARACTER = 6,
    COPY_INDEX = -1,
    TERM_INDEX = -2,
    NODE_SEGMENT = -4,
    NODE = -6,
    SUPPRESS_SLOT_9 = -7,
    SAW_BA = -8,

    /* The five-byte array passed to 0282 starts at BP-0Dh. */
    TERMS = -0xD,
    SUM_TERM = TERMS + 2,
    SLOT_9_MAX = TERMS + 3,
    BEST_TERM = TERMS + 4,
    SLOT_INDEX = -0xE,
    WORD_INDEX = -0x10,
    NODE_VALUE = -0x12,
    SLOT_CODE = -0x13,

    /* List node fields. */
    NEXT_NODE = 0x2A,
    NODE_TABLE_INDEX = 0x2E,
    PR_ITEM_NAME_COMPONENT_ONE = 0x2F, /* Resolved: PR_ITEM_NAME_COMPONENT_ONE - Readied item display-name component code 0BAh latches load reduction. */
    PR_ITEM_READIED = 0x34, /* Resolved: PR_ITEM_READIED - Readied-state byte gates both equipment rebuild walks. */
    PR_ITEM_UNIT_ENCUMBRANCE = 0x37, /* Resolved: PR_ITEM_UNIT_ENCUMBRANCE - Item unit-encumbrance word feeding rebuilt character load and readied subtotal. */
    PR_ITEM_STACK_COUNT = 0x39, /* Resolved: PR_ITEM_STACK_COUNT - Item stack-count byte scales unit encumbrance during rebuild. */

    /* Character fields. */
    PR_CHARACTER_BASE_ATTACK_RATING = 0x2D, /* initial byte for +110h */
    PR_CHARACTER_RACE = 0x2E, /* Resolved: PR_CHARACTER_RACE - Character race-selection code in signed-positive +0x6B assignment gate. */
    PR_CHARACTER_SWEEP_TARGET_LIMIT = 0x6B, /* Resolved: PR_CHARACTER_SWEEP_TARGET_LIMIT - Character sweep-target limit byte derived at end of equipment rebuild. */
    PR_CHARACTER_BASE_MOVEMENT_RATE = 0x72, /* initial byte for +11Ch */
    PR_CHARACTER_RESOURCE_WORDS = 0x88, /* Resolved: PR_CHARACTER_RESOURCE_WORDS - Seven indexed character resource words added to rebuilt total load. */
    PR_CHARACTER_FIGHTER_LEVEL = 0x98, /* Resolved: PR_CHARACTER_FIGHTER_LEVEL - Character's Fighter level byte used to derive the sweep target limit. */
    PR_CHARACTER_BASE_DICE_COUNT_BASE = 0xA2, /* Resolved: PR_CHARACTER_BASE_DICE_COUNT_BASE - Indexed base damage dice count bytes copied into the character's working group. */
    PR_CHARACTER_BASE_DIE_SIDES_BASE = 0xA4, /* Resolved: PR_CHARACTER_BASE_DIE_SIDES_BASE - Indexed base damage die sides bytes copied into the character's working group. */
    PR_CHARACTER_BASE_DAMAGE_ADDEND_BASE = 0xA6, /* Resolved: PR_CHARACTER_BASE_DAMAGE_ADDEND_BASE - Indexed base damage addend bytes copied into the character's working group. */
    PR_CHARACTER_BASE_ARMOR_RATING = 0xA9, /* initial byte for +111h */
    NODE_COUNT = 0xC7,
    LIST_HEAD = 0xC8,
    SLOT_ZERO = 0xCC,
    SLOT_9_FIRST = 0xF0,
    SLOT_9_SECOND = 0xF4,
    INDEX_49_PTR = 0xF8,
    INDEX_1C_PTR = 0xFC,
    PR_CHARACTER_HANDS_IN_USE = 0x100, /* Resolved: PR_CHARACTER_HANDS_IN_USE - Character hands-in-use accumulator reset and rebuilt from readied nodes. */
    PR_CHARACTER_SAVING_THROW_MODIFIER = 0x101, /* byte cleared here and updated by 0282 */
    PR_CHARACTER_ENCUMBRANCE = 0x102, /* Resolved: PR_CHARACTER_ENCUMBRANCE - Character encumbrance accumulator rebuilt from item and resource words. */
    PR_CHARACTER_ATTACK_RATING = 0x110, /* Resolved: PR_CHARACTER_ATTACK_RATING - Adjusted attack-rating byte initialized during rebuild and updated on unarmed branch. */
    PR_CHARACTER_ARMOR_RATING = 0x111, /* Resolved: PR_CHARACTER_ARMOR_RATING - Character armor rating seeded from base then replaced by five-term sum. */
    PR_CHARACTER_ALTERNATE_ARMOR_RATING = 0x112, /* low byte of the last three terms' sum minus two */
    PR_CHARACTER_WORKING_DICE_COUNT_BASE = 0x114, /* Resolved: PR_CHARACTER_WORKING_DICE_COUNT_BASE - Indexed working damage dice-count defaults copied from character base bytes. */
    PR_CHARACTER_WORKING_DIE_SIDES_BASE = 0x116, /* Resolved: PR_CHARACTER_WORKING_DIE_SIDES_BASE - Indexed working damage die-sides defaults copied from character base bytes. */
    PR_CHARACTER_WORKING_DAMAGE_ADDEND_BASE = 0x118, /* Resolved: PR_CHARACTER_WORKING_DAMAGE_ADDEND_BASE - Indexed working signed damage-addend defaults copied from character base bytes. */
    PR_CHARACTER_PRIMARY_DAMAGE_MODIFIER = 0x119, /* Resolved: PR_CHARACTER_PRIMARY_DAMAGE_MODIFIER - Primary damage modifier byte adjusted with 1325 on initial unarmed path. */
    PR_CHARACTER_MOVEMENT_RATE = 0x11C, /* byte initialized from +72h and updated by 01FB */

    SLOT_CODE_TABLE = 0x5582,
};

/* Test the frame byte after the loop body; increment a fresh read unless done. */
static bool advance_index(machine *m, cpu *c, int slot, uint8_t last)
{
    uint8_t index = frame_byte(m, c, slot);
    cmp8(c, index, last);
    if (index == last)
        return false;
    frame_store8(m, c, slot, inc8(c, frame_byte(m, c, slot)));
    return true;
}

static void address_character_slot(machine *m, cpu *c, int index_slot)
{
    set_al(c, frame_byte(m, c, index_slot));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    c->di = add16(c, c->di, c->ax);
}

static void clear_slots(machine *m, cpu *c)
{
    frame_store8(m, c, SLOT_INDEX, 0);
    do {
        address_character_slot(m, c, SLOT_INDEX);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + SLOT_ZERO), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + SLOT_ZERO + 2), c->ax);
    } while (advance_index(m, c, SLOT_INDEX, 12));
}

static void load_node(machine *m, cpu *c, int owner_ptr, uint16_t link)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, owner_ptr), link, link + 2);
    frame_store16(m, c, NODE, c->ax);
    frame_store16(m, c, NODE_SEGMENT, c->dx);
}

static bool node_present(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, NODE);
    c->ax = or16(c, c->ax, frame_word(m, c, NODE_SEGMENT));
    return c->ax != 0;
}

static bool node_byte_equals(machine *m, cpu *c, uint16_t field, uint8_t expected)
{
    c->di = les(m, c, c->ss, frame_address(c, NODE));
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + field));
    cmp8(c, value, expected);
    return value == expected;
}

static void count_and_total_node(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    uint16_t count_at = (uint16_t)(c->di + NODE_COUNT);
    wr8(m, c->es, count_at, inc8(c, rd8(m, c->es, count_at)));

    /* A zero multiplier leaves the node word unchanged. Keep only the low product word. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, NODE), PR_ITEM_UNIT_ENCUMBRANCE);
    frame_store16(m, c, NODE_VALUE, c->ax);
    if (!node_byte_equals(m, c, PR_ITEM_STACK_COUNT, 0)) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE), PR_ITEM_STACK_COUNT);
        clear_ah(c);
        mul16(c, frame_word(m, c, NODE_VALUE));
        frame_store16(m, c, NODE_VALUE, c->ax);
    }

    c->ax = frame_word(m, c, NODE_VALUE);
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    uint16_t total_at = (uint16_t)(c->di + PR_CHARACTER_ENCUMBRANCE);
    wr16(m, c->es, total_at, add16(c, rd16(m, c->es, total_at), c->ax));
}

/* The node's unsigned index selects a 16-byte row in DS. */
static void index_node_table(machine *m, cpu *c, int node_slot)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, node_slot), NODE_TABLE_INDEX);
    clear_ah(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
}

static bool slot_present(machine *m, cpu *c, uint16_t slot)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, CHARACTER), slot);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + slot + 2)));
    return c->ax != 0;
}

static void store_node_pointer(machine *m, cpu *c, uint16_t slot)
{
    c->ax = frame_word(m, c, NODE);
    c->dx = frame_word(m, c, NODE_SEGMENT);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, CHARACTER), slot);
    wr16(m, c->es, (uint16_t)(c->di + slot + 2), c->dx);
}

static void assign_node_slot(machine *m, cpu *c)
{
    index_node_table(m, c, NODE);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + SLOT_CODE_TABLE)));
    frame_store8(m, c, SLOT_CODE, get_al(c));

    /* Codes 0 through 8 replace the pointer at the corresponding index. */
    set_al(c, frame_byte(m, c, SLOT_CODE));
    cmp8(c, get_al(c), 0); /* An unsigned byte cannot be below zero. */
    cmp8(c, get_al(c), 8);
    if (get_al(c) <= 8) {
        c->cx = frame_word(m, c, NODE);
        c->bx = frame_word(m, c, NODE_SEGMENT);
        address_character_slot(m, c, SLOT_CODE);
        wr16(m, c->es, (uint16_t)(c->di + SLOT_ZERO), c->cx);
        wr16(m, c->es, (uint16_t)(c->di + SLOT_ZERO + 2), c->bx);
        return;
    }

    /* Code 9 fills the first vacant pointer of a pair. */
    cmp8(c, get_al(c), 9);
    if (get_al(c) != 9)
        return;
    if (!slot_present(m, c, SLOT_9_FIRST))
        store_node_pointer(m, c, SLOT_9_FIRST);
    else if (!slot_present(m, c, SLOT_9_SECOND))
        store_node_pointer(m, c, SLOT_9_SECOND);
}

static void index_selected_node(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, NODE_VALUE);
    wr16(m, c->ds, PR_READIED_ITEM_WEIGHT, add16(c, rd16(m, c->ds, PR_READIED_ITEM_WEIGHT), c->ax));
    assign_node_slot(m, c);

    /* These extra pointers are independent of the slot code. */
    if (node_byte_equals(m, c, NODE_TABLE_INDEX, 0x49))
        store_node_pointer(m, c, INDEX_49_PTR);
    if (node_byte_equals(m, c, NODE_TABLE_INDEX, 0x1C))
        store_node_pointer(m, c, INDEX_1C_PTR);
    if (node_byte_equals(m, c, PR_ITEM_NAME_COMPONENT_ONE, 0xBA))
        frame_store8(m, c, SAW_BA, 1);

    index_node_table(m, c, NODE);
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + PR_ITEM_HANDS_REQUIRED)));
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_HANDS_IN_USE);
    clear_ah(c);
    c->ax = add16(c, c->ax, c->dx);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_HANDS_IN_USE);
}

static void store_character_byte(machine *m, cpu *c, uint16_t field, uint8_t value)
{
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    wr8(m, c->es, (uint16_t)(c->di + field), value);
}

static void build_node_index(machine *m, cpu *c)
{
    clear_slots(m, c);
    frame_store8(m, c, SAW_BA, 0);
    store_character_byte(m, c, NODE_COUNT, 0);
    load_node(m, c, CHARACTER, LIST_HEAD);
    store_character_byte(m, c, PR_CHARACTER_HANDS_IN_USE, 0);
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_ENCUMBRANCE), c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, PR_READIED_ITEM_WEIGHT, c->ax);

    while (node_present(m, c)) {
        count_and_total_node(m, c);
        if (!node_byte_equals(m, c, PR_ITEM_READIED, 0))
            index_selected_node(m, c);
        load_node(m, c, NODE, NEXT_NODE);
    }
}

static void add_character_words(machine *m, cpu *c)
{
    frame_store8(m, c, WORD_INDEX, 0);
    do {
        set_al(c, frame_byte(m, c, WORD_INDEX));
        cbw(c);
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
        c->di = add16(c, c->di, c->ax);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_RESOURCE_WORDS));
        c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
        c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_ENCUMBRANCE)));
        dos16_les_di_write_ax(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ENCUMBRANCE);
    } while (advance_index(m, c, WORD_INDEX, 6));
}

static void address_copy_byte(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, COPY_INDEX));
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    c->di = add16(c, c->di, c->ax);
}

static void copy_indexed_byte(machine *m, cpu *c, uint16_t source, uint16_t destination)
{
    address_copy_byte(m, c);
    set_dl(c, rd8(m, c->es, (uint16_t)(c->di + source)));
    address_copy_byte(m, c);
    wr8(m, c->es, (uint16_t)(c->di + destination), get_dl(c));
}

static void copy_character_byte(machine *m, cpu *c, uint16_t source, uint16_t destination)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), source);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), destination);
}

static uint16_t term_address(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, TERM_INDEX));
    cbw(c);
    c->di = c->ax;
    return (uint16_t)(c->bp + c->di + TERMS);
}

static void initialize_terms_and_fields(machine *m, cpu *c)
{
    frame_store8(m, c, COPY_INDEX, 1);
    do {
        copy_indexed_byte(m, c, PR_CHARACTER_BASE_DICE_COUNT_BASE, PR_CHARACTER_WORKING_DICE_COUNT_BASE);
        copy_indexed_byte(m, c, PR_CHARACTER_BASE_DIE_SIDES_BASE, PR_CHARACTER_WORKING_DIE_SIDES_BASE);
        copy_indexed_byte(m, c, PR_CHARACTER_BASE_DAMAGE_ADDEND_BASE, PR_CHARACTER_WORKING_DAMAGE_ADDEND_BASE);
    } while (advance_index(m, c, COPY_INDEX, 2));

    frame_store8(m, c, TERM_INDEX, 0);
    do {
        wr8(m, c->ss, term_address(m, c), 0);
    } while (advance_index(m, c, TERM_INDEX, 4));
    frame_store8(m, c, SUPPRESS_SLOT_9, 0);
    store_character_byte(m, c, PR_CHARACTER_SAVING_THROW_MODIFIER, 0);
    copy_character_byte(m, c, PR_CHARACTER_BASE_ARMOR_RATING, PR_CHARACTER_ARMOR_RATING);
    copy_character_byte(m, c, PR_CHARACTER_BASE_MOVEMENT_RATE, PR_CHARACTER_MOVEMENT_RATE);
    copy_character_byte(m, c, PR_CHARACTER_BASE_ATTACK_RATING, PR_CHARACTER_ATTACK_RATING);
}

/* Add signed AL to the zero-extended character byte. */
static void add_al_to_110(machine *m, cpu *c)
{
    cbw(c);
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ATTACK_RATING);
    clear_ah(c);
    c->ax = add16(c, c->ax, c->dx);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ATTACK_RATING);
}

/* Here both bytes are sign-extended before the addition. */
static void add_al_to_119(machine *m, cpu *c)
{
    cbw(c);
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_PRIMARY_DAMAGE_MODIFIER);
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_PRIMARY_DAMAGE_MODIFIER);
}

static bool apply_pair_adjustments(machine *m, cpu *c, uint16_t ret_1282, uint16_t ret_1325)
{
    push_frame_far_pointer(m, c, CHARACTER);
    /* Resolved: map_strength_to_attack_adjustment - takes the far character pointer; AL adjusts +110h */
    if (!call_near_1282(m, c, ret_1282))
        return false;
    add_al_to_110(m, c);

    /* 1325 maps the result of 11EA when the character's +AAh byte allows it. */
    push_frame_far_pointer(m, c, CHARACTER);
    if (!call_near_1325(m, c, ret_1325))
        return false;
    add_al_to_119(m, c);
    return true;
}

static bool apply_slot_zero_or_defaults(machine *m, cpu *c)
{
    push_frame_far_pointer(m, c, CHARACTER);
    /* Resolved: map_dexterity_to_first_armor_term - takes the far character pointer; AL supplies the first term */
    if (!call_near_10E6(m, c, 0x0E7A))
        return false;
    frame_store8(m, c, TERMS, get_al(c));

    if (!slot_present(m, c, SLOT_ZERO) && !apply_pair_adjustments(m, c, 0x0E96, 0x0EB7))
        return false;

    /* 0000 checks slot zero again and applies its table row when present. */
    push_frame_far_pointer(m, c, CHARACTER);
    return call_near_0000(m, c, 0x0ED7);
}

static void push_character_and_node(machine *m, cpu *c)
{
    push_frame_far_pointer(m, c, CHARACTER);
    push_far_pointer_at_ss(m, c, frame_address(c, NODE));
}

static bool apply_selected_nodes(machine *m, cpu *c)
{
    load_node(m, c, CHARACTER, LIST_HEAD);
    while (node_present(m, c)) {
        if (!node_byte_equals(m, c, PR_ITEM_READIED, 0)) {
            /* 01FB updates +11Ch; 0282 receives the term array and the suppression flag. */
            push_character_and_node(m, c);
            if (!call_near_01FB(m, c, 0x0F0C))
                return false;
            push_character_and_node(m, c);
            dos16_push_ss_di_offset(m, c, frame_address(c, TERMS));
            dos16_push_ss_di_offset(m, c, frame_address(c, SUPPRESS_SLOT_9));
            if (!call_near_0282(m, c, 0x0F26))
                return false;
        }
        load_node(m, c, NODE, NEXT_NODE);
    }

    uint8_t suppress = frame_byte(m, c, SUPPRESS_SLOT_9);
    cmp8(c, suppress, 0);
    if (suppress != 0)
        frame_store8(m, c, SLOT_9_MAX, 0);
    return true;
}

static void reduce_total_if_ba_seen(machine *m, cpu *c)
{
    uint8_t saw_ba = frame_byte(m, c, SAW_BA);
    cmp8(c, saw_ba, 0);
    if (saw_ba == 0)
        return;

    /* Subtract 5000 without unsigned underflow, then enforce the selected subtotal. */
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    uint16_t total = rd16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_ENCUMBRANCE));
    cmp16(c, total, 5000);
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    uint16_t total_at = (uint16_t)(c->di + PR_CHARACTER_ENCUMBRANCE);
    if (total < 5000) {
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, total_at, c->ax);
    } else {
        wr16(m, c->es, total_at, sub16(c, rd16(m, c->es, total_at), 5000));
    }

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ENCUMBRANCE);
    uint16_t subtotal = rd16(m, c->ds, PR_READIED_ITEM_WEIGHT);
    cmp16(c, c->ax, subtotal);
    if (c->ax < subtotal) {
        c->ax = rd16(m, c->ds, PR_READIED_ITEM_WEIGHT);
        dos16_les_di_write_ax(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ENCUMBRANCE);
    }
}

static void sum_terms(machine *m, cpu *c)
{
    /* Compare the sign-extended best term with the zero-extended character byte. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ARMOR_RATING);
    clear_ah(c);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, BEST_TERM));
    cbw(c);
    cmp16(c, c->ax, c->dx);
    if ((int16_t)c->ax < (int16_t)c->dx) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ARMOR_RATING);
        frame_store8(m, c, BEST_TERM, get_al(c));
    }

    store_character_byte(m, c, PR_CHARACTER_ARMOR_RATING, 0);
    frame_store8(m, c, TERM_INDEX, 0);
    do {
        set_al(c, rd8(m, c->ss, term_address(m, c)));
        cbw(c);
        c->dx = c->ax;
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ARMOR_RATING);
        clear_ah(c);
        c->ax = add16(c, c->ax, c->dx);
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ARMOR_RATING);
    } while (advance_index(m, c, TERM_INDEX, 4));
}

static void sum_last_three_minus_two(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, SLOT_9_MAX));
    cbw(c);
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, SUM_TERM));
    cbw(c);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, BEST_TERM));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->ax = dec16(c, c->ax);
    c->ax = dec16(c, c->ax);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ALTERNATE_ARMOR_RATING);
}

static bool character_byte_positive(machine *m, cpu *c, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + field));
    cmp8(c, value, 0);
    return (int8_t)value > 0;
}

static void res_00ba_0bb8(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x14);
    build_node_index(m, c);
    add_character_words(m, c);
    initialize_terms_and_fields(m, c);
    if (!apply_slot_zero_or_defaults(m, c))
        return;
    if (!apply_selected_nodes(m, c))
        return;
    reduce_total_if_ba_seen(m, c);

    push_frame_far_pointer(m, c, CHARACTER);
    /* Resolved: cap_movement_rate_by_adjusted_encumbrance - takes the far character pointer; no register result consumed */
    if (!call_near_03A0(m, c, 0x0F8E))
        return;
    sum_terms(m, c);
    sum_last_three_minus_two(m, c);

    if (character_byte_positive(m, c, PR_CHARACTER_FIGHTER_LEVEL) && character_byte_positive(m, c, PR_CHARACTER_RACE))
        copy_character_byte(m, c, PR_CHARACTER_FIGHTER_LEVEL, PR_CHARACTER_SWEEP_TARGET_LIMIT);
    else
        store_character_byte(m, c, PR_CHARACTER_SWEEP_TARGET_LIMIT, 1);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_rebuild_equipment_slots_and_derived_character_fields, 0x0BB8u, res_00ba_0bb8)
