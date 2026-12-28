#include "dos16.h" /* OVL_03C6_10A7: Step 4 stable address. */
#include "ds_names.h"
DOS16_CALL_NEAR(0C5F)
DOS16_CALL_NEAR(0CB9)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(03A0)

/* Computes DI = (uint16_t)byte_val << 2 using two 1-bit shifts. */
static uint16_t shift_idx_4(cpu *c, uint8_t byte_val)
{
    set_al(c, byte_val);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1u);
    c->di = shl16(c, c->di, 1u);
    return c->di;
}

/* Computes DI = (uint16_t)byte_val * 7. */
static uint16_t mul_idx_7(cpu *c, uint8_t byte_val)
{
    set_al(c, byte_val);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 7u;
    mul16(c, c->dx);
    c->di = c->ax;
    return c->di;
}

static void ovl_03c6_10a7(machine *m, cpu *c)
{
    uint16_t arg_flag, arg_y, arg_x, arg_ptr_lo, arg_ptr_hi;
    uint16_t loc_res, loc_idx, loc_i, loc_a, loc_b, loc_found, loc_count;
    uint16_t di, cx;
    uint8_t count;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8u);

    arg_flag = (uint16_t)(c->bp + 6u);
    arg_y = (uint16_t)(c->bp + 8u);
    arg_x = (uint16_t)(c->bp + 0x0Au);
    arg_ptr_lo = (uint16_t)(c->bp + 0x0Cu);
    arg_ptr_hi = (uint16_t)(c->bp + 0x0Eu);

    loc_res = (uint16_t)(c->bp - 1u);
    loc_idx = (uint16_t)(c->bp - 2u);
    loc_i = (uint16_t)(c->bp - 3u);
    loc_a = (uint16_t)(c->bp - 4u);
    loc_b = (uint16_t)(c->bp - 5u);
    loc_found = (uint16_t)(c->bp - 6u);
    loc_count = (uint16_t)(c->bp - 7u);

    /* Only run when DS:[49F3h] == 5; otherwise return 1. */
    const uint8_t compared_55 = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, compared_55, 5u);
    if (compared_55 != 5u) {
        wr8(m, c->ss, loc_res, 1u);
        set_al(c, rd8(m, c->ss, loc_res));
        c->sp = c->bp;
        c->bp = pop16(m, c);
        retf(m, c, 0x0Au);
        return;
    }

    wr8(m, c->ss, loc_res, 0u);

    /* Call near 0C5Fh with far pointer [BP+0Ch] to get index into DS:5F27h table. */
    push16(m, c, rd16(m, c->ss, arg_ptr_hi));
    push16(m, c, rd16(m, c->ss, arg_ptr_lo));
    if (!call_near_0C5F(m, c, 0x10C5u))
        return;
    wr8(m, c->ss, loc_idx, get_al(c));

    /* Store ES:[DI+6Ch] & 7Fh, [BP+0Ah], and [BP+8] at DS:[idx*4 + 5F2Ah/5F27h/5F28h]. */
    c->di = les(m, c, c->ss, arg_ptr_lo);
    set_al(c, and8(c, rd8(m, c->es, (uint16_t)(c->di + 0x6Cu)), 0x7Fu));
    set_dl(c, get_al(c));
    di = shift_idx_4(c, rd8(m, c->ss, loc_idx));
    wr8(m, c->ds, (uint16_t)(di + 0x5F2Au), get_dl(c));

    set_dl(c, rd8(m, c->ss, arg_x));
    di = shift_idx_4(c, rd8(m, c->ss, loc_idx));
    wr8(m, c->ds, (uint16_t)(di + (unsigned)PR_COMBAT_SLOT_X), get_dl(c));

    set_dl(c, rd8(m, c->ss, arg_y));
    di = shift_idx_4(c, rd8(m, c->ss, loc_idx));
    wr8(m, c->ds, (uint16_t)(di + (unsigned)PR_COMBAT_SLOT_Y), get_dl(c));

    /* Call near 0CB9h with ([BP+0Ch], 8, SS:[BP-4], SS:[BP-5]). */
    push16(m, c, rd16(m, c->ss, arg_ptr_hi));
    push16(m, c, rd16(m, c->ss, arg_ptr_lo));
    set_al(c, 8u);
    push16(m, c, c->ax);
    c->di = loc_a;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = loc_b;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_0CB9(m, c, 0x111Du))
        return;

    /* Validate [BP-4] == 0, [BP-5] != 0, and DS:[[BP-5]*4 + 2744h] != FFh. */
    bool valid = false;
    const uint8_t compared_105 = rd8(m, c->ss, loc_a);
    cmp8(c, compared_105, 0u);
    if (compared_105 == 0u) {
        const uint8_t compared_107 = rd8(m, c->ss, loc_b);
        cmp8(c, compared_107, 0u);
        if (compared_107 != 0u) {
            di = shift_idx_4(c, rd8(m, c->ss, loc_b));
            const uint8_t entry = rd8(m, c->ds, (uint16_t)(di + 0x2744u));
            cmp8(c, entry, 0xFFu);
            valid = entry != 0xFFu;
        }
    }

    if (!valid) {
        di = shift_idx_4(c, rd8(m, c->ss, loc_idx));
        wr8(m, c->ds, (uint16_t)(di + 0x5F2Au), 0u);
        set_al(c, rd8(m, c->ss, loc_res));
        c->sp = c->bp;
        c->bp = pop16(m, c);
        retf(m, c, 0x0Au);
        return;
    }

    wr8(m, c->ss, loc_res, 1u);

    const uint8_t compared_127 = rd8(m, c->ss, arg_flag);
    cmp8(c, compared_127, 0u);
    if (compared_127 != 0u) {
        c->di = les(m, c, c->ss, arg_ptr_lo);
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108u));
        const uint8_t compared_131 = rd8(m, c->es, (uint16_t)(c->di + 0x13u));
        cmp8(c, compared_131, 0u);
        if (compared_131 == 0u) {
            /* First loop: visit matching entries at DS:66D6h (stride 7) and call the external target; callee effects UNKNOWN here. */
            set_al(c, rd8(m, c->ds, 0x6715u));
            wr8(m, c->ss, loc_count, get_al(c));
            set_al(c, 1u);
            count = rd8(m, c->ss, loc_count);
            cmp8(c, get_al(c), count);
            if (1u <= count) {
                wr8(m, c->ss, loc_i, get_al(c));
                for (;;) {
                    di = mul_idx_7(c, rd8(m, c->ss, loc_i));
                    c->ax = rd16(m, c->ds, (uint16_t)(di + (unsigned)PR_MARKER_CHARACTER_OFF));
                    c->dx = rd16(m, c->ds, (uint16_t)(di + (unsigned)PR_MARKER_CHARACTER_SEG));
                    const uint16_t compared_145 = rd16(m, c->ss, arg_ptr_hi);
                    cmp16(c, c->dx, compared_145);
                    if (c->dx == compared_145) {
                        const uint16_t compared_147 = rd16(m, c->ss, arg_ptr_lo);
                        cmp16(c, c->ax, compared_147);
                        if (c->ax == compared_147) {
                            di = mul_idx_7(c, rd8(m, c->ss, loc_i));
                            const uint8_t compared_150 = rd8(m, c->ds, (uint16_t)(di + 0x66DCu));
                            cmp8(c, compared_150, 0x1Fu);
                            if (compared_150 != 0x1Fu) {
                                di = mul_idx_7(c, rd8(m, c->ss, loc_i));
                                set_al(c, rd8(m, c->ds, (uint16_t)(di + 0x66DCu)));
                                wr8(m, c->ss, loc_b, get_al(c));
                            }
                            di = mul_idx_7(c, rd8(m, c->ss, loc_i));
                            c->di = add16(c, di, 0x66D6u);
                            push16(m, c, c->ds);
                            push16(m, c, c->di);
                            c->ax = 7u;
                            push16(m, c, c->ax);
                            set_al(c, 0u);
                            push16(m, c, c->ax);
                            if (!call_0AF8_16A8(m, c, 0x11E4u))
                                return;
                        }
                    }
                    set_al(c, rd8(m, c->ss, loc_i));
                    const uint8_t compared_169 = rd8(m, c->ss, loc_count);
                    cmp8(c, get_al(c), compared_169);
                    if (get_al(c) == compared_169)
                        break;
                    wr8(m, c->ss, loc_i, inc8(c, rd8(m, c->ss, loc_i)));
                }
            }

            /* Second loop: compare sign-extended table bytes against the zero-extended argument bytes before setting the local match flag. */
            wr8(m, c->ss, loc_found, 0u);
            set_al(c, rd8(m, c->ds, 0x6715u));
            wr8(m, c->ss, loc_count, get_al(c));
            set_al(c, 1u);
            count = rd8(m, c->ss, loc_count);
            cmp8(c, get_al(c), count);
            if (1u <= count) {
                wr8(m, c->ss, loc_i, get_al(c));
                for (;;) {
                    di = mul_idx_7(c, rd8(m, c->ss, loc_i));
                    c->ax = rd16(m, c->ds, (uint16_t)(di + (unsigned)PR_MARKER_CHARACTER_OFF));
                    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(di + (unsigned)PR_MARKER_CHARACTER_SEG)));
                    if (c->ax != 0u) {
                        set_al(c, rd8(m, c->ss, arg_x));
                        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                        c->cx = c->ax;
                        cx = c->cx;
                        di = mul_idx_7(c, rd8(m, c->ss, loc_i));
                        set_al(c, rd8(m, c->ds, (uint16_t)(di + 0x66DAu)));
                        cbw(c);
                        cmp16(c, c->ax, cx);
                        if (c->ax == cx) {
                            set_al(c, rd8(m, c->ss, arg_y));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->cx = c->ax;
                            cx = c->cx;
                            di = mul_idx_7(c, rd8(m, c->ss, loc_i));
                            set_al(c, rd8(m, c->ds, (uint16_t)(di + 0x66DBu)));
                            cbw(c);
                            cmp16(c, c->ax, cx);
                            if (c->ax == cx)
                                wr8(m, c->ss, loc_found, 1u);
                        }
                    }
                    set_al(c, rd8(m, c->ss, loc_i));
                    const uint8_t compared_212 = rd8(m, c->ss, loc_count);
                    cmp8(c, get_al(c), compared_212);
                    if (get_al(c) == compared_212)
                        break;
                    wr8(m, c->ss, loc_i, inc8(c, rd8(m, c->ss, loc_i)));
                }
            }

            /* If not found, write [BP-5] to *(DS:6716h) + y*50 + x + 7. */
            const uint8_t compared_220 = rd8(m, c->ss, loc_found);
            cmp8(c, compared_220, 0u);
            if (compared_220 == 0u) {
                set_bl(c, rd8(m, c->ss, loc_b));
                set_al(c, rd8(m, c->ss, arg_x));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->cx = c->ax;
                set_al(c, rd8(m, c->ss, arg_y));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->dx = 0x32u;
                mul16(c, c->dx);
                c->di = les(m, c, c->ds, 0x6716u);
                c->di = add16(c, c->di, c->ax);
                c->di = add16(c, c->di, c->cx);
                wr8(m, c->es, (uint16_t)(c->di + 7u), get_bl(c));
            }
        }
    }

    if (!call_near_03A0(m, c, 0x1289u))
        return;

    set_al(c, rd8(m, c->ss, loc_res));
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0Au);
}

DOS16_HANDLER(pr_try_combat_slot_placement_and_rebuild_occupancy, 0x10A7u, ovl_03c6_10a7)
