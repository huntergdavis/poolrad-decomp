/* RES_08AE_017B, START.EXE segment 8AEh [017Bh,01A5h).
 * Written by a model that is not recorded from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(137C)
DOS16_CALL_NEAR(1742)
DOS16_CALL_NEAR(17AE)
DOS16_CALL_NEAR(13B1)

static void res_08ae_017b(machine *m, cpu *c)
{
    enum {
        DS_MODE = 0x5372u,
        DS_SAVED_MODE = 0x5373u
    };

    push16(m, c, c->bp);
    c->bp = c->sp;

    set_al(c, rd8(m, c->ds, DS_MODE));
    wr8(m, c->ds, DS_SAVED_MODE, get_al(c));

    /* When DS:5372 is not 2, call 137C, 1742(0), 17AE(0), and 13B1. */
    uint8_t mode = rd8(m, c->ds, DS_MODE);
    cmp8(c, mode, 2u);
    if (mode != 2u) {
        if (!call_near_137C(m, c, 0x0191u))
            return;
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        if (!call_near_1742(m, c, 0x0198u))
            return;
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        if (!call_near_17AE(m, c, 0x019Fu))
            return;
        if (!call_near_13B1(m, c, 0x01A3u))
            return;
    }

    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_save_driver_mode_and_maybe_silence, 0x017Bu, res_08ae_017b)
