/* OVL_0077_189D: Join matching stacks in the live member's inventory.
 * BP+6 points far to the initial target. Remove fully absorbed nodes;
 * on overflow fill the target to 255 and continue with the remainder
 * as the new target. Stop at a null link. No return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 1509)

#define remove_inventory_node call_00BA_1509

enum {
    ARG_TARGET = 6,
    CURRENT_OFF = -4,
    CURRENT_SEG = -2,
    SAVED_NEXT = -8,
    TARGET_OFF = -0xC,
    TARGET_SEG = -0xA,
    TARGET_COUNT = -0xD,
    MEMBER_INVENTORY_OFF = 0xC8,
    MEMBER_INVENTORY_SEG = 0xCA,
    NEXT_OFF = 0x2A,
    NEXT_SEG = 0x2C,
    PR_ITEM_TYPE = 0x2E, /* Resolved: PR_ITEM_TYPE - Item type/table code in stack compatibility comparison. */
    PR_ITEM_NAME_COMPONENT_ONE = 0x2F, /* Resolved: PR_ITEM_NAME_COMPONENT_ONE - Item display-name component code compared for stack compatibility. */
    PR_ITEM_NAME_COMPONENT_TWO = 0x30, /* Resolved: PR_ITEM_NAME_COMPONENT_TWO - Item display-name component compared between current and destination stack. */
    PR_ITEM_NAME_COMPONENT_THREE = 0x31, /* Resolved: PR_ITEM_NAME_COMPONENT_THREE - Item-name component compared across join candidate and live destination stack. */
    PR_ITEM_MODIFIER = 0x32, /* Resolved: PR_ITEM_MODIFIER - Item modifier equality in stack compatibility comparison. */
    PR_ITEM_SAVING_THROW_MODIFIER = 0x33, /* Resolved: PR_ITEM_SAVING_THROW_MODIFIER - Item saving-throw modifier byte compared for stack compatibility. */
    PR_ITEM_CURSE_MARKER = 0x36, /* Resolved: PR_ITEM_CURSE_MARKER - Item curse-marker byte compared between join candidate and saved target. */
    PR_ITEM_UNIT_ENCUMBRANCE = 0x37, /* Resolved: PR_ITEM_UNIT_ENCUMBRANCE - Unit-encumbrance word equality between two candidate inventory stacks. */
    STACK_COUNT = 0x39,
    PR_ITEM_FIRST_EFFECT_BYTE = 0x3C, /* Resolved: PR_ITEM_FIRST_EFFECT_BYTE - First item effect byte self-compared and tested below two for Join eligibility. */
    PR_ITEM_EFFECT_BYTE = 0x3D, /* Resolved: PR_ITEM_EFFECT_BYTE - Current inventory node's item-effect byte reread on both sides of Join comparison. */
    PR_ITEM_READY_EFFECT_SELECTOR = 0x3E, /* Resolved: PR_ITEM_READY_EFFECT_SELECTOR - Item effect selector reread on both sides of Join's final equality. */
    STACK_LIMIT = 255,
};

static void save_node_pointer(machine *m, cpu *c, int slot)
{
    frame_store16(m, c, slot, c->ax);
    frame_store16(m, c, slot + 2, c->dx);
}

static void copy_node_pointer(machine *m, cpu *c, int from, int to)
{
    c->ax = frame_word(m, c, from);
    c->dx = frame_word(m, c, from + 2);
    save_node_pointer(m, c, to);
}

static bool current_is_target(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, CURRENT_OFF);
    c->dx = frame_word(m, c, CURRENT_SEG);
    uint16_t segment = frame_word(m, c, TARGET_SEG);
    cmp16(c, c->dx, segment);
    if (c->dx != segment)
        return false;

    uint16_t offset = frame_word(m, c, TARGET_OFF);
    cmp16(c, c->ax, offset);
    return c->ax == offset;
}

static uint8_t read_node_byte(machine *m, cpu *c, int node_slot, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, node_slot));
    return rd8(m, c->es, (uint16_t)(c->di + field));
}

static bool current_byte_matches(machine *m, cpu *c, int other_slot, uint16_t field)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CURRENT_OFF), field);
    uint8_t other = read_node_byte(m, c, other_slot, field);
    cmp8(c, get_al(c), other);
    return get_al(c) == other;
}

