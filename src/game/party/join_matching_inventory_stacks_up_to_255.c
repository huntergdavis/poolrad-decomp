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
    FIELD_2E = 0x2E, /* UNKNOWN: FIELD_2E - fourth byte compared with the target. */
    FIELD_2F = 0x2F, /* UNKNOWN: FIELD_2F - first byte compared with the target. */
    FIELD_30 = 0x30, /* UNKNOWN: FIELD_30 - second byte compared with the target. */
    FIELD_31 = 0x31, /* UNKNOWN: FIELD_31 - third byte compared with the target. */
    FIELD_32 = 0x32, /* UNKNOWN: FIELD_32 - fifth byte compared with the target. */
    FIELD_33 = 0x33, /* UNKNOWN: FIELD_33 - sixth byte compared with the target. */
    FIELD_36 = 0x36, /* UNKNOWN: FIELD_36 - last byte compared with the target. */
    FIELD_37 = 0x37, /* UNKNOWN: FIELD_37 - word required to match the target. */
    STACK_COUNT = 0x39,
    FIELD_3C = 0x3C, /* UNKNOWN: FIELD_3C - self-compared byte, then must be below 2. */
    FIELD_3D = 0x3D, /* UNKNOWN: FIELD_3D - byte checked against a second read of itself. */
    FIELD_3E = 0x3E, /* UNKNOWN: FIELD_3E - final byte checked against a second read of itself. */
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
    if (!current_byte_matches(m, c, TARGET_OFF, FIELD_2F) ||
        !current_byte_matches(m, c, TARGET_OFF, FIELD_30) ||
        !current_byte_matches(m, c, TARGET_OFF, FIELD_31) ||
        !current_byte_matches(m, c, TARGET_OFF, FIELD_2E) ||
        !current_byte_matches(m, c, TARGET_OFF, FIELD_32) ||
        !current_byte_matches(m, c, TARGET_OFF, FIELD_33) ||
        !current_byte_matches(m, c, TARGET_OFF, FIELD_36))
        return false;

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, CURRENT_OFF), FIELD_37);
    c->di = les(m, c, c->ss, frame_address(c, TARGET_OFF));
    uint16_t target_word = rd16(m, c->es, (uint16_t)(c->di + FIELD_37));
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
    if (!current_byte_matches(m, c, CURRENT_OFF, FIELD_3C))
        return false;
    uint8_t value = read_node_byte(m, c, CURRENT_OFF, FIELD_3C);
    cmp8(c, value, 2);
    return value < 2 &&
           current_byte_matches(m, c, CURRENT_OFF, FIELD_3D) &&
           current_byte_matches(m, c, CURRENT_OFF, FIELD_3E);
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
