/* OVL_0031_02EB: test a target row for a far record and a level byte.
 * Return AL = 0 below the level threshold. Otherwise accept a shortcut
 * or require a nonempty slot list with no +0255 mismatch (AL = 1). */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0068, 0061)
DOS16_CALL_FAR(0096, 002F)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_NEAR(0255)

enum {
    ARG_LEVEL = 6,
    ARG_ROW = 8,
    ARG_RECORD = 0xA,
    ACCEPTED = -1,
    NEIGHBOR_POINTER = -5,
    SLOT_COUNT = -6,
    LIST_INDEX = -7,
    LIST_LIMIT = -8,

    PR_TARGET_LEVEL_LIMIT = 0x3207,  /* Resolved: PR_TARGET_LEVEL_LIMIT - unsigned row byte required to be at least the level. */
    DS_3208 = 0x3208,  /* UNKNOWN: DS_3208 - zero accepts a row other than 3 without filtering. */
    ROW_RADIUS = 0x3209,
    FILTERED_SLOTS = 0x6DE4,
};

static uint8_t row_byte(machine *m, cpu *c, uint16_t column)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_ROW));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return rd8(m, c->ds, (uint16_t)(c->di + column));
}

static bool needs_slot_filter(machine *m, cpu *c)
{
    uint8_t row = frame_byte(m, c, ARG_ROW);
    cmp8(c, row, 3);
    if (row != 3)
        return true;

    /* U5E +1BF8 writes the neighbor pointer; only its nonzero AL matters here. */
    push_frame_far_pointer(m, c, ARG_RECORD);
    dos16_push_ss_di_offset(m, c, frame_address(c, NEIGHBOR_POINTER));
    if (!call_0068_0061(m, c, 0x033A))
        return false;
    return test_al(m, c) == 0;
}

static void push_slot_coordinate(machine *m, cpu *c, uint16_t coordinate)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LIST_INDEX));
    c->di = c->ax;
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + FILTERED_SLOTS)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + coordinate)));
}

static bool check_slot_origins(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, SLOT_COUNT));
    frame_store8(m, c, LIST_LIMIT, get_al(c));
    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, LIST_LIMIT);
    cmp8(c, get_al(c), limit);
    if (get_al(c) <= limit) {
        frame_store8(m, c, LIST_INDEX, get_al(c));
        for (;;) {
            /* Recompute the slot after pushing X. +0255 also receives the caller BP. */
            push_slot_coordinate(m, c, PR_COMBAT_SLOT_X);
            push_slot_coordinate(m, c, PR_COMBAT_SLOT_Y);
            push_byte_arg(m, c, frame_byte(m, c, ARG_ROW));
            push16(m, c, c->bp);
            if (!call_near_0255(m, c, 0x03C9))
                return false;
            if (test_al(m, c) != 0)
                return true;  /* Mismatch: leave ACCEPTED untouched. */

            set_al(c, frame_byte(m, c, LIST_INDEX));
            limit = frame_byte(m, c, LIST_LIMIT);
            cmp8(c, get_al(c), limit);
            if (get_al(c) == limit)
                break;
            frame_store8(m, c, LIST_INDEX, inc8(c, frame_byte(m, c, LIST_INDEX)));
        }
    }
    frame_store8(m, c, ACCEPTED, 1);
    return true;
}

static bool filter_slots(machine *m, cpu *c)
{
    push_frame_far_pointer(m, c, ARG_RECORD);
    push_byte_arg(m, c, frame_byte(m, c, ARG_ROW));
    /* Resolved: compute_scaled_target_row_byte - takes the row in AL of the pushed word; AX feeds the target filter. */
    if (!call_0096_002F(m, c, 0x0354))
        return false;
    push16(m, c, c->ax);
    if (!call_00BA_2433(m, c, 0x035A))
        return false;

    /* The target filter publishes slot IDs at DS:6DE4 and their count in AL. */
    frame_store8(m, c, SLOT_COUNT, get_al(c));
    uint8_t count = frame_byte(m, c, SLOT_COUNT);
    cmp8(c, count, 0);
    if (count == 0)
        return true;

    uint8_t radius = row_byte(m, c, ROW_RADIUS);
    cmp8(c, radius, 0);
    if (radius != 0)
        return check_slot_origins(m, c);
    frame_store8(m, c, ACCEPTED, 1);
    return true;
}

static bool check_target_row(machine *m, cpu *c)
{
    frame_store8(m, c, ACCEPTED, 0);
    set_al(c, row_byte(m, c, PR_TARGET_LEVEL_LIMIT));
    uint8_t level = frame_byte(m, c, ARG_LEVEL);
    cmp8(c, get_al(c), level);
    if (get_al(c) < level)
        return true;

    uint8_t row = frame_byte(m, c, ARG_ROW);
    cmp8(c, row, 3);
    if (row != 3) {
        uint8_t row_flag = row_byte(m, c, DS_3208);
        cmp8(c, row_flag, 0);
        if (row_flag == 0) {
            frame_store8(m, c, ACCEPTED, 1);
            return true;
        }
    }

    /* The original tests the row a second time before the neighbor call. */
    bool filter = needs_slot_filter(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    if (filter)
        return filter_slots(m, c);
    frame_store8(m, c, ACCEPTED, 1);
    return true;
}

static void ovl_0031_02eb(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    if (!check_target_row(m, c))
        return;
    set_al(c, frame_byte(m, c, ACCEPTED));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_test_target_row_candidate_eligibility, 0x02EBu, ovl_0031_02eb)
