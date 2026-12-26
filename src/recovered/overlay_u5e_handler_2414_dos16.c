/* OVL_005E_2414, GAME.OVR unit 5Eh [2414h,2574h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0085, 005C)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00BA, 2B88)
DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(00BA, 09E3)
DOS16_CALL_FAR(0096, 0039)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(00BA, 16EC)

/* Stack frame offsets relative to BP. */
enum {
    ARG_OUT_PTR = 0x06,
    ARG_MODE = 0x0A,
    ARG_INDEX = 0x0C,
    LOCAL_INDEX = 0x01,
    LOCAL_DIV3 = 0x03,
    LOCAL_WORD_5 = 0x05,
    LOCAL_BYTE_6 = 0x06,
    LOCAL_PTR_SEG = 0x08,
    LOCAL_PTR_OFF = 0x0A,
    LOCAL_BUF_19 = 0x19,
    LOCAL_BUF_1A = 0x1A
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_local_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_PTR_SEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF)));
}

static uint16_t index_di(cpu *c, uint8_t idx)
{
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, 4);
    return c->di;
}

static bool body(machine *m, cpu *c)
{
    /* 241A..243D */
    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_PTR_SEG), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_BYTE_6), 1);
    wr16(m, c->ss, (uint16_t)(c->bp - LOCAL_WORD_5), 0xFFFF);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    wr8(m, c->es, c->di, 0);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_INDEX)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX), get_al(c));

    /* 243D..2458 */
    uint8_t index = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX));
    cmp8(c, index, 0);
    if (index == 0) { /* 2441 JNE 245B */
        push_al(m, c, 0);
        push_al(m, c, 1);
        c->di = (uint16_t)(c->bp - LOCAL_WORD_5);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - LOCAL_BYTE_6);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_0085_005C(m, c, 0x2458)) /* 2453 LCALL 0085:005C */
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX), get_al(c));
    }

    /* 245B..248B */
    index = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX));
    cmp8(c, index, 0);
    if (index > 0) { /* 245F JBE 248B */
        c->di = index_di(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX)));
        uint8_t entry = rd8(m, c->ds, (uint16_t)(c->di + 0x3205));
        cmp8(c, entry, 0);
        if (entry == 0) { /* 2471 JNE 248B */
            c->di = (uint16_t)(c->bp - LOCAL_BUF_1A);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x23F5;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x2482)) /* 247D LCALL 0AF8:0B0B */
                return false;
            if (!call_00BA_1693(m, c, 0x2487)) /* 2482 LCALL 00BA:1693 */
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX), 0);
        }
    }

    /* 248B..24B2 */
    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
    cmp8(c, mode, 0);
    if (mode == 0) { /* 248F JNE 24B2 */
        if (!call_00BA_2B88(m, c, 0x2496)) /* 2491 LCALL 00BA:2B88 */
            return false;
        push_local_ptr(m, c);
        push_al(m, c, 3);
        push_al(m, c, 1);
        if (!call_03E0_007F(m, c, 0x24A7)) /* 24A2 LCALL 03E0:007F */
            return false;
        push_local_ptr(m, c);
        if (!call_00BA_09E3(m, c, 0x24B2)) /* 24AD LCALL 00BA:09E3 */
            return false;
    }

    /* 24B2..24B8 */
    index = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX));
    cmp8(c, index, 0);
    if (index == 0) /* 24B6 JA 24BB; 24B8 JMP 256E */
        return true;

    /* 24BB..24D5 */
    c->di = index_di(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX)));
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3206)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cwd(c);
    c->cx = 3;
    div16(c, c->cx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_DIV3), get_al(c));

    /* 24D5..2501 */
    uint8_t div3 = rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_DIV3));
    cmp8(c, div3, 0);
    if (div3 == 0) { /* 24D9 JNE 2503 */
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX)));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE)));
        push_al(m, c, 1);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0096_0039(m, c, 0x24F0)) /* 24EB LCALL 0096:0039 */
            return false;
        push_local_ptr(m, c);
        if (!call_00BA_2637(m, c, 0x24FB)) /* 24F6 LCALL 00BA:2637 */
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
        wr8(m, c->es, c->di, get_al(c));
        return true;
    }

    /* 2503..256E */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    wr8(m, c->es, c->di, 1);
    push_local_ptr(m, c);
    c->di = (uint16_t)(c->bp - LOCAL_BUF_19);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x2405;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x251F)) /* 251A LCALL 0AF8:0B0B */
        return false;
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x252A)) /* 2525 LCALL 00BA:16EC */
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_INDEX)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, c->di, get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_DIV3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    cbw(c);
    cmp16(c, c->ax, c->dx);
    if ((int16_t)c->ax > (int16_t)c->dx) { /* 254E JLE 2561 */
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_DIV3)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 3),
            sub8(c, rd8(m, c->es, (uint16_t)(c->di + 3)), get_al(c)));
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOCAL_PTR_OFF));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 3), 1);
    }
    return true;
}

static void ovl_005e_2414(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_005e_2414, 0x2414u, ovl_005e_2414)
