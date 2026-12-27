/* OVL_001C_0234: ECL RANDOM, two script operands, no stack arguments.
 * The range is the low byte of decoded slot 1 plus one, capped at FFh.
 * Store the zero-extended low byte of the truncated roll at the address
 * packed from the two raw bytes of slot 2. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(0AF8, 11C0)
DOS16_CALL_FAR(0AF8, 119A)
DOS16_CALL_FAR(0AF8, 119E)
DOS16_CALL_FAR(002B, 0052)

enum {
    RANGE_BYTE = -1,
    ROLLED_BYTE = -2,
    DESTINATION = -4,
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

static bool store_ecl_byte_as_word(machine *m, cpu *c, int address_slot,
                                   int byte_slot, uint16_t return_ip)
{
    push_frame_word(m, c, (uint16_t)address_slot);
    push_zero_extended_byte(m, c, frame_byte(m, c, byte_slot));
    return call_002B_0052(m, c, return_ip);
}

static void set_random_range(machine *m, cpu *c)
{
    frame_store8(m, c, RANGE_BYTE, get_al(c));
    uint8_t limit = frame_byte(m, c, RANGE_BYTE);
    cmp8(c, limit, 0xFF);
    if (limit < 0xFF)
        frame_store8(m, c, RANGE_BYTE, inc8(c, frame_byte(m, c, RANGE_BYTE)));
}

static bool roll_and_truncate(machine *m, cpu *c)
{
    push_zero_extended_byte(m, c, frame_byte(m, c, RANGE_BYTE));
    if (!call_0AF8_11C0(m, c, 0x0271))
        return false;

    /* SYSTEM converts the nonnegative DX:AX roll to Real and back by truncation. */
    c->dx = xor16(c, c->dx, c->dx);
    if (!call_0AF8_119A(m, c, 0x0278))
        return false;
    if (!call_0AF8_119E(m, c, 0x027D))
        return false;
    frame_store8(m, c, ROLLED_BYTE, get_al(c));
    return true;
}

static void ovl_001c_0234(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    if (!load_ecl_operands(m, c, 2, 0x0242))
        return;
    if (!read_ecl_slot(m, c, 1, 0x024A))
        return;
    set_random_range(m, c);

    if (!pack_ecl_word(m, c, SLOT_2_HIGH, SLOT_2_LOW, 0x0263))
        return;
    frame_store16(m, c, DESTINATION, c->ax);
    if (!roll_and_truncate(m, c))
        return;
    if (!store_ecl_byte_as_word(m, c, DESTINATION, ROLLED_BYTE, 0x028E))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_0234, 0x0234u, ovl_001c_0234)
