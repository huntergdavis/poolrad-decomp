/* OVL_007F_0020: subtract a word amount from the far record's word at +0102h.
 * Store the difference modulo 65536 and leave it in AX with the subtraction flags. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_AMOUNT = 6,
    ARG_RECORD = 8,
    PR_CHARACTER_ENCUMBRANCE = 0x102, /* Resolved: PR_CHARACTER_ENCUMBRANCE - Character encumbrance word decremented by the caller amount. */
};

static void ovl_007f_0020(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_ENCUMBRANCE);
    c->ax = sub16(c, c->ax, frame_word(m, c, ARG_AMOUNT));
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_ENCUMBRANCE);

    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_subtract_from_character_encumbrance, 0x0020u, ovl_007f_0020)
