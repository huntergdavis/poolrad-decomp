#include "dos16.h" /* OVL_009E_0E52: Step 4 stable address. */
DOS16_CALL_FAR(0AF8, 023F)

static void ovl_009e_0e52(machine *m, cpu *c)
{
    uint16_t bp, di, off, seg;

    /* Prologue: save BP and reserve 8 bytes for node pointers. */
    push16(m, c, c->bp);
    bp = c->sp;
    c->bp = bp;
    c->sp = sub16(c, c->sp, 8u);

    /* Pass 9 to 0AF8:023F and save the returned AX:DX pair. */
    c->ax = 9u;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x0E61u)) {
        return;
    }
    wr16(m, c->ss, (uint16_t)(bp - 4u), c->ax);
    wr16(m, c->ss, (uint16_t)(bp - 2u), c->dx);

    /* Load the list header pointer and append the new node at the tail. */
    di = les(m, c, c->ss, (uint16_t)(bp + 0x0Eu));
    c->ax = rd16(m, c->es, (uint16_t)(di + 0x7Fu));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(di + 0x81u)));
    if (c->ax == 0u) {
        off = rd16(m, c->ss, (uint16_t)(bp - 4u));
        seg = rd16(m, c->ss, (uint16_t)(bp - 2u));
        di = les(m, c, c->ss, (uint16_t)(bp + 0x0Eu));
        wr16(m, c->es, (uint16_t)(di + 0x7Fu), off);
        wr16(m, c->es, (uint16_t)(di + 0x81u), seg);
    } else {
        di = les(m, c, c->ss, (uint16_t)(bp + 0x0Eu));
        off = rd16(m, c->es, (uint16_t)(di + 0x7Fu));
        seg = rd16(m, c->es, (uint16_t)(di + 0x81u));
        wr16(m, c->ss, (uint16_t)(bp - 8u), off);
        wr16(m, c->ss, (uint16_t)(bp - 6u), seg);
        for (;;) {
            di = les(m, c, c->ss, (uint16_t)(bp - 8u));
            c->ax = rd16(m, c->es, (uint16_t)(di + 5u));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(di + 7u)));
            if (c->ax == 0u) {
                break;
            }
            di = les(m, c, c->ss, (uint16_t)(bp - 8u));
            off = rd16(m, c->es, (uint16_t)(di + 5u));
            seg = rd16(m, c->es, (uint16_t)(di + 7u));
            wr16(m, c->ss, (uint16_t)(bp - 8u), off);
            wr16(m, c->ss, (uint16_t)(bp - 6u), seg);
        }
        off = rd16(m, c->ss, (uint16_t)(bp - 4u));
        seg = rd16(m, c->ss, (uint16_t)(bp - 2u));
        di = les(m, c, c->ss, (uint16_t)(bp - 8u));
        wr16(m, c->es, (uint16_t)(di + 5u), off);
        wr16(m, c->es, (uint16_t)(di + 7u), seg);
    }

    /* Populate the new node's link and data fields. */
    di = les(m, c, c->ss, (uint16_t)(bp - 4u));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(di + 5u), c->ax);
    wr16(m, c->es, (uint16_t)(di + 7u), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(bp + 0x0Cu)));
    di = les(m, c, c->ss, (uint16_t)(bp - 4u));
    wr8(m, c->es, di, get_al(c));

    c->ax = rd16(m, c->ss, (uint16_t)(bp + 0x0Au));
    di = les(m, c, c->ss, (uint16_t)(bp - 4u));
    wr16(m, c->es, (uint16_t)(di + 1u), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(bp + 6u)));
    di = les(m, c, c->ss, (uint16_t)(bp - 4u));
    wr8(m, c->es, (uint16_t)(di + 4u), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(bp + 8u)));
    di = les(m, c, c->ss, (uint16_t)(bp - 4u));
    wr8(m, c->es, (uint16_t)(di + 3u), get_al(c));

    c->dx = seg;
    c->di = di;
    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0Cu);
}

DOS16_HANDLER(pr_effect_list_append, 0x0E52u, ovl_009e_0e52)
