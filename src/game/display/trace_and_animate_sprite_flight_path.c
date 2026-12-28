/* RES_00BA_1A29, START.EXE segment 0BAh [1A29h,1FEBh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03DB, 0025)
DOS16_CALL_FAR(03DB, 002A)
DOS16_CALL_FAR(03DB, 002F)
DOS16_CALL_FAR(03E0, 0048)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(0464, 0D71)
DOS16_CALL_FAR(0464, 1B52)
DOS16_CALL_FAR(0A40, 029C)
DOS16_CALL_FAR(0AF8, 16A8)

/* Stack frame offsets. */
enum {
    ARG_DELAY   = 0x006,
    ARG_FRAMES  = 0x008,
    ARG_DST_Y   = 0x00A,
    ARG_DST_X   = 0x00C,
    ARG_SRC_Y   = 0x00E,
    ARG_SRC_X   = 0x010,
    LOC_DIRS    = 0x094,
    LOC_STEP_D  = 0x095,
    LOC_LINE    = 0x0AE,
    LOC_IDX     = 0x0B1,
    LOC_LEN     = 0x0B2,
    LOC_FRAME   = 0x0B3,
    LOC_DONE    = 0x0B5,
    LOC_STOP    = 0x0B6,
    LOC_CAM_X   = 0x0B7,
    LOC_CAM_Y   = 0x0B8,
    LOC_ORIG_X  = 0x0B9,
    LOC_ORIG_Y  = 0x0BA,
    LOC_ACC_X   = 0x0BB,
    LOC_ACC_Y   = 0x0BC,
    LOC_DX      = 0x0BD,
    LOC_DY      = 0x0BE,
    LOC_STEP_X  = 0x0BF,
    LOC_STEP_Y  = 0x0C0,
    LOC_PX      = 0x0C1,
    LOC_PY      = 0x0C2,
    FRAME_SIZE  = 0x0C2
};

/* Global addresses in DS. */
enum {
    DS_2736 = 0x2736,
    DS_273F = 0x273F,
    DS_4A20 = 0x4A20,
    DS_4A22 = 0x4A22,
    DS_4A24 = 0x4A24,
    DS_4A26 = 0x4A26,
    DS_6716 = 0x6716,
    DS_6E36 = 0x6E36,
    DS_6E38 = 0x6E38
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static uint16_t mul3_arg(machine *m, cpu *c, uint16_t arg_off)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off)));
    cbw(c);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    return c->ax;
}

static int16_t abs16(cpu *c, int8_t v)
{
    set_al(c, (uint8_t)v);
    cbw(c);
    cwd(c);
    c->ax = xor16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, c->dx);
    return (int16_t)c->ax;
}

static bool in_view(machine *m, cpu *c, uint16_t arg_x, uint16_t arg_y, uint16_t ret_ip)
{
    c->di = les(m, c, c->ds, DS_6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_x)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);

    c->di = les(m, c, c->ds, DS_6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_y)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);
    return call_03E0_0048(m, c, ret_ip);
}

static bool draw_sprite(machine *m, cpu *c, uint8_t frame, uint8_t mode,
                        uint16_t src_lo, uint16_t src_hi, uint16_t ret_ip)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PX))); cbw(c); push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PY))); cbw(c); push16(m, c, c->ax);
    push_byte_arg(m, c, frame);
    push_byte_arg(m, c, mode);
    push16(m, c, rd16(m, c->ds, src_hi));
    push16(m, c, rd16(m, c->ds, src_lo));
    push16(m, c, rd16(m, c->ds, DS_4A22));
    push16(m, c, rd16(m, c->ds, DS_4A20));
    return call_0464_0D71(m, c, ret_ip);
}

