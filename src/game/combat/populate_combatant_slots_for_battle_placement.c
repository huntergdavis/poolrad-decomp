/* OVL_0033_19F5, GAME.OVR unit 33h [19F5h,1E1Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(00BA, 23DB)
DOS16_CALL_FAR(03E0, 0039)
DOS16_CALL_FAR(0AF8, 0A5B)
DOS16_CALL_FAR(0899, 0122)
DOS16_CALL_NEAR(1577)
DOS16_CALL_FAR(0078, 002A)

/* Computes [bp-0x0B] zero-extended and shifted left by 2 into DI. */
static uint16_t slot_off(machine *m, cpu *c, uint16_t bp)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x0B)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return c->di;
}

/* Calls 0AF8:0A5B with DX:AX = sbyte(DS:[DS:[0x6AAF] + tbl_off]) and
 * BX:CX = word(ES:[DI + 0x0582]) from ES:DI = DS:[0x49D6], then adds
 * sbyte(DS:[base_off]) and stores AL at DS:[out_off]. */
static bool call_and_add_byte(machine *m, cpu *c, uint16_t tbl_off,
                              uint16_t base_off, uint16_t out_off, uint16_t ret_ip)
{
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0582));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + tbl_off)));
    cbw(c);
    cwd(c);
    if (!call_0AF8_0A5B(m, c, ret_ip))
        return false;
    c->cx = c->ax;
    c->bx = c->dx;
    set_al(c, rd8(m, c->ds, base_off));
    cbw(c);
    cwd(c);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    wr8(m, c->ds, out_off, get_al(c));
    return true;
}

/* Computes DI = [bp-0x0D] * 0x0C + sbyte([bp-0x02]) * 2. */
static uint16_t pair_off(machine *m, cpu *c, uint16_t bp)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x02)));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x0D)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x000Cu;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    return c->di;
}

/* Computes DI = sbyte(DS:[0x4658]) * 0x108 + [bp-0x0C] * 0x42
 * + sbyte([bp-0x02]) * 0x0B + sbyte([bp-0x01]). */
static uint16_t cell_off(machine *m, cpu *c, uint16_t bp)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x01)));
    cbw(c);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x02)));
    cbw(c);
    c->dx = 0x000Bu;
    mul16(c, c->dx);
    c->bx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x0C)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x0042u;
    mul16(c, c->dx);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ds, 0x4658));
    cbw(c);
    c->dx = 0x0108u;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    c->di = add16(c, c->di, c->bx);
    c->ax = pop16(m, c);
    c->di = add16(c, c->di, c->ax);
    return c->di;
}

/* Loads ES:DI = DS:[0x6716] and adds sbyte([bp-0x02]) * 0x32 + sbyte([bp-0x01]). */
static uint16_t ptr6716_off(machine *m, cpu *c, uint16_t bp)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x01)));
    cbw(c);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x02)));
    cbw(c);
    c->dx = 0x0032u;
    mul16(c, c->dx);
    c->di = les(m, c, c->ds, 0x6716);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
    return c->di;
}

/* Computes DI = DS:[0x6715] * 7. */
static uint16_t rec7_off(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, 0x6715));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x0007u;
    mul16(c, c->dx);
    c->di = c->ax;
    return c->di;
}

