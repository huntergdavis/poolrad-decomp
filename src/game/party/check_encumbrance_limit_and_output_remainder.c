/* OVL_007F_0054: test the far record's word at +0102h plus the amount
 * (wrapped to 16 bits) against the unsigned class limit. Set the result
 * byte to 1 if above the limit, 0 otherwise, then write the recalculated
 * difference or zero through the far output pointer. Reload the result
 * byte in AL after that store, which can alias the result slot. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)

enum {
    ARG_REMAINING_OUT = 6,
    ARG_AMOUNT = 0xA,
    ARG_RECORD = 0xC,
    LOC_OVER_LIMIT = -1,
    PR_CHARACTER_ENCUMBRANCE = 0x102, /* Resolved: PR_CHARACTER_ENCUMBRANCE - Character encumbrance word for proposed-load check and remaining-word computation. */
};

/* +0000 returns the record's class limit in AX (OVL_007F_0A88). */
static bool get_class_limit(machine *m, cpu *c, uint16_t return_ip)
{
    push_frame_far_pointer(m, c, ARG_RECORD);
    return call_near_0000(m, c, return_ip);
}

static void ovl_007f_0054(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (!get_class_limit(m, c, 0x0064))
        return;
    c->dx = c->ax;
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_ENCUMBRANCE);
    c->ax = add16(c, c->ax, frame_word(m, c, ARG_AMOUNT));
    cmp16(c, c->ax, c->dx);

    if (c->ax > c->dx) {
        /* Recalculate from the live record rather than reusing the first limit. */
        frame_store8(m, c, LOC_OVER_LIMIT, 1);
        if (!get_class_limit(m, c, 0x0083))
            return;
        c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
        c->ax = sub16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_ENCUMBRANCE)));
        dos16_les_di_write_ax(m, c, c->ss, frame_address(c, ARG_REMAINING_OUT), 0);
    } else {
        frame_store8(m, c, LOC_OVER_LIMIT, 0);
        c->di = les(m, c, c->ss, frame_address(c, ARG_REMAINING_OUT));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, c->di, c->ax);
    }

    /* The output word can overlap the result byte. */
    set_al(c, frame_byte(m, c, LOC_OVER_LIMIT));
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_check_encumbrance_limit_and_output_remainder, 0x0054u, ovl_007f_0054)
