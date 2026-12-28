/* OVL_007F_0508: add resource words from members with status 0 or B3h
 * to the shared 32-bit totals. Stop when the byte counter reread after
 * +0020 equals 6 (normally seven iterations), then clear 14 member bytes.
 * No arguments or scalar result; updates the records, totals and DS:6DC0. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0020)
DOS16_CALL_FAR(0AF8, 16A8)

enum {
    MEMBER_SEG = -2,
    MEMBER_OFF = -4,
    RESOURCE_COUNTER = -5,
    RESOURCE_INDEX = -6,
    MEMBER_STATUS = 0x84,
    NEXT_OFF = 0x104,
    NEXT_SEG = 0x106,
    PARTY_HEAD_OFF = 0x5D96,
    PARTY_HEAD_SEG = 0x5D98,
    RESOURCE_WORDS = 0x88,
    RESOURCE_TOTALS = 0x67F4,
    LAST_RESOURCE = 6,
    RESOURCE_BYTES = 14,
    DS_6DC0 = 0x6DC0  /* UNKNOWN: DS_6DC0 - byte set to 1 before the first null check, even for an empty list. */
};

static bool matches_transfer_status(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
    uint8_t status = rd8(m, c->es, (uint16_t)(c->di + MEMBER_STATUS));
    cmp8(c, status, 0);
    if (status == 0)
        return true;

    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
    status = rd8(m, c->es, (uint16_t)(c->di + MEMBER_STATUS));
    cmp8(c, status, 0xB3);
    return status == 0xB3;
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

static bool collect_resource(machine *m, cpu *c)
{
    select_resource_total(m, c);
    c->cx = rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di));
    c->bx = rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di + 2));

    /* Add the zero-extended member word to the low and high words of the total. */
    uint16_t address = member_resource_address(m, c);
    c->ax = rd16(m, c->es, address);
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    c->cx = c->ax;
    c->bx = c->dx;
    select_resource_total(m, c);
    wr16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di), c->cx);
    wr16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di + 2), c->bx);

    /* Record subtraction takes the member and the amount reread after both stores. */
    push_frame_far_pointer(m, c, (uint16_t)MEMBER_OFF);
    address = member_resource_address(m, c);
    push16(m, c, rd16(m, c->es, address));
    return call_near_0020(m, c, 0x05AB);
}

static bool collect_and_clear_member(machine *m, cpu *c)
{
    frame_store8(m, c, RESOURCE_COUNTER, 0);
    for (;;) {
        set_al(c, frame_byte(m, c, RESOURCE_COUNTER));
        frame_store8(m, c, RESOURCE_INDEX, get_al(c));
        if (!collect_resource(m, c))
            return false;

        uint8_t index = frame_byte(m, c, RESOURCE_COUNTER);
        cmp8(c, index, LAST_RESOURCE);
        if (index == LAST_RESOURCE)
            break;
        frame_store8(m, c, RESOURCE_COUNTER, inc8(c, frame_byte(m, c, RESOURCE_COUNTER)));
    }

    /* SYSTEM FillChar clears the whole array, not the words one at a time. */
    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFF));
    c->di = add16(c, c->di, RESOURCE_WORDS);
    push_far_pointer(m, c, c->es, c->di);
    push_word_arg(m, c, RESOURCE_BYTES);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, 0x05C6);
}

static void ovl_007f_0508(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFF);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);
    wr8(m, c->ds, DS_6DC0, 1);

    for (;;) {
        c->ax = frame_word(m, c, MEMBER_OFF);
        c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEG));
        if (c->ax == 0)
            break;
        if (matches_transfer_status(m, c) && !collect_and_clear_member(m, c))
            return;

        /* Follow the link only after the member's resource writes. */
        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFF), NEXT_OFF, NEXT_SEG);
        frame_store16(m, c, MEMBER_OFF, c->ax);
        frame_store16(m, c, MEMBER_SEG, c->dx);
    }
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_pool_and_clear_eligible_party_resources, 0x0508u, ovl_007f_0508)
