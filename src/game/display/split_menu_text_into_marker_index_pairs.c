/* OVL_03B0_00CB: split a copy of the far Pascal string at BP+8 into
 * item ranges at digit or uppercase-letter positions. BP+6 is the
 * parent BP in SS. Store start/end byte pairs there and the item count
 * in end[0]. An empty scan reports one when the parent outputs do not
 * alias the scan's local slots. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 0DC0)

enum {
    ARG_PARENT_BP = 6,
    ARG_STRING_PTR = 8,
    LOC_STRING = -0x29,
    LOC_ITEM = -0x2A,
    LOC_POSITION = -0x2B,
    LOC_LENGTH = -0x2C,
    LOC_BOUND = -0x2E,
    ITEM_START = -0x8F,
    ITEM_END = -0x8E,
    FIRST_PAIR = 0xFF73, /* parent BP - 8Dh */
    PAIR_BYTES_TO_CLEAR = 40,
    STRING_CAPACITY = 40,
    CS_DIGITS_AND_CAPITALS = 0xAB
};

/* StrStore copies at most 40 characters to the local Pascal string. */
static bool copy_input_string(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_STRING_PTR));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_STRING));
    push_word_arg(m, c, STRING_CAPACITY);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool clear_item_pairs(machine *m, cpu *c)
{
    /* FillChar clears only pairs 1 through 20, not a limit on the scan. */
    c->di = frame_word(m, c, ARG_PARENT_BP);
    c->di = add16(c, c->di, FIRST_PAIR);
    push_far_pointer(m, c, c->ss, c->di);
    push_word_arg(m, c, PAIR_BYTES_TO_CLEAR);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, 0x00F9);
}

/* DI addresses the parent frame plus twice the zero-extended item byte.
 * ITEM_START and ITEM_END are relative to that adjusted base. */
static void locate_item_pair(machine *m, cpu *c, int index_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    c->ax = shl16(c, c->ax, 1);
    c->di = frame_word(m, c, ARG_PARENT_BP);
    c->di = add16(c, c->di, c->ax);
}

static void start_item(machine *m, cpu *c)
{
    locate_item_pair(m, c, LOC_ITEM);
    uint8_t start = rd8(m, c->ss, (uint16_t)(c->di + ITEM_START));
    cmp8(c, start, 0);
    if (start != 0) {
        /* Close the preceding item two positions before this marker. */
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_POSITION));
        c->ax = dec16(c, c->ax);
        c->ax = dec16(c, c->ax);
        set_dl(c, get_al(c));
        locate_item_pair(m, c, LOC_ITEM);
        wr8(m, c->ss, (uint16_t)(c->di + ITEM_END), get_dl(c));
        frame_store8(m, c, LOC_ITEM, inc8(c, frame_byte(m, c, LOC_ITEM)));
    }

    set_dl(c, frame_byte(m, c, LOC_POSITION));
    locate_item_pair(m, c, LOC_ITEM);
    wr8(m, c->ss, (uint16_t)(c->di + ITEM_START), get_dl(c));
}

static bool scan_item_markers(machine *m, cpu *c)
{
    set_al(c, 1);
    uint8_t bound = frame_byte(m, c, LOC_BOUND);
    cmp8(c, get_al(c), bound);
    if (get_al(c) > bound)
        return true;

    frame_store8(m, c, LOC_POSITION, get_al(c));
    for (;;) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_POSITION));
        c->di = c->ax;
        push_byte_arg(m, c, frame_byte(m, c, LOC_STRING + c->di));
        push_cs_pointer(m, c, CS_DIGITS_AND_CAPITALS);
        if (!call_0AF8_0DC0(m, c, 0x0130))
            return false;
        /* FLAGS: SYSTEM set membership returns ZF clear for a member. */
        if (!flag_z(c))
            start_item(m, c);

        /* Pair stores can alias the position or bound. */
        set_al(c, frame_byte(m, c, LOC_POSITION));
        bound = frame_byte(m, c, LOC_BOUND);
        cmp8(c, get_al(c), bound);
        if (get_al(c) == bound)
            return true;
        frame_store8(m, c, LOC_POSITION, inc8(c, frame_byte(m, c, LOC_POSITION)));
    }
}

static void ovl_03b0_00cb(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x2E);
    if (!copy_input_string(m, c, 0x00E4) || !clear_item_pairs(m, c))
        return;

    frame_store8(m, c, LOC_ITEM, 1);
    set_al(c, frame_byte(m, c, LOC_STRING));
    frame_store8(m, c, LOC_LENGTH, get_al(c));
    set_al(c, frame_byte(m, c, LOC_LENGTH));
    frame_store8(m, c, LOC_BOUND, get_al(c));
    if (!scan_item_markers(m, c))
        return;

    /* Close the final item at the saved length, then publish the count. */
    set_dl(c, frame_byte(m, c, LOC_LENGTH));
    locate_item_pair(m, c, LOC_ITEM);
    wr8(m, c->ss, (uint16_t)(c->di + ITEM_END), get_dl(c));
    set_al(c, frame_byte(m, c, LOC_ITEM));
    c->di = frame_word(m, c, ARG_PARENT_BP);
    wr8(m, c->ss, (uint16_t)(c->di + ITEM_END), get_al(c));
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_split_menu_text_into_marker_index_pairs, 0x00CBu, ovl_03b0_00cb)
