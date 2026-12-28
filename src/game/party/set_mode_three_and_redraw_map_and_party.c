/* RES_00BA_2B5E, START.EXE segment 00BAh [2B5Eh,2B87h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(03CD, 002A)
DOS16_CALL_FAR(03CA, 0025)
DOS16_CALL_FAR(03CA, 002A)
DOS16_CALL_NEAR(290B)
DOS16_CALL_NEAR(0767)

enum {
    DS_ACTIVE_LO = 0x5D92,
    DS_ACTIVE_HI = 0x5D94,
};

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, PR_GAME_MODE, 3);
    if (!call_03CD_002A(m, c, 0x2B6B))
        return false;
    if (!call_03CA_0025(m, c, 0x2B70))
        return false;
    if (!call_03CA_002A(m, c, 0x2B75))
        return false;
    if (!call_near_290B(m, c, 0x2B79))
        return false;
    push16(m, c, rd16(m, c->ds, DS_ACTIVE_HI));
    push16(m, c, rd16(m, c->ds, DS_ACTIVE_LO));
    return call_near_0767(m, c, 0x2B85);
}

static void res_00ba_2b5e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_set_mode_three_and_redraw_map_and_party, 0x2B5Eu, res_00ba_2b5e)
