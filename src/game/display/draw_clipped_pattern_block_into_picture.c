/* RES_0464_2632, START.EXE segment 464h [2632h,2A0Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_NEAR(007B)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 1685)

/* Frame offsets: positive from BP (arguments). */
enum {
    ARG_PTR = 0x06,
    ARG_SRC = 0x0A,
    ARG_VAL = 0x0E,
    ARG_W   = 0x10,
    ARG_H   = 0x12,
    ARG_X   = 0x14,
    ARG_Y   = 0x16
};

/* Frame offsets: magnitudes subtracted from BP (locals). */
enum {
    LOC_BUF8 = 0x08,
    LOC_0A   = 0x0A,
    LOC_0C   = 0x0C,
    LOC_0E   = 0x0E,
    LOC_10   = 0x10,
    LOC_12   = 0x12,
    LOC_14   = 0x14,
    LOC_16   = 0x16,
    LOC_18   = 0x18,
    LOC_1C   = 0x1C,
    LOC_1E   = 0x1E,
    LOC_20   = 0x20,
    LOC_21   = 0x21,
    LOC_23   = 0x23,
    LOC_24   = 0x24
};

/* DS addresses referenced by this routine. */
enum {
    DS_0D02 = 0x0D02,
    DS_0D06 = 0x0D06,
    DS_25F6 = 0x25F6,
    DS_4A1E = 0x4A1E,
    DS_4A28 = 0x4A28,
    DS_4AD0 = 0x4AD0,
    DS_4C20 = 0x4C20,
    DS_4D70 = 0x4D70,
    DS_70C7 = 0x70C7
};

static uint16_t rd_loc16(machine *m, cpu *c, uint16_t mag)
{
    return rd16(m, c->ss, frame_below(c, mag));
}

static void wr_loc16(machine *m, cpu *c, uint16_t mag, uint16_t v)
{
    wr16(m, c->ss, frame_below(c, mag), v);
}

static uint8_t rd_loc8(machine *m, cpu *c, uint16_t mag)
{
    return rd8(m, c->ss, frame_below(c, mag));
}

static void wr_loc8(machine *m, cpu *c, uint16_t mag, uint8_t v)
{
    wr8(m, c->ss, frame_below(c, mag), v);
}

/* Compute (loc16 - shl) << n times using shl16. */
static void shl_loc16(machine *m, cpu *c, uint16_t mag, unsigned count)
{
    c->ax = rd_loc16(m, c, mag);
    for (unsigned i = 0; i < count; i++)
        c->ax = shl16(c, c->ax, 1);
    wr_loc16(m, c, mag, c->ax);
}

/* Push ES:(DI + loc_16 + 0x17) after LES DI, [bp + ARG_PTR]. */
static void push_buf_ptr(machine *m, cpu *c)
{
    c->ax = rd_loc16(m, c, LOC_16);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, 0x17);
    push16(m, c, c->es);
    push16(m, c, c->di);
}

/* Update DS_4A28, DS_4AD0, DS_4C20 for row LOC_1E before writing. */
static void update_row_start(machine *m, cpu *c)
{
    c->di = rd_loc16(m, c, LOC_1E);
    wr8(m, c->ds, (uint16_t)(c->di + DS_4A28), 1);
    c->ax = rd_loc16(m, c, LOC_0E);
    wr_loc16(m, c, LOC_16, add16(c, rd_loc16(m, c, LOC_16), c->ax));
    c->di = rd_loc16(m, c, LOC_1E);
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + DS_4C20));
    uint16_t cur16 = rd_loc16(m, c, LOC_16);
    cmp16(c, c->ax, cur16);
    if (c->ax > cur16) {
        c->ax = rd_loc16(m, c, LOC_20);
        c->di = rd_loc16(m, c, LOC_1E);
        c->di = shl16(c, c->di, 1);
        wr16(m, c->ds, (uint16_t)(c->di + DS_4AD0), c->ax);
        c->ax = rd_loc16(m, c, LOC_16);
        c->di = rd_loc16(m, c, LOC_1E);
        c->di = shl16(c, c->di, 1);
        wr16(m, c->ds, (uint16_t)(c->di + DS_4C20), c->ax);
    }
}

