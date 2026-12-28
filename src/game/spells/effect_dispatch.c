/* OVL_009E_0000, GAME.OVR unit 9Eh [0000h,0026h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

static bool call_ind_001E(machine *m, cpu *c, uint16_t ret_ip, uint16_t seg, uint16_t off)
{
    return dos16_enter(m, c, seg, off, ret_ip, seg);
}

static void ovl_009e_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Forward [bp+0Eh], [bp+0Ch], [bp+0Ah], [bp+08h], and ax (al=[bp+06h])
     * to the far pointer at ds:[0x6828 + (uint16_t)byte[bp+10h] * 4]. */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0Eu)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0Cu)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0Au)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x08u)));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x06u)));
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x10u)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1u);
    c->di = shl16(c, c->di, 1u);

    uint16_t addr = (uint16_t)(c->di + 0x6828u);
    uint16_t off = rd16(m, c->ds, addr);
    uint16_t seg = rd16(m, c->ds, (uint16_t)(addr + 2u));
    if (!call_ind_001E(m, c, 0x0022u, seg, off))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 12u);
}

DOS16_HANDLER(pr_effect_dispatch, 0x0000u, ovl_009e_0000)
