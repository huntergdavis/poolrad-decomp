/* OVL_0077_28BE: For the far record at BP+6, sum the products of
 * unsigned words and 32-bit weights, starting at index 0 and stopping
 * after index 4. Return (wrapping sum + 100) div weight[3] in DX:AX,
 * using signed LongInt division truncated toward zero. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0A5B)
DOS16_CALL_FAR(0AF8, 0A76)

#define long_multiply call_0AF8_0A5B
#define long_divide   call_0AF8_0A76

enum {
    ARG_RECORD = 6,
    QUOTIENT_HIGH = -2,
    QUOTIENT_LOW = -4,
    SUM_HIGH = -6,
    SUM_LOW = -8,
    INDEX = -9,
    /* Resolved: PR_CHARACTER_COIN_WORDS - First five character coin words used for weighted valuation. */
    PR_CHARACTER_COIN_WORDS = 0x88,
    /* Resolved: PR_COIN_WEIGHTS - table of 32-bit weights; entry 3 is also the divisor. */
    PR_COIN_WEIGHTS = 0x0D24,
    DIVISOR_LOW = PR_COIN_WEIGHTS + 3 * 4,
    DIVISOR_HIGH = DIVISOR_LOW + 2,
};

static void load_record_factor(machine *m, cpu *c)
{
    /* Sign-extend the byte index, but zero-extend the word into BX:CX. */
    set_al(c, frame_byte(m, c, INDEX));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = add16(c, c->di, c->ax);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_COIN_WORDS));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
}

static void load_weight(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, INDEX));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + PR_COIN_WEIGHTS));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + PR_COIN_WEIGHTS + 2));
}

static bool sum_weighted_words(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, SUM_LOW, c->ax);
    frame_store16(m, c, SUM_HIGH, c->ax);
    frame_store8(m, c, INDEX, 0);
    for (;;) {
        load_record_factor(m, c);
        load_weight(m, c);
        if (!long_multiply(m, c, 0x2902))
            return false;

        /* Carry from the low word feeds the high word of the running sum. */
        frame_store16(m, c, SUM_LOW, add16(c, frame_word(m, c, SUM_LOW), c->ax));
        frame_store16(m, c, SUM_HIGH, adc16(c, frame_word(m, c, SUM_HIGH), c->dx));
        uint8_t index = frame_byte(m, c, INDEX);
        cmp8(c, index, 4);
        if (index == 4)
            return true;
        frame_store8(m, c, INDEX, inc8(c, frame_byte(m, c, INDEX)));
    }
}

static void ovl_0077_28be(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    if (!sum_weighted_words(m, c))
        return;

    c->ax = frame_word(m, c, SUM_LOW);
    c->dx = frame_word(m, c, SUM_HIGH);
    c->ax = add16(c, c->ax, 100);
    c->dx = adc16(c, c->dx, 0);

    /* Fetch weight[3] again. A zero divisor takes the runtime's error path. */
    c->cx = rd16(m, c->ds, DIVISOR_LOW);
    c->bx = rd16(m, c->ds, DIVISOR_HIGH);
    if (!long_divide(m, c, 0x2927))
        return;
    frame_store16(m, c, QUOTIENT_LOW, c->ax);
    frame_store16(m, c, QUOTIENT_HIGH, c->dx);
    c->ax = frame_word(m, c, QUOTIENT_LOW);
    c->dx = frame_word(m, c, QUOTIENT_HIGH);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_compute_weighted_coin_word_value_with_offset, 0x28BEu, ovl_0077_28be)
