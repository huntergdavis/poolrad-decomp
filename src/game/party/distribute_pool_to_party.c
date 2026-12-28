/* OVL_007F_063A: distribute shares to party members, then revisit the list.
 * Only a strictly positive signed 32-bit total reaches both divisions by
 * the status count. A zero total or negative high word stores a zero share
 * and remainder without division. Resource loops stop when the reread byte
 * index equals 6 ascending or 0 descending (normally seven iterations).
 * No arguments or scalar result. Replace totals with zero-extended leftovers. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(05E0)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 0A76)
DOS16_CALL_NEAR(0054)
DOS16_CALL_NEAR(003A)
DOS16_CALL_NEAR(0000)

enum {
    MEMBER_SEG = -2,
    MEMBER_OFF = -4,
    STATUS_COUNT = -9,
    LOCAL_A = -0xA,   /* UNKNOWN: LOCAL_A - byte cleared before the count, not read directly. */
    AMOUNT = -0xC,
    SHARES = -0x1A,
    REMAINING = -0x28,
    RESOURCE_INDEX = -0x29,
    MEMBER_STATUS = 0x84,
    NEXT_OFF = 0x104,
    NEXT_SEG = 0x106,
    PARTY_HEAD_OFF = 0x5D96,
    PARTY_HEAD_SEG = 0x5D98,
    PR_CHARACTER_ENCUMBRANCE = 0x102, /* Resolved: PR_CHARACTER_ENCUMBRANCE - Current party member encumbrance word subtracted from the second-pass limit. */
    RESOURCE_WORDS = 0x88,
    RESOURCE_TOTALS = 0x67F4,
    LAST_RESOURCE = 6,
    RESOURCE_BYTES = 14,
    DS_6DC0 = 0x6DC0  /* UNKNOWN: DS_6DC0 - byte cleared before the final pass, set to 1 on a nonzero total reread. */
};

static void start_party_walk(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFF);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);
}

static bool have_member(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, MEMBER_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEG));
    return c->ax != 0;
}

static void advance_member(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFF), NEXT_OFF, NEXT_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);
}

static void select_resource_total(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, RESOURCE_INDEX));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
}

static uint16_t member_resource_address(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, RESOURCE_INDEX));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + RESOURCE_WORDS);
}

/* Each use of either local array reads and sign-extends the index again. */
static uint16_t local_resource_address(machine *m, cpu *c, int array)
{
    set_al(c, frame_byte(m, c, RESOURCE_INDEX));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    return frame_address(c, array + c->di);
}

static uint16_t local_amount(machine *m, cpu *c, int array)
{
    uint16_t address = local_resource_address(m, c, array);
    return rd16(m, c->ss, address);
}

static void store_local_dx(machine *m, cpu *c, int array)
{
    uint16_t address = local_resource_address(m, c, array);
    wr16(m, c->ss, address, c->dx);
}

static void zero_local_amount(machine *m, cpu *c, int array)
{
    uint16_t address = local_resource_address(m, c, array);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, address, c->ax);
}

static bool next_resource(machine *m, cpu *c)
{
    uint8_t index = frame_byte(m, c, RESOURCE_INDEX);
    cmp8(c, index, LAST_RESOURCE);
    if (index == LAST_RESOURCE)
        return false;
    frame_store8(m, c, RESOURCE_INDEX, inc8(c, frame_byte(m, c, RESOURCE_INDEX)));
    return true;
}

static bool previous_resource(machine *m, cpu *c)
{
    uint8_t index = frame_byte(m, c, RESOURCE_INDEX);
    cmp8(c, index, 0);
    if (index == 0)
        return false;
    frame_store8(m, c, RESOURCE_INDEX, dec8(c, frame_byte(m, c, RESOURCE_INDEX)));
    return true;
}

static bool clear_resource_array(machine *m, cpu *c, int array, uint16_t return_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, array));
    push_word_arg(m, c, RESOURCE_BYTES);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, return_ip);  /* SYSTEM FillChar */
}

static bool total_is_positive(machine *m, cpu *c)
{
    select_resource_total(m, c);
    uint16_t high = rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di + 2));
    cmp16(c, high, 0);
    if ((int16_t)high != 0)
        return (int16_t)high > 0;

    uint16_t low = rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di));
    cmp16(c, low, 0);
    return low != 0;
}

static bool divide_total_by_count(machine *m, cpu *c, uint16_t return_ip)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, STATUS_COUNT));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    select_resource_total(m, c);
    c->ax = rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di));
    c->dx = rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di + 2));
    /* SYSTEM signed LongInt division stops with a divide error if the
     * count reread for this call is zero (callees.txt). */
    return call_0AF8_0A76(m, c, return_ip);
}

