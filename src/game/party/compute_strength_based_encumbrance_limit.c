/* OVL_007F_0000: forward a far record pointer to 00BA:13AB.
 * Return its AX result plus 1500, wrapping at 16 bits, in AX. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 13AB)

enum {
    ARG_RECORD = 6,
    RESULT_WORD = -2
};

static void ovl_007f_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    push_frame_far_pointer(m, c, ARG_RECORD);
    /* 00BA:13AB takes the record pointer and supplies AX (doc.md).
     * +0054 uses AX + 1500, not the raw result, as the record's class
     * value (OVL_007F_063A/callees.txt). */
    if (!call_00BA_13AB(m, c, 0x0011))
        return;

    c->ax = add16(c, c->ax, 1500);
    frame_store16(m, c, RESULT_WORD, c->ax);
    c->ax = frame_word(m, c, RESULT_WORD);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_compute_strength_based_encumbrance_limit, 0x0000u, ovl_007f_0000)
