/* OVL_001C_01A3: ECL arithmetic. No stack arguments. Decode slots 1 and 2
 * as words and store the result at the address packed from operand 3.
 * Opcodes 4..7 select addition, second minus first, unsigned first / second
 * or the low word of the unsigned product. Other opcodes reuse the stack word. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0052)

enum {
    DESTINATION = -2,
    SECOND_WORD = -4,
    FIRST_WORD = -6,
    SLOT_INDEX = -7,
    RESULT_WORD = -9,
    ECL_OPCODE = 0x6F7F,
    SLOT_3_LOW = 0x7048,
    SLOT_3_HIGH = 0x7088,
    OP_ADD = 4,
    OP_SUBTRACT = 5,
    OP_DIVIDE = 6,
    OP_MULTIPLY = 7
};

static bool load_ecl_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool read_ecl_slot(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    push_byte_arg(m, c, slot);
    return call_002B_0025(m, c, return_ip);
}

/* U25:06AF assembles AX. Push the high byte before reading the low byte. */
static bool pack_ecl_word(machine *m, cpu *c, uint16_t high_offset,
                          uint16_t low_offset, uint16_t return_ip)
{
    push_byte_arg(m, c, rd8(m, c->ds, high_offset));
    push_byte_arg(m, c, rd8(m, c->ds, low_offset));
    return call_002B_004D(m, c, return_ip);
}

static bool store_ecl_word(machine *m, cpu *c, int address_slot, int value_slot,
                           uint16_t return_ip)
{
    push_frame_word(m, c, (uint16_t)address_slot);
    push_frame_word(m, c, (uint16_t)value_slot);
    return call_002B_0052(m, c, return_ip);
}

static bool read_arithmetic_inputs(machine *m, cpu *c)
{
    frame_store8(m, c, SLOT_INDEX, 1);
    for (;;) {
        if (!read_ecl_slot(m, c, frame_byte(m, c, SLOT_INDEX), 0x01C3))
            return false;

        /* Re-read the signed byte index after the call; slot 1 maps to BP-6. */
        c->dx = c->ax;
        set_al(c, frame_byte(m, c, SLOT_INDEX));
        cbw(c);
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        frame_store16(m, c, FIRST_WORD - 2 + c->di, c->dx);

        uint8_t slot = frame_byte(m, c, SLOT_INDEX);
        cmp8(c, slot, 2);
        if (slot == 2)
            return true;
        frame_store8(m, c, SLOT_INDEX, inc8(c, frame_byte(m, c, SLOT_INDEX)));
    }
}

static void compute_result(machine *m, cpu *c)
{
    uint8_t opcode = rd8(m, c->ds, ECL_OPCODE);
    set_al(c, opcode);

    cmp8(c, opcode, OP_ADD);
    if (opcode == OP_ADD) {
        c->ax = frame_word(m, c, FIRST_WORD);
        c->ax = add16(c, c->ax, frame_word(m, c, SECOND_WORD));
        frame_store16(m, c, RESULT_WORD, c->ax);
        return;
    }

    cmp8(c, opcode, OP_SUBTRACT);
    if (opcode == OP_SUBTRACT) {
        c->ax = frame_word(m, c, SECOND_WORD);
        c->ax = sub16(c, c->ax, frame_word(m, c, FIRST_WORD));
        frame_store16(m, c, RESULT_WORD, c->ax);
        return;
    }

    cmp8(c, opcode, OP_DIVIDE);
    if (opcode == OP_DIVIDE) {
        c->ax = frame_word(m, c, FIRST_WORD);
        c->dx = xor16(c, c->dx, c->dx);
        /* A zero divisor stops the original with a divide error; dos16.h does not model it. */
        div16(c, frame_word(m, c, SECOND_WORD));
        frame_store16(m, c, RESULT_WORD, c->ax);
        return;
    }

    cmp8(c, opcode, OP_MULTIPLY);
    if (opcode == OP_MULTIPLY) {
        c->ax = frame_word(m, c, FIRST_WORD);
        mul16(c, frame_word(m, c, SECOND_WORD));
        frame_store16(m, c, RESULT_WORD, c->ax);
    }
}

static void ovl_001c_01a3(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    if (!load_ecl_operands(m, c, 3, 0x01B1))
        return;
    if (!read_arithmetic_inputs(m, c))
        return;
    if (!pack_ecl_word(m, c, SLOT_3_HIGH, SLOT_3_LOW, 0x01E3))
        return;
    frame_store16(m, c, DESTINATION, c->ax);

    compute_result(m, c);
    if (!store_ecl_word(m, c, DESTINATION, RESULT_WORD, 0x0230))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_arithmetic_ops, 0x01A3u, ovl_001c_01a3)
