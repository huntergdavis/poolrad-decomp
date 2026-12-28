/* OVL_0025_0756: Find the far pointer at BP+6 in the party list.
 * AL returns its zero-based index or, if absent, the list length, modulo 256.
 * AH retains the high byte of the final OR of the two member pointer words. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    WANTED_OFFSET = 6,
    WANTED_SEGMENT = 8,
    RESULT_INDEX = -1,
    MEMBER_INDEX = -2,
    MEMBER_OFFSET = -6,
    MEMBER_SEGMENT = -4,
    FOUND = -7,

    PARTY_HEAD_OFFSET = 0x5D96,
    PARTY_HEAD_SEGMENT = 0x5D98,
    NEXT_MEMBER_OFFSET = 0x104,
    NEXT_MEMBER_SEGMENT = 0x106
};

static void start_at_party_head(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFFSET);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEGMENT);
    frame_store16(m, c, MEMBER_OFFSET, c->ax);
    frame_store16(m, c, MEMBER_SEGMENT, c->dx);
}

static bool have_member(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, MEMBER_OFFSET);
    c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEGMENT));
    return c->ax != 0;
}

static void advance_member(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFFSET),
                            NEXT_MEMBER_OFFSET, NEXT_MEMBER_SEGMENT);
    frame_store16(m, c, MEMBER_OFFSET, c->ax);
    frame_store16(m, c, MEMBER_SEGMENT, c->dx);
}

/* Match the pointer words themselves, not their combined physical address. */
static bool is_wanted_member(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, MEMBER_OFFSET);
    c->dx = frame_word(m, c, MEMBER_SEGMENT);
    uint16_t segment = frame_word(m, c, WANTED_SEGMENT);
    cmp16(c, c->dx, segment);
    if (c->dx != segment)
        return false;

    uint16_t offset = frame_word(m, c, WANTED_OFFSET);
    cmp16(c, c->ax, offset);
    return c->ax == offset;
}

static void ovl_0025_0756(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    start_at_party_head(m, c);
    frame_store8(m, c, FOUND, 0);
    frame_store8(m, c, MEMBER_INDEX, 0);

    /* Even a match goes back through the pointer test before checking FOUND. */
    while (have_member(m, c)) {
        uint8_t found = frame_byte(m, c, FOUND);
        cmp8(c, found, 0);
        if (found != 0)
            break;

        if (is_wanted_member(m, c)) {
            frame_store8(m, c, FOUND, 1);
        } else {
            frame_store8(m, c, MEMBER_INDEX, inc8(c, frame_byte(m, c, MEMBER_INDEX)));
            advance_member(m, c);
        }
    }

    set_al(c, frame_byte(m, c, MEMBER_INDEX));
    frame_store8(m, c, RESULT_INDEX, get_al(c));
    set_al(c, frame_byte(m, c, RESULT_INDEX));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_find_party_member_index_or_length, 0x0756u, ovl_0025_0756)
