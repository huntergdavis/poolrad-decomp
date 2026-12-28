/* RES_00BA_0B73: pass the two caller words and an indexed byte to 2199.
 * Stop when the byte index reread after a call equals 4. Normally the
 * four calls use DS:286C through DS:286F.
 * Return AL = 1 if any call returned nonzero AL, otherwise 0. */
/* UNKNOWN: purpose - test bytes indexed from DS:286B, starting at index 1.
 * GUESS: a helplessness test; because the source filename in doc.md contains HELPLESS. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(2199)

enum {
    ARG_6 = 6,       /* UNKNOWN: ARG_6 - word passed to 2199 after ARG_8 */
    ARG_8 = 8,       /* UNKNOWN: ARG_8 - first word pushed for 2199 */
    LOCAL_ANY_MATCH = -1,
    LOCAL_INDEX = -2,
    LOCAL_6 = -6,    /* UNKNOWN: LOCAL_6 - four-byte area passed by address, never read here */
    DS_286B = 0x286B, /* UNKNOWN: DS_286B - base for the one-based byte index */
};

static bool test_table_entry(machine *m, cpu *c)
{
    push_frame_word(m, c, ARG_8);
    push_frame_word(m, c, ARG_6);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOCAL_INDEX));
    c->di = c->ax;
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_286B)));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOCAL_6));
    /* UNKNOWN: call_near_2199 - two words, zero-extended table byte and far local address; tests AL */
    return call_near_2199(m, c, 0x0BA1);
}

static void res_00ba_0b73(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    frame_store8(m, c, LOCAL_ANY_MATCH, 0);
    frame_store8(m, c, LOCAL_INDEX, 1);

    /* Latch a match but still make the remaining calls. */
    for (;;) {
        if (!test_table_entry(m, c))
            return;
        if (test_al(m, c) != 0)
            frame_store8(m, c, LOCAL_ANY_MATCH, 1);

        uint8_t index = frame_byte(m, c, LOCAL_INDEX);
        cmp8(c, index, 4);
        if (index == 4)
            break;
        frame_store8(m, c, LOCAL_INDEX, inc8(c, frame_byte(m, c, LOCAL_INDEX)));
    }
    set_al(c, frame_byte(m, c, LOCAL_ANY_MATCH));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_test_helplessness_effect_keys, 0x0B73u, res_00ba_0b73)
