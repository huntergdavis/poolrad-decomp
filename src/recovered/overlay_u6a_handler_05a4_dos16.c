/* OVL_006A_05A4, GAME.OVR unit 6Ah [05A4h,077Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(025C)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(0709, 0626)

enum {
    LOC_RET = 0x01,
    LOC_TITLE = 0x2A,
    LOC_ROW_FLAG = 0x3E,
    LOC_I = 0x3F,
    LOC_J = 0x40,
    LOC_COL = 0x41,
    LOC_CELLS = 0x42,
    LOC_ANY = 0x43,
    LOC_HDR = 0x51,
    LOC_TMP_143 = 0x143
};

static void push_ss_loc(machine *m, cpu *c, uint16_t loc)
{
    c->di = (uint16_t)(c->bp - loc);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static uint16_t cell_offset(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_I)));
    cbw(c);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_J)));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, c->dx);
    return (uint16_t)(c->bp + c->di - LOC_CELLS);
}

static bool collect_cells(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), 0);
    for (;;) {
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        set_al(c, i);
        cbw(c);
        c->di = c->ax;
        wr8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_ROW_FLAG), 0);

        wr8(m, c->ss, (uint16_t)(c->bp - LOC_J), 1);
        for (;;) {
            push_ss_loc(m, c, LOC_TMP_143);
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_J)));
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_I)));
            if (!call_near_025C(m, c, 0x05DD))
                return false;
            push16(m, c, c->ax);
            if (!call_00BA_1037(m, c, 0x05E3))
                return false;

            c->di = cell_offset(m, c);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->ax = 2;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x060D))
                return false;

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_J)));
            cbw(c);
            c->dx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_I)));
            cbw(c);
            c->si = c->ax;
            c->ax = shl16(c, c->ax, 1);
            c->ax = add16(c, c->ax, c->si);
            c->di = les(m, c, c->ds, 0x5D92);
            c->di = add16(c, c->di, c->ax);
            c->di = add16(c, c->di, c->dx);
            uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0xB1));
            cmp8(c, b, 0);
            if (b == 0) {
                push_cs_off(m, c, 0x056E);
                c->di = cell_offset(m, c);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->ax = 2;
                push16(m, c, c->ax);
                if (!call_0AF8_0B25(m, c, 0x065C))
                    return false;
            } else {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_I)));
                cbw(c);
                c->di = c->ax;
                wr8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_ROW_FLAG), 1);
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_ANY), 1);
            }

            uint8_t j = rd8(m, c->ss, (uint16_t)(c->bp - LOC_J));
            cmp8(c, j, 3);
            if (j == 3)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_J), inc8(c, j));
        }

        i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        cmp8(c, i, 1);
        if (i == 1)
            return true;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), inc8(c, i));
    }
}

static bool draw_rows(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    push_ss_loc(m, c, LOC_HDR);
    push_cs_off(m, c, 0x0570);
    if (!call_0AF8_0B0B(m, c, 0x069E))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x06A9))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CELLS), 3);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), 0);
    for (;;) {
        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        set_al(c, i);
        cbw(c);
        c->di = c->ax;
        uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_ROW_FLAG));
        cmp8(c, flag, 0);
        if (flag != 0) {
            set_al(c, i);
            cmp8(c, i, 0);
            if (i == 0) {
                push_cs_off(m, c, 0x057E);
                push_ss_loc(m, c, LOC_TITLE);
                c->ax = 0x28;
                push16(m, c, c->ax);
                if (!call_0AF8_0B25(m, c, 0x06DF))
                    return false;
            } else {
                cmp8(c, i, 1);
                if (i == 1) {
                    push_cs_off(m, c, 0x0591);
                    push_ss_loc(m, c, LOC_TITLE);
                    c->ax = 0x28;
                    push16(m, c, c->ax);
                    if (!call_0AF8_0B25(m, c, 0x06F8))
                        return false;
                }
            }

            push_al(m, c, 1);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELLS)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 0x11);
            push16(m, c, c->ax);
            push_al(m, c, 0x0A);
            push_ss_loc(m, c, LOC_TITLE);
            if (!call_0709_0626(m, c, 0x0711))
                return false;

            wr8(m, c->ss, (uint16_t)(c->bp - LOC_COL), 0x13);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_J), 1);
            for (;;) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COL)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = inc16(c, c->ax);
                push16(m, c, c->ax);
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELLS)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = add16(c, c->ax, 0x11);
                push16(m, c, c->ax);
                push_al(m, c, 0x0A);
                c->di = cell_offset(m, c);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                if (!call_0709_0626(m, c, 0x0757))
                    return false;

                wr8(m, c->ss, (uint16_t)(c->bp - LOC_COL), add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COL)), 3));
                uint8_t j = rd8(m, c->ss, (uint16_t)(c->bp - LOC_J));
                cmp8(c, j, 3);
                if (j == 3)
                    break;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_J), inc8(c, j));
            }
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_CELLS), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELLS))));
        }

        i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        cmp8(c, i, 1);
        if (i == 1)
            return true;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), inc8(c, i));
    }
}

static void ovl_006a_05a4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0144);

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ANY), 0);
    if (!collect_cells(m, c))
        return;

    uint8_t any = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ANY));
    cmp8(c, any, 0);
    if (any != 0) {
        if (!draw_rows(m, c))
            return;
    }

    any = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ANY));
    set_al(c, any);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_RET), any);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RET)));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006a_05a4, 0x05A4u, ovl_006a_05a4)
