/* OVL_001C_0DEF: ECL AND/OR. No stack arguments.
 * Combine two slot words and keep the low byte. Pass it with zero to
 * 002B:0070, then store it zero-extended at operand 3's raw address.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0070)
DOS16_CALL_FAR(002B, 0052)

enum {
    ECL_OPCODE = 0x6F7F,
    AND_OPCODE = 0x2F,
    SLOT_3_LOW = 0x7088,
    SLOT_3_HIGH = 0x7048,
    LEFT_WORD = -6,
    RIGHT_WORD = -4,
    DESTINATION = -2,
    RESULT_BYTE = -7,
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

static bool store_local_byte(machine *m, cpu *c, int address_at,
                             int value_at, uint16_t return_ip)
{
    push_frame_word(m, c, (uint16_t)address_at);
    push_zero_extended_byte(m, c, frame_byte(m, c, value_at));
    return call_002B_0052(m, c, return_ip);
}

static bool load_bitwise_operands(machine *m, cpu *c)
{
    if (!load_operands(m, c, 3, 0x0DFD))
        return false;
    if (!read_slot(m, c, 1, 0x0E05))
        return false;
    frame_store16(m, c, LEFT_WORD, c->ax);
    if (!read_slot(m, c, 2, 0x0E10))
        return false;
    frame_store16(m, c, RIGHT_WORD, c->ax);

    if (!pack_operand_word(m, c, SLOT_3_LOW, SLOT_3_HIGH, 0x0E20))
        return false;
    frame_store16(m, c, DESTINATION, c->ax);
    return true;
}

static void combine_words(machine *m, cpu *c)
{
    uint8_t opcode = rd8(m, c->ds, ECL_OPCODE);
    cmp8(c, opcode, AND_OPCODE);
    c->ax = frame_word(m, c, LEFT_WORD);
    uint16_t right = frame_word(m, c, RIGHT_WORD);
    if (opcode == AND_OPCODE)
        c->ax = and16(c, c->ax, right);
    else
        c->ax = or16(c, c->ax, right);
    frame_store8(m, c, RESULT_BYTE, get_al(c));
}

static void ovl_001c_0def(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    if (!load_bitwise_operands(m, c))
        return;
    combine_words(m, c);

    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_zero_extended_byte(m, c, frame_byte(m, c, RESULT_BYTE));
    /* Resolved: pr_rec_ecl_compare_words - takes zero then the widened result; no return value used */
    if (!call_002B_0070(m, c, 0x0E4C))
        return;
    if (!store_local_byte(m, c, DESTINATION, RESULT_BYTE, 0x0E5A))
        return;

    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_bitwise_and_or, 0x0DEFu, ovl_001c_0def)
