/* RES_00BA_19DE, START.EXE segment BAh [19DEh,1A29h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(1892)

/* Offsets in this routine's stack frame. */
enum { ARG_TARGET = 0x06 };

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Push the target byte and three constant bytes, then invoke helper 1892h. */
static bool call_entry(machine *m, cpu *c, uint8_t a, uint8_t b, uint8_t d, uint16_t ret_ip)
{
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_TARGET)));
    push_al(m, c, a);
    push_al(m, c, b);
    push_al(m, c, d);
    return call_near_1892(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    if (!call_entry(m, c, 0, 0, 0, 0x19F2))
        return false;
    if (!call_entry(m, c, 0, 1, 1, 0x1A03))
        return false;
    if (!call_entry(m, c, 1, 2, 1, 0x1A14))
        return false;
    return call_entry(m, c, 1, 3, 0, 0x1A25);
}

static void res_00ba_19de(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_res_00ba_19de, 0x19DEu, res_00ba_19de)
