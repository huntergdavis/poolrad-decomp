/* OVL_007F_00A8: copy seven LongInts from a far pointer; weight the first five.
 * On success, return (sum of products + 100) div weight[3] in DX:AX.
 * Products and sum wrap at 32 bits; division is signed and truncates. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(0AF8, 0A5B)
DOS16_CALL_FAR(0AF8, 0A76)

enum {
    ARG_VALUES = 6,
    RESULT_HIGH = -2,
    RESULT_LOW = -4,
    VALUES = -0x20,
    SUM_HIGH = -0x22,
    SUM_LOW = -0x24,
    TERM_INDEX = -0x25,
    WEIGHTS = 0x0D24,
    DIVISOR = WEIGHTS + 3 * 4
};

static void load_term_offset(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, TERM_INDEX));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
}

static bool accumulate_weighted_term(machine *m, cpu *c)
{
    load_term_offset(m, c);
    c->cx = rd16(m, c->ss, frame_address(c, VALUES + c->di));
    c->bx = rd16(m, c->ss, frame_address(c, VALUES + c->di + 2));
    load_term_offset(m, c);
    c->ax = rd16(m, c->ds, (uint16_t)(WEIGHTS + c->di));
    c->dx = rd16(m, c->ds, (uint16_t)(WEIGHTS + c->di + 2));

    /* SYSTEM LongInt multiply: DX:AX times BX:CX, low 32 bits in DX:AX. */
    if (!call_0AF8_0A5B(m, c, 0x00F9))
        return false;
    frame_store16(m, c, SUM_LOW, add16(c, frame_word(m, c, SUM_LOW), c->ax));
    frame_store16(m, c, SUM_HIGH, adc16(c, frame_word(m, c, SUM_HIGH), c->dx));
    return true;
}

static bool divide_adjusted_sum(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, SUM_LOW);
    c->dx = frame_word(m, c, SUM_HIGH);
    c->ax = add16(c, c->ax, 100);
    c->dx = adc16(c, c->dx, 0);

    /* Reread weight[3] for SYSTEM LongInt division: the stack can alias it. */
    c->cx = rd16(m, c->ds, DIVISOR);
    c->bx = rd16(m, c->ds, DIVISOR + 2);
    /* A zero divisor sends SYSTEM to its runtime-error target 00E2h
     * instead of returning a quotient (doc.md, Stops). */
    return call_0AF8_0A76(m, c, 0x011E);
}

static void ovl_007f_00a8(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x26);

    /* SYSTEM Move takes the source, the local destination and the byte count. */
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_VALUES));
    dos16_push_ss_di_offset(m, c, frame_address(c, VALUES));
    push_word_arg(m, c, 28);
    if (!call_0AF8_0A3F(m, c, 0x00C1))
        return;

    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, SUM_LOW, c->ax);
    frame_store16(m, c, SUM_HIGH, c->ax);
    frame_store8(m, c, TERM_INDEX, 0);
    for (;;) {
        if (!accumulate_weighted_term(m, c))
            return;

        uint8_t index = frame_byte(m, c, TERM_INDEX);
        cmp8(c, index, 4);
        if (index == 4)
            break;
        frame_store8(m, c, TERM_INDEX, inc8(c, frame_byte(m, c, TERM_INDEX)));
    }

    if (!divide_adjusted_sum(m, c))
        return;
    frame_store16(m, c, RESULT_LOW, c->ax);
    frame_store16(m, c, RESULT_HIGH, c->dx);
    c->ax = frame_word(m, c, RESULT_LOW);
    c->dx = frame_word(m, c, RESULT_HIGH);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_divide_adjusted_weighted_resource_sum, 0x00A8u, ovl_007f_00a8)
