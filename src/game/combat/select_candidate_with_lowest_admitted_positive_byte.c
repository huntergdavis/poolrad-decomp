#include "dos16.h"
DOS16_CALL_FAR(00BA, 2433)

static void ovl_005e_1351(machine *m, cpu *c)
{
    uint16_t out_ptr, arg_ptr, arg_seg;
    uint16_t best_val, found_flag, count, count_copy, idx, item_off, item_seg;

    push16(m, c, c->bp);
    c->bp = c->sp;
    out_ptr = (uint16_t)(c->bp + 6u);
    arg_ptr = (uint16_t)(c->bp + 0x0Au);
    arg_seg = (uint16_t)(c->bp + 0x0Cu);
    best_val = (uint16_t)(c->bp - 4u);
    found_flag = (uint16_t)(c->bp - 1u);
    count = (uint16_t)(c->bp - 2u);
    count_copy = (uint16_t)(c->bp - 9u);
    idx = (uint16_t)(c->bp - 3u);
    item_off = (uint16_t)(c->bp - 8u);
    item_seg = (uint16_t)(c->bp - 6u);
    c->sp = sub16(c, c->sp, 0x0Au);

    wr8(m, c->ss, best_val, 0x0Du);
    c->di = les(m, c, c->ss, out_ptr);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2u), c->ax);

    /* Call 00BA:2433 with [arg_ptr] and byte 0FFh (in AX). */
    push16(m, c, rd16(m, c->ss, arg_seg));
    push16(m, c, rd16(m, c->ss, arg_ptr));
    set_al(c, 0xFFu);
    push16(m, c, c->ax);
    if (!call_00BA_2433(m, c, 0x1375u))
        return;

    wr8(m, c->ss, count, get_al(c));
    wr8(m, c->ss, found_flag, 0u);
    set_al(c, rd8(m, c->ss, count));
    wr8(m, c->ss, count_copy, get_al(c));

    /* Loop idx from 1 up to count_copy (unsigned). */
    set_al(c, 1u);
    const uint8_t compared_44 = rd8(m, c->ss, count_copy);
    cmp8(c, 1u, compared_44);
    if (1u <= compared_44) {
        wr8(m, c->ss, idx, 1u);
        for (;;) {
            /* Load far pointer from DS:[DS:[idx + 6DE4h] * 4 + 65B9h]. */
            set_al(c, rd8(m, c->ss, idx));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6DE4u)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            c->di = shl16(c, c->di, 1u);
            c->di = shl16(c, c->di, 1u);
            c->ax = rd16(m, c->ds, (uint16_t)(c->di + 0x65B9u));
            c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x65BBu));
            wr16(m, c->ss, item_off, c->ax);
            wr16(m, c->ss, item_seg, c->dx);

            /* Select item when sub+10h is 0 and signed byte +76h is in (0, best_val). */
            c->di = les(m, c, c->ss, item_off);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
            uint8_t sub_10 = rd8(m, c->es, (uint16_t)(c->di + 0x10u));
            cmp8(c, sub_10, 0u);
            if (sub_10 == 0u) {
                c->di = les(m, c, c->ss, item_off);
                uint8_t val_76 = rd8(m, c->es, (uint16_t)(c->di + 0x76u));
                cmp8(c, val_76, 0u);
                if ((int8_t)val_76 > 0) {
                    c->di = les(m, c, c->ss, item_off);
                    val_76 = rd8(m, c->es, (uint16_t)(c->di + 0x76u));
                    set_al(c, val_76);
                    uint8_t cur_best = rd8(m, c->ss, best_val);
                    cmp8(c, val_76, cur_best);
                    if ((int8_t)val_76 < (int8_t)cur_best) {
                        c->di = les(m, c, c->ss, item_off);
                        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x76u)));
                        wr8(m, c->ss, best_val, get_al(c));
                        c->ax = rd16(m, c->ss, item_off);
                        c->dx = rd16(m, c->ss, item_seg);
                        c->di = les(m, c, c->ss, out_ptr);
                        wr16(m, c->es, c->di, c->ax);
                        wr16(m, c->es, (uint16_t)(c->di + 2u), c->dx);
                        wr8(m, c->ss, found_flag, 1u);
                    }
                }
            }

            uint8_t cur_idx = rd8(m, c->ss, idx);
            set_al(c, cur_idx);
            const uint8_t compared_93 = rd8(m, c->ss, count_copy);
            cmp8(c, cur_idx, compared_93);
            if (cur_idx == compared_93)
                break;
            wr8(m, c->ss, idx, inc8(c, rd8(m, c->ss, idx)));
        }
    }

    set_al(c, rd8(m, c->ss, found_flag));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8u);
}

DOS16_HANDLER(pr_select_candidate_with_lowest_admitted_positive_byte, 0x1351u, ovl_005e_1351)
