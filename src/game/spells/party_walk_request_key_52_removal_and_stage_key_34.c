/* OVL_0038_1BA8: walk the chain from DS:5D96, calling effect removal for
 * each node. For nonzero +10Dh, compare +10Eh with AL from 23B7 on the
 * supplied far pointer. A match passes a bonus to 0043 and a roll to 0084.
 * Return discards the pointer and three unused words. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6814 - byte table; an unsigned value of at least 6 adds one. */

DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_FAR(00B0, 0043)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00B0, 0084)

#define effect_list_remove call_00B0_002A
#define roll_dice call_00B0_0048
#define str_load call_0AF8_0B0B

enum {
    ARG_C = 0x0C, /* UNKNOWN: ARG_C - far pointer passed to 23B7 for each eligible node. */
    LOC_NODE_SEG = -2,
    LOC_NODE_OFF = -4,
    LOC_BONUS = -5,
    LOCAL_6 = -6, /* UNKNOWN: LOCAL_6 - byte returned in AL by 0043 and passed to 0084. */
    LOC_MESSAGE = -0x1D,
    CS_MESSAGE = 0x1B91,
    LIST_HEAD_OFF = 0x5D96,
    LIST_HEAD_SEG = 0x5D98,
    NODE_NEXT_OFF = 0x104,
    NODE_NEXT_SEG = 0x106,
    FIELD_10D = 0x10D, /* UNKNOWN: FIELD_10D - zero skips the call to 23B7. */
    FIELD_10E = 0x10E, /* UNKNOWN: FIELD_10E - byte compared with AL, then used as a signed index. */
    FIELD_2E = 0x2E,   /* UNKNOWN: FIELD_2E - node byte equal to 7 adds two to the bonus. */
};

static void save_node(machine *m, cpu *c)
{
    frame_store16(m, c, LOC_NODE_OFF, c->ax);
    frame_store16(m, c, LOC_NODE_SEG, c->dx);
}

static bool node_present(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LOC_NODE_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, LOC_NODE_SEG));
    return c->ax != 0;
}

static void compute_bonus(machine *m, cpu *c)
{
    frame_store8(m, c, LOC_BONUS, 0);

    /* Reload +10Eh and sign-extend the byte to a word for the table lookup. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, LOC_NODE_OFF), FIELD_10E);
    cbw(c);
    c->di = c->ax;
    uint8_t table_byte = rd8(m, c->ds, (uint16_t)(c->di + PR_SIDE_ACTIVE_CHARACTER_COUNT));
    cmp8(c, table_byte, 6);
    if (table_byte >= 6)
        frame_store8(m, c, LOC_BONUS, inc8(c, frame_byte(m, c, LOC_BONUS)));

    c->di = les(m, c, c->ss, frame_address(c, LOC_NODE_OFF));
    uint8_t byte_2e = rd8(m, c->es, (uint16_t)(c->di + FIELD_2E));
    cmp8(c, byte_2e, 7);
    if (byte_2e == 7)
        frame_store8(m, c, LOC_BONUS, add8(c, frame_byte(m, c, LOC_BONUS), 2));
}

static bool process_match(machine *m, cpu *c)
{
    compute_bonus(m, c);
    push_far_pointer_at_ss(m, c, frame_address(c, LOC_NODE_OFF));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, frame_byte(m, c, LOC_BONUS));
    /* UNKNOWN: call_00B0_0043 - takes the node, zero and bonus; save AL across the roll. */
    if (!call_00B0_0043(m, c, 0x1C36))
        return false;
    frame_store8(m, c, LOCAL_6, get_al(c));

    /* The node and 34h stay on the stack while roll_dice consumes 1 and 4. */
    push_far_pointer_at_ss(m, c, frame_address(c, LOC_NODE_OFF));
    PUSH_BYTE_ARGS(m, c, 0x34, 1, 4);
    if (!roll_dice(m, c, 0x1C4D))
        return false;
    clear_ah(c);
    push16(m, c, c->ax);
    PUSH_BYTE_ARGS(m, c, 0x0C, 0, 1);
    push_byte_arg(m, c, frame_byte(m, c, LOCAL_6));

    /* UNKNOWN: call_00B0_0084 - takes node, 34h, zero-extended roll, 0Ch, 0, 1,
     * saved byte and local string address; no result tested. */
    return dos16_call_copy_cs_literal_then_call(m, c, frame_address(c, LOC_MESSAGE),
                                                CS_MESSAGE, 0x1C6C, str_load, 0x1C71, call_00B0_0084);
}

static bool process_node(machine *m, cpu *c)
{
    push_far_pointer_at_ss(m, c, frame_address(c, LOC_NODE_OFF));
    push_byte_arg(m, c, 0x52);
    PUSH_NIL_POINTER(m, c);
    if (!effect_list_remove(m, c, 0x1BDA))
        return false;

    c->di = les(m, c, c->ss, frame_address(c, LOC_NODE_OFF));
    uint8_t byte_10d = rd8(m, c->es, (uint16_t)(c->di + FIELD_10D));
    cmp8(c, byte_10d, 0);
    if (byte_10d == 0)
        return true;

    push_frame_far_pointer(m, c, ARG_C);
    /* UNKNOWN: call_00BA_23B7 - takes the caller's far pointer; compare AL with the current node. */
    if (!call_00BA_23B7(m, c, 0x1BF3))
        return false;
    c->di = les(m, c, c->ss, frame_address(c, LOC_NODE_OFF));
    uint8_t byte_10e = rd8(m, c->es, (uint16_t)(c->di + FIELD_10E));
    cmp8(c, get_al(c), byte_10e);
    if (get_al(c) != byte_10e)
        return true;
    return process_match(m, c);
}

static void ovl_0038_1ba8(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x1E);
    c->ax = rd16(m, c->ds, LIST_HEAD_OFF);
    c->dx = rd16(m, c->ds, LIST_HEAD_SEG);
    save_node(m, c);

    while (node_present(m, c)) {
        if (!process_node(m, c))
            return;

        /* Calls can change both the frame pointer slot and the link it addresses. */
        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, LOC_NODE_OFF),
                                NODE_NEXT_OFF, NODE_NEXT_SEG);
        save_node(m, c);
    }
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_party_walk_request_key_52_removal_and_stage_key_34, 0x1BA8u, ovl_0038_1ba8)
