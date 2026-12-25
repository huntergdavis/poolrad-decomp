/* OVL_0025_0511, GAME.OVR unit 25h [0511h,0544h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03D0, 003E)
DOS16_CALL_FAR(03D0, 0039)

/* Stack frame offsets. */
enum {
    ARG_B06 = 0x006,
    ARG_B08 = 0x008
};

/* Global addresses in DS. */
enum {
    DS_49FD = 0x49FD,
    DS_49FE = 0x49FE,
    DS_84E1 = 0x84E1
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_84E1, 0);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_B08)));
    wr8(m, c->ds, DS_49FD, get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_B06)));
    wr8(m, c->ds, DS_49FE, get_al(c));

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_B08)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_B06)));
    if (!call_03D0_003E(m, c, 0x0532))
        return false;

    push_al(m, c, 3);
    push_al(m, c, 3);
    push_al(m, c, 1);
    return call_03D0_0039(m, c, 0x0540);
}

static void ovl_0025_0511(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_0025_0511, 0x0511u, ovl_0025_0511)
