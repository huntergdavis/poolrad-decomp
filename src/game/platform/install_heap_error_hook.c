/* OVL_0016_00AC, GAME.OVR unit 16h [00ACh,00BEh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

static void ovl_0016_00ac(machine *m, cpu *c)
{
    /* Unit 0x16 init: install the resident INT 3Fh stub for entry 1 at DS:0x4414. */
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->ax = 0x0025u;
    c->dx = dos16_seg(m, c, 0x00B3u);
    wr16(m, c->ds, 0x4414u, c->ax);
    wr16(m, c->ds, 0x4416u, c->dx);
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_install_heap_error_hook, 0x00ACu, ovl_0016_00ac)
