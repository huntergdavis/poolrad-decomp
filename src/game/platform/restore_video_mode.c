/* RES_0464_00FF, START.EXE segment 464h [00FFh,010Ch).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(00CF)

/* Data segment globals. */
enum { DS_FLAG_4A1C = 0x4A1C };

static void res_0464_00ff(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    set_al(c, rd8(m, c->ds, DS_FLAG_4A1C));
    push16(m, c, c->ax);
    if (!call_near_00CF(m, c, 0x010A))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_restore_video_mode, 0x00FFu, res_0464_00ff)
