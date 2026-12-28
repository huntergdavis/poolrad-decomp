/* RES_00BA_255B, START.EXE segment BAh [255Bh,2637h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0066)
DOS16_CALL_FAR(03DB, 003E)

/* Stack frame offsets and DS addresses referenced more than once. */
enum {
    ARG_P6 = 0x06,
    ARG_PA = 0x0A,
    LOC_M1 = 0x01,
    LOC_M2FE = 0x2FE,
    LOC_M2FF = 0x2FF,
    DS_6716 = 0x6716,
    DS_671B = 0x671B,
};

static void push_arg_pa(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PA + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PA)));
}

static bool body(machine *m, cpu *c)
{
    c->di = DS_671B;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - LOC_M2FE);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x00D8;
    push16(m, c, c->ax);
    if (!call_0AF8_1685(m, c, 0x2576))
        return false;

    c->di = les(m, c, c->ds, DS_6716);
    wr8(m, c->es, (uint16_t)(c->di + 6), 1);

    push_arg_pa(m, c);
    if (!call_03E0_005C(m, c, 0x258A))
        return false;
    push16(m, c, c->ax);

    push_arg_pa(m, c);
    if (!call_03E0_0061(m, c, 0x2596))
        return false;
    push16(m, c, c->ax);

    c->ax = 0x00FF;
    push16(m, c, c->ax);
    set_al(c, 0xFF);
    push16(m, c, c->ax);

    push_arg_pa(m, c);
    if (!call_03E0_0066(m, c, 0x25A9))
        return false;
    push16(m, c, c->ax);

    push16(m, c, rd16(m, c->ds, (uint16_t)(DS_6716 + 2)));
    push16(m, c, rd16(m, c->ds, DS_6716));
    if (!call_03DB_003E(m, c, 0x25B7))
        return false;

    c->di = les(m, c, c->ds, DS_6716);
    wr8(m, c->es, (uint16_t)(c->di + 6), 0);

    /* Scan entries indexed by [bp-0x2FF] starting at 1. */
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_M2FF), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_M2FF)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->si = c->di;
        c->di = shl16(c, c->di, 1);
        c->di = add16(c, c->di, c->si);

        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6718)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);

        c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9));
        c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BB));
        uint16_t arg_hi = rd16(m, c->ss, (uint16_t)(c->bp + ARG_P6 + 2));
        cmp16(c, c->dx, arg_hi);
        if (c->dx == arg_hi) {
            uint16_t arg_lo = rd16(m, c->ss, (uint16_t)(c->bp + ARG_P6));
            cmp16(c, c->ax, arg_lo);
            if (c->ax == arg_lo)
                break;
        }

        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_M2FF));
        set_al(c, idx);
        uint8_t limit = rd8(m, c->ds, 0x671A);
        cmp8(c, idx, limit);
        if (idx >= limit)
            break;

        uint16_t m2ff = (uint16_t)(c->bp - LOC_M2FF);
        wr8(m, c->ss, m2ff, inc8(c, rd8(m, c->ss, m2ff)));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_M2FF)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);

    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6719)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_M1), get_al(c));

    c->di = (uint16_t)(c->bp - LOC_M2FE);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = DS_671B;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 0x00D8;
    push16(m, c, c->ax);
    if (!call_0AF8_1685(m, c, 0x262E))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_M1)));
    return true;
}

static void res_00ba_255b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0300);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_read_halved_candidate_entry_byte, 0x255Bu, res_00ba_255b)
