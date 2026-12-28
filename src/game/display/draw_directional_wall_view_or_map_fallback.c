/* OVL_03BD_05FD, GAME.OVR unit 3BDh [05FDh,0DB4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(0174)
DOS16_CALL_NEAR(047B)
DOS16_CALL_NEAR(031F)
#define call_near_is_in_map_grid call_near_031F
DOS16_CALL_NEAR(0211)
DOS16_CALL_NEAR(05F3)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_DIR = 0x06,
    ARG_Y   = 0x08,
    ARG_X   = 0x0A
};

/* Data-segment addresses. */
enum {
    DS_TBL_2736 = 0x2736,
    DS_TBL_273F = 0x273F,
    DS_BYTE_6AAC = 0x6AAC,
    FRAME_SZ    = 0x18
};

/* Set AL to value and push AX (keeping whatever AH holds). */
/* Compute (ARG_DIR + add_val) % 8 using idiv by 8, returning the remainder in AL. */
static uint8_t dir_plus_mod8(machine *m, cpu *c, uint16_t add_val)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, add_val);
    cwd(c);
    c->cx = 8;
    idiv16(c, c->cx);
    uint16_t tmp = c->ax;
    c->ax = c->dx;
    c->dx = tmp;
    return get_al(c);
}

/* Read signed byte delta from ds:tbl_off[dir]. */
static int16_t load_delta(machine *m, cpu *c, uint8_t dir, uint16_t tbl_off)
{
    set_al(c, dir);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + tbl_off)));
    cbw(c);
    return (int16_t)c->ax;
}

/* Add delta[dir] to local word ss:(bp - disp_x) and ss:(bp - disp_y). */
static void advance_word_pos(machine *m, cpu *c, uint16_t disp_x, uint16_t disp_y, uint8_t dir)
{
    int16_t dx = load_delta(m, c, dir, DS_TBL_2736);
    c->ax = add16(c, (uint16_t)dx, rd16(m, c->ss, (uint16_t)(c->bp - disp_x)));
    wr16(m, c->ss, (uint16_t)(c->bp - disp_x), c->ax);

    int16_t dy = load_delta(m, c, dir, DS_TBL_273F);
    c->ax = add16(c, (uint16_t)dy, rd16(m, c->ss, (uint16_t)(c->bp - disp_y)));
    wr16(m, c->ss, (uint16_t)(c->bp - disp_y), c->ax);
}

/* Call near 047B with ([bp-0xD], [bp-0xF], dir). */
static bool call_047b(machine *m, cpu *c, uint8_t dir, uint16_t ret_ip)
{
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0D)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0F)));
    push_byte_arg(m, c, dir);
    return call_near_047B(m, c, ret_ip);
}

/* Call near 0211 with (ds:x_ds + [bp-0x12] + adj, ds:y_ds, [bp-val_disp], kind). */
static bool call_0211(machine *m, cpu *c, uint16_t x_ds, uint16_t y_ds,
                      uint16_t val_disp, uint8_t kind, int8_t adj, uint16_t ret_ip)
{
    c->ax = rd16(m, c->ds, x_ds);
    c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x12)));
    if (adj > 0)
        c->ax = inc16(c, c->ax);
    else if (adj < 0)
        c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, rd8(m, c->ds, y_ds));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - val_disp)));
    push_byte_arg(m, c, kind);
    return call_near_0211(m, c, ret_ip);
}