static bool trace_path(machine *m, cpu *c)
{
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_DIRS));
    c->ax = 0x94; push16(m, c, c->ax);
    push_byte_arg(m, c, 8);
    if (!call_0AF8_16A8(m, c, 0x1A50)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LINE));
    c->ax = 0x1A; push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x1A62)) return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FRAME), 0);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_LINE),     mul3_arg(m, c, ARG_SRC_X));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_LINE + 2), mul3_arg(m, c, ARG_SRC_Y));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_LINE + 4), mul3_arg(m, c, ARG_DST_X));
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_LINE + 6), mul3_arg(m, c, ARG_DST_Y));

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LINE));
    if (!call_03DB_002A(m, c, 0x1AAF)) return false;

    for (;;) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LINE));
        if (!call_03DB_002F(m, c, 0x1ABA)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        set_al(c, get_al(c) == 0 ? (uint8_t)inc16(c, (uint16_t)(c->ax & 0xFF00)) : 0);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), get_al(c));

        set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_D)));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_DIRS), get_dl(c));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX),
            inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));

        uint8_t stop = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STOP));
        cmp8(c, stop, 0);
        if (stop != 0)
            break;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LEN), get_al(c));
    return true;
}

static bool setup_camera(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_X))); cbw(c); c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DST_X))); cbw(c);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DX), (uint8_t)sub16(c, c->ax, c->dx));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_Y))); cbw(c); c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DST_Y))); cbw(c);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DY), (uint8_t)sub16(c, c->ax, c->dx));

    if (!in_view(m, c, ARG_SRC_X, ARG_SRC_Y, 0x1B3B)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    bool src_ok = (get_al(c) != 0);
    bool both_ok = false;
    if (src_ok) {
        if (!in_view(m, c, ARG_DST_X, ARG_DST_Y, 0x1B68)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        both_ok = (get_al(c) != 0);
    }

    if (both_ok) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        c->di = les(m, c, c->ds, DS_6716);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2))); cbw(c);
        c->ax = add16(c, c->ax, 3);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_X), get_al(c));
        c->di = les(m, c, c->ds, DS_6716);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3))); cbw(c);
        c->ax = add16(c, c->ax, 3);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_Y), get_al(c));
    } else if (abs16(c, (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_DX))) <= 6 &&
               abs16(c, (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_DY))) <= 6) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DX))); cbw(c); cwd(c);
        c->cx = 2; idiv16(c, c->cx); c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_X))); cbw(c);
        c->ax = add16(c, c->ax, c->dx);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_X), get_al(c));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DY))); cbw(c); cwd(c);
        c->cx = 2; idiv16(c, c->cx); c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_Y))); cbw(c);
        c->ax = add16(c, c->ax, c->dx);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_Y), get_al(c));
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 0);
        c->di = les(m, c, c->ds, DS_6716);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2))); cbw(c);
        c->ax = add16(c, c->ax, 3);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_X), get_al(c));
        c->di = les(m, c, c->ds, DS_6716);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3))); cbw(c);
        c->ax = add16(c, c->ax, 3);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_Y), get_al(c));
    }

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_X)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_Y)));
    push_byte_arg(m, c, 0xFF);
    push_byte_arg(m, c, 8);
    return call_03E0_0052(m, c, 0x1C20);
}

static bool adjust_cam_axis(machine *m, cpu *c, uint16_t d_off, uint16_t arg_off,
                            uint16_t es_off, uint16_t cam_off)
{
    uint8_t d = rd8(m, c->ss, (uint16_t)(c->bp - d_off));
    cmp8(c, d, 0);
    if (d == 0)
        return true;

    c->di = les(m, c, c->ds, DS_6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + es_off))); cbw(c);
    c->dx = add16(c, c->ax, 6);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off))); cbw(c);
    cmp16(c, c->ax, c->dx);
    if ((int16_t)c->ax >= (int16_t)c->dx) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off))); cbw(c);
        c->ax = add16(c, c->ax, 3);
        wr8(m, c->ss, (uint16_t)(c->bp - cam_off), get_al(c));
    } else {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off)));
        c->di = les(m, c, c->ds, DS_6716);
        uint8_t base = rd8(m, c->es, (uint16_t)(c->di + es_off));
        cmp8(c, get_al(c), base);
        if ((int8_t)get_al(c) <= (int8_t)base) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off))); cbw(c);
            c->ax = sub16(c, c->ax, 3);
            wr8(m, c->ss, (uint16_t)(c->bp - cam_off), get_al(c));
        }
    }
    return true;
}

