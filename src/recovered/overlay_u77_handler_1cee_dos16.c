/* OVL_0077_1CEE, GAME.OVR unit 77h [1CEEh,1EC8h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1073)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 1509)
DOS16_CALL_FAR(008F, 0025)
DOS16_CALL_FAR(03F1, 0137)

enum {
    ARG_ITEM = 0x06,
    LOC_PRICE = 0x02,
    LOC_PART1 = 0x04,
    LOC_PART2 = 0x06,
    LOC_OUT = 0x08,
    LOC_TXT_17 = 0x17,
    LOC_TXT_1D = 0x1D,
    LOC_TXT_3F = 0x3F,
    LOC_BUF_108 = 0x108,
    LOC_BUF_208 = 0x208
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

static void compute_price(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PRICE), c->ax);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    uint16_t v3a = rd16(m, c->es, (uint16_t)(c->di + 0x3A));
    cmp16(c, v3a, 0);
    if (v3a > 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x3A));
        c->ax = shr16(c, c->ax, 1);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_PRICE), c->ax);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    uint8_t qty = rd8(m, c->es, (uint16_t)(c->di + 0x39));
    cmp8(c, qty, 1);
    if (qty <= 1)
        return;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    uint8_t kind = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
    cmp8(c, kind, 0x49);
    bool direct_mul = false;
    if (kind == 0x49) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
        kind = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
        cmp8(c, kind, 0x1C);
        direct_mul = (kind == 0x1C);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x39)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    mul16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PRICE)));
    if (!direct_mul) {
        c->dx = xor16(c, c->dx, c->dx);
        c->cx = 0x14;
        div16(c, c->cx);
    }
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PRICE), c->ax);
}

static bool sell_item(machine *m, cpu *c)
{
    push_ss_loc(m, c, LOC_TXT_1D);
    push_cs_off(m, c, 0x1CC0);
    if (!call_0AF8_0B0B(m, c, 0x1DF5))
        return false;
    if (!call_00BA_1693(m, c, 0x1DFA))
        return false;

    push_far_at(m, c, c->ds, 0x5D92);
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    if (!call_00BA_1509(m, c, 0x1E0D))
        return false;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PRICE));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = 5;
    div16(c, c->cx);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PART1), c->ax);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PRICE));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = 5;
    div16(c, c->cx);
    uint16_t tmp = c->dx;
    c->dx = c->ax;
    c->ax = tmp;
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PART2), c->ax);

    push_far_at(m, c, c->ds, 0x5D92);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PART2));
    c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PART1)));
    push16(m, c, c->ax);
    push_ss_loc(m, c, LOC_OUT);
    if (!call_008F_0025(m, c, 0x1E41))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_ss_loc(m, c, LOC_TXT_3F);
        push_cs_off(m, c, 0x1CC6);
        if (!call_0AF8_0B0B(m, c, 0x1E54))
            return false;
        if (!call_00BA_1693(m, c, 0x1E59))
            return false;

        uint16_t out = rd16(m, c->ss, (uint16_t)(c->bp - LOC_OUT));
        uint16_t part1 = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PART1));
        c->ax = out;
        cmp16(c, out, part1);
        if (out > part1) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PART1));
            c->di = les(m, c, c->ds, 0x5D92);
            wr16(m, c->es, (uint16_t)(c->di + 0x90), add16(c, rd16(m, c->es, (uint16_t)(c->di + 0x90)), c->ax));
        } else {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_OUT));
            c->di = les(m, c, c->ds, 0x5D92);
            wr16(m, c->es, (uint16_t)(c->di + 0x90), add16(c, rd16(m, c->es, (uint16_t)(c->di + 0x90)), c->ax));
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PART1));
            c->ax = sub16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_OUT)));
            c->dx = xor16(c, c->dx, c->dx);
            wr16(m, c->ds, 0x6804, add16(c, rd16(m, c->ds, 0x6804), c->ax));
            wr16(m, c->ds, 0x6806, adc16(c, rd16(m, c->ds, 0x6806), c->dx));
        }
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PART2));
        c->di = les(m, c, c->ds, 0x5D92);
        wr16(m, c->es, (uint16_t)(c->di + 0x8E), add16(c, rd16(m, c->es, (uint16_t)(c->di + 0x8E)), c->ax));
    } else {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PART1));
        c->di = les(m, c, c->ds, 0x5D92);
        wr16(m, c->es, (uint16_t)(c->di + 0x90), add16(c, rd16(m, c->es, (uint16_t)(c->di + 0x90)), c->ax));
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PART2));
        c->di = les(m, c, c->ds, 0x5D92);
        wr16(m, c->es, (uint16_t)(c->di + 0x8E), add16(c, rd16(m, c->es, (uint16_t)(c->di + 0x8E)), c->ax));
    }
    return true;
}

static void ovl_0077_1cee(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0208);

    compute_price(m, c);

    push_far_at(m, c, c->ds, 0x4716);
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, 0);
    if (!call_00BA_0442(m, c, 0x1D74)) return;

    push_al(m, c, 1);
    push_al(m, c, 0x15);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, 0x0E);
    push_al(m, c, 1);
    push_ss_loc(m, c, LOC_BUF_208);
    push_cs_off(m, c, 0x1C8B);
    if (!call_0AF8_0B0B(m, c, 0x1D96)) return;
    push_ss_loc(m, c, LOC_BUF_108);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PRICE)));
    if (!call_00BA_1073(m, c, 0x1DA4)) return;
    if (!call_0AF8_0B98(m, c, 0x1DA9)) return;
    push_cs_off(m, c, 0x1C9A);
    if (!call_0AF8_0B98(m, c, 0x1DB3)) return;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x1DBD)) return;
    if (!call_0709_0768(m, c, 0x1DC2)) return;

    push_ss_loc(m, c, LOC_TXT_17);
    push_cs_off(m, c, 0x1CB1);
    if (!call_0AF8_0B0B(m, c, 0x1DD1)) return;
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    if (!call_03C5_0039(m, c, 0x1DDF)) return;
    cmp8(c, get_al(c), 0x59);
    if (get_al(c) == 0x59) {
        if (!sell_item(m, c))
            return;
    }

    push_al(m, c, 1);
    push_al(m, c, 0x15);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    if (!call_03F1_0137(m, c, 0x1EC2)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_0077_1cee, 0x1CEEu, ovl_0077_1cee)
