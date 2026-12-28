/* OVL_0075_06B3, GAME.OVR unit 75h [06B3h,08F6h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03CD, 0025)
DOS16_CALL_FAR(0464, 1B52)
DOS16_CALL_FAR(0464, 1E5C)
DOS16_CALL_FAR(0709, 0DBE)

/* DS addresses and frame offsets used more than once. */
enum {
    ARG_FLAG_6   = 0x06,
    DS_TBL_0900  = 0x0900,
    DS_TBL_090B  = 0x090B,
    DS_PTR_091D  = 0x091D,
    DS_PTR_092D  = 0x092D,
    DS_PTR_093D  = 0x093D,
    DS_TBL_094D  = 0x094D,
    DS_TBL_095F  = 0x095F,
    DS_PAIR_5E52 = 0x5E52,
    DS_PAIR_5E56 = 0x5E56
};

static uint16_t byte_index(machine *m, cpu *c, uint16_t neg)
{
    set_al(c, rd8(m, c->ss, frame_below(c, neg)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    return c->di;
}

static bool call_entry(machine *m, cpu *c, uint16_t tbl, uint16_t ptr2, uint8_t flag_val,
                       uint16_t ret_hi, uint16_t ret_lo)
{
    uint16_t di = byte_index(m, c, 1);
    uint8_t val = rd8(m, c->ds, (uint16_t)(di + tbl));
    cmp8(c, val, 0x7F);
    bool high = (val > 0x7F);

    c->di = DS_PTR_091D;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->di = ptr2;
    push16(m, c, c->ds);
    push16(m, c, c->di);

    uint16_t di2 = byte_index(m, c, 1);
    set_al(c, rd8(m, c->ds, (uint16_t)(di2 + tbl)));
    if (high)
        set_al(c, and8(c, get_al(c), 0x7F));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);

    set_al(c, flag_val);
    push16(m, c, c->ax);

    uint16_t pair = high ? DS_PAIR_5E56 : DS_PAIR_5E52;
    push16(m, c, rd16(m, c->ds, (uint16_t)(pair + 2)));
    push16(m, c, rd16(m, c->ds, pair));
    return call_0464_1E5C(m, c, high ? ret_hi : ret_lo);
}

static bool body(machine *m, cpu *c)
{
    uint8_t arg = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    cmp8(c, arg, 0);
    if (arg != 0) {
        c->ax = 0x0011;
        push16(m, c, c->ax);
        c->ax = 0x000F;
        push16(m, c, c->ax);
        if (!call_03CD_0025(m, c, 0x06CF))
            return false;
        if (!call_0464_1B52(m, c, 0x06D4))
            return false;

        /* Outer loop bp-2 from 0 to 8. */
        wr8(m, c->ss, frame_below(c, 2), 0);
        for (;;) {
            /* Inner loop over DS_TBL_0900 (0..0x0A) with flag 1. */
            wr8(m, c->ss, frame_below(c, 1), 0);
            for (;;) {
                if (!call_entry(m, c, DS_TBL_0900, DS_PTR_092D, 1, 0x071E, 0x0748))
                    return false;
                uint8_t cur = rd8(m, c->ss, frame_below(c, 1));
                cmp8(c, cur, 0x0A);
                if (cur == 0x0A)
                    break;
                wr8(m, c->ss, frame_below(c, 1), inc8(c, cur));
            }

            /* Inner loop over DS_TBL_090B (0..0x11) with flag 1. */
            wr8(m, c->ss, frame_below(c, 1), 0);
            for (;;) {
                if (!call_entry(m, c, DS_TBL_090B, DS_PTR_093D, 1, 0x078F, 0x07B9))
                    return false;
                uint8_t cur = rd8(m, c->ss, frame_below(c, 1));
                cmp8(c, cur, 0x11);
                if (cur == 0x11)
                    break;
                wr8(m, c->ss, frame_below(c, 1), inc8(c, cur));
            }

            /* Call 03CD:0025 with word entries from DS_TBL_094D and DS_TBL_095F, then 0464:1B52. */
            uint16_t di1 = byte_index(m, c, 2);
            c->di = shl16(c, di1, 1);
            push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_TBL_094D)));
            uint16_t di2 = byte_index(m, c, 2);
            c->di = shl16(c, di2, 1);
            push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_TBL_095F)));
            if (!call_03CD_0025(m, c, 0x07DE))
                return false;
            if (!call_0464_1B52(m, c, 0x07E3))
                return false;

            uint8_t outer = rd8(m, c->ss, frame_below(c, 2));
            cmp8(c, outer, 8);
            if (outer == 8)
                break;
            wr8(m, c->ss, frame_below(c, 2), inc8(c, outer));
        }
    }

    /* Loop over DS_TBL_0900 (0..0x0A) with flag 0. */
    wr8(m, c->ss, frame_below(c, 1), 0);
    for (;;) {
        if (!call_entry(m, c, DS_TBL_0900, DS_PTR_092D, 0, 0x082D, 0x0857))
            return false;
        uint8_t cur = rd8(m, c->ss, frame_below(c, 1));
        cmp8(c, cur, 0x0A);
        if (cur == 0x0A)
            break;
        wr8(m, c->ss, frame_below(c, 1), inc8(c, cur));
    }

    /* Loop over DS_TBL_090B (0..0x11) with flag 0. */
    wr8(m, c->ss, frame_below(c, 1), 0);
    for (;;) {
        if (!call_entry(m, c, DS_TBL_090B, DS_PTR_093D, 0, 0x089E, 0x08C8))
            return false;
        uint8_t cur = rd8(m, c->ss, frame_below(c, 1));
        cmp8(c, cur, 0x11);
        if (cur == 0x11)
            break;
        wr8(m, c->ss, frame_below(c, 1), inc8(c, cur));
    }

    uint8_t arg2 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    cmp8(c, arg2, 0);
    if (arg2 != 0) {
        c->ax = 0x0017;
        push16(m, c, c->ax);
        c->ax = 0x0019;
        push16(m, c, c->ax);
        if (!call_03CD_0025(m, c, 0x08E1))
            return false;
        if (!call_0464_1B52(m, c, 0x08E6))
            return false;
        if (!call_0709_0DBE(m, c, 0x08EB))
            return false;
        if (!call_0709_0DBE(m, c, 0x08F0))
            return false;
    }

    return true;
}

static void ovl_0075_06b3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_render_position_table_bitmap_animation, 0x06B3u, ovl_0075_06b3)
