/* OVL_005E_116A, GAME.OVR unit 5Eh [116Ah,1351h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(1351)
DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(00BA, 09E3)
DOS16_CALL_FAR(00BA, 1FEB)
DOS16_CALL_FAR(03E0, 0075)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 23DB)
DOS16_CALL_FAR(00BA, 2637)

enum {
    ARG_REC = 0x06,
    LOC_ROLL = 0x01,
    LOC_LEFT = 0x02,
    LOC_CAP = 0x03,
    LOC_VAL = 0x04,
    LOC_ANY = 0x05,
    LOC_STOP = 0x06,
    LOC_TARGET = 0x0A,
    LOC_CAT = 0x0B,
    LOC_TXT_15 = 0x15,
    LOC_TXT_18 = 0x18,
    LOC_TXT_1B = 0x1B,
    LOC_TXT_1E = 0x1E
};

static void push_far_at(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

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

static void pick_category(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    int8_t v96 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x96));
    set_al(c, (uint8_t)v96);
    cmp8(c, (uint8_t)v96, 1);
    if (v96 >= 1) {
        cmp8(c, (uint8_t)v96, 8);
        if (v96 <= 8) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAT), get_al(c));
            return;
        }
    }
    cmp8(c, (uint8_t)v96, 9);
    if (v96 >= 9) {
        cmp8(c, (uint8_t)v96, 0x0D);
        if (v96 <= 0x0D) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAT), 9);
            return;
        }
    }
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAT), 0x0A);
}

static bool process_targets(machine *m, cpu *c)
{
    for (;;) {
        push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        push_ss_loc(m, c, LOC_TARGET);
        if (!call_near_1351(m, c, 0x120D))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0)
            return true;
        uint8_t left = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEFT));
        cmp8(c, left, 0);
        if (left == 0)
            return true;
        uint8_t stop = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STOP));
        cmp8(c, stop, 0);
        if (stop != 0)
            return true;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAT)));
        cbw(c);
        c->cx = c->ax;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x76)));
        cbw(c);
        c->dx = 0x0A;
        mul16(c, c->dx);
        c->di = c->ax;
        c->di = add16(c, c->di, c->cx);
        int8_t val = (int8_t)rd8(m, c->ds, (uint16_t)(c->di + 0x0447));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_VAL), (uint8_t)val);

        set_al(c, (uint8_t)val);
        cbw(c);
        cwd(c);
        c->ax = xor16(c, c->ax, c->dx);
        c->ax = sub16(c, c->ax, c->dx);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ROLL)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        cmp16(c, c->ax, c->dx);
        if ((int16_t)c->ax < (int16_t)c->dx) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), 1);
            continue;
        }

        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ANY), 1);
        push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
        push_al(m, c, 3);
        push_al(m, c, 0);
        if (!call_03E0_007F(m, c, 0x1270))
            return false;
        push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
        if (!call_00BA_09E3(m, c, 0x127B))
            return false;

        val = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL));
        cmp8(c, (uint8_t)val, 0);
        if (val > 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            wr8(m, c->es, (uint16_t)(c->di + 0x10), 1);
            push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
            push_al(m, c, 1);
            push_ss_loc(m, c, LOC_TXT_15);
            push_cs_off(m, c, 0x1140);
            if (!call_0AF8_0B0B(m, c, 0x12A6))
                return false;
            if (!call_00BA_1FEB(m, c, 0x12AB))
                return false;
        } else {
            push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
            push_ss_loc(m, c, LOC_TXT_18);
            push_cs_off(m, c, 0x114A);
            if (!call_0AF8_0B0B(m, c, 0x12C2))
                return false;
            push_al(m, c, 0x0A);
            push_al(m, c, 0);
            if (!call_00BA_16EC(m, c, 0x12CD))
                return false;
            push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
            if (!call_03E0_0075(m, c, 0x12D8))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
            wr8(m, c->es, (uint16_t)(c->di + 0x10C), 8);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TARGET));
            wr8(m, c->es, (uint16_t)(c->di + 0x10D), 0);
        }

        uint8_t cap = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAP));
        cmp8(c, cap, 0);
        if (cap > 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAP), dec8(c, cap));
        left = dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEFT)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_LEFT), left);
        cmp8(c, left, 0);
        if (left == 0) {
            cap = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAP));
            cmp8(c, cap, 0);
            if (cap > 0) {
                val = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL));
                cmp8(c, (uint8_t)val, 0);
                if (val < 0)
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LEFT), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEFT))));
            }
        }
        if (!call_00BA_17E3(m, c, 0x1310))
            return false;
    }
}

static void ovl_005e_116a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1E);

    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    push_ss_loc(m, c, LOC_TXT_1B);
    push_cs_off(m, c, 0x1130);
    if (!call_0AF8_0B0B(m, c, 0x1185)) return;
    push_al(m, c, 0x0A);
    push_al(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x1190)) return;
    if (!call_03C5_002F(m, c, 0x1195)) return;
    if (!call_0709_0DBE(m, c, 0x119A)) return;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ANY), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 0x11), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAP), 6);

    push_al(m, c, 1);
    push_al(m, c, 0x0C);
    if (!call_00B0_0048(m, c, 0x11BE)) return;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LEFT), get_al(c));

    push_al(m, c, 1);
    push_al(m, c, 0x14);
    if (!call_00B0_0048(m, c, 0x11CC)) return;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ROLL), get_al(c));

    pick_category(m, c);
    if (!process_targets(m, c)) return;

    uint8_t any = rd8(m, c->ss, (uint16_t)(c->bp - LOC_ANY));
    cmp8(c, any, 0);
    if (any == 0) {
        push_ss_loc(m, c, LOC_TXT_1E);
        push_cs_off(m, c, 0x1157);
        if (!call_0AF8_0B0B(m, c, 0x132E)) return;
        if (!call_00BA_1693(m, c, 0x1333)) return;
    }
    if (!call_00BA_23DB(m, c, 0x1338)) return;
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_00BA_2637(m, c, 0x1343)) return;
    wr8(m, c->ds, 0x6E31, get_al(c));
    if (!call_00BA_17E3(m, c, 0x134B)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_005e_116a, 0x116Au, ovl_005e_116a)
