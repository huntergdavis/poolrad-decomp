/* OVL_009E_0FD2, GAME.OVR unit 9Eh [0FD2h,100Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_NEAR(0026)

enum {
    ARG_REC = 0x06,
    LOC_OUT = 0x04
};

static void push_far_at(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    for (;;) {
        push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        push_al(m, c, 0x19);
        c->di = (uint16_t)(c->bp - LOC_OUT);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_2199(m, c, 0x0FEB))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0)
            return true;

        push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        push_al(m, c, 0x19);
        push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_OUT));
        if (!call_near_0026(m, c, 0x1002))
            return false;
    }
}

static void ovl_009e_0fd2(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);

    if (!body(m, c))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_009e_0fd2, 0x0FD2u, ovl_009e_0fd2)
