/* OVL_001C_0E5E: ECL GETTABLE. No stack arguments.
 * Pass slot 1's raw word plus the low byte of slot 2 to 002B:0057.
 * Store the returned word at slot 3's raw address.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 0057)
DOS16_CALL_FAR(002B, 0052)

enum {
    SLOT_1_LOW = 0x7086,
    SLOT_1_HIGH = 0x7046,
    SLOT_3_LOW = 0x7088,
    SLOT_3_HIGH = 0x7048,
    TABLE_BASE = -2,
    DESTINATION = -4,
    INDEXED_ADDRESS = -6,
    RESULT_WORD = -8,
    BYTE_INDEX = -9,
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

static bool load_table_operands(machine *m, cpu *c)
{
    if (!load_operands(m, c, 3, 0x0E6C))
        return false;
    if (!pack_operand_word(m, c, SLOT_1_LOW, SLOT_1_HIGH, 0x0E79))
        return false;
    frame_store16(m, c, TABLE_BASE, c->ax);

    if (!read_slot(m, c, 2, 0x0E84))
        return false;
    frame_store8(m, c, BYTE_INDEX, get_al(c));

    if (!pack_operand_word(m, c, SLOT_3_LOW, SLOT_3_HIGH, 0x0E94))
        return false;
    frame_store16(m, c, DESTINATION, c->ax);
    return true;
}

static bool store_table_result(machine *m, cpu *c)
{
    push_frame_word(m, c, (uint16_t)INDEXED_ADDRESS);
    /* Resolved: load_ecl_word_by_address_class - takes the indexed address and returns AX.
     * Earlier guess: reads an ECL word; because GETTABLE passes its result to the word store.
     */
    if (!call_002B_0057(m, c, 0x0EAA))
        return false;
    frame_store16(m, c, RESULT_WORD, c->ax);
    return store_local_word(m, c, DESTINATION, RESULT_WORD, 0x0EB8);
}

static void ovl_001c_0e5e(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);

    if (!load_table_operands(m, c))
        return;

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BYTE_INDEX));
    c->ax = add16(c, c->ax, frame_word(m, c, TABLE_BASE));
    frame_store16(m, c, INDEXED_ADDRESS, c->ax);

    if (!store_table_result(m, c))
        return;

    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_get_table_value, 0x0E5Eu, ovl_001c_0e5e)
