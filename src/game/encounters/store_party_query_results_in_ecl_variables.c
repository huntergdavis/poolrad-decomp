/* OVL_001C_13D7: store four party aggregates for OVL_001C_1435.
 * The sole argument is the caller's BP. Its frame supplies four ECL
 * destinations and four byte values; only the last is signed.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 0052)

enum {
    CALLER_BP = 6,

    /* Offsets from the caller's BP, not this procedure's BP. */
    DESTINATION_1 = -0x13,
    DESTINATION_2 = -0x15,
    DESTINATION_3 = -0x17,
    DESTINATION_4 = -0x19,
    MINIMUM = -0x11,
    MAXIMUM = -0x10,
    MEAN = -0xF,
    EFFECT_RESULT = -0xA,
};

enum extension { ZERO_EXTEND, SIGN_EXTEND };

static bool store_aggregate(machine *m, cpu *c, int destination, int field,
                            enum extension extend, uint16_t return_ip)
{
    c->di = frame_word(m, c, CALLER_BP);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->di + destination)));

    c->di = frame_word(m, c, CALLER_BP);
    uint8_t value = rd8(m, c->ss, (uint16_t)(c->di + field));
    if (extend == SIGN_EXTEND) {
        set_al(c, value);
        cbw(c);
        push16(m, c, c->ax);
    } else {
        push_zero_extended_byte(m, c, value);
    }
    return call_002B_0052(m, c, return_ip);
}

static void ovl_001c_13d7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* 1435 clears all three statistics on the effect lookup path.
     * Both statistics paths leave EFFECT_RESULT at its initial zero. */
    if (!store_aggregate(m, c, DESTINATION_1, MINIMUM, ZERO_EXTEND, 0x13F0))
        return;
    if (!store_aggregate(m, c, DESTINATION_2, MAXIMUM, ZERO_EXTEND, 0x1406))
        return;
    if (!store_aggregate(m, c, DESTINATION_3, MEAN, ZERO_EXTEND, 0x141C))
        return;
    if (!store_aggregate(m, c, DESTINATION_4, EFFECT_RESULT, SIGN_EXTEND, 0x1431))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_store_party_query_results_in_ecl_variables, 0x13D7u, ovl_001c_13d7)
