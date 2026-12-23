/* OVL_001C_02E0, GAME.OVR unit 1Ch [02E0h,03B4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0078, 002A)
DOS16_CALL_FAR(00BA, 0767)

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    uint16_t loc_cur_hi = (uint16_t)(c->bp - 2);
    uint16_t loc_cur_lo = (uint16_t)(c->bp - 4);
    uint16_t loc_count = (uint16_t)(c->bp - 6);
    uint16_t loc_idx = (uint16_t)(c->bp - 7);
    uint16_t loc_flag = (uint16_t)(c->bp - 8);

    wr8(m, c->ds, 0x4430, 1);
    push_al(m, c, 1);
    if (!call_002B_002A(m, c, 0x02F3)) /* 02EE */
        return false;

    wr8(m, c->ss, loc_idx, 0);
    push_al(m, c, 1);
    if (!call_002B_0025(m, c, 0x02FF)) /* 02FA */
        return false;

    wr8(m, c->ss, loc_count, get_al(c));
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, loc_cur_lo, c->ax);
    wr16(m, c->ss, loc_cur_hi, c->dx);

    set_al(c, rd8(m, c->ss, loc_count));
    set_al(c, and8(c, get_al(c), 0x80));
    wr8(m, c->ss, loc_flag, get_al(c));

    set_al(c, rd8(m, c->ss, loc_count));
    set_al(c, and8(c, get_al(c), 0x7F));
    wr8(m, c->ss, loc_count, get_al(c));

    cmp8(c, rd8(m, c->ss, loc_count), 0);
    if (!flag_c(c) && !flag_z(c)) { /* 0323: jbe 034D */
        for (;;) {
            set_al(c, rd8(m, c->ss, loc_idx));
            cmp8(c, get_al(c), rd8(m, c->ss, loc_count));
            if (!flag_c(c)) /* 032B: jae 034D */
                break;

            c->ax = rd16(m, c->ss, loc_cur_lo);
            c->ax = or16(c, c->ax, rd16(m, c->ss, loc_cur_hi));
            if (flag_z(c)) /* 0333: je 034D */
                break;

            c->di = les(m, c, c->ss, loc_cur_lo);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
            wr16(m, c->ss, loc_cur_lo, c->ax);
            wr16(m, c->ss, loc_cur_hi, c->dx);
            wr8(m, c->ss, loc_idx, inc8(c, rd8(m, c->ss, loc_idx)));
        }
    }

    c->ax = rd16(m, c->ss, loc_cur_lo);
    c->ax = or16(c, c->ax, rd16(m, c->ss, loc_cur_hi));
    if (!flag_z(c)) { /* 0353: je 0362 */
        c->ax = rd16(m, c->ss, loc_cur_lo);
        c->dx = rd16(m, c->ss, loc_cur_hi);
        wr16(m, c->ds, 0x5D92, c->ax);
        wr16(m, c->ds, 0x5D94, c->dx);
    }

    cmp8(c, rd8(m, c->ss, loc_flag), 0);
    if (flag_z(c)) /* 0366: je 03B0 */
        return true;

    cmp8(c, rd8(m, c->ds, 0x84D2), 0);
    if (flag_z(c)) /* 036D: je 03B0 */
        return true;

    cmp8(c, rd8(m, c->ds, 0x84D3), 0);
    if (flag_z(c)) /* 0374: je 03B0 */
        return true;

    c->ax = rd16(m, c->ds, 0x4436);
    c->dx = rd16(m, c->ds, 0x4438);
    cmp16(c, c->dx, rd16(m, c->ds, 0x5D94));
    if (flag_z(c)) { /* 0381: jne 038E */
        cmp16(c, c->ax, rd16(m, c->ds, 0x5D92));
        if (flag_z(c)) /* 0387: jne 038E */
            wr8(m, c->ds, 0x4430, 0);
    }

    push_al(m, c, 0);
    push_al(m, c, 1);
    if (!call_0078_002A(m, c, 0x0399)) /* 0394 */
        return false;

    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    if (!call_00BA_0767(m, c, 0x03A6)) /* 03A1 */
        return false;

    wr8(m, c->ds, 0x84D2, 0);
    wr8(m, c->ds, 0x84D3, 0);
    return true;
}

static void ovl_001c_02e0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_02e0, 0x02E0u, ovl_001c_02e0)