static bool split_resource(machine *m, cpu *c)
{
    if (!total_is_positive(m, c)) {
        zero_local_amount(m, c, SHARES);
        zero_local_amount(m, c, REMAINING);
        return true;
    }

    /* Use the low quotient word from the first division, then divide again for CX. */
    if (!divide_total_by_count(m, c, 0x06BF))
        return false;
    c->dx = c->ax;
    store_local_dx(m, c, SHARES);

    if (!divide_total_by_count(m, c, 0x06EE))
        return false;
    c->ax = c->cx;
    c->dx = c->bx;
    c->dx = c->ax;
    store_local_dx(m, c, REMAINING);
    return true;
}

static bool prepare_shares(machine *m, cpu *c)
{
    frame_store8(m, c, LOCAL_A, 0);
    if (!call_near_05E0(m, c, 0x0655))
        return false;
    frame_store8(m, c, STATUS_COUNT, get_al(c));  /* Status 0 or B3h. */
    if (!clear_resource_array(m, c, SHARES, 0x0669))
        return false;
    if (!clear_resource_array(m, c, REMAINING, 0x067A))
        return false;

    frame_store8(m, c, RESOURCE_INDEX, 0);
    do {
        if (!split_resource(m, c))
            return false;
    } while (next_resource(m, c));
    return true;
}

static void push_member_and_resource(machine *m, cpu *c, int array)
{
    push_frame_far_pointer(m, c, (uint16_t)MEMBER_OFF);
    push16(m, c, local_amount(m, c, array));
}

static bool check_amount(machine *m, cpu *c, int array, uint16_t return_ip)
{
    push_member_and_resource(m, c, array);
    dos16_push_ss_di_offset(m, c, frame_address(c, AMOUNT));
    /* +0054 takes the member, a word and an out address. It calls +0000
     * for the record's class value (callees.txt). AL selects the path;
     * the exact test is unknown. */
    return call_near_0054(m, c, return_ip);
}

/* +003A adds the supplied word to the member's +0102h field. */
static bool add_amount_to_record(machine *m, cpu *c, uint16_t return_ip)
{
    push_frame_far_pointer(m, c, (uint16_t)MEMBER_OFF);
    push_frame_word(m, c, (uint16_t)AMOUNT);
    return call_near_003A(m, c, return_ip);
}

static void store_member_dx(machine *m, cpu *c)
{
    uint16_t address = member_resource_address(m, c);
    wr16(m, c->es, address, c->dx);
}

static void add_amount_to_member_resource(machine *m, cpu *c)
{
    uint16_t address = member_resource_address(m, c);
    c->ax = rd16(m, c->es, address);
    c->ax = add16(c, c->ax, frame_word(m, c, AMOUNT));
    c->dx = c->ax;
    store_member_dx(m, c);
}

static bool give_adjusted_share(machine *m, cpu *c)
{
    add_amount_to_member_resource(m, c);

    /* Retain the difference between the scheduled share and the out word. */
    c->dx = local_amount(m, c, SHARES);
    c->ax = local_amount(m, c, REMAINING);
    c->ax = add16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, frame_word(m, c, AMOUNT));
    c->dx = c->ax;
    store_local_dx(m, c, REMAINING);
    return add_amount_to_record(m, c, 0x086F);
}

static bool give_full_share_and_test_skip(machine *m, cpu *c)
{
    uint16_t address = member_resource_address(m, c);
    c->dx = rd16(m, c->es, address);
    c->ax = local_amount(m, c, SHARES);
    c->ax = add16(c, c->ax, c->dx);
    c->dx = c->ax;
    store_member_dx(m, c);
    push_member_and_resource(m, c, SHARES);
    if (!call_near_003A(m, c, 0x07AB))
        return false;

    uint16_t remaining = local_amount(m, c, REMAINING);
    cmp16(c, remaining, 0);
    if (remaining == 0)
        return true;
    if (!check_amount(m, c, REMAINING, 0x07D3))
        return false;
    return test_al(m, c) != 0;
}

static bool give_one_extra(machine *m, cpu *c)
{
    uint16_t address = member_resource_address(m, c);
    c->ax = rd16(m, c->es, address);
    c->ax = inc16(c, c->ax);
    c->dx = c->ax;
    store_member_dx(m, c);
    push_frame_far_pointer(m, c, (uint16_t)MEMBER_OFF);
    push_word_arg(m, c, 1);
    if (!call_near_003A(m, c, 0x0808))
        return false;

    address = local_resource_address(m, c, REMAINING);
    wr16(m, c->ss, address, dec16(c, rd16(m, c->ss, address)));
    return true;
}

