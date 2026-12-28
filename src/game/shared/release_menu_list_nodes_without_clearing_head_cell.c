#include "dos16.h"
DOS16_CALL_FAR(0AF8, 0254)

enum {
    ARG_HEAD_PTR = 6,
    CUR_OFF = 4,
    CUR_SEG = 2,
    PREV_OFF = 8,
    PREV_SEG = 6,
    NEXT_OFF = 0x2A,
    NEXT_SEG = 0x2C
};

static void ovl_03b0_11f3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8u);

    /* Load initial node pointer from *ARG_HEAD_PTR. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_HEAD_PTR));
    c->ax = rd16(m, c->es, c->di);
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 2u));
    wr16(m, c->ss, (uint16_t)(c->bp - CUR_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - CUR_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - CUR_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - CUR_SEG)));
        if (c->ax == 0u)
            break;

        /* Save current node pointer, advance to the far pointer stored at node+0x2A, call 0AF8:0254(prev, 0x2E). */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - CUR_OFF));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - CUR_SEG));
        wr16(m, c->ss, (uint16_t)(c->bp - PREV_OFF), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - PREV_SEG), c->dx);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - CUR_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + NEXT_OFF));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + NEXT_SEG));
        wr16(m, c->ss, (uint16_t)(c->bp - CUR_OFF), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - CUR_SEG), c->dx);

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - PREV_SEG)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - PREV_OFF)));
        c->ax = 0x2Eu;
        push16(m, c, c->ax);
        if (!call_0AF8_0254(m, c, 0x123Du))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_release_menu_list_nodes_without_clearing_head_cell, 0x11F3u, ovl_03b0_11f3)
