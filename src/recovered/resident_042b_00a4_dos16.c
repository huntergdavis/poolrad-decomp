/* RES_042B_00A4, START.EXE segment 42Bh [00A4h,0390h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0802, 0212)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AA2, 0012)
DOS16_CALL_FAR(0AF8, 13E2)
DOS16_CALL_FAR(0AF8, 1410)
DOS16_CALL_FAR(0AF8, 04A2)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0AF8, 1491)
DOS16_CALL_FAR(0AF8, 04F7)
DOS16_CALL_FAR(0AF8, 0567)
DOS16_CALL_FAR(0AF8, 00E9)
DOS16_CALL_FAR(0AF8, 0898)
DOS16_CALL_FAR(0AF8, 081C)
DOS16_CALL_FAR(0A32, 000B)
DOS16_CALL_FAR(0464, 00CF)
DOS16_CALL_FAR(0709, 0071)
DOS16_CALL_FAR(0709, 00A0)
DOS16_CALL_FAR(0AF8, 029C)
DOS16_CALL_FAR(0AA2, 01F2)
DOS16_CALL_FAR(0AA2, 01A3)
DOS16_CALL_FAR(0464, 00FF)
DOS16_CALL_FAR(0AF8, 09AF)
DOS16_CALL_FAR(08AE, 017B)
DOS16_CALL_FAR(0AF8, 08E1)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 05C1)

/* DS addresses referenced more than once. */
enum {
    DS_4408 = 0x4408,
    DS_440A = 0x440A,
    DS_4848 = 0x4848,
    DS_484A = 0x484A,
    DS_484C = 0x484C,
    DS_484D = 0x484D,
    DS_494D = 0x494D,
    DS_49CD = 0x49CD,
    DS_4A02 = 0x4A02,
    DS_4A1A = 0x4A1A,
    DS_4A1B = 0x4A1B,
    DS_4A1C = 0x4A1C,
    DS_4A1E = 0x4A1E,
    DS_5372 = 0x5372,
    DS_537A = 0x537A,
    DS_547C = 0x547C,
    DS_8608 = 0x8608,
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_ds_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->ds);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void adjust_4408_440a(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_440A);
    c->ax = sub16(c, c->ax, 0x0400);
    c->dx = c->ax;
    c->ax = rd16(m, c->ds, DS_4408);
    wr16(m, c->ds, DS_4848, c->ax);
    wr16(m, c->ds, DS_484A, c->dx);
    c->ax = rd16(m, c->ds, DS_4848);
    c->dx = rd16(m, c->ds, DS_484A);
    wr16(m, c->ds, DS_4408, c->ax);
    wr16(m, c->ds, DS_440A, c->dx);
}

static bool print_8608_cs_msg(machine *m, cpu *c, uint16_t cs_off,
                              uint16_t ret_919, uint16_t ret_84a)
{
    push_ds_off(m, c, DS_8608);
    push_cs_off(m, c, cs_off);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    if (!call_0AF8_0919(m, c, ret_919))
        return false;
    return call_0AF8_084A(m, c, ret_84a);
}

static bool read_byte_484d(machine *m, cpu *c, uint16_t ret_898, uint16_t ret_81c)
{
    push_ds_off(m, c, DS_484D);
    if (!call_0AF8_0898(m, c, ret_898))
        return false;
    wr8(m, c->ds, DS_484C, get_al(c));
    return call_0AF8_081C(m, c, ret_81c);
}

static bool read_str_into_ds(machine *m, cpu *c, uint16_t dst,
                             uint16_t ret_8e1, uint16_t ret_81c, uint16_t ret_b25)
{
    push_ds_off(m, c, DS_484D);
    push_ds_off(m, c, dst);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    if (!call_0AF8_08E1(m, c, ret_8e1))
        return false;
    if (!call_0AF8_081C(m, c, ret_81c))
        return false;
    push_ds_off(m, c, dst);
    push_ds_off(m, c, dst);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_b25);
}

