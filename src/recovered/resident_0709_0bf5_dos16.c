#include "dos16.h"
#define DOS16_SEG_0C0C 0x2345u
#define DOS16_SEG_0C34 0x369Cu
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(05EB)
DOS16_CALL_NEAR(0626)
DOS16_CALL_FAR(0899, 0059)

static void res_0709_0bf5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2Au);
    const uint16_t local_buf = (uint16_t)(c->bp - 0x29u);

    /* Call 0AF8:0B25 with [bp+6], ss:(bp-29h), and 28h. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6u));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = local_buf;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28u;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0C0Eu))
        return;

    /* Call near 05EBh with AL=0, 18h, 0, 28h. */
    set_al(c, 0u);
    push16(m, c, c->ax);
    set_al(c, 0x18u);
    push16(m, c, c->ax);
    set_al(c, 0u);
    push16(m, c, c->ax);
    set_al(c, 0x28u);
    push16(m, c, c->ax);
    if (!call_near_05EB(m, c, 0x0C1Eu))
        return;

    /* Call near 0626h with AL=0, 18h, byte [bp+0Ah], and ss:(bp-29h). */
    set_al(c, 0u);
    push16(m, c, c->ax);
    set_al(c, 0x18u);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0Au)));
    push16(m, c, c->ax);
    c->di = local_buf;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_0626(m, c, 0x0C31u))
        return;

    /* Call 0899:0059 and store AL into [bp-2Ah]. */
    if (!call_0899_0059(m, c, 0x0C36u))
        return;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2Au), get_al(c));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6u);
}

DOS16_HANDLER(pr_res_0709_0bf5, 0x0BF5u, res_0709_0bf5)
