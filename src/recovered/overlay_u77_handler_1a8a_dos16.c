/* OVL_0077_1A8A, GAME.OVR unit 77h [1A8Ah,1C8Bh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0096, 003E)
DOS16_CALL_NEAR(299C)
DOS16_CALL_FAR(00BA, 2B88)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(0096, 0039)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(0096, 0043)
DOS16_CALL_FAR(00BA, 1509)

/* Positive stack-frame argument offsets. */
enum {
    ARG_OUT_OFF = 0x06,
    ARG_ITEM_OFF = 0x0A,
    ARG_ITEM_SEG = 0x0C
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_NUMBER = 0x01,
    LOC_WORD_3 = 0x03,
    LOC_BYTE_4 = 0x04,
    LOC_STR_A = 0x0A,
    LOC_STR_11 = 0x11
};

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
}

static void push_al(machine *m, cpu *c, uint8_t val)
{
    set_al(c, val);
    push16(m, c, c->ax);
}

static void push_ss_local(machine *m, cpu *c, uint16_t neg)
{
    c->di = frame_off(c, neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void push_item(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_ITEM_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF)));
}

static void push_5d92(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
}

static bool show_use_text(machine *m, cpu *c)
{
    uint8_t number = rd8(m, c->ss, frame_off(c, LOC_NUMBER));
    cmp8(c, number, 0x38);
    if (number > 0x38)
        wr8(m, c->ss, frame_off(c, LOC_NUMBER), sub8(c, number, 0x17));

    push_5d92(m, c);
    push_ss_local(m, c, LOC_STR_11);
    push_cs_off(m, c, 0x1A77);
    if (!call_0AF8_0B0B(m, c, 0x1B49))
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x1B54))
        return false;

    uint8_t mode = rd8(m, c->ds, 0x49F3);
    cmp8(c, mode, 5);
    if (mode == 5) {
        push_al(m, c, 0);
        push_al(m, c, 0x17);
        push_al(m, c, 0x0A);
        push_ss_local(m, c, LOC_STR_A);
        push_cs_off(m, c, 0x1A84);
        if (!call_0AF8_0B0B(m, c, 0x1B73))
            return false;
        if (!call_0709_0626(m, c, 0x1B78))
            return false;
        push_5d92(m, c);
        push_item(m, c);
        push_al(m, c, 5);
        push_al(m, c, 0x17);
        push_al(m, c, 0);
        push_al(m, c, 1);
        if (!call_00BA_0442(m, c, 0x1B97))
            return false;
    } else {
        push_5d92(m, c);
        push_item(m, c);
        push_al(m, c, 1);
        push_al(m, c, 0x16);
        push_al(m, c, 0);
        push_al(m, c, 1);
        if (!call_00BA_0442(m, c, 0x1BB8))
            return false;
    }

    if (!call_0709_0DBE(m, c, 0x1BBD))
        return false;
    return call_00BA_17E3(m, c, 0x1BC2);
}

static bool consume_item(machine *m, cpu *c)
{
    push_item(m, c);
    if (!call_0096_003E(m, c, 0x1C27))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_5d92(m, c);
        push_item(m, c);
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_NUMBER)));
        return call_0096_0043(m, c, 0x1C42);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
    uint8_t b3c = rd8(m, c->es, (uint16_t)(c->di + 0x3C));
    cmp8(c, b3c, 0);
    if (b3c == 0)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
    uint8_t b39 = rd8(m, c->es, (uint16_t)(c->di + 0x39));
    cmp8(c, b39, 1);
    if (b39 > 1) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
        wr8(m, c->es, (uint16_t)(c->di + 0x39), dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x39))));
        return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
    wr8(m, c->es, (uint16_t)(c->di + 0x3C), dec8(c, rd8(m, c->es, (uint16_t)(c->di + 0x3C))));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
    b3c = rd8(m, c->es, (uint16_t)(c->di + 0x3C));
    cmp8(c, b3c, 0);
    if (b3c == 0) {
        push_5d92(m, c);
        push_item(m, c);
        return call_00BA_1509(m, c, 0x1C85);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr16(m, c->ss, frame_off(c, LOC_WORD_3), 0xFFFF);
    wr8(m, c->ds, 0x6DBF, 0);
    wr8(m, c->ss, frame_off(c, LOC_NUMBER), 0);

    push_item(m, c);
    if (!call_0096_003E(m, c, 0x1AA9))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_ITEM_SEG));
        wr16(m, c->ds, 0x6B80, c->ax);
        wr16(m, c->ds, 0x6B82, c->dx);
        push_al(m, c, 2);
        push_al(m, c, 1);
        push_ss_local(m, c, LOC_WORD_3);
        push_ss_local(m, c, LOC_BYTE_4);
        if (!call_near_299C(m, c, 0x1ACE))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_NUMBER), get_al(c));
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
        uint8_t b3d = rd8(m, c->es, (uint16_t)(c->di + 0x3D));
        cmp8(c, b3d, 0);
        if (b3d > 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
            uint8_t b3e = rd8(m, c->es, (uint16_t)(c->di + 0x3E));
            cmp8(c, b3e, 0x80);
            if (b3e < 0x80) {
                wr8(m, c->ds, 0x6DBF, 1);
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM_OFF));
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x3D)));
                wr8(m, c->ss, frame_off(c, LOC_NUMBER), get_al(c));
            }
        }
    }

    uint8_t number = rd8(m, c->ss, frame_off(c, LOC_NUMBER));
    cmp8(c, number, 0);
    if (number == 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        wr8(m, c->es, c->di, 0);
    } else {
        uint8_t mode = rd8(m, c->ds, 0x49F3);
        cmp8(c, mode, 5);
        if (mode == 5) {
            c->di = les(m, c, c->ds, 0x5D92);
            uint8_t b10f = rd8(m, c->es, (uint16_t)(c->di + 0x010F));
            cmp8(c, b10f, 0);
            if (b10f == 0) {
                if (!call_00BA_2B88(m, c, 0x1B1E))
                    return false;
            }
        }

        uint8_t flag = rd8(m, c->ds, 0x6DBF);
        cmp8(c, flag, 0);
        if (flag != 0) {
            if (!show_use_text(m, c))
                return false;
        }

        wr8(m, c->ds, 0x6DBF, 1);
        push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_NUMBER)));
        c->di = les(m, c, c->ds, 0x5D92);
        push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x010F)));
        push_al(m, c, 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0096_0039(m, c, 0x1BE2))
            return false;
        wr8(m, c->ds, 0x6DBF, 0);

        mode = rd8(m, c->ds, 0x49F3);
        cmp8(c, mode, 5);
        if (mode == 5) {
            set_al(c, rd8(m, c->ss, frame_off(c, LOC_NUMBER)));
            set_ah(c, 0);
            c->di = c->ax;
            set_cl(c, 4);
            c->di = shl16(c, c->di, get_cl(c));
            uint8_t entry = rd8(m, c->ds, (uint16_t)(c->di + 0x3205));
            cmp8(c, entry, 0);
            if (entry != 0) {
                push_5d92(m, c);
                if (!call_00BA_2637(m, c, 0x1C0D))
                    return false;
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
                wr8(m, c->es, c->di, get_al(c));
            }
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_OFF));
    uint8_t out_val = rd8(m, c->es, c->di);
    cmp8(c, out_val, 0);
    if (out_val != 0)
        return consume_item(m, c);
    return true;
}

static void ovl_0077_1a8a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_0077_1a8a, 0x1A8Au, ovl_0077_1a8a)