/* Layer 2 sweep for one side (dir_disp = 1 or 2, other_disp = 2 or 1). */
static bool draw_layer2_sweep(machine *m, cpu *c, uint16_t dir_disp, uint16_t other_disp,
                              int8_t adj, int16_t step12,
                              uint16_t r1, uint16_t r2, uint16_t r3,
                              uint16_t r4, uint16_t r5, uint16_t r6, uint16_t r7)
{
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0D), rd16(m, c->ss, (uint16_t)(c->bp - 5)));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0F), rd16(m, c->ss, (uint16_t)(c->bp - 7)));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x10), 0);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x12), c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x17), 0);

    for (;;) {
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - 0x10));
        cmp8(c, idx, 4);
        if (idx >= 4)
            return true;

        if (!call_047b(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR)), r1))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x14), get_al(c));

        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0D)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x0F)));
        if (!call_near_is_in_map_grid(m, c, r2))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            if (!call_047b(m, c, rd8(m, c->ss, (uint16_t)(c->bp - other_disp)), r3))
                return false;
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) == 0)
                wr8(m, c->ss, (uint16_t)(c->bp - 0x17), 0);
        }

        uint8_t v14 = rd8(m, c->ss, (uint16_t)(c->bp - 0x14));
        cmp8(c, v14, 0);
        if (v14 != 0) {
            uint8_t v17 = rd8(m, c->ss, (uint16_t)(c->bp - 0x17));
            cmp8(c, v17, 0);
            if (v17 > 0) {
                if (!call_0211(m, c, 0x0CBC, 0x0CD0, 0x17, 9, adj, r4))
                    return false;
            }
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x14)));
            wr8(m, c->ss, (uint16_t)(c->bp - 0x17), get_al(c));
            if (!call_0211(m, c, 0x0CAA, 0x0CBE, 0x14, 0, 0, r5))
                return false;
        } else {
            uint8_t v17 = rd8(m, c->ss, (uint16_t)(c->bp - 0x17));
            cmp8(c, v17, 0);
            if (v17 > 0) {
                uint8_t d = rd8(m, c->ss, (uint16_t)(c->bp - dir_disp));
                c->dx = (uint16_t)load_delta(m, c, d, DS_TBL_2736);
                c->ax = sub16(c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0D)), c->dx);
                push16(m, c, c->ax);
                c->dx = (uint16_t)load_delta(m, c, d, DS_TBL_273F);
                c->ax = sub16(c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0F)), c->dx);
                push16(m, c, c->ax);
                push_byte_arg(m, c, d);
                if (!call_near_047B(m, c, r6))
                    return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) != 0) {
                    if (!call_0211(m, c, 0x0CBC, 0x0CD0, 0x17, 9, adj, r7))
                        return false;
                }
            }
            wr8(m, c->ss, (uint16_t)(c->bp - 0x17), 0);
        }

        wr8(m, c->ss, (uint16_t)(c->bp - 0x10), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x10))));
        uint16_t w12 = rd16(m, c->ss, (uint16_t)(c->bp - 0x12));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x12),
             step12 < 0 ? sub16(c, w12, (uint16_t)(-step12)) : add16(c, w12, (uint16_t)step12));
        advance_word_pos(m, c, 0x0D, 0x0F, rd8(m, c->ss, (uint16_t)(c->bp - dir_disp)));
    }
}

/* Layer 2 side edge loop (count = 3). */
static bool draw_layer2_edge(machine *m, cpu *c, uint16_t dir_disp,
                             uint16_t x_ds, uint16_t y_ds, uint8_t kind,
                             int8_t adj, int16_t step12,
                             uint16_t r_47b, uint16_t r_211_a, uint16_t r_211_b)
{
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0D), rd16(m, c->ss, (uint16_t)(c->bp - 5)));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0F), rd16(m, c->ss, (uint16_t)(c->bp - 7)));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x10), 0);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x12), c->ax);

    for (;;) {
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - 0x10));
        cmp8(c, idx, 3);
        if (idx >= 3)
            return true;

        if (!call_047b(m, c, rd8(m, c->ss, (uint16_t)(c->bp - dir_disp)), r_47b))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x15), get_al(c));
        cmp8(c, get_al(c), 0);
        if (get_al(c) != 0) {
            idx = rd8(m, c->ss, (uint16_t)(c->bp - 0x10));
            cmp8(c, idx, 0);
            if (idx == 0) {
                if (!call_0211(m, c, x_ds, y_ds, 0x15, kind, 0, r_211_a))
                    return false;
            } else {
                if (!call_0211(m, c, x_ds, y_ds, 0x15, kind, adj, r_211_b))
                    return false;
            }
        }

        wr8(m, c->ss, (uint16_t)(c->bp - 0x10), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x10))));
        uint16_t w12 = rd16(m, c->ss, (uint16_t)(c->bp - 0x12));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x12),
             step12 < 0 ? sub16(c, w12, (uint16_t)(-step12)) : add16(c, w12, (uint16_t)step12));
        advance_word_pos(m, c, 0x0D, 0x0F, rd8(m, c->ss, (uint16_t)(c->bp - dir_disp)));
    }
}

