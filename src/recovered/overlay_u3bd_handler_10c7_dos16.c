/* OVL_03BD_10C7, GAME.OVR unit 3BDh [10C7h,1206h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0802, 0716)
DOS16_CALL_FAR(0464, 00FF)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0AF8, 0254)

/* Stack frame offsets relative to BP. */
enum {
    ARG_SLOT = 0x06,
    LOCAL_SIZE = 0x02,
    LOCAL_BUF_SEG = 0x04,
    LOCAL_BUF_OFF = 0x06,
    LOCAL_POS = 0x08,
    LOCAL_STR_A = 0x0A,
    LOCAL_KEY = 0x0B,
    LOCAL_STR_10B = 0x10B,
    LOCAL_STR_110 = 0x110
};

static void push_local(machine *m, cpu *c, uint16_t neg_off)
{
    c->di = (uint16_t)(c->bp - neg_off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static bool copy_chunk(machine *m, cpu *c, uint16_t src_add, uint16_t ret_ip)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_POS));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_BUF_OFF));
    c->di = add16(c, c->di, c->ax);
    push16(m, c, c->es);
    push16(m, c, c->di);

    c->di = les(m, c, c->ds, 0x6A5C);
    if (src_add != 0)
        c->di = add16(c, c->di, src_add);
    push16(m, c, c->es);
    push16(m, c, c->di);

    c->ax = 0x0100;
    push16(m, c, c->ax);
    return call_0AF8_1685(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    /* 10CE..10E8 */
    set_al(c, rd8(m, c->ds, 0x5376));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_local(m, c, LOCAL_STR_A);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x10E8)) /* 10E3 LCALL 0AF8:1366 */
        return false;

    /* 10E8..1125 */
    push_local(m, c, LOCAL_STR_10B);
    push_cs_off(m, c, 0x109D);
    if (!call_0AF8_0B0B(m, c, 0x10F8)) /* 10F3 LCALL 0AF8:0B0B */
        return false;
    push_local(m, c, LOCAL_STR_A);
    if (!call_0AF8_0B98(m, c, 0x1102)) /* 10FD LCALL 0AF8:0B98 */
        return false;
    push_local(m, c, LOCAL_STR_110);
    push_cs_off(m, c, 0x10A1);
    if (!call_0AF8_0B0B(m, c, 0x1112)) /* 110D LCALL 0AF8:0B0B */
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
    push16(m, c, c->ax);
    push_local(m, c, LOCAL_SIZE);
    push_local(m, c, LOCAL_BUF_OFF);
    if (!call_0802_0716(m, c, 0x1125)) /* 1120 LCALL 0802:0716 */
        return false;

    /* 1125..1130 */
    bool bad = false;
    uint16_t size = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_SIZE));
    cmp16(c, size, 0);
    if (size == 0) {
        bad = true;
    } else {
        size = rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_SIZE));
        cmp16(c, size, 0x0402);
        if (size != 0x0402)
            bad = true;
    }

    if (bad) {
        /* 1132..1160 */
        if (!call_0464_00FF(m, c, 0x1137)) /* 1132 LCALL 0464:00FF */
            return false;
        c->di = 0x8608;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        push_cs_off(m, c, 0x10A6);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        if (!call_0AF8_0919(m, c, 0x1149)) /* 1144 LCALL 0AF8:0919 */
            return false;
        if (!call_0AF8_084A(m, c, 0x114E)) /* 1149 LCALL 0AF8:084A */
            return false;
        if (!call_0899_0059(m, c, 0x1153)) /* 114E LCALL 0899:0059 */
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_KEY), get_al(c));
        if (!call_0464_00FF(m, c, 0x115B)) /* 1156 LCALL 0464:00FF */
            return false;
        if (!call_0899_0000(m, c, 0x1160)) /* 115B LCALL 0899:0000 */
            return false;
    }

    /* 1160..11E4 */
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_POS), 2);
    if (!copy_chunk(m, c, 0x0000, 0x117E)) /* 1179 LCALL 0AF8:1685 */
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_POS),
         add16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_POS)), 0x0100));
    if (!copy_chunk(m, c, 0x0100, 0x11A0)) /* 119B LCALL 0AF8:1685 */
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_POS),
         add16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_POS)), 0x0100));
    if (!copy_chunk(m, c, 0x0200, 0x11C2)) /* 11BD LCALL 0AF8:1685 */
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_POS),
         add16(c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_POS)), 0x0100));
    if (!copy_chunk(m, c, 0x0300, 0x11E4)) /* 11DF LCALL 0AF8:1685 */
        return false;

    /* 11E4..11FF */
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_BUF_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_BUF_OFF)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_SIZE)));
    if (!call_0AF8_0254(m, c, 0x11F2)) /* 11ED LCALL 0AF8:0254 */
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, 0x49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x18A), c->ax);
    return true;
}

static void ovl_03bd_10c7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x110);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_ovl_03bd_10c7, 0x10C7u, ovl_03bd_10c7)
