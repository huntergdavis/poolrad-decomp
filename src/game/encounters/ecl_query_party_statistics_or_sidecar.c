/* OVL_001C_1435: ECL party statistics. No stack arguments.
 * Operands 1 and 2 select a statistic or an effect search and supply the key.
 * Store minimum, maximum, mean and effect result via operands 3 through 6;
 * the unused results are zero. Other selectors make no stores.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_NEAR(13D7)

enum {
    PARTY_HEAD_OFF = 0x5D96,
    PARTY_HEAD_SEG = 0x5D98,
    NEXT_MEMBER_OFF = 0x104,
    NEXT_MEMBER_SEG = 0x106,
    PR_MEMBER_DERIVED_ENTRY_THREE = 0x79,   /* Resolved: PR_MEMBER_DERIVED_ENTRY_THREE - Derived member-table entry three aggregated for ECL selector 6BA7h. */
    PR_CHARACTER_MOVEMENT_RATE = 0x11C, /* Resolved: PR_CHARACTER_MOVEMENT_RATE - Working character movement byte aggregated by ECL selector 6C1Bh. */
    SLOT_1_TAG = 0x7006,
    SLOT_1_LOW = 0x7086,
    SLOT_1_HIGH = 0x7046,
    SLOT_3_LOW = 0x7088,
    SLOT_3_HIGH = 0x7048,
    SLOT_4_LOW = 0x7089,
    SLOT_4_HIGH = 0x7049,
    SLOT_5_LOW = 0x708A,
    SLOT_5_HIGH = 0x704A,
    SLOT_6_LOW = 0x708B,
    SLOT_6_HIGH = 0x704B,

    SELECTOR = -2,
    SUM = -4,
    EFFECT_KEY = -5,
    MEMBER = -9,
    EFFECT_RESULT = -0xA,
    PR_EFFECT_CURSOR = -0xE, /* Resolved: PR_EFFECT_CURSOR - address passed to effect_list_find, not read here */
    MEAN = -0xF,
    MAXIMUM = -0x10,
    MINIMUM = -0x11,
    DESTINATION_1 = -0x13,
    DESTINATION_2 = -0x15,
    DESTINATION_3 = -0x17,
    DESTINATION_4 = -0x19,
    COUNT = -0x1A,
};

static bool load_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool read_slot(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    push_byte_arg(m, c, slot);
    return call_002B_0025(m, c, return_ip);
}

static bool pack_operand_word(machine *m, cpu *c, uint16_t low_at,
                              uint16_t high_at, uint16_t return_ip)
{
    push_byte_arg(m, c, rd8(m, c->ds, low_at));
    push_byte_arg(m, c, rd8(m, c->ds, high_at));
    return call_002B_004D(m, c, return_ip);
}

static bool read_destination(machine *m, cpu *c, uint16_t low_at, uint16_t high_at,
                             int destination_at, uint16_t return_ip)
{
    if (!pack_operand_word(m, c, low_at, high_at, return_ip))
        return false;
    frame_store16(m, c, destination_at, c->ax);
    return true;
}

static void start_party_scan(machine *m, cpu *c, int member_at)
{
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFF);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEG);
    frame_store16(m, c, member_at, c->ax);
    frame_store16(m, c, member_at + 2, c->dx);
}

static bool frame_has_pointer(machine *m, cpu *c, int pointer_at)
{
    c->ax = frame_word(m, c, pointer_at);
    c->ax = or16(c, c->ax, frame_word(m, c, pointer_at + 2));
    return c->ax != 0;
}

static void next_party_member(machine *m, cpu *c, int member_at)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, member_at),
                            NEXT_MEMBER_OFF, NEXT_MEMBER_SEG);
    frame_store16(m, c, member_at, c->ax);
    frame_store16(m, c, member_at + 2, c->dx);
}

static bool read_query(machine *m, cpu *c)
{
    /* A variable reference selects by its raw word, not by its value. */
    uint8_t tag = rd8(m, c->ds, SLOT_1_TAG);
    cmp8(c, tag, 1);
    if (tag == 1) {
        if (!pack_operand_word(m, c, SLOT_1_LOW, SLOT_1_HIGH, 0x1468))
            return false;
    } else if (!read_slot(m, c, 1, 0x1475)) {
        return false;
    }
    frame_store16(m, c, SELECTOR, c->ax);

    if (!read_slot(m, c, 2, 0x1480))
        return false;
    frame_store8(m, c, EFFECT_KEY, get_al(c));

    return read_destination(m, c, SLOT_3_LOW, SLOT_3_HIGH, DESTINATION_1, 0x1490)
        && read_destination(m, c, SLOT_4_LOW, SLOT_4_HIGH, DESTINATION_2, 0x14A0)
        && read_destination(m, c, SLOT_5_LOW, SLOT_5_HIGH, DESTINATION_3, 0x14B0)
        && read_destination(m, c, SLOT_6_LOW, SLOT_6_HIGH, DESTINATION_4, 0x14C0);
}

