/* OVL_007F_0203: add a word amount to the live member's +0090h and
 * +0102h words. If +0054 reports the class limit exceeded, show a
 * message, add only the remaining word, and put the difference in
 * the 32-bit pool at DS:6804h. No separate return value. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6804 - low word of pool entry 4, receives the excess. */
/* DS:6806 - high word of the same entry, includes carry and borrow. */

DOS16_CALL_NEAR(0054)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_NEAR(003A)

enum {
    ARG_AMOUNT = 6,
    LOC_REMAINING = -2,
    LOC_MESSAGE = -0x2A,
    PR_CHARACTER_PLATINUM_QUANTITY = 0x90, /* Resolved: PR_CHARACTER_PLATINUM_QUANTITY - Active character's platinum quantity word, credited by fixed-resource branch. */
};

/* +0054 supplies the limit test and remaining word. OVL_007F_0A88
 * documents +003A as adding to record+0102h and 1693 as displaying text. */
#define call_check_class_limit call_near_0054
#define call_add_to_field_102  call_near_003A
#define call_str_load          call_0AF8_0B0B
#define call_display_1693      call_00BA_1693

static bool credit_live_member(machine *m, cpu *c, int amount_slot, uint16_t return_ip)
{
    c->ax = frame_word(m, c, amount_slot);
    load_live_member(m, c);
    uint16_t offset = (uint16_t)(c->di + PR_CHARACTER_PLATINUM_QUANTITY);
    wr16(m, c->es, offset, add16(c, rd16(m, c->es, offset), c->ax));

    /* Reread both arguments after the first store, which may alias them. */
    push_live_member(m, c);
    push16(m, c, frame_word(m, c, amount_slot));
    return call_add_to_field_102(m, c, return_ip);
}

static void pool_excess(machine *m, cpu *c)
{
    /* Zero-extend both words: pool := (amount + pool) - remaining. */
    c->ax = frame_word(m, c, LOC_REMAINING);
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = frame_word(m, c, ARG_AMOUNT);
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, rd16(m, c->ds, PR_POOLED_COINS_PLATINUM_LOW));
    c->dx = adc16(c, c->dx, rd16(m, c->ds, PR_POOLED_COINS_PLATINUM_HIGH));
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    wr16(m, c->ds, PR_POOLED_COINS_PLATINUM_LOW, c->ax);
    wr16(m, c->ds, PR_POOLED_COINS_PLATINUM_HIGH, c->dx);
}

static void ovl_007f_0203(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x2A);
    push_live_member(m, c);
    push_frame_word(m, c, ARG_AMOUNT);
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_REMAINING));
    if (!call_check_class_limit(m, c, 0x021D))
        return;

    if (test_al(m, c) == 0) {
        if (!credit_live_member(m, c, ARG_AMOUNT, 0x028E))
            return;
    } else {
        if (!dos16_call_copy_cs_literal_then_call(
                m, c, frame_address(c, LOC_MESSAGE), 0x01DB,
                0x0230, call_str_load, 0x0235, call_display_1693))
            return;
        if (!credit_live_member(m, c, LOC_REMAINING, 0x0250))
            return;
        pool_excess(m, c);
    }
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_credit_active_record_and_pool_excess, 0x0203u, ovl_007f_0203)
