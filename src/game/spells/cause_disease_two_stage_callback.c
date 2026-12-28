/* OVL_0038_0BCF, GAME.OVR unit 38h [0BCFh,0C06h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0025)

static bool call_with_tag(machine *m, cpu *c, uint8_t tag, uint16_t ret_ip)
{
    set_al(c, tag);
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x08)));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x06)));
    push16(m, c, c->ax);
    return call_00B0_0025(m, c, ret_ip);
}

static void ovl_0038_0bcf(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!call_with_tag(m, c, 0x2B, 0x0BEA))
        return;
    if (!call_with_tag(m, c, 0x2C, 0x0C02))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_cause_disease_two_stage_callback, 0x0BCFu, ovl_0038_0bcf)
