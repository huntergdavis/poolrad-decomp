/* OVL_0077_17ED: Split the inventory stack at the far pointer BP+6.
 * Give the new successor half the unsigned byte count, rounded down;
 * the source keeps the rest. For zero or one, display a message instead.
 * No return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)

#define get_mem         call_0AF8_023F
#define move_bytes      call_0AF8_1685
#define str_load        call_0AF8_0B0B
#define display_message call_00BA_1693

enum {
    ARG_SOURCE = 6,
    NEW_NODE_SEG = -2,
    NEW_NODE_OFF = -4,
    NEW_COUNT = -5,
    SOURCE_REMAINDER = -6,
    MESSAGE = -0x17,
    NEXT_OFF = 0x2A,
    NEXT_SEG = 0x2C,
    PR_ITEM_READIED = 0x34, /* Resolved: PR_ITEM_READIED - Split clears the readied mark in the new inventory node. */
    STACK_COUNT = 0x39,
    NODE_BYTES = 63,
    CS_CANNOT_SPLIT = 0x17DC,
};

static bool copy_inventory_node(machine *m, cpu *c)
{
    push_word_arg(m, c, NODE_BYTES);
    if (!get_mem(m, c, 0x1825))
        return false;
    frame_store16(m, c, NEW_NODE_OFF, c->ax);
    frame_store16(m, c, NEW_NODE_SEG, c->dx);

    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_SOURCE));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, NEW_NODE_OFF));
    push_word_arg(m, c, NODE_BYTES);
    return move_bytes(m, c, 0x183E);
}

static void insert_split_stack(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, NEW_COUNT));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, NEW_NODE_OFF), STACK_COUNT);
    c->di = les(m, c, c->ss, frame_address(c, NEW_NODE_OFF));
    wr8(m, c->es, (uint16_t)(c->di + PR_ITEM_READIED), 0);

    /* Refresh the copy's link from the source before replacing that link. */
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, ARG_SOURCE), NEXT_OFF, NEXT_SEG);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, NEW_NODE_OFF), NEXT_OFF);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_SEG), c->dx);

    set_al(c, frame_byte(m, c, SOURCE_REMAINDER));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_SOURCE), STACK_COUNT);
    c->ax = frame_word(m, c, NEW_NODE_OFF);
    c->dx = frame_word(m, c, NEW_NODE_SEG);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, ARG_SOURCE), NEXT_OFF);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_SEG), c->dx);
}

static bool split_inventory_stack(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_SOURCE), STACK_COUNT);
    clear_ah(c);
    c->ax = shr16(c, c->ax, 1);
    frame_store8(m, c, NEW_COUNT, get_al(c));

    uint8_t half = frame_byte(m, c, NEW_COUNT);
    cmp8(c, half, 0);
    if (half == 0)
        return dos16_call_copy_cs_literal_then_call(m, c, frame_address(c, MESSAGE),
                                                    CS_CANNOT_SPLIT, 0x1892, str_load,
                                                    0x1897, display_message);

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, NEW_COUNT));
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_SOURCE), STACK_COUNT);
    clear_ah(c);
    c->ax = sub16(c, c->ax, c->dx);
    frame_store8(m, c, SOURCE_REMAINDER, get_al(c));

    if (!copy_inventory_node(m, c))
        return false;
    insert_split_stack(m, c);
    return true;
}

static void ovl_0077_17ed(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x18);
    if (!split_inventory_stack(m, c))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_split_inventory_stack_into_linked_copy, 0x17EDu, ovl_0077_17ed)
