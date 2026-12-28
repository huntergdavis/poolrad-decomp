/* OVL_001C_0EBC: ECL indexed word store, three script operands, no stack
 * arguments. Store decoded slot 1 at the 16-bit sum of the raw word
 * packed from slot 2 and the decoded word from slot 3. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0052)

enum {
    ADDRESS_DELTA = -2,
    BASE_ADDRESS = -4,
    VALUE_WORD = -6,
    DESTINATION = -8,
    SLOT_2_LOW = 0x7047,
    SLOT_2_HIGH = 0x7087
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

static void ovl_001c_0ebc(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    if (!load_ecl_operands(m, c, 3, 0x0ECA))
        return;
    if (!read_ecl_slot(m, c, 1, 0x0ED2))
        return;
    frame_store16(m, c, VALUE_WORD, c->ax);

    if (!pack_ecl_word(m, c, SLOT_2_HIGH, SLOT_2_LOW, 0x0EE2))
        return;
    frame_store16(m, c, BASE_ADDRESS, c->ax);
    if (!read_ecl_slot(m, c, 3, 0x0EED))
        return;
    frame_store16(m, c, ADDRESS_DELTA, c->ax);

    c->ax = frame_word(m, c, BASE_ADDRESS);
    c->ax = add16(c, c->ax, frame_word(m, c, ADDRESS_DELTA));
    frame_store16(m, c, DESTINATION, c->ax);
    if (!store_ecl_word(m, c, DESTINATION, VALUE_WORD, 0x0F04))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_store_value_at_base_plus_offset, 0x0EBCu, ovl_001c_0ebc)
