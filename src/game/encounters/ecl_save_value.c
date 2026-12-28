/* OVL_001C_0292: ECL SAVE. No stack arguments.
 * Store operand 1 at operand 2's raw address. Tags below 0x80 select
 * the slot value; the other tags select the string in slot 1.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 0052)
DOS16_CALL_FAR(002B, 005C)

enum {
    SLOT_1_TAG = 0x7006,
    SLOT_1_STRING = 0x70C8,
    SLOT_2_LOW = 0x7087,
    SLOT_2_HIGH = 0x7047,
    SOURCE_WORD = -2,
    DESTINATION = -4,
};

/* Byte arguments use a whole stack word, keeping the current AH. */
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

static bool store_local_word(machine *m, cpu *c, int address_at,
                             int value_at, uint16_t return_ip)
{
    push_frame_word(m, c, (uint16_t)address_at);
    push_frame_word(m, c, (uint16_t)value_at);
    return call_002B_0052(m, c, return_ip);
}

static bool save_word(machine *m, cpu *c)
{
    if (!read_slot(m, c, 1, 0x02BF))
        return false;
    frame_store16(m, c, SOURCE_WORD, c->ax);
    return store_local_word(m, c, DESTINATION, SOURCE_WORD, 0x02CD);
}

static bool save_string(machine *m, cpu *c)
{
    push_frame_word(m, c, (uint16_t)DESTINATION);
    c->di = SLOT_1_STRING;
    push_far_pointer(m, c, c->ds, c->di);
    return call_002B_005C(m, c, 0x02DC);
}

static void ovl_001c_0292(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);

    if (!load_operands(m, c, 2, 0x02A0))
        return;
    if (!pack_operand_word(m, c, SLOT_2_LOW, SLOT_2_HIGH, 0x02AD))
        return;
    frame_store16(m, c, DESTINATION, c->ax);

    uint8_t tag = rd8(m, c->ds, SLOT_1_TAG);
    cmp8(c, tag, 0x80);
    if (tag < 0x80) {
        if (!save_word(m, c))
            return;
    } else if (!save_string(m, c)) {
        return;
    }

    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_save_value, 0x0292u, ovl_001c_0292)
