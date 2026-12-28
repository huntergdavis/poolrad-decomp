/* OVL_009E_1041, GAME.OVR unit 9Eh [1041h,1078h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0026)

/* Stack frame offsets. */
enum {
    ARG_PTR    = 0x006,
    LOC_IDX    = 0x001,
    FRAME_SIZE = 0x002
};

/* Global addresses in DS. */
enum {
    DS_0C23 = 0x0C23
};

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
    for (;;) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR)));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_0C23)));
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        if (!call_near_0026(m, c, 0x106C))
            return false;

        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        cmp8(c, idx, 2);
        if (idx == 2)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, idx));
    }
    return true;
}

static void ovl_009e_1041(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_request_removal_for_two_record_effect_keys, 0x1041u, ovl_009e_1041)
