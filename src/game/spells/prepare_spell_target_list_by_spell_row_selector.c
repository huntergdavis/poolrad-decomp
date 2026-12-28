/* OVL_0086_0A91, GAME.OVR unit 86h [0A91h,0BAEh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 2C48)

/* Stack frame offsets relative to BP. */
enum {
    ARG_OUT_PTR = 0x06,
    ARG_INDEX = 0x0C,
    LOCAL_BUF_17 = 0x17
};

static uint16_t slot_offset(cpu *c, uint8_t idx)
{
    set_al(c, idx);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return c->di;
}

static bool body(machine *m, cpu *c)
{
    /* 0A97..0AC8 */
    c->ax = rd16(m, c->ds, PR_SPELL_TARGET_OFF);
    c->ax = or16(c, c->ax, rd16(m, c->ds, PR_SPELL_TARGET_SEG));
    if (c->ax == 0) { /* 0A9E JNE 0AAE */
        c->ax = rd16(m, c->ds, 0x5D92);
        c->dx = rd16(m, c->ds, 0x5D94);
        wr16(m, c->ds, PR_SPELL_TARGET_OFF, c->ax);
        wr16(m, c->ds, PR_SPELL_TARGET_SEG, c->dx);
    }

    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ds, 0x6C95, c->ax);
    wr16(m, c->ds, 0x6C97, c->dx);
    wr8(m, c->ds, 0x6C94, 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    wr8(m, c->es, c->di, 1);

    /* 0AC8..0AD9 */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_INDEX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, 4);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3201)));
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1) /* 0AD9 JNE 0ADE; 0ADB JMP 0BA8 */
        return true;

    /* 0ADE..0AE0 */
    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2) { /* 0AE0 JNE 0B32 */
        if (!call_00BA_27D9(m, c, 0x0AE7)) /* 0AE2 LCALL 00BA:27D9 */
            return false;
        c->di = (uint16_t)(c->bp - LOCAL_BUF_17);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0A7E;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0AF6)) /* 0AF1 LCALL 0AF8:0B0B */
            return false;
        set_al(c, 1);
        push16(m, c, c->ax);
        c->di = 0x6DB5;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_00BA_2C48(m, c, 0x0B03)) /* 0AFE LCALL 00BA:2C48 */
            return false;

        c->ax = rd16(m, c->ds, PR_SPELL_TARGET_OFF);
        c->ax = or16(c, c->ax, rd16(m, c->ds, PR_SPELL_TARGET_SEG));
        if (c->ax == 0) { /* 0B0A JNE 0B22 */
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->ds, 0x6C95, c->ax);
            wr16(m, c->ds, 0x6C97, c->ax);
            wr8(m, c->ds, 0x6C94, 0);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
            wr8(m, c->es, c->di, 0);
        } else {
            c->ax = rd16(m, c->ds, PR_SPELL_TARGET_OFF);
            c->dx = rd16(m, c->ds, PR_SPELL_TARGET_SEG);
            wr16(m, c->ds, 0x6C95, c->ax);
            wr16(m, c->ds, 0x6C97, c->dx);
        }
        return true; /* 0B30 JMP 0BA8 */
    }

    /* 0B32..0B34 */
    cmp8(c, get_al(c), 4);
    if (get_al(c) == 4) { /* 0B34 JNE 0BA1 */
        c->cx = rd16(m, c->ds, 0x5D96);
        c->bx = rd16(m, c->ds, 0x5D98);
        c->di = slot_offset(c, rd8(m, c->ds, 0x6C94));
        wr16(m, c->ds, (uint16_t)(c->di + 0x6C91), c->cx);
        wr16(m, c->ds, (uint16_t)(c->di + 0x6C93), c->bx);

        for (;;) { /* 0B51..0B9D */
            c->di = slot_offset(c, rd8(m, c->ds, 0x6C94));
            c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x6C91));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x106)));
            if (c->ax == 0) /* 0B6A JE 0B9F */
                break;

            c->di = slot_offset(c, rd8(m, c->ds, 0x6C94));
            c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x6C91));
            c->cx = rd16(m, c->es, (uint16_t)(c->di + 0x104));
            c->bx = rd16(m, c->es, (uint16_t)(c->di + 0x106));

            set_al(c, rd8(m, c->ds, 0x6C94));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = inc16(c, c->ax);
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6C91), c->cx);
            wr16(m, c->ds, (uint16_t)(c->di + 0x6C93), c->bx);
            wr8(m, c->ds, 0x6C94, inc8(c, rd8(m, c->ds, 0x6C94)));
        }
        return true; /* 0B9F JMP 0BA8 */
    }

    /* 0BA1..0BA8 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_PTR));
    wr8(m, c->es, c->di, 0);
    return true;
}

static void ovl_0086_0a91(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x18);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_prepare_spell_target_list_by_spell_row_selector, 0x0A91u, ovl_0086_0a91)
