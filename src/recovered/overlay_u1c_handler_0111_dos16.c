/* OVL_001C_0111: ECL GOSUB. No stack arguments.
 * Load one target operand, save the following PC on the GOSUB stack,
 * and set the script PC to the target.
 */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0075)

/* Byte arguments use a whole stack word, keeping the current AH. */
static bool load_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

static bool push_gosub_frame_and_jump(machine *m, cpu *c)
{
    push_byte_arg(m, c, 1);
    return call_002B_0075(m, c, 0x0124);
}

static void ovl_001c_0111(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    if (!load_operands(m, c, 1, 0x011C))
        return;
    if (!push_gosub_frame_and_jump(m, c))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_0111, 0x0111u, ovl_001c_0111)
