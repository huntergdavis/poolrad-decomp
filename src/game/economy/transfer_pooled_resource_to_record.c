/* OVL_007F_0A88: transfer a word amount from the pool selected by a
 * signed byte index to a far record. Test the class limit before clamping:
 * show a message on excess, otherwise debit the pool and update the indexed
 * record word and +0102h. No separate return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0054)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_NEAR(003A)

enum {
    ARG_INDEX = 6,
    ARG_AMOUNT = 8,
    ARG_RECORD = 0xA,
    LOC_REMAINING = -2,
    LOC_MESSAGE = -0xD,
    POOL_LOW = 0x67F4,
    POOL_HIGH = 0x67F6,
    PR_CHARACTER_RESOURCE_WORDS = 0x88, /* Resolved: PR_CHARACTER_RESOURCE_WORDS - Indexed character resource word credited from corresponding pool entry. */
};

/* +0054 supplies the limit test and remaining word. OVL_007F_0A88
 * documents +003A as adding to record+0102h and 1693 as displaying text. */
#define call_check_class_limit call_near_0054
#define call_add_to_field_102  call_near_003A
#define call_str_load          call_0AF8_0B0B
#define call_display_1693      call_00BA_1693

static void push_record_and_amount(machine *m, cpu *c)
{
    push_frame_far_pointer(m, c, ARG_RECORD);
    push_frame_word(m, c, ARG_AMOUNT);
}

static void load_pool_index(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ARG_INDEX));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
}

static bool amount_fits_pool(machine *m, cpu *c)
{
    load_pool_index(m, c);
    c->cx = rd16(m, c->ds, (uint16_t)(c->di + POOL_LOW));
    c->bx = rd16(m, c->ds, (uint16_t)(c->di + POOL_HIGH));
    c->ax = frame_word(m, c, ARG_AMOUNT);
    c->dx = xor16(c, c->dx, c->dx);

    /* Signed high words decide first; equal high words leave an unsigned test. */
    cmp16(c, c->dx, c->bx);
    if (c->dx != c->bx)
        return (int16_t)c->dx < (int16_t)c->bx;
    cmp16(c, c->ax, c->cx);
    return c->ax <= c->cx;
}

static void debit_pool(machine *m, cpu *c)
{
    /* Even for a negative pool, the replacement is just its low word. */
    if (!amount_fits_pool(m, c)) {
        load_pool_index(m, c);
        c->ax = rd16(m, c->ds, (uint16_t)(c->di + POOL_LOW));
        frame_store16(m, c, ARG_AMOUNT, c->ax);
    }

    c->ax = frame_word(m, c, ARG_AMOUNT);
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    load_pool_index(m, c);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + POOL_LOW));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + POOL_HIGH));
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    c->cx = c->ax;
    c->bx = c->dx;
    load_pool_index(m, c);
    wr16(m, c->ds, (uint16_t)(c->di + POOL_LOW), c->cx);
    wr16(m, c->ds, (uint16_t)(c->di + POOL_HIGH), c->bx);
}

static void load_indexed_record(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ARG_INDEX));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = add16(c, c->di, c->ax);
}

static bool transfer_from_pool(machine *m, cpu *c)
{
    debit_pool(m, c);
    load_indexed_record(m, c);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_RESOURCE_WORDS));
    c->ax = add16(c, c->ax, frame_word(m, c, ARG_AMOUNT));
    c->dx = c->ax;
    load_indexed_record(m, c);
    wr16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_RESOURCE_WORDS), c->dx);

    push_record_and_amount(m, c);
    return call_add_to_field_102(m, c, 0x0B54);
}

static void ovl_007f_0a88(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xE);
    push_record_and_amount(m, c);
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_REMAINING));
    if (!call_check_class_limit(m, c, 0x0AA0))
        return;

    if (test_al(m, c) != 0) {
        if (!dos16_call_copy_cs_literal_then_call(
                m, c, frame_address(c, LOC_MESSAGE), 0x0A7D,
                0x0AB3, call_str_load, 0x0AB8, call_display_1693))
            return;
    } else if (!transfer_from_pool(m, c)) {
        return;
    }
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_transfer_pooled_resource_to_record, 0x0A88u, ovl_007f_0a88)