static bool store_party_results(machine *m, cpu *c, uint16_t return_ip)
{
    push16(m, c, c->bp);
    return call_near_13D7(m, c, return_ip);
}

static bool find_member_effect(machine *m, cpu *c)
{
    push_frame_far_pointer(m, c, (uint16_t)MEMBER);
    push_byte_arg(m, c, frame_byte(m, c, EFFECT_KEY));
    dos16_push_ss_di_offset(m, c, frame_address(c, PR_EFFECT_CURSOR));
    if (!call_00BA_2199(m, c, 0x14FE))
        return false;
    frame_store8(m, c, EFFECT_RESULT, get_al(c));
    return true;
}

static void clear_statistics(machine *m, cpu *c)
{
    /* The search reuses the count as a one-based index over min, max, mean. */
    frame_store8(m, c, COUNT, 1);
    for (;;) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, COUNT));
        c->di = c->ax;
        frame_store8(m, c, MINIMUM + c->di - 1, 0);

        uint8_t index = frame_byte(m, c, COUNT);
        cmp8(c, index, 3);
        if (index == 3)
            return;
        frame_store8(m, c, COUNT, inc8(c, frame_byte(m, c, COUNT)));
    }
}

static bool search_effects(machine *m, cpu *c)
{
    while (frame_has_pointer(m, c, MEMBER)) {
        uint8_t result = frame_byte(m, c, EFFECT_RESULT);
        cmp8(c, result, 0);
        if (result != 0)
            break;

        if (!find_member_effect(m, c))
            return false;
        next_party_member(m, c, MEMBER);
    }
    clear_statistics(m, c);
    return store_party_results(m, c, 0x1535);
}

static void include_member(machine *m, cpu *c, uint16_t field)
{
    frame_store8(m, c, COUNT, inc8(c, frame_byte(m, c, COUNT)));

    /* Each comparison, replacement and addition fetches the member byte anew. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER), field);
    uint8_t minimum = frame_byte(m, c, MINIMUM);
    cmp8(c, get_al(c), minimum);
    if (get_al(c) < minimum) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER), field);
        frame_store8(m, c, MINIMUM, get_al(c));
    }

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER), field);
    uint8_t maximum = frame_byte(m, c, MAXIMUM);
    cmp8(c, get_al(c), maximum);
    if (get_al(c) > maximum) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER), field);
        frame_store8(m, c, MAXIMUM, get_al(c));
    }

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER), field);
    clear_ah(c);
    frame_store16(m, c, SUM, add16(c, frame_word(m, c, SUM), c->ax));
}

static bool collect_statistics(machine *m, cpu *c, uint16_t field, uint16_t return_ip)
{
    while (frame_has_pointer(m, c, MEMBER)) {
        include_member(m, c, field);
        next_party_member(m, c, MEMBER);
    }

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, COUNT));
    c->cx = c->ax;
    c->ax = frame_word(m, c, SUM);
    c->dx = xor16(c, c->dx, c->dx);
    /* At 15A1 or 161B, the original stops with a divide error when COUNT is 0
     * (empty party or byte count wrap). dos16.h does not model that stop. */
    div16(c, c->cx);
    frame_store8(m, c, MEAN, get_al(c));
    return store_party_results(m, c, return_ip);
}

static bool run_query(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, SUM, c->ax);
    frame_store8(m, c, COUNT, 0);
    frame_store8(m, c, MINIMUM, 0xFF);
    frame_store8(m, c, MAXIMUM, 0);

    c->ax = frame_word(m, c, SELECTOR);
    cmp16(c, c->ax, 0);
    if (c->ax == 0)
        return search_effects(m, c);
    cmp16(c, c->ax, 0x6BA7);
    if (c->ax == 0x6BA7)
        /* divisor 0 (empty party): original raises the divide error, C continues; not modelled, see dos16.h.
         * 6BA7: DIV CX at 15A1; byte-count wrap to zero is also excluded.
         * On CX=0 the C writes MEAN and attempts 13D7 (15A8); see #2449. */
        return collect_statistics(m, c, PR_MEMBER_DERIVED_ENTRY_THREE, 0x15AB);
    cmp16(c, c->ax, 0x6C1B);
    if (c->ax == 0x6C1B)
        /* divisor 0 (empty party): original raises the divide error, C continues; not modelled, see dos16.h.
         * 6C1B: DIV CX at 161B; byte-count wrap to zero is also excluded.
         * On CX=0 the C writes MEAN and attempts 13D7 (1622); see #2449. */
        return collect_statistics(m, c, PR_CHARACTER_MOVEMENT_RATE, 0x1625);
    return true;
}

static void ovl_001c_1435(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x1A);
    if (!load_operands(m, c, 6, 0x1443))
        return;
    start_party_scan(m, c, MEMBER);
    frame_store8(m, c, EFFECT_RESULT, 0);
    if (!read_query(m, c))
        return;
    if (!run_query(m, c))
        return;

    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_query_party_statistics_or_sidecar, 0x1435u, ovl_001c_1435)
