#include "dos16.h"
DOS16_CALL_NEAR(0C5F)
DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(06E9)

/*
 * OVL_03C6_071A(arg_word_0a, arg_word_08, mode) -> AL
 * [bp+6] = mode (byte): 0 means stop on a nonzero callee result; nonzero means stop on a zero result.
 * [bp+8], [bp+0xa] = two word args passed to call_near_0C5F.
 * Calls call_near_0C5F to get an index (saved at [bp-3]).
 * If byte [ds:idx*4 + 0x5f2a] == 0, returns 0.
 * Otherwise loops i = 0..3:
 *   calls call_near_0000(count, i, ss:[bp-4], ss:[bp-5]).
 *   If AL != 0, calls call_near_06E9(dx+base_x, dy+base_y).
 *   Updates result [bp-1] and possibly breaks early depending on mode.
 */
static void ovl_03c6_071a(machine *m, cpu *c)
{
    uint16_t saved_bp = c->bp;
    uint16_t frame;
    uint8_t idx;
    uint8_t result = 1;
    uint8_t i;

    push16(m, c, saved_bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    frame = c->bp;

    wr8(m, c->ss, (uint16_t)(frame - 1), 1);

    push16(m, c, rd16(m, c->ss, (uint16_t)(frame + 0x0a)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(frame + 8)));
    if (!call_near_0C5F(m, c, 0x072E))
        return;

    idx = get_al(c);
    wr8(m, c->ss, (uint16_t)(frame - 3), idx);

    set_al(c, rd8(m, c->ss, (uint16_t)(frame - 3)));
    set_ah(c, 0);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    const uint8_t compared_45 = rd8(m, c->ds, (uint16_t)(c->di + 0x5f2a));
    cmp8(c, compared_45, 0);
    if (compared_45 == 0) {
        wr8(m, c->ss, (uint16_t)(frame - 1), 0);
    } else {
        i = 0;
        wr8(m, c->ss, (uint16_t)(frame - 2), 0);
        for (;;) {
            uint8_t cur_idx = rd8(m, c->ss, (uint16_t)(frame - 3));
            uint8_t count;

            set_al(c, cur_idx);
            set_ah(c, 0);
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            count = rd8(m, c->ds, (uint16_t)(c->di + 0x5f2a));
            set_al(c, count);
            push16(m, c, c->ax);

            set_al(c, rd8(m, c->ss, (uint16_t)(frame - 2)));
            push16(m, c, c->ax);

            c->di = (uint16_t)(frame - 4);
            push16(m, c, c->ss);
            push16(m, c, c->di);

            c->di = (uint16_t)(frame - 5);
            push16(m, c, c->ss);
            push16(m, c, c->di);

            if (!call_near_0000(m, c, 0x0775))
                return;

            or8(c, get_al(c), get_al(c));
            if (get_al(c) != 0) {
                uint16_t x, y;
                uint8_t idx2;

                set_al(c, rd8(m, c->ss, (uint16_t)(frame - 4)));
                cbw(c);
                c->dx = c->ax;

                idx2 = rd8(m, c->ss, (uint16_t)(frame - 3));
                set_al(c, idx2);
                set_ah(c, 0);
                c->di = c->ax;
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x604a)));
                cbw(c);
                c->ax = add16(c, c->ax, c->dx);
                x = c->ax;
                push16(m, c, x);

                set_al(c, rd8(m, c->ss, (uint16_t)(frame - 5)));
                cbw(c);
                c->dx = c->ax;

                idx2 = rd8(m, c->ss, (uint16_t)(frame - 3));
                set_al(c, idx2);
                set_ah(c, 0);
                c->di = c->ax;
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6092)));
                cbw(c);
                c->ax = add16(c, c->ax, c->dx);
                y = c->ax;
                push16(m, c, y);

                if (!call_near_06E9(m, c, 0x07A7))
                    return;

                or8(c, get_al(c), get_al(c));
                if (get_al(c) == 0) {
                    wr8(m, c->ss, (uint16_t)(frame - 1), 0);
                    const uint8_t compared_117 = rd8(m, c->ss, (uint16_t)(frame + 6));
                    cmp8(c, compared_117, 0);
                    if (compared_117 != 0)
                        break;
                } else {
                    wr8(m, c->ss, (uint16_t)(frame - 1), 1);
                    const uint8_t compared_122 = rd8(m, c->ss, (uint16_t)(frame + 6));
                    cmp8(c, compared_122, 0);
                    if (compared_122 == 0)
                        break;
                }
            }

            i = rd8(m, c->ss, (uint16_t)(frame - 2));
            cmp8(c, i, 3);
            if (i == 3)
                break;

            i = inc8(c, rd8(m, c->ss, (uint16_t)(frame - 2)));
            wr8(m, c->ss, (uint16_t)(frame - 2), i);
        }
    }

    result = rd8(m, c->ss, (uint16_t)(frame - 1));
    set_al(c, result);
    c->sp = frame;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 6);
}

DOS16_HANDLER(pr_test_slot_step_grid_range, 0x071Au, ovl_03c6_071a)
