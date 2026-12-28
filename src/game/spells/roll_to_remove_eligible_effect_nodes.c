/* OVL_0086_2385, GAME.OVR unit 86h [2385h,24CBh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)

/* Negative frame offsets relative to BP. */
static void push_frame_ptr(machine *m, cpu *c, uint16_t off_delta)
{
    push16(m, c, rd16(m, c->ss, frame_below(c, (uint16_t)(off_delta - 2))));
    push16(m, c, rd16(m, c->ss, frame_below(c, off_delta)));
}

static uint16_t zero_ext_byte(cpu *c, uint8_t value)
{
    set_al(c, value);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    return c->ax;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, 0x6820, 1);
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_00BA_26C2(m, c, 0x2399))
        return false;

    wr8(m, c->ss, frame_below(c, 0x02), get_al(c));
    uint8_t limit = rd8(m, c->ds, 0x6C94);
    wr8(m, c->ss, frame_below(c, 0x10), limit);

    set_al(c, 1);
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return true;

    wr8(m, c->ss, frame_below(c, 0x01), get_al(c));
    for (;;) {
        wr8(m, c->ss, frame_below(c, 0x07), 0);

        /* Load base far pointer from DS:6C95 into [BP-6]:[BP-4]. */
        c->ax = rd16(m, c->ds, 0x6C95);
        c->dx = rd16(m, c->ds, 0x6C97);
        wr16(m, c->ss, frame_below(c, 0x06), c->ax);
        wr16(m, c->ss, frame_below(c, 0x04), c->dx);

        /* Load head far pointer at +0x7F into [BP-0x0B]:[BP-0x09]. */
        c->di = les(m, c, c->ss, frame_below(c, 0x06));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x7F));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x81));
        wr16(m, c->ss, frame_below(c, 0x0B), c->ax);
        wr16(m, c->ss, frame_below(c, 0x09), c->dx);

        /* Walk list while [BP-0x0B] | [BP-0x09] != 0. */
        for (;;) {
            c->ax = rd16(m, c->ss, frame_below(c, 0x0B));
            c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, 0x09)));
            if (c->ax == 0)
                break;

            c->di = les(m, c, c->ss, frame_below(c, 0x0B));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x05));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x07));
            wr16(m, c->ss, frame_below(c, 0x0F), c->ax);
            wr16(m, c->ss, frame_below(c, 0x0D), c->dx);

            c->di = les(m, c, c->ss, frame_below(c, 0x0B));
            uint8_t tag = rd8(m, c->es, (uint16_t)(c->di + 0x03));
            cmp8(c, tag, 0xFF);
            if (tag < 0xFF) {
                c->di = les(m, c, c->ss, frame_below(c, 0x0B));
                uint8_t low = and8(c, rd8(m, c->es, (uint16_t)(c->di + 0x03)), 0x0F);
                set_al(c, low);
                wr8(m, c->ds, 0x4845, low);

                uint8_t v = rd8(m, c->ss, frame_below(c, 0x02));
                set_al(c, v);
                cmp8(c, v, low);
                if (v > low) {
                    c->dx = zero_ext_byte(c, rd8(m, c->ds, 0x4845));
                    c->ax = zero_ext_byte(c, rd8(m, c->ss, frame_below(c, 0x02)));
                    c->ax = sub16(c, c->ax, c->dx);
                    c->si = c->ax;
                    c->ax = shl16(c, c->ax, 1);
                    c->ax = shl16(c, c->ax, 1);
                    c->ax = add16(c, c->ax, c->si);
                    c->ax = add16(c, c->ax, 0x32);
                    wr8(m, c->ds, 0x4844, get_al(c));
                } else {
                    uint8_t cur = rd8(m, c->ss, frame_below(c, 0x02));
                    uint8_t rhs = rd8(m, c->ds, 0x4845);
                    set_al(c, cur);
                    cmp8(c, cur, rhs);
                    if (cur < rhs) {
                        c->dx = zero_ext_byte(c, rd8(m, c->ss, frame_below(c, 0x02)));
                        c->ax = zero_ext_byte(c, rd8(m, c->ds, 0x4845));
                        c->ax = sub16(c, c->ax, c->dx);
                        c->ax = shl16(c, c->ax, 1);
                        c->dx = c->ax;
                        c->ax = 0x32;
                        c->ax = sub16(c, c->ax, c->dx);
                        wr8(m, c->ds, 0x4844, get_al(c));
                    } else {
                        wr8(m, c->ds, 0x4844, 0x32);
                    }
                }

                push_byte_arg(m, c, 0x01);
                push_byte_arg(m, c, 0x64);
                if (!call_00B0_0048(m, c, 0x2468))
                    return false;

                uint8_t thresh = rd8(m, c->ds, 0x4844);
                cmp8(c, get_al(c), thresh);
                if (get_al(c) <= thresh) {
                    push_frame_ptr(m, c, 0x06);
                    c->di = les(m, c, c->ss, frame_below(c, 0x0B));
                    push_byte_arg(m, c, rd8(m, c->es, c->di));
                    push_frame_ptr(m, c, 0x0B);
                    if (!call_00B0_002A(m, c, 0x2486))
                        return false;
                    wr8(m, c->ss, frame_below(c, 0x07), 1);
                }
            }

            c->ax = rd16(m, c->ss, frame_below(c, 0x0F));
            c->dx = rd16(m, c->ss, frame_below(c, 0x0D));
            wr16(m, c->ss, frame_below(c, 0x0B), c->ax);
            wr16(m, c->ss, frame_below(c, 0x09), c->dx);
        }

        uint8_t found = rd8(m, c->ss, frame_below(c, 0x07));
        cmp8(c, found, 0);
        if (found != 0) {
            push_frame_ptr(m, c, 0x06);
            push_byte_arg(m, c, 1);
            c->di = frame_below(c, 0x1C);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x2379;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x24B7))
                return false;
            if (!call_00BA_1FEB(m, c, 0x24BC))
                return false;
        }

        uint8_t i = rd8(m, c->ss, frame_below(c, 0x01));
        uint8_t lim = rd8(m, c->ss, frame_below(c, 0x10));
        set_al(c, i);
        cmp8(c, i, lim);
        if (i == lim)
            return true;
        wr8(m, c->ss, frame_below(c, 0x01), inc8(c, i));
    }
}

static void ovl_0086_2385(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_roll_to_remove_eligible_effect_nodes, 0x2385u, ovl_0086_2385)
