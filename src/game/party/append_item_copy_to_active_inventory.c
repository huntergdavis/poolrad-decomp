/* OVL_0023_0239: append a copy of the picked item to the live member's list.
 * BP+6 points far to the result byte; BP+A points far to the 63-byte item.
 * Write 1 after displaying the capacity warning, or 0 before appending. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0085, 004D)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(00BA, 0BB8)

enum {
    ARG_RESULT_PTR = 6,
    ARG_ITEM_PTR = 0xA,
    LOC_NODE_OFF = -4,
    LOC_NODE_SEG = -2,
    LOC_NEW_OFF = -8,
    LOC_WARNING = -0x13,
    NODE_NEXT_OFF = 0x2A,
    NODE_NEXT_SEG = 0x2C,
    MEMBER_HEAD_OFF = 0xC8,
    MEMBER_HEAD_SEG = 0xCA,
    ITEM_BYTES = 0x3F,
    CS_WARNING = 0x22E
};

/* The empty list reuses the cursor slot; otherwise keep the tail intact.
 * Return the new far pointer in DX:AX for the caller to link. */
static bool copy_unlinked_item(machine *m, cpu *c, int slot,
                               uint16_t after_getmem, uint16_t after_move)
{
    push_word_arg(m, c, ITEM_BYTES);
    if (!call_0AF8_023F(m, c, after_getmem))
        return false;
    frame_store16(m, c, slot, c->ax);
    frame_store16(m, c, slot + 2, c->dx);

    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_ITEM_PTR));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, slot));
    push_word_arg(m, c, ITEM_BYTES);
    if (!call_0AF8_0A3F(m, c, after_move))
        return false;

    c->di = les(m, c, c->ss, frame_address(c, slot));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_OFF), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_SEG), c->ax);
    c->ax = frame_word(m, c, slot);
    c->dx = frame_word(m, c, slot + 2);
    return true;
}

static void find_item_tail(machine *m, cpu *c)
{
    for (;;) {
        dos16_les_di_read_ax(m, c, c->ss, frame_address(c, LOC_NODE_OFF), NODE_NEXT_OFF);
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + NODE_NEXT_SEG)));
        if (c->ax == 0)
            return;

        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, LOC_NODE_OFF),
                                NODE_NEXT_OFF, NODE_NEXT_SEG);
        frame_store16(m, c, LOC_NODE_OFF, c->ax);
        frame_store16(m, c, LOC_NODE_SEG, c->dx);
    }
}

static bool append_item(machine *m, cpu *c)
{
    /* Capacity check: a nonzero AL rejects this item. */
    push_live_member(m, c);
    push_frame_far_pointer(m, c, ARG_ITEM_PTR);
    if (!call_0085_004D(m, c, 0x0252))
        return false;
    if (test_al(m, c) != 0) {
        if (!dos16_call_copy_cs_literal_then_call(m, c, frame_address(c, LOC_WARNING),
                CS_WARNING, 0x0265, call_0AF8_0B0B, 0x026A, call_00BA_1693))
            return false;
        c->di = les(m, c, c->ss, frame_address(c, ARG_RESULT_PTR));
        wr8(m, c->es, c->di, 1);
        return true;
    }

    c->di = les(m, c, c->ss, frame_address(c, ARG_RESULT_PTR));
    wr8(m, c->es, c->di, 0);
    dos16_les_di_read_ax_dx(m, c, c->ds, PR_LIVE_MEMBER_PTR, MEMBER_HEAD_OFF, MEMBER_HEAD_SEG);
    frame_store16(m, c, LOC_NODE_OFF, c->ax);
    frame_store16(m, c, LOC_NODE_SEG, c->dx);

    /* Link through the member for an empty list, or through the final node. */
    c->ax = frame_word(m, c, LOC_NODE_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, LOC_NODE_SEG));
    if (c->ax == 0) {
        if (!copy_unlinked_item(m, c, LOC_NODE_OFF, 0x02A0, 0x02B9))
            return false;
        dos16_les_di_write_ax(m, c, c->ds, PR_LIVE_MEMBER_PTR, MEMBER_HEAD_OFF);
        wr16(m, c->es, (uint16_t)(c->di + MEMBER_HEAD_SEG), c->dx);
    } else {
        find_item_tail(m, c);
        if (!copy_unlinked_item(m, c, LOC_NEW_OFF, 0x0305, 0x031E))
            return false;
        dos16_les_di_write_ax(m, c, c->ss, frame_address(c, LOC_NODE_OFF), NODE_NEXT_OFF);
        wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_SEG), c->dx);
    }

    push_live_member(m, c);
    /* Resolved: rebuild_equipment_slots_and_derived_character_fields - takes the live member far pointer after append; no result tested. */
    return call_00BA_0BB8(m, c, 0x0349);
}

static void ovl_0023_0239(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x14);
    if (!append_item(m, c))
        return;
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_append_item_copy_to_active_inventory, 0x0239u, ovl_0023_0239)
