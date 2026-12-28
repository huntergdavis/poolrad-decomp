/* RES_0899_0122, START.EXE segment 899h [0122h,013Ch).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0A40, 02FD)
DOS16_CALL_NEAR(0059)

static const uint16_t LOCAL_KEY = (uint16_t)(-0x0001);

static bool body(machine *m, cpu *c)
{
    if (!call_0A40_02FD(m, c, 0x012D))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;
    if (!call_near_0059(m, c, 0x0135))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_KEY), get_al(c));
    return true;
}

static void res_0899_0122(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_consume_one_pending_key_if_available, 0x0122u, res_0899_0122)
