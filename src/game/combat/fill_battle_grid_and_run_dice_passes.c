#include "dos16.h" /* OVL_0033_11B4: Step 4 stable address. */
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(0BDE)
DOS16_CALL_NEAR(0D13)
DOS16_CALL_NEAR(0E9E)
DOS16_CALL_NEAR(0000)

static void ovl_0033_11b4(machine *m, cpu *c)
{
    uint16_t local_x, local_y;
    uint8_t ds_49fa;

    push16(m, c, c->bp);
    c->bp = c->sp;
    local_x = (uint16_t)(c->bp - 1u);
    local_y = (uint16_t)(c->bp - 2u);
    c->sp = sub16(c, c->sp, 4u);

    /* Call 0AF8:16A8 with [DS:6716h]+7, 04E2h, and byte 17h (in AX). */
    c->di = les(m, c, c->ds, 0x6716u);
    c->di = add16(c, c->di, 7u);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x04E2u;
    push16(m, c, c->ax);
    set_al(c, 0x17u);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x11D0u))
        return;

    /* Load bytes from [DS:49D2h]+186h and +188h. */
    c->di = les(m, c, c->ds, 0x49D2u);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x186u)));
    wr8(m, c->ss, local_x, get_al(c));
    c->di = les(m, c, c->ds, 0x49D2u);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x188u)));
    wr8(m, c->ss, local_y, get_al(c));

    /* Offset local_x based on DS:49FAh. */
    ds_49fa = rd8(m, c->ds, 0x49FAu);
    cmp8(c, ds_49fa, 3u);
    if (ds_49fa == 3u)
        wr8(m, c->ss, local_x, add8(c, rd8(m, c->ss, local_x), 0x0Du));

    ds_49fa = rd8(m, c->ds, 0x49FAu);
    cmp8(c, ds_49fa, 4u);
    if (ds_49fa == 4u)
        wr8(m, c->ss, local_x, add8(c, rd8(m, c->ss, local_x), 0x1Au));

    /* Store byte from DS:[local_y * 2Ch + local_x + 3648h] to DS:465Ah. */
    set_al(c, rd8(m, c->ss, local_x));
    cbw(c);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, local_y));
    cbw(c);
    c->dx = 0x002Cu;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3648u)));
    wr8(m, c->ds, 0x465Au, get_al(c));

    if (!call_near_0BDE(m, c, 0x121Cu))
        return;
    if (!call_near_0D13(m, c, 0x1220u))
        return;
    if (!call_near_0E9E(m, c, 0x1224u))
        return;
    if (!call_near_0000(m, c, 0x1228u))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_fill_battle_grid_and_run_dice_passes, 0x11B4u, ovl_0033_11b4)
