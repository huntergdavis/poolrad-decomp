#include "dos16.h" /* OVL_03B9_048F: Step 4 stable address. */
DOS16_CALL_FAR(0464, 2595)
DOS16_CALL_FAR(0AF8, 16A8)

static void ovl_03b9_048f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->es);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    uint8_t count = rd8(m, c->es, c->di);
    set_al(c, count);
    wr8(m, c->ss, (uint16_t)(c->bp - 5), count);

    set_al(c, 1);
    count = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    cmp8(c, 1, count);
    if ((int8_t)count >= 1) {
        wr8(m, c->ds, 0x70c7, 1);
        for (;;) {
            set_al(c, rd8(m, c->ds, 0x70c7));
            cbw(c);
            set_cl(c, 3);
            c->ax = shl16(c, c->ax, get_cl(c));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
            c->di = add16(c, c->di, c->ax);
            c->di = add16(c, c->di, 0xfffe);
            push16(m, c, c->es);
            push16(m, c, c->di);
            if (!call_0464_2595(m, c, 0x04cf))
                return;

            set_al(c, rd8(m, c->ds, 0x70c7));
            count = rd8(m, c->ss, (uint16_t)(c->bp - 5));
            cmp8(c, get_al(c), count);
            if (get_al(c) == count)
                break;
            wr8(m, c->ds, 0x70c7, inc8(c, rd8(m, c->ds, 0x70c7)));
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x42;
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x04e8))
        return;

    wr8(m, c->ds, 0x6b0a, 0);
    wr8(m, c->ds, 0x6b1c, 0xff);

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_release_bitmap_set_and_reset_state, 0x048Fu, ovl_03b9_048f)
