/* OVL_0017_0627, GAME.OVR unit 17h [0627h,0809h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0464, 0111)
DOS16_CALL_FAR(0464, 1951)
DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(0464, 2595)
DOS16_CALL_FAR(0709, 0C3F)
DOS16_CALL_FAR(0AF8, 11C0)
DOS16_CALL_FAR(0464, 2A0D)
DOS16_CALL_FAR(0A40, 029C)
DOS16_CALL_FAR(0A40, 02FD)
DOS16_CALL_FAR(0899, 0104)
DOS16_CALL_NEAR(0206)

enum {
    LOC_HANDLE = 0x04,
    LOC_ACC = 0x08,
    LOC_IDX = 0x09,
    LOC_NAME = 0x32,
    LOC_DEADLINE = 0x36,
    LOC_LIMIT = 0x37,
    LOC_TMP_3C = 0x3C
};

static void push_ss_loc(machine *m, cpu *c, uint16_t loc)
{
    c->di = (uint16_t)(c->bp - loc);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool beep_step(machine *m, cpu *c, uint8_t tone, uint16_t ms, uint16_t r1, uint16_t r2)
{
    push_al(m, c, 1);
    push_al(m, c, tone);
    if (!call_0464_2A0D(m, c, r1))
        return false;
    c->ax = ms;
    push16(m, c, c->ax);
    return call_0A40_029C(m, c, r2);
}

static bool wait_for_key_or_timeout(machine *m, cpu *c)
{
    for (;;) {
        uint8_t mode = rd8(m, c->ds, 0x4A1E);
        cmp8(c, mode, 1);
        if (mode == 1) {
            c->ax = 4;
            push16(m, c, c->ax);
            if (!call_0AF8_11C0(m, c, 0x0721))
                return false;
            c->dx = xor16(c, c->dx, c->dx);
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_ACC), add16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_ACC)), c->ax));
            wr16(m, c->ss, (uint16_t)(c->bp - (LOC_ACC - 2)), adc16(c, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_ACC - 2))), c->dx));

            int16_t hi = (int16_t)rd16(m, c->ss, (uint16_t)(c->bp - (LOC_ACC - 2)));
            cmp16(c, (uint16_t)hi, 0);
            bool hit = false;
            if (hi > 0) {
                hit = true;
            } else if (hi == 0) {
                uint16_t lo = rd16(m, c->ss, (uint16_t)(c->bp - LOC_ACC));
                cmp16(c, lo, 0xC350);
                hit = (lo > 0xC350);
            }

            if (hit) {
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - LOC_ACC), c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp - (LOC_ACC - 2)), c->ax);
                c->ax = 3;
                push16(m, c, c->ax);
                if (!call_0AF8_11C0(m, c, 0x074F))
                    return false;
                c->ax = inc16(c, c->ax);
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT), get_al(c));
                set_al(c, 0);
                uint8_t lim = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT));
                cmp8(c, 0, lim);
                /* JBE after CMP 0, lim is always taken for unsigned byte lim. */
                {
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0);
                    for (;;) {
                        if (!beep_step(m, c, 9, 0x96, 0x0770, 0x0779)) return false;
                        if (!beep_step(m, c, 0x0B, 0x64, 0x0784, 0x078D)) return false;
                        if (!beep_step(m, c, 0x0F, 0x32, 0x0798, 0x07A1)) return false;
                        if (!beep_step(m, c, 0x0B, 0x64, 0x07AC, 0x07B5)) return false;
                        if (!beep_step(m, c, 9, 0x96, 0x07C0, 0x07C9)) return false;
                        push_al(m, c, 1);
                        push_al(m, c, 1);
                        if (!call_0464_2A0D(m, c, 0x07D4)) return false;

                        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
                        lim = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT));
                        set_al(c, i);
                        cmp8(c, i, lim);
                        if (i == lim)
                            break;
                        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, i));
                    }
                }
            }
        }

        if (!call_0A40_02FD(m, c, 0x07E1))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0)
            return true;

        if (!call_0709_0C3F(m, c, 0x07EA))
            return false;
        uint16_t dl_hi = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_DEADLINE - 2)));
        cmp16(c, c->dx, dl_hi);
        if ((int16_t)c->dx > (int16_t)dl_hi)
            return true;
        if ((int16_t)c->dx == (int16_t)dl_hi) {
            uint16_t dl_lo = rd16(m, c->ss, (uint16_t)(c->bp - LOC_DEADLINE));
            cmp16(c, c->ax, dl_lo);
            if (c->ax >= dl_lo)
                return true;
        }
    }
}

static void ovl_0017_0627(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x3C);

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_ACC), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (LOC_ACC - 2)), c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_HANDLE), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (LOC_HANDLE - 2)), c->ax);

    c->di = 0x547C;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    push_ss_loc(m, c, LOC_NAME);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0650)) return;
    wr8(m, c->ds, 0x547C, 0);

    push_ss_loc(m, c, LOC_TMP_3C);
    c->di = 0x0621;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0664)) return;
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_ss_loc(m, c, LOC_HANDLE);
    if (!call_0464_0111(m, c, 0x0677)) return;

    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_HANDLE - 2))));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_HANDLE)));
    if (!call_0464_1951(m, c, 0x0688)) return;

    c->ax = 5;
    push16(m, c, c->ax);
    if (!call_near_0000(m, c, 0x0690)) return;

    uint8_t g = rd8(m, c->ds, 0x49D1);
    cmp8(c, g, 0);
    if (g == 0) {
        push_ss_loc(m, c, LOC_NAME);
        c->di = 0x547C;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        c->ax = 0xFF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x06AA)) return;
    } else {
        push_ss_loc(m, c, LOC_TMP_3C);
        c->di = 0x0621;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x06BC)) return;
        push_al(m, c, 2);
        push_al(m, c, 0);
        push_al(m, c, 0);
        push_ss_loc(m, c, LOC_HANDLE);
        if (!call_0464_0111(m, c, 0x06CF)) return;

        push_ss_loc(m, c, LOC_NAME);
        c->di = 0x547C;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        c->ax = 0xFF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x06E2)) return;

        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_HANDLE - 2))));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_HANDLE)));
        if (!call_0464_1951(m, c, 0x06F3)) return;

        push_ss_loc(m, c, LOC_HANDLE);
        if (!call_0464_2595(m, c, 0x06FD)) return;

        if (!call_0709_0C3F(m, c, 0x0702)) return;
        c->ax = add16(c, c->ax, 0x01F4);
        c->dx = adc16(c, c->dx, 0);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_DEADLINE), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_DEADLINE - 2)), c->dx);

        if (!wait_for_key_or_timeout(m, c)) return;
        if (!call_0899_0104(m, c, 0x0801)) return;
        if (!call_near_0206(m, c, 0x0805)) return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0017_0627, 0x0627u, ovl_0017_0627)
