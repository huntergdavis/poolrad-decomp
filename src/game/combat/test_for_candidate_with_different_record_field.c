/* OVL_0031_0255: build candidates at the origin X/Y bytes using the row's
 * radius. BP+6 is the unused caller BP. Return AL = 1 if any candidate's
 * +10E byte differs from the live member's zero-test result, else 0. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03DB, 003E)
DOS16_CALL_FAR(00BA, 23B7)

enum {
    ARG_ROW = 8,
    ARG_ORIGIN_Y = 0xA,
    ARG_ORIGIN_X = 0xC,
    FOUND_DIFFERENCE = -1,
    CANDIDATE_INDEX = -2,
    CANDIDATE_LIMIT = -3,

    ROW_RADIUS = 0x3209,
    SLOT_POINTERS = 0x65B9,
    MAP_POINTER = 0x6716,
    CANDIDATE_COUNT = 0x671A,
    CANDIDATE_BASE = 0x6718,  /* Three bytes per record, one-based. */
    PR_CANDIDATE_COMBAT_SIDE = 0x10E,  /* Resolved: PR_CANDIDATE_COMBAT_SIDE - Candidate combatant side byte compared with active-character side-zero predicate. */
};

static bool build_candidates(machine *m, cpu *c)
{
    push_byte_arg(m, c, frame_byte(m, c, ARG_ORIGIN_X));
    push_byte_arg(m, c, frame_byte(m, c, ARG_ORIGIN_Y));
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_ROW));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    push_zero_extended_byte(m, c, rd8(m, c->ds, (uint16_t)(c->di + ROW_RADIUS)));

    /* U3C2 +0909: direction mode FF, shape 1, then the far map pointer. */
    PUSH_BYTE_ARGS(m, c, 0xFF, 1);
    push_far_pointer_at(m, c, c->ds, MAP_POINTER);
    return call_03DB_003E(m, c, 0x028C);
}

static void read_candidate_field(machine *m, cpu *c)
{
    /* The first byte of each candidate selects a four-byte slot pointer. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CANDIDATE_INDEX));
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + CANDIDATE_BASE)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    dos16_les_di_read_al(m, c, c->ds, (uint16_t)(c->di + SLOT_POINTERS), PR_CANDIDATE_COMBAT_SIDE);
}

static bool compare_candidates(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, CANDIDATE_COUNT));
    frame_store8(m, c, CANDIDATE_LIMIT, get_al(c));
    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, CANDIDATE_LIMIT);
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return true;

    frame_store8(m, c, CANDIDATE_INDEX, get_al(c));
    for (;;) {
        /* Repeat the live member's +10E == 0 test even after a mismatch. */
        push_live_member(m, c);
        if (!call_00BA_23B7(m, c, 0x02AE))
            return false;
        set_dl(c, get_al(c));
        read_candidate_field(m, c);
        cmp8(c, get_al(c), get_dl(c));
        if (get_al(c) != get_dl(c))
            frame_store8(m, c, FOUND_DIFFERENCE, 1);

        set_al(c, frame_byte(m, c, CANDIDATE_INDEX));
        limit = frame_byte(m, c, CANDIDATE_LIMIT);
        cmp8(c, get_al(c), limit);
        if (get_al(c) == limit)
            return true;
        frame_store8(m, c, CANDIDATE_INDEX, inc8(c, frame_byte(m, c, CANDIDATE_INDEX)));
    }
}

static void ovl_0031_0255(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    frame_store8(m, c, FOUND_DIFFERENCE, 0);
    if (!build_candidates(m, c) || !compare_candidates(m, c))
        return;
    set_al(c, frame_byte(m, c, FOUND_DIFFERENCE));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_test_for_candidate_with_different_record_field, 0x0255u, ovl_0031_0255)
