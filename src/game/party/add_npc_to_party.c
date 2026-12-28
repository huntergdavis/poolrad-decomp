/* OVL_006F_1262, GAME.OVR unit 6Fh [1262h,1426h).
 * Written by Gemini Helium from the disassembly, then made more readable;
 * checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_NEAR(0EC4)
DOS16_CALL_FAR(0AF8, 11C0)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(1446)
DOS16_CALL_NEAR(0482)

enum {
    DS_WIN1_PTR   = 0x49D6,
    WIN1_GATE_67C = 0x067C,
    REC_SIZE      = 0x011D,
    REC_BYTE_96   = 0x0096,
    REC_BYTE_9E   = 0x009E,
    REC_BYTE_AB   = 0x00AB,
    REC_BYTE_BB   = 0x00BB,
    REC_BYTE_BC   = 0x00BC,

    TBL_DEFAULT   = 0x08E1,
    TBL_INDEX_0   = 0x08D7,
    TBL_INDEX_5   = 0x08EB,
    TBL_INDEX_6   = 0x08F5,
    TBL_BYTE_BB   = 0x08C7,
};

static bool pick_from_table(machine *m, cpu *c, uint16_t ret_ip, uint16_t table_base)
{
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 5);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, ret_ip))
        return false;
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_9E)));
    cbw(c);
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + table_base)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    wr8(m, c->es, (uint16_t)(c->di + REC_BYTE_BC), get_al(c));
    return true;
}

/* Collect indices 0..6 whose signed byte at +96h..+9Ch is positive. Fall back to index 2 if none. */
static void collect_positive_indices(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 9), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0A), 0);

    for (;;) {
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - 0x0A));
        set_al(c, idx);
        cbw(c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
        c->di = add16(c, c->di, c->ax);
        int8_t val = (int8_t)rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_96));
        cmp8(c, (uint8_t)val, 0);
        if (val > 0) {
            uint8_t count = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
            wr8(m, c->ss, (uint16_t)(c->bp - 9), count);
            set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0A)));
            set_al(c, count);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x0F), get_dl(c));
        }

        idx = rd8(m, c->ss, (uint16_t)(c->bp - 0x0A));
        cmp8(c, idx, 6);
        if (idx == 6)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x0A),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0A))));
    }

    uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp - 9));
    cmp8(c, count, 0);
    if (count == 0) {
        /* Fallback: single entry with index 2. */
        wr8(m, c->ss, (uint16_t)(c->bp - 9), 1);
        set_al(c, 1);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x0F), 2);
    }
}

static bool dispatch_index(machine *m, cpu *c, uint8_t index)
{
    cmp8(c, index, 0);
    if (index == 0)
        return pick_from_table(m, c, 0x131F, TBL_INDEX_0);
    cmp8(c, index, 5);
    if (index == 5)
        return pick_from_table(m, c, 0x1356, TBL_INDEX_5);
    cmp8(c, index, 6);
    if (index == 6)
        return pick_from_table(m, c, 0x138C, TBL_INDEX_6);
    return pick_from_table(m, c, 0x13BE, TBL_DEFAULT);
}

static bool pick_byte_bb(machine *m, cpu *c)
{
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 8);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x13EE))
        return false;

    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + REC_BYTE_9E)));
    cbw(c);
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + TBL_BYTE_BB)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    wr8(m, c->es, (uint16_t)(c->di + REC_BYTE_BB), get_al(c));
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_WIN1_PTR);
    uint16_t gate = rd16(m, c->es, (uint16_t)(c->di + WIN1_GATE_67C));
    cmp16(c, gate, 7);
    if (gate > 7)
        return true;

    c->ax = REC_SIZE;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x1280))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 6)));
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 8)));
    if (!call_near_0EC4(m, c, 0x1294))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x12), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->es);

    c->ax = 0x100;
    push16(m, c, c->ax);
    if (!call_0AF8_11C0(m, c, 0x12A6))
        return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x12));
    wr8(m, c->es, (uint16_t)(c->di + REC_BYTE_AB), get_al(c));

    collect_positive_indices(m, c);

    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x1303))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 9), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 9)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    uint8_t chosen = rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x0F));
    set_al(c, chosen);

    if (!dispatch_index(m, c, chosen))
        return false;
    if (!pick_byte_bb(m, c))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 6)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 8)));
    if (!call_near_1446(m, c, 0x1419))
        return false;

    set_al(c, 1);
    push16(m, c, c->ax);
    return call_near_0482(m, c, 0x1420);
}

static void ovl_006f_1262(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_add_npc_to_party, 0x1262u, ovl_006f_1262)
