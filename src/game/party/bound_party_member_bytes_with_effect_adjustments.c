/* OVL_0025_1FB1: Find the unsigned byte range of party member field +11C.
 * Seed both bounds from the unadjusted head byte, then include each member's
 * effect-adjusted byte. Write through far pointers at BP+6 (min) and BP+A (max). */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 2199)

enum {
    MINIMUM_PTR = 6,
    MAXIMUM_PTR = 0xA,
    MEMBER_OFFSET = -4,
    MEMBER_SEGMENT = -2,
    EFFECT_CURSOR = -8,
    MEMBER_VALUE = -9,

    PARTY_HEAD_OFFSET = 0x5D96,
    PARTY_HEAD_SEGMENT = 0x5D98,
    NEXT_MEMBER_OFFSET = 0x104,
    NEXT_MEMBER_SEGMENT = 0x106,
    PR_CHARACTER_MOVEMENT_RATE = 0x11C, /* Resolved: PR_CHARACTER_MOVEMENT_RATE - Working movement-rate byte used to seed and update ECL party bounds. */
    DOUBLE_VALUE_KEY = 0x27,
    HALVE_VALUE_KEY = 0x2A
};

static void start_at_party_head(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFFSET);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEGMENT);
    frame_store16(m, c, MEMBER_OFFSET, c->ax);
    frame_store16(m, c, MEMBER_SEGMENT, c->dx);
}

static bool have_member(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, MEMBER_OFFSET);
    c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEGMENT));
    return c->ax != 0;
}

static void advance_member(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFFSET),
                            NEXT_MEMBER_OFFSET, NEXT_MEMBER_SEGMENT);
    frame_store16(m, c, MEMBER_OFFSET, c->ax);
    frame_store16(m, c, MEMBER_SEGMENT, c->dx);
}

/* The lookup reports a match in AL; false here means the call did not return normally. */
static bool find_member_effect(machine *m, cpu *c, uint8_t key, uint16_t return_ip)
{
    push_far_pointer_at_ss(m, c, frame_address(c, MEMBER_OFFSET));
    push_byte_arg(m, c, key);
    dos16_push_ss_di_offset(m, c, frame_address(c, EFFECT_CURSOR));
    return call_00BA_2199(m, c, return_ip);
}

static bool adjust_member_value(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER_OFFSET), PR_CHARACTER_MOVEMENT_RATE);
    frame_store8(m, c, MEMBER_VALUE, get_al(c));

    /* Doubling takes precedence. Only the low byte of the shifted word survives. */
    if (!find_member_effect(m, c, DOUBLE_VALUE_KEY, 0x2009))
        return false;
    if (test_al(m, c) != 0) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, MEMBER_VALUE));
        c->ax = shl16(c, c->ax, 1);
        frame_store8(m, c, MEMBER_VALUE, get_al(c));
        return true;
    }

    if (!find_member_effect(m, c, HALVE_VALUE_KEY, 0x202C))
        return false;
    if (test_al(m, c) != 0) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, MEMBER_VALUE));
        c->ax = shr16(c, c->ax, 1);
        frame_store8(m, c, MEMBER_VALUE, get_al(c));
    }
    return true;
}

/* The maximum store may alias the minimum, its pointer or the local value. */
static void extend_range(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, MEMBER_VALUE));
    c->di = les(m, c, c->ss, frame_address(c, MAXIMUM_PTR));
    uint8_t maximum = rd8(m, c->es, c->di);
    cmp8(c, get_al(c), maximum);
    if (get_al(c) > maximum) {
        set_al(c, frame_byte(m, c, MEMBER_VALUE));
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, MAXIMUM_PTR), 0);
    }

    set_al(c, frame_byte(m, c, MEMBER_VALUE));
    c->di = les(m, c, c->ss, frame_address(c, MINIMUM_PTR));
    uint8_t minimum = rd8(m, c->es, c->di);
    cmp8(c, get_al(c), minimum);
    if (get_al(c) < minimum) {
        set_al(c, frame_byte(m, c, MEMBER_VALUE));
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, MINIMUM_PTR), 0);
    }
}

static void ovl_0025_1fb1(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    start_at_party_head(m, c);

    /* Read the head separately for each bound, even for a nil head (0000:011C). */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER_OFFSET), PR_CHARACTER_MOVEMENT_RATE);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, MAXIMUM_PTR), 0);
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER_OFFSET), PR_CHARACTER_MOVEMENT_RATE);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, MINIMUM_PTR), 0);

    while (have_member(m, c)) {
        if (!adjust_member_value(m, c))
            return;
        extend_range(m, c);
        advance_member(m, c);
    }
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_bound_party_member_bytes_with_effect_adjustments, 0x1FB1u, ovl_0025_1fb1)
