/* OVL_03C6_0105, GAME.OVR unit 3C6h [0105h,0127h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0464, 2A0D)

/* DS address referenced by this routine. */
enum { DS_4A1E = 0x4A1E };

static bool body(machine *m, cpu *c)
{
    /* Call 0464:2A0D twice when byte [0x4A1E] == 1. */
    uint8_t val = rd8(m, c->ds, DS_4A1E);
    set_al(c, val);
    cmp8(c, val, 1);
    if (val != 1)
        return true;

    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    if (!call_0464_2A0D(m, c, 0x011A))
        return false;

    push_byte_arg(m, c, 8);
    push_byte_arg(m, c, 8);
    return call_0464_2A0D(m, c, 0x0125);
}

static void ovl_03c6_0105(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_apply_mode_one_matching_palette_pairs, 0x0105u, ovl_03c6_0105)
