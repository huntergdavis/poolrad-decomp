#include "dos16.h" /* OVL_03CE_014E: Step 4 stable address. */
DOS16_CALL_FAR(0464, 2595)

/* Load byte at arg_addr, zero-extend to AX, and shift left by 3 into DI. */
static uint16_t entry_stride8(machine *m, cpu *c, uint16_t arg_addr)
{
    set_al(c, rd8(m, c->ss, arg_addr));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3u);
    c->di = shl16(c, c->di, get_cl(c));
    return c->di;
}

static void ovl_03ce_014e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    uint16_t arg_6 = (uint16_t)(c->bp + 6u);

    c->sp = sub16(c, c->sp, 2u);

    /* Call 0464:2595 with DS:(entry*8+0x5E5A) when that dword is nonzero. */
    uint16_t di = entry_stride8(m, c, arg_6);
    c->ax = rd16(m, c->ds, (uint16_t)(di + 0x5E5Au));
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(di + 0x5E5Cu)));
    if (c->ax != 0u) {
        di = entry_stride8(m, c, arg_6);
        c->di = add16(c, di, 0x5E5Au);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_0464_2595(m, c, 0x017Fu))
            return;
    }

    /* Call 0464:2595 with DS:(entry*8+0x5E5E) when that dword is nonzero. */
    di = entry_stride8(m, c, arg_6);
    c->ax = rd16(m, c->ds, (uint16_t)(di + 0x5E5Eu));
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(di + 0x5E60u)));
    if (c->ax != 0u) {
        di = entry_stride8(m, c, arg_6);
        c->di = add16(c, di, 0x5E5Eu);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_0464_2595(m, c, 0x01AAu))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2u);
}

DOS16_HANDLER(pr_release_non_nil_bitmaps_in_table_pair, 0x014Eu, ovl_03ce_014e)