static void ovl_0033_19f5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0010);
    uint16_t bp = c->bp;

    if (!call_00BA_23DB(m, c, 0x1A00))
        return;

    /* Clear DS:[4*i + 0x5F2A] for i = 1..0xFF. */
    wr8(m, c->ss, (uint16_t)(bp - 0x0F), 0);
    wr8(m, c->ss, (uint16_t)(bp - 0x0E), 0);
    wr8(m, c->ss, (uint16_t)(bp - 0x0B), 1);
    for (;;) {
        c->di = slot_off(m, c, bp);
        wr8(m, c->ds, (uint16_t)(c->di + 0x5F2A), 0);
        uint8_t idx = rd8(m, c->ss, (uint16_t)(bp - 0x0B));
        cmp8(c, idx, 0xFF);
        if (idx == 0xFF)
            break;
        wr8(m, c->ss, (uint16_t)(bp - 0x0B), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x0B))));
    }

    if (!call_03E0_0039(m, c, 0x1A2C))
        return;

    wr8(m, c->ds, 0x4650, 0);
    wr8(m, c->ds, 0x4652, 0);
    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    wr8(m, c->ds, 0x4656, get_al(c));

    if (!call_and_add_byte(m, c, 0x2736, 0x4650, 0x4651, 0x1A61))
        return;
    if (!call_and_add_byte(m, c, 0x273F, 0x4652, 0x4653, 0x1A92))
        return;

    /* DS:[0x4657] = ((DS:[0x6AAF] + 4) % 8) >> 1 (signed idiv, dividend non-negative). */
    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 4);
    cwd(c);
    c->cx = 8;
    idiv16(c, c->cx);
    uint16_t rem = c->dx;
    c->dx = c->ax;
    c->ax = shr16(c, rem, 1);
    wr8(m, c->ds, 0x4657, get_al(c));

    /* DS:[0x4654 + i] = (DS:[0x6814 + i] + 1) >> 1 for i = 0, 1. */
    wr8(m, c->ds, 0x4658, 0);
    for (;;) {
        set_al(c, rd8(m, c->ds, 0x4658));
        cbw(c);
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + PR_SIDE_ACTIVE_CHARACTER_COUNT)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = inc16(c, c->ax);
        c->ax = shr16(c, c->ax, 1);
        set_dl(c, get_al(c));
        set_al(c, rd8(m, c->ds, 0x4658));
        cbw(c);
        c->di = c->ax;
        wr8(m, c->ds, (uint16_t)(c->di + 0x4654), get_dl(c));
        uint8_t cur = rd8(m, c->ds, 0x4658);
        cmp8(c, cur, 1);
        if (cur == 1)
            break;
        wr8(m, c->ds, 0x4658, inc8(c, rd8(m, c->ds, 0x4658)));
    }

    /* Fill DS:[0x4440 + cell_off] for DS:[0x4658] in 0..1, [bp-0x0C] in 0..3,
     * [bp-0x02] in 0..5, [bp-0x01] in 0..0x0A using signed comparisons against
     * DS:[pair_off + 0x0306] and DS:[pair_off + 0x0307]. */
    wr8(m, c->ds, 0x4658, 0);
    for (;;) {
        wr8(m, c->ss, (uint16_t)(bp - 0x0C), 0);
        for (;;) {
            uint8_t c_val = rd8(m, c->ss, (uint16_t)(bp - 0x0C));
            cmp8(c, c_val, 1);
            if (c_val == 1) {
                wr8(m, c->ss, (uint16_t)(bp - 0x0D), 4);
            } else {
                set_al(c, rd8(m, c->ds, 0x4658));
                cbw(c);
                c->di = c->ax;
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x4656)));
                wr8(m, c->ss, (uint16_t)(bp - 0x0D), get_al(c));
            }
            wr8(m, c->ss, (uint16_t)(bp - 0x02), 0);
            for (;;) {
                wr8(m, c->ss, (uint16_t)(bp - 0x01), 0);
                for (;;) {
                    c->di = pair_off(m, c, bp);
                    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x0306)));
                    uint8_t b1 = rd8(m, c->ss, (uint16_t)(bp - 0x01));
                    cmp8(c, get_al(c), b1);
                    uint8_t mark = 0;
                    if ((int8_t)get_al(c) <= (int8_t)b1) {
                        c->di = pair_off(m, c, bp);
                        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x0307)));
                        b1 = rd8(m, c->ss, (uint16_t)(bp - 0x01));
                        cmp8(c, get_al(c), b1);
                        if ((int8_t)get_al(c) >= (int8_t)b1)
                            mark = 1;
                    }
                    c->di = cell_off(m, c, bp);
                    wr8(m, c->ds, (uint16_t)(c->di + 0x4440), mark);
                    b1 = rd8(m, c->ss, (uint16_t)(bp - 0x01));
                    cmp8(c, b1, 0x0A);
                    if (b1 == 0x0A)
                        break;
                    wr8(m, c->ss, (uint16_t)(bp - 0x01), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x01))));
                }
                uint8_t b2 = rd8(m, c->ss, (uint16_t)(bp - 0x02));
                cmp8(c, b2, 5);
                if (b2 == 5)
                    break;
                wr8(m, c->ss, (uint16_t)(bp - 0x02), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x02))));
            }
            c_val = rd8(m, c->ss, (uint16_t)(bp - 0x0C));
            cmp8(c, c_val, 3);
            if (c_val == 3)
                break;
            wr8(m, c->ss, (uint16_t)(bp - 0x0C), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x0C))));
        }
        uint8_t cur = rd8(m, c->ds, 0x4658);
        cmp8(c, cur, 1);
        if (cur == 1)
            break;
        wr8(m, c->ds, 0x4658, inc8(c, rd8(m, c->ds, 0x4658)));
    }

    /* Walk the far-pointer list starting at DS:[0x5D96]:[0x5D98];
     * [bp-0x0A]:[bp-0x08] is current, [bp-0x06]:[bp-0x04] is previous,
     * next link is at ES:[DI+0x0104]:[DI+0x0106]. */
    wr8(m, c->ss, (uint16_t)(bp - 0x0B), 1);
    wr8(m, c->ds, 0x5F2A, 1);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(bp - 0x06), c->ax);
    wr16(m, c->ss, (uint16_t)(bp - 0x04), c->dx);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(bp - 0x0A), c->ax);
    wr16(m, c->ss, (uint16_t)(bp - 0x08), c->dx);

    while ((c->ax = or16(c, rd16(m, c->ss, (uint16_t)(bp - 0x0A)),
                         rd16(m, c->ss, (uint16_t)(bp - 0x08)))) != 0) {
        if (!call_0899_0122(m, c, 0x1C20))
            return;

        c->cx = rd16(m, c->ss, (uint16_t)(bp - 0x0A));
        c->bx = rd16(m, c->ss, (uint16_t)(bp - 0x08));
        c->di = slot_off(m, c, bp);
        wr16(m, c->ds, (uint16_t)(c->di + 0x65B9), c->cx);
        wr16(m, c->ds, (uint16_t)(c->di + 0x65BB), c->bx);

        c->di = les(m, c, c->ss, (uint16_t)(bp - 0x0A));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x010E)));
        wr8(m, c->ds, 0x4658, get_al(c));

        set_dl(c, rd8(m, c->ss, (uint16_t)(bp - 0x0B)));
        c->di = slot_off(m, c, bp);
        wr8(m, c->ds, (uint16_t)(c->di + 0x5F29), get_dl(c));

        c->di = les(m, c, c->ss, (uint16_t)(bp - 0x0A));
        set_al(c, and8(c, rd8(m, c->es, (uint16_t)(c->di + 0x006C)), 7));
        set_dl(c, get_al(c));
        c->di = slot_off(m, c, bp);
        wr8(m, c->ds, (uint16_t)(c->di + 0x5F2A), get_dl(c));

        /* Push AX = [bp-0x0B] with AH = 0 from slot_off, then call near 1577. */
        set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x0B)));
        push16(m, c, c->ax);
        if (!call_near_1577(m, c, 0x1C78))
            return;

        if (or8(c, get_al(c), get_al(c)) != 0) {
            c->ax = rd16(m, c->ss, (uint16_t)(bp - 0x0A));
            c->dx = rd16(m, c->ss, (uint16_t)(bp - 0x08));
            wr16(m, c->ss, (uint16_t)(bp - 0x06), c->ax);
            wr16(m, c->ss, (uint16_t)(bp - 0x04), c->dx);

            c->di = les(m, c, c->ss, (uint16_t)(bp - 0x0A));
            uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x010D));
            cmp8(c, b10d, 0);
            if (b10d == 0) {
                c->di = slot_off(m, c, bp);
                wr8(m, c->ds, (uint16_t)(c->di + 0x5F2A), 0);
                uint8_t b84d4 = rd8(m, c->ds, 0x84D4);
                cmp8(c, b84d4, 0);
                if (b84d4 == 0) {
                    c->di = les(m, c, c->ss, (uint16_t)(bp - 0x0A));
                    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
                    uint8_t b13 = rd8(m, c->es, (uint16_t)(c->di + 0x0013));
                    cmp8(c, b13, 0);
                    if (b13 == 0) {
                        /* Record saved byte and write 0x1F at DS:[0x6716] offset + 7. */
                        c->di = slot_off(m, c, bp);
                        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + PR_COMBAT_SLOT_X)));
                        wr8(m, c->ss, (uint16_t)(bp - 0x01), get_al(c));
                        c->di = slot_off(m, c, bp);
                        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + PR_COMBAT_SLOT_Y)));
                        wr8(m, c->ss, (uint16_t)(bp - 0x02), get_al(c));

                        wr8(m, c->ds, 0x6715, inc8(c, rd8(m, c->ds, 0x6715)));

                        c->di = ptr6716_off(m, c, bp);
                        set_cl(c, rd8(m, c->es, (uint16_t)(c->di + 7u)));
                        c->di = rec7_off(m, c);
                        wr8(m, c->ds, (uint16_t)(c->di + 0x66DC), get_cl(c));

                        c->di = ptr6716_off(m, c, bp);
                        wr8(m, c->es, (uint16_t)(c->di + 7u), 0x1F);

                        c->cx = rd16(m, c->ss, (uint16_t)(bp - 0x0A));
                        c->bx = rd16(m, c->ss, (uint16_t)(bp - 0x08));
                        c->di = rec7_off(m, c);
                        wr16(m, c->ds, (uint16_t)(c->di + PR_MARKER_CHARACTER_OFF), c->cx);
                        wr16(m, c->ds, (uint16_t)(c->di + PR_MARKER_CHARACTER_SEG), c->bx);

                        set_cl(c, rd8(m, c->ss, (uint16_t)(bp - 0x01)));
                        c->di = rec7_off(m, c);
                        wr8(m, c->ds, (uint16_t)(c->di + 0x66DA), get_cl(c));

                        set_cl(c, rd8(m, c->ss, (uint16_t)(bp - 0x02)));
                        c->di = rec7_off(m, c);
                        wr8(m, c->ds, (uint16_t)(c->di + 0x66DB), get_cl(c));
                    }
                }
            }
            if (!call_03E0_0039(m, c, 0x1D79))
                return;
            wr8(m, c->ss, (uint16_t)(bp - 0x0B), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x0B))));
            wr8(m, c->ds, 0x5F2A, inc8(c, rd8(m, c->ds, 0x5F2A)));
            wr8(m, c->ss, (uint16_t)(bp - 0x0E), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x0E))));
        } else {
            c->di = slot_off(m, c, bp);
            wr8(m, c->ds, (uint16_t)(c->di + 0x5F2A), 0);
            c->di = les(m, c, c->ss, (uint16_t)(bp - 0x0A));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
            uint8_t b13 = rd8(m, c->es, (uint16_t)(c->di + 0x0013));
            cmp8(c, b13, 1);
            if (b13 == 1) {
                /* Clear slot pointer, copy current to DS:[0x5D92]:[0x5D94], push 1 then 0 (AL only) for 0078:002A. */
                wr8(m, c->ss, (uint16_t)(bp - 0x0F), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x0F))));
                c->di = slot_off(m, c, bp);
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->ds, (uint16_t)(c->di + 0x65B9), c->ax);
                wr16(m, c->ds, (uint16_t)(c->di + 0x65BB), c->ax);
                c->ax = rd16(m, c->ss, (uint16_t)(bp - 0x0A));
                c->dx = rd16(m, c->ss, (uint16_t)(bp - 0x08));
                wr16(m, c->ds, 0x5D92, c->ax);
                wr16(m, c->ds, 0x5D94, c->dx);
                set_al(c, 1);
                push16(m, c, c->ax);
                set_al(c, 0);
                push16(m, c, c->ax);
                if (!call_0078_002A(m, c, 0x1DD4))
                    return;
                c->ax = rd16(m, c->ss, (uint16_t)(bp - 0x06));
                c->dx = rd16(m, c->ss, (uint16_t)(bp - 0x04));
                wr16(m, c->ss, (uint16_t)(bp - 0x0A), c->ax);
                wr16(m, c->ss, (uint16_t)(bp - 0x08), c->dx);
            } else {
                c->ax = rd16(m, c->ss, (uint16_t)(bp - 0x0A));
                c->dx = rd16(m, c->ss, (uint16_t)(bp - 0x08));
                wr16(m, c->ss, (uint16_t)(bp - 0x06), c->ax);
                wr16(m, c->ss, (uint16_t)(bp - 0x04), c->dx);
                wr8(m, c->ss, (uint16_t)(bp - 0x0B), inc8(c, rd8(m, c->ss, (uint16_t)(bp - 0x0B))));
                wr8(m, c->ds, 0x5F2A, inc8(c, rd8(m, c->ds, 0x5F2A)));
            }
        }

        c->di = les(m, c, c->ss, (uint16_t)(bp - 0x0A));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0106));
        wr16(m, c->ss, (uint16_t)(bp - 0x0A), c->ax);
        wr16(m, c->ss, (uint16_t)(bp - 0x08), c->dx);
    }

    c->di = les(m, c, c->ss, (uint16_t)(bp - 0x06));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x0104), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x0106), c->ax);

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_populate_combatant_slots_for_battle_placement, 0x19F5u, ovl_0033_19f5)