static bool matches_target_fields(machine *m, cpu *c)
{
    if (!current_byte_matches(m, c, TARGET_OFF, PR_ITEM_NAME_COMPONENT_ONE) ||
        !current_byte_matches(m, c, TARGET_OFF, PR_ITEM_NAME_COMPONENT_TWO) ||
        !current_byte_matches(m, c, TARGET_OFF, PR_ITEM_NAME_COMPONENT_THREE) ||
        !current_byte_matches(m, c, TARGET_OFF, PR_ITEM_TYPE) ||
        !current_byte_matches(m, c, TARGET_OFF, PR_ITEM_MODIFIER) ||
        !current_byte_matches(m, c, TARGET_OFF, PR_ITEM_SAVING_THROW_MODIFIER) ||
        !current_byte_matches(m, c, TARGET_OFF, PR_ITEM_CURSE_MARKER))
        return false;

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, CURRENT_OFF), PR_ITEM_UNIT_ENCUMBRANCE);
    c->di = les(m, c, c->ss, frame_address(c, TARGET_OFF));
    uint16_t target_word = rd16(m, c->es, (uint16_t)(c->di + PR_ITEM_UNIT_ENCUMBRANCE));
    cmp16(c, c->ax, target_word);
    return c->ax == target_word;
}

static bool can_join_current(machine *m, cpu *c)
{
    if (current_is_target(m, c))
        return false;
    uint8_t count = read_node_byte(m, c, CURRENT_OFF, STACK_COUNT);
    cmp8(c, count, 0);
    if (count == 0 || !matches_target_fields(m, c))
        return false;

    /* Unlike the earlier comparisons, both operands here use the current node. */
    if (!current_byte_matches(m, c, CURRENT_OFF, PR_ITEM_FIRST_EFFECT_BYTE))
        return false;
    uint8_t value = read_node_byte(m, c, CURRENT_OFF, PR_ITEM_FIRST_EFFECT_BYTE);
    cmp8(c, value, 2);
    return value < 2 &&
           current_byte_matches(m, c, CURRENT_OFF, PR_ITEM_EFFECT_BYTE) &&
           current_byte_matches(m, c, CURRENT_OFF, PR_ITEM_READY_EFFECT_SELECTOR);
}

static void fill_target_and_keep_remainder(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, TARGET_OFF));
    wr8(m, c->es, (uint16_t)(c->di + STACK_COUNT), STACK_LIMIT);

    /* Subtract only the space that was available in the target. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TARGET_COUNT));
    c->dx = c->ax;
    c->ax = STACK_LIMIT;
    c->ax = sub16(c, c->ax, c->dx);
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CURRENT_OFF), STACK_COUNT);
    clear_ah(c);
    c->ax = sub16(c, c->ax, c->dx);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, CURRENT_OFF), STACK_COUNT);

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CURRENT_OFF), STACK_COUNT);
    frame_store8(m, c, TARGET_COUNT, get_al(c));
    copy_node_pointer(m, c, CURRENT_OFF, TARGET_OFF);
}

static bool join_current(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CURRENT_OFF), STACK_COUNT);
    clear_ah(c);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TARGET_COUNT));
    c->ax = add16(c, c->ax, c->dx);
    cmp16(c, c->ax, STACK_LIMIT);
    if ((int16_t)c->ax > STACK_LIMIT) {
        fill_target_and_keep_remainder(m, c);
        return true;
    }

    /* Accumulate in the frame until the target fills or the list ends. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, CURRENT_OFF), STACK_COUNT);
    frame_store8(m, c, TARGET_COUNT, add8(c, frame_byte(m, c, TARGET_COUNT), get_al(c)));
    push_live_member(m, c);
    push_far_pointer_at_ss(m, c, frame_address(c, CURRENT_OFF));
    return remove_inventory_node(m, c, 0x1A18);
}

static void ovl_0077_189d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xE);
    copy_node_pointer(m, c, ARG_TARGET, TARGET_OFF);
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, TARGET_OFF), STACK_COUNT);
    frame_store8(m, c, TARGET_COUNT, get_al(c));

    dos16_les_di_read_ax_dx(m, c, c->ds, PR_LIVE_MEMBER_PTR,
                            MEMBER_INVENTORY_OFF, MEMBER_INVENTORY_SEG);
    save_node_pointer(m, c, CURRENT_OFF);
    for (;;) {
        c->ax = frame_word(m, c, CURRENT_OFF);
        c->ax = or16(c, c->ax, frame_word(m, c, CURRENT_SEG));
        if (c->ax == 0)
            break;

        /* Save the successor before a successful join can free this node. */
        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, CURRENT_OFF), NEXT_OFF, NEXT_SEG);
        save_node_pointer(m, c, SAVED_NEXT);
        if (can_join_current(m, c) && !join_current(m, c))
            return;
        copy_node_pointer(m, c, SAVED_NEXT, CURRENT_OFF);
    }

    set_al(c, frame_byte(m, c, TARGET_COUNT));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, TARGET_OFF), STACK_COUNT);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_join_matching_inventory_stacks_up_to_255, 0x189Du, ovl_0077_189d)
