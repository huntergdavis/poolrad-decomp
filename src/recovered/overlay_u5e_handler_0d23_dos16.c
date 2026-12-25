/* OVL_005E_0D23, GAME.OVR unit 5Eh [0D23h,0E52h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2E03)
DOS16_CALL_FAR(00BA, 2E8B)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_NEAR(0E52)

enum {
    ARG_REC = 0x06,
    LOC_VAL = 0x01,
    LOC_PREV = 0x02,
    LOC_CAP = 0x03,
    LOC_MIN = 0x04,
    LOC_FOUND = 0x05,
    LOC_ITEM = 0x09
};

static void push_far_at(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool compute_target_byte(machine *m, cpu *c)
{
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_00BA_2E03(m, c, 0x0D53))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = (uint16_t)(c->bp - LOC_ITEM);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_2E8B(m, c, 0x0D67))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND), 1);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0xCC));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_cl(c, 4);
            c->di = shl16(c, c->di, get_cl(c));
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x5587)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_MIN), get_al(c));
            cmp8(c, get_al(c), 2);
            if (get_al(c) < 2)
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_MIN), 2);
            wr8(m, c->ds, 0x681A, rd8(m, c->ss, (uint16_t)(c->bp - LOC_MIN)));
            return true;
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    wr8(m, c->ds, 0x681A, rd8(m, c->es, (uint16_t)(c->di + 0x113)));
    return true;
}

static void clamp_with_item(machine *m, cpu *c)
{
    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND));
    cmp8(c, found, 0);
    if (found == 0)
        return;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_ITEM));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_ITEM - 2))));
    if (c->ax == 0)
        return;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAP), 1);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_ITEM));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_ITEM - 2))));
    if (c->ax != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_ITEM));
        uint8_t v39 = rd8(m, c->es, (uint16_t)(c->di + 0x39));
        uint8_t cap = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAP));
        set_al(c, v39);
        cmp8(c, v39, cap);
        if (v39 > cap) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_ITEM));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAP), rd8(m, c->es, (uint16_t)(c->di + 0x39)));
        }
    }

    uint8_t cap = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAP));
    uint8_t val = rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL));
    set_al(c, cap);
    cmp8(c, cap, val);
    if (cap < val)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_VAL), cap);
}

static bool should_store_value(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t b8 = rd8(m, c->es, (uint16_t)(c->di + 8));
    cmp8(c, b8, 0);
    if (b8 == 0)
        return true;

    uint8_t val = rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL));
    uint8_t prev = rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV));
    set_al(c, val);
    cmp8(c, val, prev);
    if (val < prev)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    b8 = rd8(m, c->es, (uint16_t)(c->di + 8));
    cmp8(c, b8, 0);
    if (b8 == 0)
        return false;

    set_al(c, prev);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shl16(c, c->ax, 1);
    c->dx = c->ax;
    set_al(c, val);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cmp16(c, c->ax, c->dx);
    if ((int16_t)c->ax >= (int16_t)c->dx)
        return false;

    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND));
    cmp8(c, found, 0);
    return (found == 0);
}

static void ovl_005e_0d23(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0A);

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FOUND), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_PREV), rd8(m, c->es, (uint16_t)(c->di + 0x113)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xA1)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    wr8(m, c->es, (uint16_t)(c->di + 0x113), get_al(c));

    if (!compute_target_byte(m, c))
        return;

    wr8(m, c->ds, 0x681D, 0);
    push_al(m, c, 0x12);
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_00B0_002F(m, c, 0x0DBA))
        return;

    push_al(m, c, rd8(m, c->ds, 0x681A));
    if (!call_near_0E52(m, c, 0x0DC2))
        return;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_VAL), get_al(c));

    clamp_with_item(m, c);

    if (should_store_value(m, c)) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        wr8(m, c->es, (uint16_t)(c->di + 0x113), get_al(c));
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_005e_0d23, 0x0D23u, ovl_005e_0d23)