static bool animate_segment(machine *m, cpu *c)
{
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_X))); cbw(c); c->cx = c->ax;
        c->di = les(m, c, c->ds, DS_6716);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2))); cbw(c); c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_X))); cbw(c);
        c->ax = sub16(c, c->ax, c->dx); c->si = c->ax; c->ax = shl16(c, c->ax, 1);
        c->ax = add16(c, c->ax, c->si); c->ax = add16(c, c->ax, c->cx);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_PX), get_al(c));

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_Y))); cbw(c); c->cx = c->ax;
        c->di = les(m, c, c->ds, DS_6716);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3))); cbw(c); c->dx = c->ax;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_Y))); cbw(c);
        c->ax = sub16(c, c->ax, c->dx); c->si = c->ax; c->ax = shl16(c, c->ax, 1);
        c->ax = add16(c, c->ax, c->si); c->ax = add16(c, c->ax, c->cx);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_PY), get_al(c));

        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_X), rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_X)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_Y), rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_Y)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), 0);

        for (;;) {
            bool draw = false;
            uint8_t delay = rd8(m, c->ss, (uint16_t)(c->bp + ARG_DELAY));
            cmp8(c, delay, 0);
            if (delay > 0) {
                draw = true;
            } else {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PX))); cbw(c); cwd(c);
                c->cx = 3; idiv16(c, c->cx);
                uint16_t rem = c->dx; c->dx = c->ax; c->ax = rem;
                c->ax = or16(c, c->ax, c->ax);
                if (c->ax == 0) {
                    draw = true;
                } else {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PY))); cbw(c); cwd(c);
                    c->cx = 3; idiv16(c, c->cx);
                    rem = c->dx; c->dx = c->ax; c->ax = rem;
                    c->ax = or16(c, c->ax, c->ax);
                    if (c->ax == 0) draw = true;
                }
            }

            if (draw) {
                if (!draw_sprite(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FRAME)), 5, DS_6E36, DS_6E38, 0x1CD9))
                    return false;
                if (!call_0464_1B52(m, c, 0x1CDE)) return false;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DELAY)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                push16(m, c, c->ax);
                if (!call_0A40_029C(m, c, 0x1CE9)) return false;
                if (!draw_sprite(m, c, 0, 0, DS_4A24, DS_4A26, 0x1D10))
                    return false;
                uint8_t fr = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FRAME)));
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_FRAME), fr);
                uint8_t fmax = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FRAMES));
                cmp8(c, fr, fmax);
                if (fr >= fmax)
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FRAME), 0);
            }

            uint8_t idx = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), idx);
            set_al(c, idx); set_ah(c, xor8(c, get_ah(c), get_ah(c))); c->di = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_DIRS)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c))); c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_X), rd8(m, c->ds, (uint16_t)(c->di + DS_2736)));

            set_al(c, idx); set_ah(c, xor8(c, get_ah(c), get_ah(c))); c->di = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_DIRS)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c))); c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_Y), rd8(m, c->ds, (uint16_t)(c->di + DS_273F)));

            wr8(m, c->ss, (uint16_t)(c->bp - LOC_PX),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PX)),
                     rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_X))));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_PY),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PY)),
                     rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_Y))));

            int8_t px = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_PX));
            int8_t py = (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_PY));
            if ((cmp8(c, (uint8_t)px, 0), px < 0) ||
                (cmp8(c, (uint8_t)px, 0x12), px > 0x12) ||
                (cmp8(c, (uint8_t)py, 0), py < 0) ||
                (cmp8(c, (uint8_t)py, 0x12), py > 0x12)) {
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_STOP), 1);
            }

            if ((cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STOP)), 0),
                 rd8(m, c->ss, (uint16_t)(c->bp - LOC_STOP)) == 0) &&
                (cmp8(c, idx, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEN))),
                 idx < rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEN)))) {
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_X),
                    add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_X)),
                         rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_X))));
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_Y),
                    add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_Y)),
                         rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_Y))));

                int16_t abs_ax = abs16(c, (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_X)));
                cmp16(c, (uint16_t)abs_ax, 3);
                if (abs_ax == 3) {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_X))); cbw(c); push16(m, c, c->ax);
                    if (!call_03DB_0025(m, c, 0x1DC2)) return false;
                    wr8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_X),
                        add8(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_X)), get_al(c)));
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_X))); cbw(c); push16(m, c, c->ax);
                    if (!call_03DB_0025(m, c, 0x1DD0)) return false;
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_X),
                        add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_X)), get_al(c)));
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_X), 0);
                }
                int16_t abs_ay = abs16(c, (int8_t)rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_Y)));
                cmp16(c, (uint16_t)abs_ay, 3);
                if (abs_ay == 3) {
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_Y))); cbw(c); push16(m, c, c->ax);
                    if (!call_03DB_0025(m, c, 0x1DF3)) return false;
                    wr8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_Y),
                        add8(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_Y)), get_al(c)));
                    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_Y))); cbw(c); push16(m, c, c->ax);
                    if (!call_03DB_0025(m, c, 0x1E01)) return false;
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_Y),
                        add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_Y)), get_al(c)));
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_Y), 0);
                }
            }

            idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEN));
            if ((cmp8(c, idx, len), idx >= len) ||
                (cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STOP)), 0),
                 rd8(m, c->ss, (uint16_t)(c->bp - LOC_STOP)) != 0))
                break;
        }

        if (cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)),
                 rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEN))),
            rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)) <
            rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEN))) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_X))); cbw(c); c->dx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_X))); cbw(c);
            c->ax = sub16(c, c->ax, c->dx);
            push16(m, c, c->ax);
            if (!call_03DB_0025(m, c, 0x1E3E)) return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DX), get_al(c));

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_Y))); cbw(c); c->dx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_Y))); cbw(c);
            c->ax = sub16(c, c->ax, c->dx);
            push16(m, c, c->ax);
            if (!call_03DB_0025(m, c, 0x1E55)) return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DY), get_al(c));

            adjust_cam_axis(m, c, LOC_DX, ARG_SRC_X, 2, LOC_CAM_X);
            adjust_cam_axis(m, c, LOC_DY, ARG_SRC_Y, 3, LOC_CAM_Y);

            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_X)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CAM_Y)));
            push_byte_arg(m, c, 0xFF);
            push_byte_arg(m, c, 8);
            if (!call_03E0_0052(m, c, 0x1EF2)) return false;
        } else {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
            if (!in_view(m, c, ARG_DST_X, ARG_DST_Y, 0x1F23)) return false;
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) == 0) {
                push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DST_X)));
                push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DST_Y)));
                push_byte_arg(m, c, 3);
                push_byte_arg(m, c, 8);
                if (!call_03E0_0052(m, c, 0x1F3A)) return false;
            }

            c->di = les(m, c, c->ds, DS_6716);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 2))); cbw(c); c->dx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DST_X))); cbw(c);
            c->ax = sub16(c, c->ax, c->dx); c->si = c->ax; c->ax = shl16(c, c->ax, 1);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_PX), (uint8_t)add16(c, c->ax, c->si));

            c->di = les(m, c, c->ds, DS_6716);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3))); cbw(c); c->dx = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DST_Y))); cbw(c);
            c->ax = sub16(c, c->ax, c->dx); c->si = c->ax; c->ax = shl16(c, c->ax, 1);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_PY), (uint8_t)add16(c, c->ax, c->si));

            if (!draw_sprite(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FRAME)), 5, DS_6E36, DS_6E38, 0x1F99))
                return false;
            uint8_t delay = rd8(m, c->ss, (uint16_t)(c->bp + ARG_DELAY));
            cmp8(c, delay, 0);
            if (delay > 0) {
                if (!call_0464_1B52(m, c, 0x1FA4)) return false;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DELAY)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                push16(m, c, c->ax);
                if (!call_0A40_029C(m, c, 0x1FAF)) return false;
                if (!draw_sprite(m, c, 0, 0, DS_4A24, DS_4A26, 0x1FD6))
                    return false;
            }
        }

        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }

    return call_0464_1B52(m, c, 0x1FE5);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_X), rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_X)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ORIG_Y), rd8(m, c->ss, (uint16_t)(c->bp + ARG_SRC_Y)));

    if (!trace_path(m, c))
        return false;
    uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LEN));
    cmp8(c, len, 2);
    if (len < 2)
        return true;

    if (!setup_camera(m, c))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_X), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_ACC_Y), 0);
    return animate_segment(m, c);
}

static void res_00ba_1a29(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0C);
}

DOS16_HANDLER(pr_trace_and_animate_sprite_flight_path, 0x1A29u, res_00ba_1a29)
