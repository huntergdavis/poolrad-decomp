/* OVL_001C_1629: ECL PARTY SURPRISE. No stack arguments.
 * Scan the whole party for a byte at +2F equal to 4 or 10.
 * Store the match byte and the zero-initialized second result at the
 * raw addresses from operands 1 and 2, respectively.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0052)

enum {
    PARTY_HEAD_OFF = 0x5D96,
    PARTY_HEAD_SEG = 0x5D98,
    NEXT_MEMBER_OFF = 0x104,
    NEXT_MEMBER_SEG = 0x106,
    PR_CHARACTER_CLASS_CODE = 0x2F, /* Resolved: PR_CHARACTER_CLASS_CODE - Party character class-selection code in ECL 22h match test. */
    SLOT_1_LOW = 0x7086,
    SLOT_1_HIGH = 0x7046,
    SLOT_2_LOW = 0x7087,
    SLOT_2_HIGH = 0x7047,
    MEMBER = -4,
    MATCH_FOUND = -5,
    SECOND_RESULT = -6, /* Starts at zero; no later assignment in this body. */
    MATCH_MIRROR = -7,  /* Mirrors MATCH_FOUND; only written in this body. */
    DESTINATION_1 = -9,
    DESTINATION_2 = -0xB,
};

static bool load_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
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

static bool store_local_byte(machine *m, cpu *c, int address_at,
                             int value_at, uint16_t return_ip)
{
    push_frame_word(m, c, (uint16_t)address_at);
    push_zero_extended_byte(m, c, frame_byte(m, c, value_at));
    return call_002B_0052(m, c, return_ip);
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

static bool member_byte_equals(machine *m, cpu *c, uint8_t expected)
{
    c->di = les(m, c, c->ss, frame_address(c, MEMBER));
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLASS_CODE));
    cmp8(c, value, expected);
    return value == expected;
}

static void scan_party(machine *m, cpu *c)
{
    start_party_scan(m, c, MEMBER);
    frame_store8(m, c, MATCH_FOUND, 0);
    frame_store8(m, c, SECOND_RESULT, 0);
    frame_store8(m, c, MATCH_MIRROR, 0);

    while (frame_has_pointer(m, c, MEMBER)) {
        /* A miss on 4 causes a fresh read for the comparison with 10. */
        if (member_byte_equals(m, c, 4) || member_byte_equals(m, c, 10)) {
            frame_store8(m, c, MATCH_FOUND, 1);
            frame_store8(m, c, MATCH_MIRROR, 1);
        }
        next_party_member(m, c, MEMBER);
    }
}

static void ovl_001c_1629(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);
    if (!load_operands(m, c, 2, 0x1637))
        return;
    scan_party(m, c);

    /* Capture both destinations before either store, even if they coincide. */
    if (!read_destination(m, c, SLOT_1_LOW, SLOT_1_HIGH, DESTINATION_1, 0x1696))
        return;
    if (!read_destination(m, c, SLOT_2_LOW, SLOT_2_HIGH, DESTINATION_2, 0x16A6))
        return;
    if (!store_local_byte(m, c, DESTINATION_1, MATCH_FOUND, 0x16B7))
        return;
    if (!store_local_byte(m, c, DESTINATION_2, SECOND_RESULT, 0x16C5))
        return;

    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_store_party_byte_2f_match_results, 0x1629u, ovl_001c_1629)
