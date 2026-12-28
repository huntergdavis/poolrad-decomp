/* OVL_0068_04DF: Roll 1d100 for successive party members until success or
 * a nil link. On success, mark the current facing and the opposite facing
 * in the adjacent cell. No arguments; AL returns the success byte. */
#include "internal.h"

/* DS:6DDF - byte cleared after the scan, even for an empty list */

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0109)

enum {
    RESULT = -1,
    MEMBER_SEG = -3,
    MEMBER_OFF = -5,
    SUCCESS = -6,
    SAVED_MEMBER_SEG = -8,
    SAVED_MEMBER_OFF = -0x0A,

    PR_MEMBER_DERIVED_ENTRY_TWO = 0x78,     /* Resolved: PR_MEMBER_DERIVED_ENTRY_TWO - Derived member-table entry two used as inclusive door-P roll threshold. */
    NEXT_OFF = 0x104,
    NEXT_SEG = 0x106,
    MEMBER_BUSY = 0x10C,

    X_STEPS = 0x2736,
    Y_STEPS = 0x273F,
    FIRST_MEMBER_OFF = 0x5D96,
    FIRST_MEMBER_SEG = 0x5D98,
};

#define call_near_set_door_state_to_one call_near_0109

static bool scan_finished(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, MEMBER_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEG));
    if (c->ax == 0)
        return true;

    uint8_t success = frame_byte(m, c, SUCCESS);
    cmp8(c, success, 0);
    return success != 0;
}

static bool member_failed(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
    frame_store16(m, c, SAVED_MEMBER_OFF, c->di);
    frame_store16(m, c, SAVED_MEMBER_SEG, c->es);

    /* Both argument words keep AH from the pointer test. AL returns the roll. */
    PUSH_BYTE_ARGS(m, c, 1, 100);
    if (!call_roll_dice(m, c, 0x0518))
        return false;

    c->di = les(m, c, c->ss, frame_address(c, SAVED_MEMBER_OFF));
    uint8_t threshold = rd8(m, c->es, (uint16_t)(c->di + PR_MEMBER_DERIVED_ENTRY_TWO));
    cmp8(c, get_al(c), threshold);
    if (get_al(c) > threshold)
        return true;

    c->di = les(m, c, c->ss, frame_address(c, SAVED_MEMBER_OFF));
    uint8_t busy = rd8(m, c->es, (uint16_t)(c->di + MEMBER_BUSY));
    cmp8(c, busy, 0);
    return busy != 0;
}

static bool scan_party(machine *m, cpu *c)
{
    frame_store8(m, c, SUCCESS, 0);
    c->ax = rd16(m, c->ds, FIRST_MEMBER_OFF);
    c->dx = rd16(m, c->ds, FIRST_MEMBER_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);

    while (!scan_finished(m, c)) {
        bool failed = member_failed(m, c);
        if (m->status != PR_DOS16_OK)
            return false;
        if (!failed)
            frame_store8(m, c, SUCCESS, 1);

        /* Follow the link even on the successful iteration. */
        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFF), NEXT_OFF, NEXT_SEG);
        frame_store16(m, c, MEMBER_OFF, c->ax);
        frame_store16(m, c, MEMBER_SEG, c->dx);
    }
    return true;
}

static void push_adjacent_coordinate(machine *m, cpu *c, uint16_t coordinate, uint16_t steps)
{
    /* The table index is unsigned; both terms of the sum are signed bytes. */
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_PARTY_FACING));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + steps)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, coordinate));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    push16(m, c, c->ax);
}

static bool mark_both_cells(machine *m, cpu *c)
{
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
    if (!call_near_set_door_state_to_one(m, c, 0x0560))
        return false;

    push_adjacent_coordinate(m, c, PR_PARTY_MAP_X, X_STEPS);
    push_adjacent_coordinate(m, c, PR_PARTY_MAP_Y, Y_STEPS);

    /* The opposite facing is the remainder of (unsigned facing + 4) / 8. */
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_PARTY_FACING));
    c->ax = add16(c, c->ax, 4);
    cwd(c);
    c->cx = 8;
    idiv16(c, c->cx);
    uint16_t quotient = c->ax;
    c->ax = c->dx;
    c->dx = quotient;
    push16(m, c, c->ax);
    return call_near_set_door_state_to_one(m, c, 0x059E);
}

static void ovl_0068_04df(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x0A);
    if (!scan_party(m, c))
        return;

    wr8(m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE, 0);
    uint8_t success = frame_byte(m, c, SUCCESS);
    cmp8(c, success, 0);
    if (success != 0 && !mark_both_cells(m, c))
        return;

    set_al(c, frame_byte(m, c, SUCCESS));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0068_04df, 0x04DFu, ovl_0068_04df)
