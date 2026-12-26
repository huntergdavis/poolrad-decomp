/* OVL_03C6_07D4, GAME.OVR unit 3C6h [07D4h,0996h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E9, 002A)
DOS16_CALL_NEAR(0068)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_MARGIN = 0x06,
    ARG_Y      = 0x08,
    ARG_X      = 0x0A
};

/* Data-segment addresses and constants. */
enum {
    DS_TBL_2747 = 0x2747,
    DS_PTR_6716 = 0x6716,
    FRAME_SZ    = 0x0C,
    ROW_STRIDE  = 0x32
};

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Read byte at [6716] + field_off, sign-extend, and add 3. */
static uint8_t load_center(machine *m, cpu *c, uint16_t field_off)
{
    c->di = les(m, c, c->ds, DS_PTR_6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + field_off)));
    cbw(c);
    c->ax = add16(c, c->ax, 3);
    return get_al(c);
}

/* Compute (center +/- margin) as a byte using sign-extended center and zero-extended margin. */
static uint8_t offset_bound(machine *m, cpu *c, uint16_t center_disp, bool is_add)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - center_disp)));
    cbw(c);
    c->ax = is_add ? add16(c, c->ax, c->dx) : sub16(c, c->ax, c->dx);
    return get_al(c);
}

/* Return true if ARG_MARGIN != 0xFF and (ARG_X, ARG_Y) lies within [min_x..max_x, min_y..max_y]. */
static bool is_inside_window(machine *m, cpu *c)
{
    uint8_t margin = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MARGIN));
    cmp8(c, margin, 0xFF);
    if (margin == 0xFF)
        return false;

    int8_t x = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + ARG_X));
    set_al(c, (uint8_t)x);
    int8_t min_x = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - 9));
    cmp8(c, (uint8_t)x, (uint8_t)min_x);
    if (x < min_x)
        return false;

    x = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + ARG_X));
    set_al(c, (uint8_t)x);
    int8_t max_x = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - 0x0A));
    cmp8(c, (uint8_t)x, (uint8_t)max_x);
    if (x > max_x)
        return false;

    int8_t y = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y));
    set_al(c, (uint8_t)y);
    int8_t min_y = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - 0x0B));
    cmp8(c, (uint8_t)y, (uint8_t)min_y);
    if (y < min_y)
        return false;

    y = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y));
    set_al(c, (uint8_t)y);
    int8_t max_y = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - 0x0C));
    cmp8(c, (uint8_t)y, (uint8_t)max_y);
    return y <= max_y;
}

/* Adjust one center axis toward arg_off while staying within [lo_lim, hi_lim]. */
static void shift_axis(machine *m, cpu *c, uint16_t arg_off, uint16_t center_disp,
                       uint16_t min_disp, uint16_t max_disp, int8_t lo_lim, int8_t hi_lim)
{
    int8_t coord = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + arg_off));
    set_al(c, (uint8_t)coord);
    int8_t lo = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - min_disp));
    cmp8(c, (uint8_t)coord, (uint8_t)lo);
    if (coord < lo) {
        for (;;) {
            coord = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + arg_off));
            set_al(c, (uint8_t)coord);
            int8_t center = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - center_disp));
            cmp8(c, (uint8_t)coord, (uint8_t)center);
            if (coord >= center)
                break;
            cmp8(c, (uint8_t)center, (uint8_t)lo_lim);
            if (center <= lo_lim)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - center_disp), dec8(c, (uint8_t)center));
        }
        return;
    }

    coord = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + arg_off));
    set_al(c, (uint8_t)coord);
    int8_t hi = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - max_disp));
    cmp8(c, (uint8_t)coord, (uint8_t)hi);
    if (coord > hi) {
        for (;;) {
            coord = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp + arg_off));
            set_al(c, (uint8_t)coord);
            int8_t center = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - center_disp));
            cmp8(c, (uint8_t)coord, (uint8_t)center);
            if (coord <= center)
                break;
            cmp8(c, (uint8_t)center, (uint8_t)hi_lim);
            if (center >= hi_lim)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - center_disp), inc8(c, (uint8_t)center));
        }
    }
}

/* Store (center - 3) back to [6716]+2/+3 and draw the 7x7 tile grid via 03E9:002A. */
static bool draw_grid(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
    cbw(c);
    c->ax = sub16(c, c->ax, 3);
    c->di = les(m, c, c->ds, DS_PTR_6716);
    wr8(m, c->es, (uint16_t)(c->di + 2), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 8)));
    cbw(c);
    c->ax = sub16(c, c->ax, 3);
    c->di = les(m, c, c->ds, DS_PTR_6716);
    wr8(m, c->es, (uint16_t)(c->di + 3), get_al(c));

    wr8(m, c->ss, (uint16_t)(c->bp - 4), 0);
    c->di = les(m, c, c->ds, DS_PTR_6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    wr8(m, c->ss, (uint16_t)(c->bp - 8), get_al(c));

    for (uint8_t row = 0; ; row = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 6), row);
        wr8(m, c->ss, (uint16_t)(c->bp - 3), 0);
        c->di = les(m, c, c->ds, DS_PTR_6716);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2)));
        wr8(m, c->ss, (uint16_t)(c->bp - 7), get_al(c));

        for (uint8_t col = 0; ; col = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)))) {
            wr8(m, c->ss, (uint16_t)(c->bp - 5), col);
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
            cbw(c);
            c->cx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 8)));
            cbw(c);
            c->dx = ROW_STRIDE;
            mul16(c, c->dx);
            c->di = les(m, c, c->ds, DS_PTR_6716);
            c->di = add16(c, c->di, c->ax);
            c->di = add16(c, c->di, c->cx);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 7)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            push_al(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_2747)));
            push_al(m, c, 1);
            if (!call_03E9_002A(m, c, 0x096B))
                return false;

            wr8(m, c->ss, (uint16_t)(c->bp - 3),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)), 3));
            wr8(m, c->ss, (uint16_t)(c->bp - 7),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 7))));
            uint8_t cur_col = rd8(m, c->ss, (uint16_t)(c->bp - 5));
            cmp8(c, cur_col, 6);
            if (cur_col == 6)
                break;
        }

        wr8(m, c->ss, (uint16_t)(c->bp - 4),
            add8(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)), 3));
        wr8(m, c->ss, (uint16_t)(c->bp - 8),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 8))));
        uint8_t cur_row = rd8(m, c->ss, (uint16_t)(c->bp - 6));
        cmp8(c, cur_row, 6);
        if (cur_row == 6)
            break;
    }

    return call_near_0068(m, c, 0x0989);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);

    wr8(m, c->ss, (uint16_t)(c->bp - 7), load_center(m, c, 2));
    wr8(m, c->ss, (uint16_t)(c->bp - 8), load_center(m, c, 3));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MARGIN)));
    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
    cmp8(c, get_al(c), 0xFF);
    if (get_al(c) == 0xFF)
        wr8(m, c->ss, (uint16_t)(c->bp - 2), 0);

    wr8(m, c->ss, (uint16_t)(c->bp - 9), offset_bound(m, c, 7, false));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0A), offset_bound(m, c, 7, true));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0B), offset_bound(m, c, 8, false));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0C), offset_bound(m, c, 8, true));

    if (!is_inside_window(m, c)) {
        shift_axis(m, c, ARG_X, 7, 9, 0x0A, 3, 0x2E);
        shift_axis(m, c, ARG_Y, 8, 0x0B, 0x0C, 3, 0x15);
        if (!draw_grid(m, c))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_03c6_07d4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_03c6_07d4, 0x07D4u, ovl_03c6_07d4)