static bool give_share(machine *m, cpu *c)
{
    if (!check_amount(m, c, SHARES, 0x0760))
        return false;
    if (test_al(m, c) != 0)
        return give_adjusted_share(m, c);

    /* A stopped call is distinct from a zero AL allowing one extra unit. */
    bool skip_extra = give_full_share_and_test_skip(m, c);
    if (m->status != PR_DOS16_OK)
        return false;
    return skip_extra || give_one_extra(m, c);
}

static bool distribute_shares(machine *m, cpu *c)
{
    while (have_member(m, c)) {
        /* This pass uses an unsigned status bound, not +05E0's count predicate. */
        c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
        uint8_t status = rd8(m, c->es, (uint16_t)(c->di + MEMBER_STATUS));
        cmp8(c, status, 0x80);
        if (status < 0x80) {
            frame_store8(m, c, RESOURCE_INDEX, LAST_RESOURCE);
            do {
                if (!give_share(m, c))
                    return false;
            } while (previous_resource(m, c));
        }
        advance_member(m, c);
    }
    return true;
}

static bool give_all_remaining(machine *m, cpu *c)
{
    c->dx = local_amount(m, c, REMAINING);
    uint16_t address = member_resource_address(m, c);
    c->ax = rd16(m, c->es, address);
    c->ax = add16(c, c->ax, c->dx);
    c->dx = c->ax;
    store_member_dx(m, c);
    push_member_and_resource(m, c, REMAINING);
    if (!call_near_003A(m, c, 0x0981))
        return false;
    zero_local_amount(m, c, REMAINING);
    return true;
}

static bool give_from_remainder(machine *m, cpu *c)
{
    /* +0000 returns the resident result plus 1500. The difference wraps as a word. */
    push_frame_far_pointer(m, c, (uint16_t)MEMBER_OFF);
    if (!call_near_0000(m, c, 0x08CA))
        return false;
    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
    c->ax = sub16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + PR_CHARACTER_ENCUMBRANCE)));
    frame_store16(m, c, AMOUNT, c->ax);
    uint16_t amount = frame_word(m, c, AMOUNT);
    cmp16(c, amount, 0);
    if (amount == 0)
        return true;

    c->ax = local_amount(m, c, REMAINING);
    amount = frame_word(m, c, AMOUNT);
    cmp16(c, c->ax, amount);
    if (c->ax <= amount)
        return give_all_remaining(m, c);

    add_amount_to_member_resource(m, c);
    if (!add_amount_to_record(m, c, 0x0920))
        return false;
    c->ax = local_amount(m, c, REMAINING);
    c->ax = sub16(c, c->ax, frame_word(m, c, AMOUNT));
    c->dx = c->ax;
    store_local_dx(m, c, REMAINING);
    return true;
}

static bool distribute_remainders(machine *m, cpu *c)
{
    frame_store8(m, c, RESOURCE_INDEX, LAST_RESOURCE);
    do {
        uint16_t remaining = local_amount(m, c, REMAINING);
        cmp16(c, remaining, 0);
        if (remaining == 0)
            continue;

        /* Scan the entire list, even if an earlier member took the last unit. */
        start_party_walk(m, c);
        while (have_member(m, c)) {
            if (!give_from_remainder(m, c))
                return false;
            advance_member(m, c);
        }
    } while (previous_resource(m, c));
    return true;
}

static void publish_remainders(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_6DC0, 0);
    frame_store8(m, c, RESOURCE_INDEX, 0);
    do {
        c->ax = local_amount(m, c, REMAINING);
        c->dx = xor16(c, c->dx, c->dx);
        c->cx = c->ax;
        c->bx = c->dx;
        select_resource_total(m, c);
        wr16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di), c->cx);
        wr16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di + 2), c->bx);

        select_resource_total(m, c);
        c->ax = rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di));
        c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di + 2)));
        if (c->ax != 0)
            wr8(m, c->ds, DS_6DC0, 1);
    } while (next_resource(m, c));
}

static void ovl_007f_063a(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x2A);
    start_party_walk(m, c);
    if (!prepare_shares(m, c))
        return;
    if (!distribute_shares(m, c))
        return;
    if (!distribute_remainders(m, c))
        return;
    publish_remainders(m, c);
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_distribute_pool_to_party, 0x063Au, ovl_007f_063a)