/* Update DS_4D70 for row LOC_1E after writing. */
static void update_row_end(machine *m, cpu *c)
{
    c->ax = rd_loc16(m, c, LOC_16);
    c->ax = dec16(c, c->ax);
    c->di = rd_loc16(m, c, LOC_1E);
    c->di = shl16(c, c->di, 1);
    uint16_t cur = rd16(m, c->ds, (uint16_t)(c->di + DS_4D70));
    cmp16(c, c->ax, cur);
    if (c->ax > cur) {
        c->ax = rd_loc16(m, c, LOC_16);
        c->ax = dec16(c, c->ax);
        c->di = rd_loc16(m, c, LOC_1E);
        c->di = shl16(c, c->di, 1);
        wr16(m, c->ds, (uint16_t)(c->di + DS_4D70), c->ax);
    }
    c->ax = rd_loc16(m, c, LOC_10);
    wr_loc16(m, c, LOC_16, add16(c, rd_loc16(m, c, LOC_16), c->ax));
    wr_loc16(m, c, LOC_1E, inc16(c, rd_loc16(m, c, LOC_1E)));
}

static bool body(machine *m, cpu *c)
{
    /* Copy 8 bytes from [bp+ARG_SRC] to [bp-LOC_BUF8]. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_SRC));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = frame_below(c, LOC_BUF8);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 8;
    push16(m, c, c->ax);
    if (!call_0AF8_0A3F(m, c, 0x264B))
        return false;

    /* Early exit if far pointer [bp+ARG_PTR] is NULL. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2)));
    if (c->ax == 0)
        return true;

    /* Clip negative / positive ARG_Y. */
    int16_t arg_y = (int16_t)rd16(m, c->ss, (uint16_t)(c->bp + ARG_Y));
    cmp16(c, (uint16_t)arg_y, 0);
    if (arg_y < 0) {
        c->ax = (uint16_t)arg_y;
        cwd(c);
        c->ax = xor16(c, c->ax, c->dx);
        c->ax = sub16(c, c->ax, c->dx);
        wr_loc16(m, c, LOC_0A, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        wr_loc16(m, c, LOC_0E, c->ax);
    } else {
        c->ax = xor16(c, c->ax, c->ax);
        wr_loc16(m, c, LOC_0A, c->ax);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_Y));
        wr_loc16(m, c, LOC_0E, c->ax);
    }

    /* Compute (ARG_H + ARG_Y) as 32-bit and compare against es:[di+2]. */
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_H));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_Y));
    cwd(c);
    c->ax = add16(c, c->ax, c->cx);
    c->dx = adc16(c, c->dx, c->bx);
    c->cx = c->ax;
    c->bx = c->dx;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 2));
    c->dx = xor16(c, c->dx, c->dx);
    bool take_clip_hi = false;
    cmp16(c, c->dx, c->bx);
    if ((int16_t)c->dx < (int16_t)c->bx) {
        take_clip_hi = true;
    } else if ((int16_t)c->dx == (int16_t)c->bx) {
        cmp16(c, c->ax, c->cx);
        if (c->ax < c->cx)
            take_clip_hi = true;
    }

    if (take_clip_hi) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 2));
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_H));
        c->dx = xor16(c, c->dx, c->dx);
        c->cx = c->ax;
        c->bx = c->dx;
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_Y));
        cwd(c);
        c->ax = add16(c, c->ax, c->cx);
        c->dx = adc16(c, c->dx, c->bx);
        c->cx = pop16(m, c);
        c->bx = pop16(m, c);
        c->ax = sub16(c, c->ax, c->cx);
        c->dx = sbb16(c, c->dx, c->bx);
        wr_loc16(m, c, LOC_0C, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        wr_loc16(m, c, LOC_10, c->ax);
    } else {
        c->ax = xor16(c, c->ax, c->ax);
        wr_loc16(m, c, LOC_0C, c->ax);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_H));
        c->dx = xor16(c, c->dx, c->dx);
        c->cx = c->ax;
        c->bx = c->dx;
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_Y));
        cwd(c);
        c->ax = add16(c, c->ax, c->cx);
        c->dx = adc16(c, c->dx, c->bx);
        c->cx = c->ax;
        c->bx = c->dx;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 2));
        c->dx = xor16(c, c->dx, c->dx);
        c->ax = sub16(c, c->ax, c->cx);
        c->dx = sbb16(c, c->dx, c->bx);
        wr_loc16(m, c, LOC_10, c->ax);
    }

    /* Clip negative / positive ARG_X. */
    int16_t arg_x = (int16_t)rd16(m, c->ss, (uint16_t)(c->bp + ARG_X));
    cmp16(c, (uint16_t)arg_x, 0);
    if (arg_x < 0) {
        c->ax = xor16(c, c->ax, c->ax);
        wr_loc16(m, c, LOC_16, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        wr_loc16(m, c, LOC_1E, c->ax);
        c->ax = (uint16_t)arg_x;
        cwd(c);
        c->ax = xor16(c, c->ax, c->dx);
        c->ax = sub16(c, c->ax, c->dx);
        cwd(c);
        c->cx = c->ax;
        c->bx = c->dx;
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_W));
        c->dx = xor16(c, c->dx, c->dx);
        c->ax = sub16(c, c->ax, c->cx);
        c->dx = sbb16(c, c->dx, c->bx);
        wr_loc16(m, c, LOC_14, c->ax);
    } else {
        c->ax = (uint16_t)arg_x;
        wr_loc16(m, c, LOC_1E, c->ax);
        c->ax = rd_loc16(m, c, LOC_1E);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        mul16(c, rd16(m, c->es, (uint16_t)(c->di + 2)));
        wr_loc16(m, c, LOC_16, c->ax);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_W));
        c->ax = dec16(c, c->ax);
        wr_loc16(m, c, LOC_14, c->ax);

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_W));
        c->dx = xor16(c, c->dx, c->dx);
        c->cx = c->ax;
        c->bx = c->dx;
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_X));
        cwd(c);
        c->ax = add16(c, c->ax, c->cx);
        c->dx = adc16(c, c->dx, c->bx);
        c->cx = c->ax;
        c->bx = c->dx;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->ax = rd16(m, c->es, c->di);
        c->dx = xor16(c, c->dx, c->dx);
        bool clip_w = false;
        cmp16(c, c->dx, c->bx);
        if ((int16_t)c->dx < (int16_t)c->bx) {
            clip_w = true;
        } else if ((int16_t)c->dx == (int16_t)c->bx) {
            cmp16(c, c->ax, c->cx);
            if (c->ax < c->cx)
                clip_w = true;
        }
        if (clip_w) {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_X));
            cwd(c);
            c->cx = c->ax;
            c->bx = c->dx;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
            c->ax = rd16(m, c->es, c->di);
            c->ax = dec16(c, c->ax);
            c->dx = xor16(c, c->dx, c->dx);
            c->ax = sub16(c, c->ax, c->cx);
            c->dx = sbb16(c, c->dx, c->bx);
            wr_loc16(m, c, LOC_14, c->ax);
        } else {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_W));
            c->ax = dec16(c, c->ax);
            wr_loc16(m, c, LOC_14, c->ax);
        }
    }

    /* Dispatch on DS_4A1E. */
    uint8_t mode = rd8(m, c->ds, DS_4A1E);
    set_al(c, mode);
    cmp8(c, mode, 0);
    if (mode == 0 || (cmp8(c, mode, 2), mode == 2)) {
        cmp8(c, rd8(m, c->ds, DS_4A1E), 0);
        if (rd8(m, c->ds, DS_4A1E) == 0) {
            c->ax = rd_loc16(m, c, LOC_0E);
            c->ax = shl16(c, c->ax, 1);
            wr_loc16(m, c, LOC_20, c->ax);
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_H));
            c->ax = sub16(c, c->ax, rd_loc16(m, c, LOC_0A));
            c->ax = sub16(c, c->ax, rd_loc16(m, c, LOC_0C));
            c->ax = shl16(c, c->ax, 1);
            wr_loc16(m, c, LOC_12, c->ax);
            shl_loc16(m, c, LOC_0E, 1);
            shl_loc16(m, c, LOC_10, 1);
            shl_loc16(m, c, LOC_16, 1);
        } else {
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_H));
            c->ax = sub16(c, c->ax, rd_loc16(m, c, LOC_0A));
            c->ax = sub16(c, c->ax, rd_loc16(m, c, LOC_0C));
            c->ax = shl16(c, c->ax, 1);
            c->ax = shl16(c, c->ax, 1);
            wr_loc16(m, c, LOC_12, c->ax);
            shl_loc16(m, c, LOC_0E, 2);
            shl_loc16(m, c, LOC_10, 2);
            shl_loc16(m, c, LOC_16, 2);
            c->ax = rd_loc16(m, c, LOC_0E);
            wr_loc16(m, c, LOC_20, c->ax);
        }

        c->ax = rd_loc16(m, c, LOC_14);
        wr_loc16(m, c, LOC_23, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        uint16_t limit = rd_loc16(m, c, LOC_23);
        cmp16(c, c->ax, limit);
        if (c->ax > limit)
            return true;

        wr_loc16(m, c, LOC_18, c->ax);
        for (;;) {
            update_row_start(m, c);
            cmp8(c, rd8(m, c->ds, DS_4A1E), 0);
            if (rd8(m, c->ds, DS_4A1E) == 0) {
                /* Call near 0x7B then 0AF8:16A8 with table byte at DS_0D02. */
                push_buf_ptr(m, c);
                push16(m, c, rd_loc16(m, c, LOC_12));
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_VAL)));
                push16(m, c, c->ax);
                c->di = frame_below(c, LOC_BUF8);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                if (!call_near_007B(m, c, 0x286E))
                    return false;
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_0D02)));
                push16(m, c, c->ax);
                if (!call_0AF8_16A8(m, c, 0x287C))
                    return false;
            } else {
                /* Call 0AF8:16A8 with table byte at DS_0D06. */
                push_buf_ptr(m, c);
                push16(m, c, rd_loc16(m, c, LOC_12));
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_VAL)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_0D06)));
                push16(m, c, c->ax);
                if (!call_0AF8_16A8(m, c, 0x28A0))
                    return false;
            }

            c->ax = rd_loc16(m, c, LOC_12);
            wr_loc16(m, c, LOC_16, add16(c, rd_loc16(m, c, LOC_16), c->ax));
            update_row_end(m, c);

            c->ax = rd_loc16(m, c, LOC_18);
            uint16_t end = rd_loc16(m, c, LOC_23);
            cmp16(c, c->ax, end);
            if (c->ax == end)
                break;
            wr_loc16(m, c, LOC_18, inc16(c, rd_loc16(m, c, LOC_18)));
        }
        return true;
    }

    cmp8(c, mode, 1);
    if (mode != 1)
        return true;

    c->ax = rd_loc16(m, c, LOC_0E);
    wr_loc16(m, c, LOC_20, c->ax);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_H));
    c->ax = sub16(c, c->ax, rd_loc16(m, c, LOC_0A));
    c->ax = sub16(c, c->ax, rd_loc16(m, c, LOC_0C));
    wr_loc16(m, c, LOC_12, c->ax);
    shl_loc16(m, c, LOC_0E, 2);
    shl_loc16(m, c, LOC_10, 2);
    shl_loc16(m, c, LOC_16, 2);

    /* Clear 4-byte buffer at [bp-LOC_1C]. */
    c->di = frame_below(c, LOC_1C);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 4;
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x2921))
        return false;

    /* Fill [bp-LOC_1C + i] with 0xFF when (DS_25F6[i] & ARG_VAL) != 0, for i = 0..3. */
    wr_loc8(m, c, LOC_21, 0);
    for (;;) {
        set_al(c, rd_loc8(m, c, LOC_21));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_25F6)));
        set_al(c, and8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp + ARG_VAL))));
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            set_al(c, rd_loc8(m, c, LOC_21));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_1C), 0xFF);
        }
        uint8_t idx = rd_loc8(m, c, LOC_21);
        cmp8(c, idx, 3);
        if (idx == 3)
            break;
        wr_loc8(m, c, LOC_21, inc8(c, rd_loc8(m, c, LOC_21)));
    }

    c->ax = rd_loc16(m, c, LOC_14);
    wr_loc16(m, c, LOC_23, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    uint16_t limit = rd_loc16(m, c, LOC_23);
    cmp16(c, c->ax, limit);
    if (c->ax > limit)
        return true;

    wr_loc16(m, c, LOC_18, c->ax);
    for (;;) {
        update_row_start(m, c);
        set_al(c, rd_loc8(m, c, LOC_12));
        wr_loc8(m, c, LOC_24, get_al(c));
        set_al(c, 1);
        int8_t cnt = (int8_t)rd_loc8(m, c, LOC_24);
        cmp8(c, 1, (uint8_t)cnt);
        if (1 <= cnt) {
            wr8(m, c->ds, DS_70C7, 1);
            for (;;) {
                /* Copy 4 bytes from [bp-LOC_1C] to ES:(DI + LOC_16 + 0x17). */
                c->di = frame_below(c, LOC_1C);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                push_buf_ptr(m, c);
                c->ax = 4;
                push16(m, c, c->ax);
                if (!call_0AF8_1685(m, c, 0x29CB))
                    return false;
                wr_loc16(m, c, LOC_16, add16(c, rd_loc16(m, c, LOC_16), 4));
                set_al(c, rd8(m, c->ds, DS_70C7));
                uint8_t lim8 = rd_loc8(m, c, LOC_24);
                cmp8(c, get_al(c), lim8);
                if (get_al(c) == lim8)
                    break;
                wr8(m, c->ds, DS_70C7, inc8(c, rd8(m, c->ds, DS_70C7)));
            }
        }
        update_row_end(m, c);

        c->ax = rd_loc16(m, c, LOC_18);
        uint16_t end = rd_loc16(m, c, LOC_23);
        cmp16(c, c->ax, end);
        if (c->ax == end)
            break;
        wr_loc16(m, c, LOC_18, inc16(c, rd_loc16(m, c, LOC_18)));
    }
    return true;
}

static void res_0464_2632(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x24);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x12);
}

DOS16_HANDLER(pr_draw_clipped_pattern_block_into_picture, 0x2632u, res_0464_2632)
