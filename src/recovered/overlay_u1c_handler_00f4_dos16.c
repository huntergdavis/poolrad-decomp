/* OVL_001C_00F4: ECL GOTO. No stack arguments.
 * Load one ECL operand and replace the script PC with its raw word.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)

enum {
    SCRIPT_PC = 0x49ED,
    SLOT_1_LOW = 0x7086,
    SLOT_1_HIGH = 0x7046,
};

/* Byte arguments use a whole stack word, keeping the current AH. */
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

static void ovl_001c_00f4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    if (!load_operands(m, c, 1, 0x00FF))
        return;

    /* Even a tag that leaves the high byte untouched uses that byte. */
    if (!pack_operand_word(m, c, SLOT_1_LOW, SLOT_1_HIGH, 0x010C))
        return;
    wr16(m, c->ds, SCRIPT_PC, c->ax);

    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_00f4, 0x00F4u, ovl_001c_00f4)
