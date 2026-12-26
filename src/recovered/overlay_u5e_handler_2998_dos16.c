/* OVL_005E_2998, GAME.OVR unit 5Eh [2998h,2A69h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 23B7)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(00BA, 23DB)

enum {
    ARG_PTR1 = 0x06,
    ARG_PTR2 = 0x0A
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    uint16_t loc_res = (uint16_t)(c->bp - 1);
    uint16_t loc_cur_lo = (uint16_t)(c->bp - 5);
    uint16_t loc_cur_hi = (uint16_t)(c->bp - 3);
    uint16_t loc_str = (uint16_t)(c->bp - 0x13);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR1 + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR1)));
    if (!call_00BA_23B7(m, c, 0x29A9)) /* 29A4 */
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR2));
    uint8_t field_10e = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
    cmp8(c, get_al(c), field_10e);
    if (get_al(c) == field_10e) { /* 29B1: je 29BE */
        wr8(m, c->ss, loc_res, 1);
        return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR2));
    uint8_t field_10f = rd8(m, c->es, (uint16_t)(c->di + 0x10F));
    cmp8(c, field_10f, 0);
    if (field_10f != 0) { /* 29BC: je 29C5 */
        wr8(m, c->ss, loc_res, 1);
        return true;
    }

    c->di = loc_str;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x298A;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x29D4)) /* 29CF */
        return false;

    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    if (!call_03C5_0039(m, c, 0x29E2)) /* 29DD */
        return false;

    cmp8(c, get_al(c), 0x59); /* 'Y' */
    if (get_al(c) != 0x59) { /* 29E4: je 29EC */
        wr8(m, c->ss, loc_res, 0);
        return true;
    }

    wr8(m, c->ss, loc_res, 1);
    wr8(m, c->ds, 0x6DE2, 1);
    c->di = les(m, c, c->ds, 0x49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x666), 1);

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, loc_cur_lo, c->ax);
    wr16(m, c->ss, loc_cur_hi, c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, loc_cur_lo);
        c->ax = or16(c, c->ax, rd16(m, c->ss, loc_cur_hi));
        if (c->ax == 0) /* 2A13: je 2A5B */
            break;

        c->di = les(m, c, c->ss, loc_cur_lo);
        uint8_t field_10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, field_10c, 0);
        if (field_10c == 0) { /* 2A1E: jne 2A46 */
            c->di = les(m, c, c->ss, loc_cur_lo);
            uint8_t field_84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
            cmp8(c, field_84, 0x7F);
            if (field_84 > 0x7F) { /* 2A29: jbe 2A46 */
                c->di = les(m, c, c->ss, loc_cur_lo);
                wr8(m, c->es, (uint16_t)(c->di + 0x10E), 1);
                c->di = les(m, c, c->ss, loc_cur_lo);
                c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
                wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->ax);
            }
        }

        c->di = les(m, c, c->ss, loc_cur_lo);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, loc_cur_lo, c->ax);
        wr16(m, c->ss, loc_cur_hi, c->dx);
    }

    return call_00BA_23DB(m, c, 0x2A60); /* 2A5B */
}

static void ovl_005e_2998(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x14);
    if (!body(m, c))
        return;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_005e_2998, 0x2998u, ovl_005e_2998)
