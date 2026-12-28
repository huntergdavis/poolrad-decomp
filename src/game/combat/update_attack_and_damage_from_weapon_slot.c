/* RES_00BA_0000: update a character from its slot-zero node and the
 * node's 16-byte table row. BP+6 is a far character pointer. With a non-nil
 * slot, writes bytes +110h, +119h, +115h and +117h in place. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:5590 - flag byte selecting calls and additional nodes */

DOS16_CALL_NEAR(1168)
DOS16_CALL_NEAR(1282)
DOS16_CALL_NEAR(1325)

enum {
    CHARACTER = 6,
    NODE_SEGMENT = -2,
    NODE = -4,
    SAVED_TABLE_INDEX = -5,
    ADJUSTMENT = -6,

    PR_CHARACTER_BASE_ATTACK_RATING = 0x2D,   /* character byte copied to +110h */
    PR_CHARACTER_RACE = 0x2E,   /* Resolved: PR_CHARACTER_RACE - Character race-selection code checked for 2 before an extra increment. */
    NODE_TABLE_INDEX = 0x2E,
    PR_ITEM_MODIFIER = 0x32,   /* Resolved: PR_ITEM_MODIFIER - Signed item modifier contributions to attack/damage adjustments. */
    SLOT_ZERO = 0xCC,
    INDEX_49_PTR = 0xF8,
    INDEX_1C_PTR = 0xFC,
    PR_CHARACTER_ATTACK_RATING = 0x110, /* Resolved: PR_CHARACTER_ATTACK_RATING - Adjusted attack-rating byte seeded and modified on the nonnil weapon-slot path. */
    PR_CHARACTER_WORKING_DICE_COUNT_INDEX_ONE = 0x115, /* Resolved: PR_CHARACTER_WORKING_DICE_COUNT_INDEX_ONE - Character's index-one working damage dice count from readied weapon type row. */
    PR_CHARACTER_DAMAGE_DIE_SIDES = 0x117, /* copy of the table byte at 558Ch plus row offset */
    PR_CHARACTER_PRIMARY_DAMAGE_MODIFIER = 0x119, /* Resolved: PR_CHARACTER_PRIMARY_DAMAGE_MODIFIER - Primary damage modifier byte seeded and adjusted on nonnil weapon-slot path. */

    DS_558B = 0x558B, /* UNKNOWN: DS_558B - byte column copied to +115h */
    PR_WEAPON_DAMAGE_DIE_SIDES = 0x558C, /* Resolved: PR_WEAPON_DAMAGE_DIE_SIDES - byte column copied to +117h */
    DS_558D = 0x558D, /* UNKNOWN: DS_558D - starting byte for +119h */
};

static uint8_t table_byte(machine *m, cpu *c, uint16_t column)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SAVED_TABLE_INDEX));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return rd8(m, c->ds, (uint16_t)(c->di + column));
}

static bool table_flag(machine *m, cpu *c, uint8_t mask)
{
    set_al(c, table_byte(m, c, PR_ITEM_TYPE_FLAGS));
    set_al(c, and8(c, get_al(c), mask));
    return test_al(m, c) != 0;
}

static void copy_table_byte(machine *m, cpu *c, uint16_t column, uint16_t field)
{
    set_al(c, table_byte(m, c, column));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), field);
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

static bool initialize_adjusted_bytes(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_BASE_ATTACK_RATING);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CHARACTER), PR_CHARACTER_ATTACK_RATING);
    if (table_flag(m, c, 2)) {
        push_frame_far_pointer(m, c, CHARACTER);
        /* Resolved: map_dexterity_to_combat_adjustment - takes the far character pointer; AL adjusts +110h */
        if (!call_near_1168(m, c, 0x005C))
            return false;
        add_al_to_110(m, c);
    }

    copy_table_byte(m, c, DS_558D, PR_CHARACTER_PRIMARY_DAMAGE_MODIFIER);
    if (table_flag(m, c, 4))
        return apply_pair_adjustments(m, c, 0x00A9, 0x00CA);
    return true;
}

static bool slot_present(machine *m, cpu *c, uint16_t slot)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, CHARACTER), slot);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + slot + 2)));
    return c->ax != 0;
}

static void add_node_adjustment(machine *m, cpu *c, uint16_t slot)
{
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    dos16_les_di_read_al(m, c, c->es, (uint16_t)(c->di + slot), PR_ITEM_MODIFIER);
    cbw(c);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, ADJUSTMENT));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    frame_store8(m, c, ADJUSTMENT, get_al(c));
}

static void sum_node_adjustments(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE), PR_ITEM_MODIFIER);
    frame_store8(m, c, ADJUSTMENT, get_al(c));

    /* The high-bit test compares the memory byte directly, without loading AL. */
    uint8_t table_bits = table_byte(m, c, PR_ITEM_TYPE_FLAGS);
    cmp8(c, table_bits, 0x7F);
    if (table_bits > 0x7F && slot_present(m, c, INDEX_1C_PTR))
        add_node_adjustment(m, c, INDEX_1C_PTR);
    if (table_flag(m, c, 1) && slot_present(m, c, INDEX_49_PTR))
        add_node_adjustment(m, c, INDEX_49_PTR);
}

static uint8_t compare_node_index(machine *m, cpu *c, uint8_t bound)
{
    c->di = les(m, c, c->ss, frame_address(c, NODE));
    uint8_t index = rd8(m, c->es, (uint16_t)(c->di + NODE_TABLE_INDEX));
    cmp8(c, index, bound);
    return index;
}

static bool needs_extra_increment(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER));
    uint8_t selector = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_RACE));
    cmp8(c, selector, 2);
    if (selector != 2)
        return false;

    /* Each comparison reloads the node and its unsigned index. */
    return (compare_node_index(m, c, 0x28) > 0x28 &&
            compare_node_index(m, c, 0x2D) < 0x2D) ||
           compare_node_index(m, c, 0x25) == 0x25 ||
           compare_node_index(m, c, 0x24) == 0x24;
}

static bool update_from_slot_zero(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, CHARACTER), SLOT_ZERO, SLOT_ZERO + 2);
    frame_store16(m, c, NODE, c->ax);
    frame_store16(m, c, NODE_SEGMENT, c->dx);
    c->ax = frame_word(m, c, NODE);
    c->ax = or16(c, c->ax, frame_word(m, c, NODE_SEGMENT));
    if (c->ax == 0)
        return true;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, NODE), NODE_TABLE_INDEX);
    frame_store8(m, c, SAVED_TABLE_INDEX, get_al(c));
    if (!initialize_adjusted_bytes(m, c))
        return false;

    sum_node_adjustments(m, c);
    set_al(c, frame_byte(m, c, ADJUSTMENT));
    add_al_to_119(m, c);

    /* Only +110h receives the extra increment. */
    if (needs_extra_increment(m, c))
        frame_store8(m, c, ADJUSTMENT, inc8(c, frame_byte(m, c, ADJUSTMENT)));
    set_al(c, frame_byte(m, c, ADJUSTMENT));
    add_al_to_110(m, c);

    copy_table_byte(m, c, DS_558B, PR_CHARACTER_WORKING_DICE_COUNT_INDEX_ONE);
    copy_table_byte(m, c, PR_WEAPON_DAMAGE_DIE_SIDES, PR_CHARACTER_DAMAGE_DIE_SIDES);
    return true;
}

static void res_00ba_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (!update_from_slot_zero(m, c))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_update_attack_and_damage_from_weapon_slot, 0x0000u, res_00ba_0000)
