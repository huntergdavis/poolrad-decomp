/* OVL_001E_083A, GAME.OVR unit 1Eh [083Ah,090Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(0096, 004D)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void push_str_copy_args(machine *m, cpu *c, uint16_t dst_off, uint16_t src_cs_off)
{
    c->di = dst_off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = src_cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    uint16_t loc_found = (uint16_t)(c->bp - 1);
    uint16_t loc_cur_lo = (uint16_t)(c->bp - 5);
    uint16_t loc_cur_hi = (uint16_t)(c->bp - 3);
    uint16_t loc_out = (uint16_t)(c->bp - 9);
    uint16_t loc_unused = (uint16_t)(c->bp - 0x109);
    uint16_t loc_ans = (uint16_t)(c->bp - 0x10A);
    uint16_t loc_str1 = (uint16_t)(c->bp - 0x119);
    uint16_t loc_str2 = (uint16_t)(c->bp - 0x117);

    wr8(m, c->ss, loc_unused, 0);
    wr8(m, c->ss, loc_ans, 0x59); /* 'Y' */
    wr8(m, c->ss, loc_found, 0);

    c->di = les(m, c, c->ds, 0x5D92);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xC8));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCA));
    wr16(m, c->ss, loc_cur_lo, c->ax);
    wr16(m, c->ss, loc_cur_hi, c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, loc_cur_lo);
        c->ax = or16(c, c->ax, rd16(m, c->ss, loc_cur_hi));
        if (flag_z(c)) /* 0869: je 0892 */
            break;

        cmp8(c, rd8(m, c->ss, loc_found), 0);
        if (!flag_z(c)) /* 086F: jne 0892 */
            break;

        c->di = les(m, c, c->ss, loc_cur_lo);
        cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x36)), 0);
        if (!flag_z(c)) /* 0879: je 087F */
            wr8(m, c->ss, loc_found, 1);

        c->di = les(m, c, c->ss, loc_cur_lo);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, loc_cur_lo, c->ax);
        wr16(m, c->ss, loc_cur_hi, c->dx);
    }

    cmp8(c, rd8(m, c->ss, loc_found), 0);
    if (flag_z(c)) { /* 0896: jne 08C9 */
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        push_al(m, c, 0x24);
        c->di = loc_out;
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_2199(m, c, 0x08AD)) /* 08A8 */
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (flag_z(c)) { /* 08AF: jne 08C9 */
            push_str_copy_args(m, c, loc_str1, 0x081E);
            if (!call_0AF8_0B0B(m, c, 0x08C1)) /* 08BC */
                return false;
            if (!call_near_0013(m, c, 0x08C5)) /* 08C2 */
                return false;
            wr8(m, c->ss, loc_ans, get_al(c));
        }
    }

    cmp8(c, rd8(m, c->ss, loc_ans), 0x59);
    if (!flag_z(c)) /* 08CE: jne 0906 */
        return true;

    push_str_copy_args(m, c, loc_str2, 0x082D);
    if (!call_0AF8_0B0B(m, c, 0x08E0)) /* 08DB */
        return false;
    c->ax = 0x0DAC;
    push16(m, c, c->ax);
    if (!call_near_00BF(m, c, 0x08E8)) /* 08E5 */
        return false;
    wr8(m, c->ss, loc_ans, get_al(c));

    cmp8(c, rd8(m, c->ss, loc_ans), 0x59);
    if (!flag_z(c)) /* 08F1: jne 0906 */
        return true;

    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ds, 0x6C95, c->ax);
    wr16(m, c->ds, 0x6C97, c->dx);
    return call_0096_004D(m, c, 0x0906); /* 0901 */
}

static void ovl_001e_083a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x011A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001e_083a, 0x083Au, ovl_001e_083a)
