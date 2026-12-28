/* OVL_0038_317A, GAME.OVR unit 38h [317Ah,319Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 002A)

/* Offsets in this routine's stack frame. */
enum {
    ARG_FLAG   = 0x06,
    ARG_RECORD = 0x0C
};

/* Constants. */
enum { ACTION_ID = 0x17 };

static bool body(machine *m, cpu *c)
{
    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    if (flag == 0)
        return true;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_RECORD)));
    set_al(c, ACTION_ID);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    return call_00B0_002A(m, c, 0x3197);
}

static void ovl_0038_317a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_conditional_spiritual_hammer_key_removal, 0x317Au, ovl_0038_317a)
