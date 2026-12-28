/* OVL_0031_10D7, GAME.OVR unit 31h [10D7h,128Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0066)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(0068, 0084)
DOS16_CALL_FAR(0068, 002A)
DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_FAR(00B0, 0057)
DOS16_CALL_FAR(00BA, 2637)

enum {
    ARG_REC = 0x06,
    LOC_RET = 0x01,
    LOC_VAL = 0x02,
    LOC_SAVED = 0x03,
    LOC_TXT_0E = 0x0E,
    LOC_TXT_15 = 0x15
};

static void push_far_at(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

static bool call_b0_002a_zero(machine *m, cpu *c, uint8_t code, uint16_t ret_ip)
{
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, code);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    return call_00B0_002A(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_RET), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 0x14), 0);

    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_00B0_0066(m, c, 0x10F9))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t b10 = rd8(m, c->es, (uint16_t)(c->di + 0x10));
    cmp8(c, b10, 0);
    if (b10 != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 0x14), 1);
        push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = (uint16_t)(c->bp - LOC_TXT_15);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x10BA;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x112A))
            return false;
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 1);
        return call_00BA_16EC(m, c, 0x1135);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
    cmp8(c, b84, 0x7F);
    if (b84 <= 0x7F)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x84)));
    set_al(c, and8(c, get_al(c), 0x7F));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shl16(c, c->ax, 1);
    wr8(m, c->ds, PR_MORALE_SCORE, get_al(c));
    uint8_t g = rd8(m, c->ds, PR_MORALE_SCORE);
    cmp8(c, g, 0x66);
    if (g > 0x66)
        wr8(m, c->ds, PR_MORALE_SCORE, 0);

    push_byte_arg(m, c, 0x11);
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_00B0_002F(m, c, 0x1171))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x64;
    mul16(c, c->dx);
    cwd(c);
    idiv16(c, c->cx);
    c->dx = c->ax;
    c->ax = 0x64;
    c->ax = sub16(c, c->ax, c->dx);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, PR_MORALE_SCORE));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cmp16(c, c->ax, c->dx);
    if ((int16_t)c->ax >= (int16_t)c->dx) {
        g = rd8(m, c->ds, PR_MORALE_SCORE);
        cmp8(c, g, 0);
        if (g != 0)
            return true;
    }

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED), rd8(m, c->ds, PR_MORALE_SCORE));
    wr8(m, c->ds, PR_MORALE_SCORE, rd8(m, c->ds, 0x6E2F));
    push_byte_arg(m, c, 0x11);
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_00B0_002F(m, c, 0x11C4))
        return false;

    c->ax = 0x64;
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = sub16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x58C)));
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, PR_MORALE_SCORE));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cmp16(c, c->ax, c->dx);
    if (c->ax >= c->dx) {
        g = rd8(m, c->ds, PR_MORALE_SCORE);
        cmp8(c, g, 0);
        if (g != 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            uint8_t b10e = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
            cmp8(c, b10e, 0);
            if (b10e != 0)
                return true;
        }
    }

    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_0068_0084(m, c, 0x11FB))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_VAL), get_al(c));
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_0068_002A(m, c, 0x1209))
        return false;
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cmp16(c, c->ax, c->dx);
    if ((int16_t)c->ax <= (int16_t)c->dx) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 0x14), 1);
        if (!call_b0_002a_zero(m, c, 0x4A, 0x1239))
            return false;
        return call_b0_002a_zero(m, c, 0x4B, 0x124D);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    uint8_t b11 = rd8(m, c->es, (uint16_t)(c->di + 0x11));
    cmp8(c, b11, 5);
    if (b11 <= 5)
        return true;

    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, 4);
    c->di = (uint16_t)(c->bp - LOC_TXT_0E);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x10CC;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1271))
        return false;
    if (!call_00B0_0057(m, c, 0x1276))
        return false;
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    if (!call_00BA_2637(m, c, 0x1281))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_RET), get_al(c));
    return true;
}

static void ovl_0031_10d7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x16);

    if (!body(m, c))
        return;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_RET)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_check_combat_morale, 0x10D7u, ovl_0031_10d7)