static bool body(machine *m, cpu *c)
{
    if (!call_0802_0212(m, c, 0x00AF))
        return false;

    c->di = (uint16_t)(c->bp - 9);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    push_cs_off(m, c, 0x0000);
    if (!call_0AF8_0B0B(m, c, 0x00BE))
        return false;
    if (!call_0AA2_0012(m, c, 0x00C3))
        return false;

    /* Loop until [0x49CD] becomes 0. */
    for (;;) {
        push_ds_off(m, c, DS_494D);
        push_cs_off(m, c, 0x0009);
        if (!call_0AF8_13E2(m, c, 0x00D2))
            return false;

        push_ds_off(m, c, DS_494D);
        c->ax = 0x0080;
        push16(m, c, c->ax);
        if (!call_0AF8_1410(m, c, 0x00E0))
            return false;
        if (!call_0AF8_04A2(m, c, 0x00E5))
            return false;

        wr8(m, c->ds, DS_49CD, get_al(c));
        uint8_t status = rd8(m, c->ds, DS_49CD);
        cmp8(c, status, 0);
        if (status != 0) {
            if (!print_8608_cs_msg(m, c, 0x0012, 0x0101, 0x0106))
                return false;
            if (!call_0899_0059(m, c, 0x010B))
                return false;
            wr8(m, c->ds, DS_484C, get_al(c));
        }

        status = rd8(m, c->ds, DS_49CD);
        cmp8(c, status, 0);
        if (status == 0)
            break;
    }

    push_ds_off(m, c, DS_494D);
    if (!call_0AF8_1491(m, c, 0x011F))
        return false;

    wr8(m, c->ds, 0x84F0, 0);
    push_ds_off(m, c, DS_484D);
    push_cs_off(m, c, 0x002E);
    if (!call_0AF8_04F7(m, c, 0x0133))
        return false;

    push_ds_off(m, c, DS_484D);
    if (!call_0AF8_0567(m, c, 0x013D))
        return false;
    if (!call_0AF8_04A2(m, c, 0x0142))
        return false;

    c->ax = or16(c, c->ax, c->ax);
    if (c->ax != 0) {
        if (!print_8608_cs_msg(m, c, 0x0037, 0x0158, 0x015D))
            return false;
        c->ax = xor16(c, c->ax, c->ax);
        if (!call_0AF8_00E9(m, c, 0x0164))
            return false;
    }

    if (!read_byte_484d(m, c, 0x016E, 0x0176))
        return false;

    wr8(m, c->ds, 0x4A03, 0x0F);
    push_al(m, c, 0x10);
    push_ds_off(m, c, DS_4A02);
    if (!call_0A32_000B(m, c, 0x0188))
        return false;

    uint8_t v = rd8(m, c->ds, DS_4A02);
    wr8(m, c->ds, DS_4A1C, v);
    v = rd8(m, c->ds, DS_4A1C);
    wr8(m, c->ds, 0x4A1D, v);

    /* Branch on [0x484C]: 0x45 ('E'), 0x54 ('T'), or other. */
    uint8_t ch = rd8(m, c->ds, DS_484C);
    set_al(c, ch);
    cmp8(c, ch, 0x45);
    if (ch == 0x45) {
        wr8(m, c->ds, DS_4A1E, 1);
        push_al(m, c, 0x0D);
        if (!call_0464_00CF(m, c, 0x01A8))
            return false;
        wr8(m, c->ds, DS_4A1B, 0);
        wr8(m, c->ds, DS_4A1A, 0);
        push_al(m, c, rd8(m, c->ds, DS_4A1B));
        if (!call_0709_0071(m, c, 0x01BB))
            return false;
        push_al(m, c, rd8(m, c->ds, DS_4A1A));
        if (!call_0709_00A0(m, c, 0x01C4))
            return false;
    } else {
        cmp8(c, ch, 0x54);
        if (ch == 0x54) {
            wr8(m, c->ds, DS_4A1E, 2);
            adjust_4408_440a(m, c);
            push_al(m, c, 9);
            if (!call_0464_00CF(m, c, 0x01F7))
                return false;
        } else {
            wr8(m, c->ds, DS_4A1E, 0);
            push_al(m, c, 4);
            if (!call_0464_00CF(m, c, 0x0206))
                return false;
        }
    }

    /* Compare 0x00018800 - (0AA2:01F2) against (0AF8:029C). */
    if (!call_0AF8_029C(m, c, 0x020B))
        return false;
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    if (!call_0AA2_01F2(m, c, 0x0212))
        return false;

    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = 0x8800;
    c->dx = 0x0001;
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    c->cx = pop16(m, c);
    c->bx = pop16(m, c);

    cmp16(c, c->dx, c->bx);
    bool fits;
    if ((int16_t)c->dx < (int16_t)c->bx) {
        fits = true;
    } else if ((int16_t)c->dx > (int16_t)c->bx) {
        fits = false;
    } else {
        cmp16(c, c->ax, c->cx);
        fits = (c->ax <= c->cx);
    }

    if (fits) {
        c->ax = 0x8800;
        c->dx = 0x0001;
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        if (!call_0AA2_01A3(m, c, 0x0239))
            return false;
    } else {
        if (!call_0464_00FF(m, c, 0x0240))
            return false;
        push_ds_off(m, c, DS_8608);
        push_cs_off(m, c, 0x004F);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        if (!call_0AF8_0919(m, c, 0x0252))
            return false;
        if (!call_0AA2_01F2(m, c, 0x0257))
            return false;
        c->cx = c->ax;
        c->bx = c->dx;
        c->ax = 0x8800;
        c->dx = 0x0001;
        c->ax = sub16(c, c->ax, c->cx);
        c->dx = sbb16(c, c->dx, c->bx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        if (!call_0AF8_09AF(m, c, 0x026F))
            return false;
        push_cs_off(m, c, 0x0079);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        if (!call_0AF8_0919(m, c, 0x027C))
            return false;
        if (!call_0AF8_084A(m, c, 0x0281))
            return false;
        c->ax = xor16(c, c->ax, c->ax);
        if (!call_0AF8_00E9(m, c, 0x0288))
            return false;
    }

    uint16_t w43dc = rd16(m, c->ds, 0x43DC);
    cmp16(c, w43dc, 0);
    if (w43dc != 0) {
        if (!call_0464_00FF(m, c, 0x0294))
            return false;
        if (!print_8608_cs_msg(m, c, 0x0086, 0x02A6, 0x02AB))
            return false;
        c->ax = xor16(c, c->ax, c->ax);
        if (!call_0AF8_00E9(m, c, 0x02B2))
            return false;
    }

    if (!read_byte_484d(m, c, 0x02BC, 0x02C4))
        return false;

    ch = rd8(m, c->ds, DS_484C);
    set_al(c, ch);
    cmp8(c, ch, 0x54);
    if (ch == 0x54) {
        wr8(m, c->ds, DS_5372, 0);
    } else {
        cmp8(c, ch, 0x50);
        if (ch == 0x50) {
            wr8(m, c->ds, DS_5372, 1);
        } else {
            wr8(m, c->ds, DS_5372, 2);
        }
    }

    adjust_4408_440a(m, c);
    if (!call_08AE_017B(m, c, 0x0307))
        return false;

    if (!read_str_into_ds(m, c, DS_547C, 0x031A, 0x031F, 0x0332))
        return false;
    if (!read_str_into_ds(m, c, DS_537A, 0x0345, 0x034A, 0x035D))
        return false;

    if (!read_byte_484d(m, c, 0x0367, 0x036F))
        return false;

    ch = rd8(m, c->ds, DS_484C);
    cmp8(c, ch, 0x46);
    if (ch == 0x46) {
        wr8(m, c->ds, 0x49D1, 1);
    } else {
        wr8(m, c->ds, 0x49D1, 0);
    }

    push_ds_off(m, c, DS_484D);
    return call_0AF8_05C1(m, c, 0x038C);
}

static void res_042b_00a4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x000A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_res_042b_00a4, 0x00A4u, res_042b_00a4)
