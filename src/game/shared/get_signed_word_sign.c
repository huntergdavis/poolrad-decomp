/* OVL_03C2_0000: Return the sign of the signed word at BP+6.
 * AX is -1 (FFFFh), 0 or +1. RETF discards the argument word. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    SIGNED_INPUT = 6,
    SIGN_RESULT = -2
};

static uint16_t word_sign(machine *m, cpu *c)
{
    uint16_t input = frame_word(m, c, SIGNED_INPUT);
    cmp16(c, input, 0);
    if ((int16_t)input < 0)
        return 0xFFFF;

    /* The nonnegative path tests the argument again, not the saved value. */
    input = frame_word(m, c, SIGNED_INPUT);
    cmp16(c, input, 0);
    if ((int16_t)input > 0)
        return 1;

    c->ax = xor16(c, c->ax, c->ax);
    return c->ax;
}

static void ovl_03c2_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    frame_store16(m, c, SIGN_RESULT, word_sign(m, c));
    c->ax = frame_word(m, c, SIGN_RESULT);
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_get_signed_word_sign, 0x0000u, ovl_03c2_0000)
