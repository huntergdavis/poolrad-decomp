/* OVL_007D_03A3: normalize the seven words at DS:6DC2 in place.
 * If word 5 is nonzero afterwards, fold it into word 4, clear word 5
 * and cap word 4 at 99. No arguments or separate result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(02F2)

enum {
    DS_THRESHOLDS = 0x363A,
    DS_6DC2 = 0x6DC2, /* UNKNOWN: DS_6DC2 - seven words normalized by +02F2; units not established. */
    THRESHOLD_4 = DS_THRESHOLDS + 4 * 2,
    WORD_4 = DS_6DC2 + 4 * 2,
    WORD_5 = DS_6DC2 + 5 * 2,
    WORD_4_CAP = 99
};

static bool normalize_and_test_cap(machine *m, cpu *c)
{
    c->di = DS_6DC2;
    push_far_pointer(m, c, c->ds, c->di);
    if (!call_near_02F2(m, c, 0x03AF))
        return false;

    uint16_t carry = rd16(m, c->ds, WORD_5);
    cmp16(c, carry, 0);
    if (carry == 0)
        return true;

    /* Only the low word of the unsigned product enters the wrapping sum. */
    c->ax = rd16(m, c->ds, THRESHOLD_4);
    mul16(c, rd16(m, c->ds, WORD_5));
    wr16(m, c->ds, WORD_4, add16(c, rd16(m, c->ds, WORD_4), c->ax));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, WORD_5, c->ax);

    uint16_t sum = rd16(m, c->ds, WORD_4);
    cmp16(c, sum, WORD_4_CAP);
    return sum <= WORD_4_CAP;
}

static void ovl_007d_03a3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    bool within_cap_or_skipped = normalize_and_test_cap(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (!within_cap_or_skipped)
        wr16(m, c->ds, WORD_4, WORD_4_CAP);

    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_normalize_6dc2_words_and_cap_folded_word_four, 0x03A3u, ovl_007d_03a3)
