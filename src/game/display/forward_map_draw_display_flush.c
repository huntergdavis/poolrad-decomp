/* OVL_03BD_05F3, GAME.OVR unit 3BDh [05F3h,05FDh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0464, 1B52)

/* A frame is opened only to hand the far call its own return address. */
static void ovl_03bd_05f3(machine *m, cpu *c)
{
    push16(m, c, c->bp);                     /* 05f3h: push bp */
    c->bp = c->sp;                           /* 05f4h: mov bp, sp */
    if (!call_0464_1B52(m, c, 0x05FB))       /* 05f6h: lcall 464:1b52 */
        return;
    c->bp = pop16(m, c);                     /* 05fbh: pop bp */
    retf(m, c, 0);                           /* 05fch: retf */
}

DOS16_HANDLER(pr_forward_map_draw_display_flush, 0x05F3u, ovl_03bd_05f3)
