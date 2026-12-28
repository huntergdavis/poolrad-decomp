/* RES_00BA_09E3, START.EXE segment BAh [09E3h,0B73h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(16EC)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_NEAR(0973)
DOS16_CALL_NEAR(08EF)
DOS16_CALL_NEAR(0442)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_NEAR(0B73)

/* Frame offset and DS byte used more than once. */
enum {
    ARG_PTR_6    = 0x06,
    DS_BYTE_5E25 = 0x5E25
};

static void push_arg_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_6 + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_6)));
}

/* Load byte at bp-2, zero-extend AH, increment AX, and push AX. */
static void push_row_plus_1(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_below(c, 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
}

/* Push ss:(bp - dst_neg) and cs:src_off, then call 0AF8:0B0B. */
static bool call_copy_cs(machine *m, cpu *c, uint16_t dst_neg, uint16_t src_off, uint16_t ret_ip)
{
    c->di = frame_below(c, dst_neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = src_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    return call_0AF8_0B0B(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    /* Call 03F1:0137 with (0x17, 0x01, 0x26, 0x15). */
    push_byte_arg(m, c, 0x17);
    push_byte_arg(m, c, 0x01);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x15);
    if (!call_03F1_0137(m, c, 0x09FA))
        return false;

    wr8(m, c->ss, frame_below(c, 2), 1);

    /* Push [bp+6] far pointer, copy cs:09C9 to bp-4, push bp-2 and 0, call near 16EC. */
    push_arg_ptr(m, c);
    if (!call_copy_cs(m, c, 4, 0x09C9, 0x0A13))
        return false;
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, 2)));
    push_byte_arg(m, c, 0);
    if (!call_near_16EC(m, c, 0x0A1E))
        return false;

    wr8(m, c->ss, frame_below(c, 2), inc8(c, rd8(m, c->ss, frame_below(c, 2))));

    /* Call 0709:0626 with (0x17, [bp-2]+1, 0x0A, ss:[bp-0x0C] from cs:09CB). */
    push_byte_arg(m, c, 0x17);
    push_row_plus_1(m, c);
    push_byte_arg(m, c, 0x0A);
    if (!call_copy_cs(m, c, 0x0C, 0x09CB, 0x0A3D))
        return false;
    if (!call_0709_0626(m, c, 0x0A42))
        return false;

    /* Call near 0973 with [bp+6], 0x21, [bp-2]+1, 0. */
    push_arg_ptr(m, c);
    push_byte_arg(m, c, 0x21);
    push_row_plus_1(m, c);
    push_byte_arg(m, c, 0);
    if (!call_near_0973(m, c, 0x0A59))
        return false;

    wr8(m, c->ss, frame_below(c, 2), add8(c, rd8(m, c->ss, frame_below(c, 2)), 2));

    /* Call 0709:0626 with (0x17, [bp-2]+1, 0x0A, ss:[bp-5] from cs:09D5). */
    push_byte_arg(m, c, 0x17);
    push_row_plus_1(m, c);
    push_byte_arg(m, c, 0x0A);
    if (!call_copy_cs(m, c, 5, 0x09D5, 0x0A79))
        return false;
    if (!call_0709_0626(m, c, 0x0A7E))
        return false;

    /* Call near 08EF with [bp+6], 0x1A, [bp-2]+1. */
    push_arg_ptr(m, c);
    push_byte_arg(m, c, 0x1A);
    push_row_plus_1(m, c);
    if (!call_near_08EF(m, c, 0x0A92))
        return false;

    /* Save [bp-2]+1 into ds:0x5E25. */
    set_al(c, rd8(m, c->ss, frame_below(c, 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    wr8(m, c->ds, DS_BYTE_5E25, get_al(c));

    /* If far ptr es:[di+0xCC] is non-null, call near 0442 and 0709:0768. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_6));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
    if (c->ax != 0) {
        wr8(m, c->ss, frame_below(c, 2), add8(c, rd8(m, c->ss, frame_below(c, 2)), 2));
        wr8(m, c->ss, frame_below(c, 1), 0x17);

        push_arg_ptr(m, c);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_6));
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xCC)));
        for (int i = 0; i < 4; i++)
            push_byte_arg(m, c, 0);
        if (!call_near_0442(m, c, 0x0AD5))
            return false;

        push_byte_arg(m, c, 0x17);
        push_row_plus_1(m, c);
        push_byte_arg(m, c, 0x26);
        set_al(c, rd8(m, c->ss, frame_below(c, 2)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = inc16(c, c->ax);
        c->ax = inc16(c, c->ax);
        c->ax = inc16(c, c->ax);
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 1);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_6));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0xCC));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0709_0768(m, c, 0x0B00))
            return false;
    }

    /* Update [bp-2] = ds:0x5E25 + 1. */
    set_al(c, rd8(m, c->ds, DS_BYTE_5E25));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    wr8(m, c->ss, frame_below(c, 2), get_al(c));

    /* Branch on es:[di+0x10D] == 0. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_6));
    uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, b, 0);
    if (b == 0) {
        push_byte_arg(m, c, 0x17);
        push_row_plus_1(m, c);
        push_byte_arg(m, c, 0x0F);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_6));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)));
        cbw(c);
        c->dx = 0x000D;
        mul16(c, c->dx);
        c->di = c->ax;
        c->di = add16(c, c->di, 0x1047);
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_0709_0626(m, c, 0x0B3C))
            return false;
    } else {
        push_arg_ptr(m, c);
        if (!call_near_0B73(m, c, 0x0B48))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_byte_arg(m, c, 0x17);
            push_row_plus_1(m, c);
            push_byte_arg(m, c, 0x0F);
            if (!call_copy_cs(m, c, 0x0D, 0x09D8, 0x0B68))
                return false;
            if (!call_0709_0626(m, c, 0x0B6D))
                return false;
        }
    }

    return true;
}

static void res_00ba_09e3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_draw_combatant_status_box, 0x09E3u, res_00ba_09e3)
