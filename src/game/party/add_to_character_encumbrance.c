/* OVL_007F_003A: add a word increment to a far record's word at +0102h.
 * Store the wrapping 16-bit sum and leave it in AX. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_INCREMENT = 6,
    ARG_RECORD = 8,
    PR_CHARACTER_ENCUMBRANCE = 0x102  /* Resolved: PR_CHARACTER_ENCUMBRANCE - Character encumbrance word incremented by the caller amount. */
};

static void ovl_007f_003a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_ENCUMBRANCE);
    c->ax = add16(c, c->ax, frame_word(m, c, ARG_INCREMENT));
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_ENCUMBRANCE);

    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_add_to_character_encumbrance, 0x003Au, ovl_007f_003a)
