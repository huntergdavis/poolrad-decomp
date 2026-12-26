/* OVL_006C_1F37, GAME.OVR unit 6Ch [1F37h,2033h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_NEAR(3291)

/* Stack frame offsets relative to BP. */
enum {
    LOCAL_PTR_SEG = 0x03,
    LOCAL_PTR_OFF = 0x05,
    LOCAL_BUF_105 = 0x105,
    LOCAL_BUF_114 = 0x114,
    LOCAL_BUF_214 = 0x214
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_local_buf(machine *m, cpu *c, uint16_t neg_off)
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

static void push_local_ptr(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF));
    push16(m, c, c->es);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    /* 1F3E..1F47 */
    c->ax = rd16(m, c->ds, 0x5D92);
    c->ax = or16(c, c->ax, rd16(m, c->ds, 0x5D94));
    if (c->ax == 0) /* 1F45 JNE 1F4A; 1F47 JMP 202F */
        return true;

    /* 1F4A..1F54 */
    c->di = les(m, c, c->ds, 0x5D92);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_PTR_SEG), c->es);

    /* 1F54..1F86 */
    push_local_buf(m, c, LOCAL_BUF_105);
    push_cs_off(m, c, 0x1ED2);
    if (!call_0AF8_0B0B(m, c, 0x1F64)) /* 1F5F LCALL 0AF8:0B0B */
        return false;
    push_local_ptr(m, c);
    if (!call_0AF8_0B98(m, c, 0x1F6E)) /* 1F69 LCALL 0AF8:0B98 */
        return false;
    push_cs_off(m, c, 0x1ED8);
    if (!call_0AF8_0B98(m, c, 0x1F78)) /* 1F73 LCALL 0AF8:0B98 */
        return false;
    push_al(m, c, 0x0E);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    if (!call_03C5_0039(m, c, 0x1F86)) /* 1F81 LCALL 03C5:0039 */
        return false;

    /* 1F86..1F8A */
    cmp8(c, get_al(c), 0x59);
    if (get_al(c) == 0x59) { /* 1F88 JE 1F8D; 1F8A JMP 2010 */
        /* 1F8D..1FAD */
        push_local_buf(m, c, LOCAL_BUF_114);
        push_cs_off(m, c, 0x1EE3);
        if (!call_0AF8_0B0B(m, c, 0x1F9D)) /* 1F98 LCALL 0AF8:0B0B */
            return false;
        push_al(m, c, 0x0E);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        if (!call_03C5_0039(m, c, 0x1FAB)) /* 1FA6 LCALL 03C5:0039 */
            return false;

        cmp8(c, get_al(c), 0x59);
        if (get_al(c) == 0x59) { /* 1FAD JNE 2010 */
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF));
            uint8_t value = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
            cmp8(c, value, 0);
            if (value == 0) { /* 1FB8 JNE 1FE5 */
                push_local_buf(m, c, LOCAL_BUF_214);
                push_cs_off(m, c, 0x1EF2);
                if (!call_0AF8_0B0B(m, c, 0x1FCA)) /* 1FC5 LCALL 0AF8:0B0B */
                    return false;
                push_local_ptr(m, c);
                if (!call_0AF8_0B98(m, c, 0x1FD4)) /* 1FCF LCALL 0AF8:0B98 */
                    return false;
                push_cs_off(m, c, 0x1EFC);
                if (!call_0AF8_0B98(m, c, 0x1FDE)) /* 1FD9 LCALL 0AF8:0B98 */
                    return false;
                if (!call_00BA_1693(m, c, 0x1FE3)) /* 1FDE LCALL 00BA:1693 */
                    return false;
            } else {
                push_local_buf(m, c, LOCAL_BUF_214);
                push_local_ptr(m, c);
                if (!call_0AF8_0B0B(m, c, 0x1FF5)) /* 1FF0 LCALL 0AF8:0B0B */
                    return false;
                push_cs_off(m, c, 0x1F07);
                if (!call_0AF8_0B98(m, c, 0x1FFF)) /* 1FFA LCALL 0AF8:0B98 */
                    return false;
                if (!call_00BA_1693(m, c, 0x2004)) /* 1FFF LCALL 00BA:1693 */
                    return false;
            }

            /* 2004..200E */
            push_al(m, c, 0x00);
            push_al(m, c, 0x01);
            return call_near_3291(m, c, 0x200E); /* 200A PUSH CS; 200B CALL 3291 */
        }
    }

    /* 2010..202F */
    push_local_buf(m, c, LOCAL_BUF_214);
    push_local_ptr(m, c);
    if (!call_0AF8_0B0B(m, c, 0x2020)) /* 201B LCALL 0AF8:0B0B */
        return false;
    push_cs_off(m, c, 0x1F1B);
    if (!call_0AF8_0B98(m, c, 0x202A)) /* 2025 LCALL 0AF8:0B98 */
        return false;
    return call_00BA_1693(m, c, 0x202F); /* 202A LCALL 00BA:1693 */
}

static void ovl_006c_1f37(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x214);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006c_1f37, 0x1F37u, ovl_006c_1f37)
