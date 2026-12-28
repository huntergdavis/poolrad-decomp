/* OVL_009E_10E4: Two word arguments. AX = zero_extend(byte at BP+8) + 100,
 * except when that byte is 0x12: then AX = zero_extend(byte at BP+6) + 1.
 * Only AL is reloaded from the local; both sums can carry into AH. */
/* UNKNOWN: purpose - the second input byte selects which sum to return. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_6 = 6, /* UNKNOWN: ARG_6 - low byte widened with zero, then incremented on the 0x12 path. */
    ARG_8 = 8, /* UNKNOWN: ARG_8 - low byte widened with zero for the default sum and reread for the test. */
    RESULT_BYTE = -1,
};

static void ovl_009e_10e4(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_8));
    c->ax = add16(c, c->ax, 100);
    frame_store8(m, c, RESULT_BYTE, get_al(c));

    uint8_t selector = frame_byte(m, c, ARG_8);
    cmp8(c, selector, 0x12);
    if (selector == 0x12) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_6));
        c->ax = inc16(c, c->ax);
        frame_store8(m, c, RESULT_BYTE, get_al(c));
    }

    /* Retain any carry into AH from the selected sum. */
    set_al(c, frame_byte(m, c, RESULT_BYTE));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_encode_byte_pair_with_12h_selector, 0x10E4u, ovl_009e_10e4)
