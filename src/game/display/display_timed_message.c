#include "dos16.h" /* RES_0709_0D68: Step 4 stable address. */
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(05EB)
DOS16_CALL_NEAR(0626)
DOS16_CALL_NEAR(0DBE)

static void push_buf(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static bool call_05eb_0_18_0_28(machine *m, cpu *c, uint16_t ret_ip)
{
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x28);
    push16(m, c, c->ax);
    return call_near_05EB(m, c, ret_ip);
}

static void res_0709_0d68(machine *m, cpu *c)
{
    enum {
        ARG_BYTE = 6,
        ARG_SRC = 8,
        LOCAL_BUF_OFF = 0x29
    };
    uint16_t local_buf;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2a);
    local_buf = (uint16_t)(c->bp - LOCAL_BUF_OFF);

    /* Pass [BP+8], SS:[BP-29h], and 28h to 0AF8:0B25 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_buf(m, c, local_buf);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0D81))
        return;

    /* Call 05EB with AL values 0, 18h, 0, 28h; all four AX pushes retain AH */
    if (!call_05eb_0_18_0_28(m, c, 0x0D91))
        return;

    /* Call 0626 with three AX pushes retaining AH and the SS:[BP-29h] pointer */
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE)));
    push16(m, c, c->ax);
    push_buf(m, c, local_buf);
    if (!call_near_0626(m, c, 0x0DA4))
        return;

    if (!call_near_0DBE(m, c, 0x0DA8))
        return;

    /* Repeat the 05EB call, again setting only AL before each push */
    if (!call_05eb_0_18_0_28(m, c, 0x0DB8))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_display_timed_message, 0x0D68u, res_0709_0d68)
