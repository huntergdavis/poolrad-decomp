/* OVL_0038_2B20: Check the live member's +CCh link; all five argument words
 * are unused. If the link is nonnull and its +2Eh byte is 55h, zero-extend
 * the 1d6 result in AL, increment AX and store its low byte at DS:6818.
 * Otherwise leave DS:6818 unchanged. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6818 - byte set from the incremented roll and halved conditionally by +2A87. */

DOS16_CALL_FAR(00B0, 004D)

enum {
    LINK_OFF = -4, LINK_SEG = -2,
    MEMBER_LINK_OFF = 0xCC, MEMBER_LINK_SEG = 0xCE,
    FIELD_2E = 0x2E,  /* UNKNOWN: FIELD_2E - byte of the linked object compared with 55h. */
};

static bool link_matches(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ds, PR_LIVE_MEMBER_PTR, MEMBER_LINK_OFF, MEMBER_LINK_SEG);
    frame_store16(m, c, LINK_OFF, c->ax);
    frame_store16(m, c, LINK_SEG, c->dx);
    c->ax = frame_word(m, c, LINK_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, LINK_SEG));
    if (c->ax == 0)
        return false;

    c->di = les(m, c, c->ss, frame_address(c, LINK_OFF));
    uint8_t linked_byte = rd8(m, c->es, (uint16_t)(c->di + FIELD_2E));
    cmp8(c, linked_byte, 0x55);
    return linked_byte == 0x55;
}

static void ovl_0038_2b20(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    if (link_matches(m, c)) {
        PUSH_BYTE_ARGS(m, c, 1, 6);
        /* 2B20 doc.md (Result and provenance; Original closure): 00B0:004D
         * is the dice latch (U9E +0E2E), not the direct dice stub 00B0:0048.
         * It stores the count byte at DS:681C, rereads count and sides, then
         * calls +0DE3. Here the AX low bytes pass 1 and 6; AL supplies the roll. */
        if (!call_00B0_004D(m, c, 0x2B57))
            return;
        clear_ah(c);
        c->ax = inc16(c, c->ax);
        wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
    }
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_set_pending_damage_to_roll_plus_one_on_link_match, 0x2B20u, ovl_0038_2b20)
