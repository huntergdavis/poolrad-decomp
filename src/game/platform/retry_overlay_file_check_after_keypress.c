/* RES_0802_0212, START.EXE segment 802h [0212h,025Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(02EB)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0899, 0059)

enum {
    BP_M02 = 0x02
};

static void res_0802_0212(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C);

    uint8_t val;
    do {
        /* Push ss:[bp-0x0B] and cs:0x01ED to call_0AF8_0B0B, then call_near_02EB. */
        c->di = (uint16_t)(c->bp - 0x0B);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x01ED;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0227))
            return;

        if (!call_near_02EB(m, c, 0x022B))
            return;
        wr8(m, c->ss, (uint16_t)(c->bp - BP_M02), get_al(c));

        /* If byte at bp-2 is 0, call 0AF8:0919, 0AF8:084A, and 0899:0059. */
        val = rd8(m, c->ss, (uint16_t)(c->bp - BP_M02));
        cmp8(c, val, 0);
        if (val == 0) {
            c->di = 0x8608;
            push16(m, c, c->ds);
            push16(m, c, c->di);
            c->di = 0x01F6;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            c->ax = xor16(c, c->ax, c->ax);
            push16(m, c, c->ax);
            if (!call_0AF8_0919(m, c, 0x0246))
                return;
            if (!call_0AF8_084A(m, c, 0x024B))
                return;
            if (!call_0899_0059(m, c, 0x0250))
                return;
            wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
        }

        /* Repeat while byte at bp-2 is 0. */
        val = rd8(m, c->ss, (uint16_t)(c->bp - BP_M02));
        cmp8(c, val, 0);
    } while (val == 0);

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_retry_overlay_file_check_after_keypress, 0x0212u, res_0802_0212)