/* Layer 0/1 side pair loop. */
static bool draw_pair_loop(machine *m, cpu *c, uint16_t start_disp, int step_count,
                           int max_idx, uint16_t init_w12, int16_t step12,
                           uint16_t adv_disp, uint16_t side_disp,
                           uint16_t x_ds_a, uint16_t y_ds_a, uint8_t kind_a,
                           uint16_t x_ds_b, uint16_t y_ds_b, uint8_t kind_b,
                           uint16_t r_47b_a, uint16_t r_211_a,
                           uint16_t r_47b_b, uint16_t r_211_b)
{
    uint8_t sdir = rd8(m, c->ss, (uint16_t)(c->bp - start_disp));
    int16_t dx = load_delta(m, c, sdir, DS_TBL_2736);
    c->ax = add16(c, (uint16_t)dx, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0D), c->ax);
    if (step_count == 2) {
        int16_t dx2 = load_delta(m, c, sdir, DS_TBL_2736);
        c->ax = add16(c, (uint16_t)dx2, rd16(m, c->ss, (uint16_t)(c->bp - 0x0D)));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0D), c->ax);
    }

    int16_t dy = load_delta(m, c, sdir, DS_TBL_273F);
    c->ax = add16(c, (uint16_t)dy, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0F), c->ax);
    if (step_count == 2) {
        int16_t dy2 = load_delta(m, c, sdir, DS_TBL_273F);
        c->ax = add16(c, (uint16_t)dy2, rd16(m, c->ss, (uint16_t)(c->bp - 0x0F)));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x0F), c->ax);
    }

    wr8(m, c->ss, (uint16_t)(c->bp - 0x10), 0);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x12), init_w12);

    for (;;) {
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - 0x10));
        cmp8(c, idx, (uint8_t)max_idx);
        if (idx >= (uint8_t)max_idx)
            return true;

        if (!call_047b(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR)), r_47b_a))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x14), get_al(c));
        cmp8(c, get_al(c), 0);
        if (get_al(c) != 0) {
            if (!call_0211(m, c, x_ds_a, y_ds_a, 0x14, kind_a, 0, r_211_a))
                return false;
        }

        if (!call_047b(m, c, rd8(m, c->ss, (uint16_t)(c->bp - side_disp)), r_47b_b))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x15), get_al(c));
        cmp8(c, get_al(c), 0);
        if (get_al(c) != 0) {
            if (!call_0211(m, c, x_ds_b, y_ds_b, 0x15, kind_b, 0, r_211_b))
                return false;
        }

        wr8(m, c->ss, (uint16_t)(c->bp - 0x10), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x10))));
        uint16_t w12 = rd16(m, c->ss, (uint16_t)(c->bp - 0x12));
        wr16(m, c->ss, (uint16_t)(c->bp - 0x12),
             step12 < 0 ? sub16(c, w12, (uint16_t)(-step12)) : add16(c, w12, (uint16_t)step12));
        advance_word_pos(m, c, 0x0D, 0x0F, rd8(m, c->ss, (uint16_t)(c->bp - adv_disp)));
    }
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    uint8_t b6aac = rd8(m, c->ds, DS_BYTE_6AAC);
    cmp8(c, b6aac, 0);
    if (b6aac != 0) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR)));
        return call_near_0000(m, c, 0x061A);
    }

    if (!call_near_0174(m, c, 0x0621))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 1), dir_plus_mod8(m, c, 6));
    wr8(m, c->ss, (uint16_t)(c->bp - 3), dir_plus_mod8(m, c, 4));
    wr8(m, c->ss, (uint16_t)(c->bp - 2), dir_plus_mod8(m, c, 2));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - 7), c->ax);

    uint8_t arg_dir = rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR));
    wr16(m, c->ss, (uint16_t)(c->bp - 9), (uint16_t)load_delta(m, c, arg_dir, DS_TBL_2736));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x0B), (uint16_t)load_delta(m, c, arg_dir, DS_TBL_273F));

    wr8(m, c->ss, (uint16_t)(c->bp - 0x13), 2);
    set_al(c, 2);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    mul16(c, rd16(m, c->ss, (uint16_t)(c->bp - 9)));
    wr16(m, c->ss, (uint16_t)(c->bp - 5), add16(c, rd16(m, c->ss, (uint16_t)(c->bp - 5)), c->ax));
    set_al(c, 2);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    mul16(c, rd16(m, c->ss, (uint16_t)(c->bp - 0x0B)));
    wr16(m, c->ss, (uint16_t)(c->bp - 7), add16(c, rd16(m, c->ss, (uint16_t)(c->bp - 7)), c->ax));

    for (;;) {
        uint8_t layer = rd8(m, c->ss, (uint16_t)(c->bp - 0x13));
        set_al(c, layer);
        cmp8(c, layer, 2);
        if (layer == 2) {
            if (!draw_layer2_sweep(m, c, 1, 2, 1, -2, 0x06D8, 0x06E7, 0x06FB, 0x0726, 0x0742, 0x077A, 0x0795))
                return false;
            if (!draw_layer2_sweep(m, c, 2, 1, -1, 2, 0x07F9, 0x0808, 0x081C, 0x0847, 0x0863, 0x089B, 0x08B6))
                return false;
            if (!draw_layer2_edge(m, c, 1, 0x0CAC, 0x0CC0, 1, -1, -2, 0x0913, 0x0938, 0x0951))
                return false;
            if (!draw_layer2_edge(m, c, 2, 0x0CAE, 0x0CC2, 2, 1, 2, 0x09AA, 0x09CF, 0x09E8))
                return false;
        } else {
            cmp8(c, layer, 1);
            if (layer == 1) {
                if (!draw_pair_loop(m, c, 1, 2, 3, 0xFFFA, 3, 2, 1, 0x0CB0, 0x0CC4, 3, 0x0CB2, 0x0CC6, 4,
                                    0x0A8A, 0x0AA9, 0x0AB9, 0x0AD8))
                    return false;
                if (!draw_pair_loop(m, c, 2, 2, 3, 6, -3, 1, 2, 0x0CB0, 0x0CC4, 3, 0x0CB4, 0x0CC8, 5,
                                    0x0B70, 0x0B8F, 0x0B9F, 0x0BBE))
                    return false;
            } else {
                cmp8(c, layer, 0);
                if (layer == 0) {
                    if (!draw_pair_loop(m, c, 1, 1, 2, 0xFFF9, 7, 2, 1, 0x0CB6, 0x0CCA, 6, 0x0CB8, 0x0CCC, 7,
                                        0x0C3C, 0x0C5B, 0x0C6B, 0x0C8A))
                        return false;
                    if (!draw_pair_loop(m, c, 2, 1, 2, 7, -7, 1, 2, 0x0CB6, 0x0CCA, 6, 0x0CBA, 0x0CCE, 8,
                                        0x0CFE, 0x0D1D, 0x0D2D, 0x0D4C))
                        return false;
                }
            }
        }

        advance_word_pos(m, c, 5, 7, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
        uint8_t next_layer = dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x13)));
        wr8(m, c->ss, (uint16_t)(c->bp - 0x13), next_layer);
        cmp8(c, next_layer, 0xFF);
        if (next_layer == 0xFF)
            break;
    }

    return call_near_05F3(m, c, 0x0DAE);
}

static void ovl_03bd_05fd(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_draw_directional_wall_view_or_map_fallback, 0x05FDu, ovl_03bd_05fd)
