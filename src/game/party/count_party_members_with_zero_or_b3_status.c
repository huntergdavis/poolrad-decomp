/* OVL_007F_05E0: count party members whose status is 0 or B3h.
 * No arguments. Return the wrapping byte count in AL with AH zero. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    RESULT_BYTE = -1,
    MEMBER_SEG = -3,
    MEMBER_OFF = -5,
    MATCH_COUNT = -6,
    MEMBER_STATUS = 0x84,
    NEXT_OFF = 0x104,
    NEXT_SEG = 0x106,
    PARTY_HEAD_OFF = 0x5D96,
    PARTY_HEAD_SEG = 0x5D98
};

static bool matches_transfer_status(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
    uint8_t status = rd8(m, c->es, (uint16_t)(c->di + MEMBER_STATUS));
    cmp8(c, status, 0);
    if (status == 0)
        return true;

    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
    status = rd8(m, c->es, (uint16_t)(c->di + MEMBER_STATUS));
    cmp8(c, status, 0xB3);
    return status == 0xB3;
}

static void ovl_007f_05e0(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFF);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);
    frame_store8(m, c, MATCH_COUNT, 0);

    for (;;) {
        c->ax = frame_word(m, c, MEMBER_OFF);
        c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEG));
        if (c->ax == 0)
            break;
        if (matches_transfer_status(m, c))
            frame_store8(m, c, MATCH_COUNT, inc8(c, frame_byte(m, c, MATCH_COUNT)));

        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFF), NEXT_OFF, NEXT_SEG);
        frame_store16(m, c, MEMBER_OFF, c->ax);
        frame_store16(m, c, MEMBER_SEG, c->dx);
    }

    set_al(c, frame_byte(m, c, MATCH_COUNT));
    frame_store8(m, c, RESULT_BYTE, get_al(c));
    set_al(c, frame_byte(m, c, RESULT_BYTE));
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_count_party_members_with_zero_or_b3_status, 0x05E0u, ovl_007f_05e0)
