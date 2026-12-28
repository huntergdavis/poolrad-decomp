/* RES_08AE_01A5, START.EXE segment 8AEh [01A5h,01D2h).
 * Written by a model that is not recorded from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(13B1)
DOS16_CALL_NEAR(137C)

static void res_08ae_01a5(machine *m, cpu *c)
{
    enum {
        ARG_VAL = 6u,
        DS_MODE = 0x5372u,
        DS_STATE = 0x5374u
    };

    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Do nothing when DS:5372 is 2. */
    uint8_t mode = rd8(m, c->ds, DS_MODE);
    cmp8(c, mode, 2u);
    if (mode != 2u) {
        uint16_t arg = rd16(m, c->ss, (uint16_t)(c->bp + ARG_VAL));
        cmp16(c, arg, 0u);
        if (arg > 0u) {
            uint16_t state = rd16(m, c->ds, DS_STATE);
            cmp16(c, state, 0u);
            if (state == 0u) {
                if (!call_near_13B1(m, c, 0x01C2u))
                    return;
            }
        } else {
            if (!call_near_137C(m, c, 0x01C8u))
                return;
        }
        /* Re-read [BP+6] after the conditional call before storing into DS:5374. */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_VAL));
        wr16(m, c->ds, DS_STATE, c->ax);
    }

    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_set_driver_active_state, 0x01A5u, res_08ae_01a5)
