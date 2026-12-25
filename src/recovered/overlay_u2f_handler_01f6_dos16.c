/* OVL_002F_01F6, GAME.OVR unit 2Fh [01F6h,02F5h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(00BA, 09E3)
DOS16_CALL_FAR(0038, 0025)
DOS16_CALL_NEAR(031A)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0034)

enum {
    BP_P06 = 0x06,
    BP_P08 = 0x08
};

static void push_bp6_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + BP_P08)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + BP_P06)));
}

static void les_subobj(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + BP_P06));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
}

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    /* Clear bytes at +0x0F, +0x12, and +7 in the nested pointer at [bp+6]+0x108. */
    les_subobj(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 0x0F), 0);
    les_subobj(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 0x12), 0);
    les_subobj(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 7), 0);

    /* Push 7 and [bp+6] to call_00B0_002F. */
    push_al(m, c, 7);
    push_bp6_ptr(m, c);
    if (!call_00B0_002F(m, c, 0x0231))
        return false;

    /* Return if signed byte at +3 is <= 0. */
    les_subobj(m, c);
    int8_t v = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 3));
    cmp8(c, (uint8_t)v, 0);
    if (v <= 0)
        return true;

    /* If byte at +3 equals 0x14, replace it with 0x13. */
    les_subobj(m, c);
    uint8_t b3 = rd8(m, c->es, (uint16_t)(c->di + 3));
    cmp8(c, b3, 0x14);
    if (b3 == 0x14) {
        les_subobj(m, c);
        wr8(m, c->es, (uint16_t)(c->di + 3), 0x13);
    }

    /* Copy [bp+6] far pointer to ds:0x5D92..0x5D95. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + BP_P06));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + BP_P08));
    wr16(m, c->ds, 0x5D92, c->ax);
    wr16(m, c->ds, 0x5D94, c->dx);

    /* Push [bp+6], 2, 1 to call_03E0_007F. */
    push_bp6_ptr(m, c);
    push_al(m, c, 2);
    push_al(m, c, 1);
    if (!call_03E0_007F(m, c, 0x027D))
        return false;

    /* Call 00BA:0BB8, 00BA:09E3 with [bp+6], then 00B0:002F with 0x0F and [bp+6]. */
    push_bp6_ptr(m, c);
    if (!call_00BA_0BB8(m, c, 0x0288))
        return false;
    push_bp6_ptr(m, c);
    if (!call_00BA_09E3(m, c, 0x0293))
        return false;
    push_al(m, c, 0x0F);
    push_bp6_ptr(m, c);
    if (!call_00B0_002F(m, c, 0x02A1))
        return false;

    /* If signed byte at +3 is > 0, branch on byte at [bp+6]+0x10F. */
    les_subobj(m, c);
    v = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 3));
    cmp8(c, (uint8_t)v, 0);
    if (v > 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + BP_P06));
        uint8_t flag = rd8(m, c->es, (uint16_t)(c->di + 0x010F));
        cmp8(c, flag, 0);
        if (flag != 0) {
            push_bp6_ptr(m, c);
            if (!call_0038_0025(m, c, 0x02C6))
                return false;
        } else {
            push_bp6_ptr(m, c);
            if (!call_near_031A(m, c, 0x02D2))
                return false;
        }
    }

    /* Call 03E0:005C, pass its AX to 03E0:0061, then pass that AX to 03E0:0034. */
    push_bp6_ptr(m, c);
    if (!call_03E0_005C(m, c, 0x02DD))
        return false;
    push16(m, c, c->ax);
    push_bp6_ptr(m, c);
    if (!call_03E0_0061(m, c, 0x02E9))
        return false;
    push16(m, c, c->ax);
    return call_03E0_0034(m, c, 0x02EF);
}

static void ovl_002f_01f6(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_002f_01f6, 0x01F6u, ovl_002f_01f6)
