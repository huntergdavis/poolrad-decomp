/* OVL_006F_02AE, GAME.OVR unit 6Fh [02AEh,032Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B57)
DOS16_CALL_FAR(0AF8, 17D6)
DOS16_CALL_FAR(0AF8, 04A2)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0BF5)

enum {
    DS_537A = 0x537Au,
    DS_537B = 0x537Bu,
    FRAME_STATUS = 0x0002u,
    FRAME_BUF1 = 0x0102u,
    FRAME_BUF2 = 0x0202u
};

static bool show_status_message(machine *m, cpu *c)
{
    /* Pushes 0x0E, ss:FRAME_BUF2, and cs:0x029A for 0AF8:0B0B. */
    set_al(c, 0x0Eu);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - FRAME_BUF2);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x029Au;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x02FCu))
        return false;

    /* Pushes ss:FRAME_BUF1 and DS:0x537B byte for 0AF8:0C3B, then calls 0AF8:0B98. */
    c->di = (uint16_t)(c->bp - FRAME_BUF1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    set_al(c, rd8(m, c->ds, DS_537B));
    push16(m, c, c->ax);
    if (!call_0AF8_0C3B(m, c, 0x030Bu))
        return false;
    if (!call_0AF8_0B98(m, c, 0x0310u))
        return false;

    /* Pushes cs:0x02AC for 0AF8:0B98, then calls 0709:0BF5. */
    c->di = 0x02ACu;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x031Au))
        return false;
    return call_0709_0BF5(m, c, 0x031Fu);
}

static void ovl_006f_02ae(machine *m, cpu *c)
{
    uint16_t status;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_BUF2);

    do {
        /* Pushes ss:FRAME_BUF1, ds:0x537A, 1, and (uint8_t)[ds:0x537A] - 1 for 0AF8:0B57. */
        c->di = (uint16_t)(c->bp - FRAME_BUF1);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = DS_537A;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        c->ax = 1u;
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ds, DS_537A));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = dec16(c, c->ax);
        push16(m, c, c->ax);
        if (!call_0AF8_0B57(m, c, 0x02D0u))
            return;
        if (!call_0AF8_17D6(m, c, 0x02D5u))
            return;
        if (!call_0AF8_04A2(m, c, 0x02DAu))
            return;

        status = c->ax;
        wr16(m, c->ss, (uint16_t)(c->bp - FRAME_STATUS), status);
        /* Runs message sequence when status is neither 0 nor 5. */
        cmp16(c, status, 0u);
        if (status != 0u) {
            cmp16(c, status, 5u);
            if (status != 5u && !show_status_message(m, c))
                return;
        }

        /* Re-reads [bp - 2] after calls; repeats until 0 or 5. */
        status = rd16(m, c->ss, (uint16_t)(c->bp - FRAME_STATUS));
        cmp16(c, status, 0u);
        if (status != 0u)
            cmp16(c, status, 5u);
    } while (status != 0u && status != 5u);

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_check_save_directory_and_prompt_until_accepted_status, 0x02AEu, ovl_006f_02ae)
