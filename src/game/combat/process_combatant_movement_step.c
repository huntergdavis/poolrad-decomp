/* OVL_0031_07F2, GAME.OVR unit 31h [07F2h,0B3Ch).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_NEAR(0FC1)
DOS16_CALL_FAR(0068, 007A)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0675)
DOS16_CALL_FAR(0068, 0039)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(0068, 0089)
DOS16_CALL_NEAR(0F4F)
DOS16_CALL_FAR(03E0, 0057)
DOS16_CALL_FAR(0068, 0034)
DOS16_CALL_FAR(0068, 002F)
DOS16_CALL_FAR(00B0, 0034)

/* Stack frame offsets. */
enum {
    ARG_REC        = 0x006,
    LOC_BASE_DIR   = 0x001,
    LOC_STEP_DIR   = 0x002,
    LOC_TRY_IDX    = 0x003,
    LOC_FLAG_04    = 0x004,
    LOC_DONE       = 0x005,
    LOC_NUM_BUF    = 0x105,
    LOC_MSG_BUF    = 0x205,
    FRAME_SIZE     = 0x206
};

/* Global addresses in DS. */
enum {
    DS_02AE = 0x02AE,
    DS_443C = 0x443C,
    DS_443D = 0x443D,
};

static void push_fp(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool draw_moves_text(machine *m, cpu *c)
{
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0x18);
    push_byte_arg(m, c, 0x0A);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_BUF));
    push_ptr(m, c, c->cs, 0x07D6);
    if (!call_0AF8_0B0B(m, c, 0x0812)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_NUM_BUF));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 6)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    push16(m, c, c->ax);
    if (!call_00BA_1037(m, c, 0x082E)) return false;
    if (!call_0AF8_0B98(m, c, 0x0833)) return false;
    push_ptr(m, c, c->cs, 0x07F0);
    if (!call_0AF8_0B98(m, c, 0x083D)) return false;
    return call_0709_0626(m, c, 0x0842);
}

static bool choose_base_dir(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t f14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
    cmp8(c, f14, 0);
    if (f14 == 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0C)));
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0A)));
        if (!call_0068_007A(m, c, 0x08C2)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_BASE_DIR), get_al(c));
        return true;
    }

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 2);
    if (!call_00B0_0048(m, c, 0x08D2)) return false;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 0x15), get_al(c));

    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    c->ax = inc16(c, c->ax);
    cwd(c);
    c->cx = 4;
    idiv16(c, c->cx);
    uint16_t rem = c->dx; c->dx = c->ax; c->ax = rem;
    c->ax = shr16(c, c->ax, 1);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_BASE_DIR), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    uint8_t b10e = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
    cmp8(c, b10e, 0);
    if (b10e == 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_BASE_DIR)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 4);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_BASE_DIR), get_al(c));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_BASE_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    cwd(c);
    c->cx = 8;
    idiv16(c, c->cx);
    rem = c->dx; c->dx = c->ax; c->ax = rem;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_BASE_DIR), get_al(c));
    return true;
}

static bool pick_step_direction(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_04), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_TRY_IDX), 1);

    for (;;) {
        uint8_t ti = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TRY_IDX));
        cmp8(c, ti, 6);
        if (ti >= 6) break;
        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0) break;

        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        push_byte_arg(m, c, ti);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_BASE_DIR)));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FLAG_04));
        if (!call_near_0675(m, c, 0x094E)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t f14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
        cmp8(c, f14, 0);
        if (f14 != 0 && (cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_04)), 0),
                         rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_04)) != 0)) {
            push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
            if (!call_0068_0039(m, c, 0x0972)) return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), get_al(c));
        } else {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_TRY_IDX),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TRY_IDX))));
        }
    }

    uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
    cmp8(c, done, 0);
    if (done != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 6), 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 0x14), 0);
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2637(m, c, 0x09A7)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), get_al(c));
        return true;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_TRY_IDX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x15)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_02AE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_BASE_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, c->dx);
    cwd(c);
    c->cx = 8;
    idiv16(c, c->cx);
    uint16_t rem = c->dx; c->dx = c->ax; c->ax = rem;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_DIR), get_al(c));

    uint8_t ti = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TRY_IDX));
    bool stuck = (cmp8(c, ti, 6), ti == 6);
    if (!stuck) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_DIR)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 4);
        cwd(c);
        c->cx = 8;
        idiv16(c, c->cx);
        rem = c->dx; c->dx = c->ax; c->ax = rem;
        c->dx = c->ax;
        set_al(c, rd8(m, c->ds, DS_443C));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        cmp16(c, c->ax, c->dx);
        stuck = (c->ax == c->dx);
    }

    if (stuck) {
        wr8(m, c->ds, DS_443D, inc8(c, rd8(m, c->ds, DS_443D)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x15)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        cwd(c);
        c->cx = 6;
        idiv16(c, c->cx);
        rem = c->dx; c->dx = c->ax; c->ax = rem;
        c->ax = inc16(c, c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 0x15), get_al(c));

        uint8_t sc = rd8(m, c->ds, DS_443D);
        cmp8(c, sc, 1);
        if (sc > 1) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->ax);
            sc = rd8(m, c->ds, DS_443D);
            cmp8(c, sc, 2);
            if (sc > 2) {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
                c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
                wr8(m, c->es, (uint16_t)(c->di + 6), 0);
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
            } else {
                push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
                push_byte_arg(m, c, 0xFF);
                push_byte_arg(m, c, 1);
                push_byte_arg(m, c, 0);
                if (!call_0068_0089(m, c, 0x0A77)) return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) == 0) {
                    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
                    if (!call_near_0F4F(m, c, 0x0A85)) return false;
                    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), get_al(c));
                }
            }
        }
    }

    ti = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TRY_IDX));
    cmp8(c, ti, 6);
    if (ti < 6) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_DIR)));
        wr8(m, c->ds, DS_443C, get_al(c));
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    if (!draw_moves_text(m, c))
        return false;

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    if (!call_near_0FC1(m, c, 0x084C))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 6)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    c->ax = or16(c, c->ax, c->ax);
    bool stop = ((int16_t)c->ax <= 0);
    if (!stop) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        int8_t b3 = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 3));
        cmp8(c, (uint8_t)b3, 0);
        stop = (b3 <= 0);
    }
    if (!stop) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t f14 = rd8(m, c->es, (uint16_t)(c->di + 0x14));
        cmp8(c, f14, 0);
        if (f14 == 0) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
            uint8_t b2f = rd8(m, c->es, (uint16_t)(c->di + 0x2F));
            cmp8(c, b2f, 5);
            stop = (b2f == 5);
        }
    }
    if (stop) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_near_0F4F(m, c, 0x0B33)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), get_al(c));
        return true;
    }

    if (!choose_base_dir(m, c))
        return false;
    if (!pick_step_direction(m, c))
        return false;

    uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
    cmp8(c, done, 0);
    if (done != 0)
        return true;

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_DIR)));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    if (!call_03E0_0057(m, c, 0x0AB8)) return false;

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 9)));
    if (!call_0068_0034(m, c, 0x0AD0)) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    uint8_t alive = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, alive, 0);
    if (alive == 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2637(m, c, 0x0AE6)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), get_al(c));
        return true;
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 9)));
    if (!call_0068_002F(m, c, 0x0B03)) return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC));
    alive = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, alive, 0);
    if (alive == 0) {
        push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
        if (!call_00BA_2637(m, c, 0x0B19)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), get_al(c));
    }

    push_fp(m, c, (uint16_t)(c->bp + ARG_REC));
    return call_00B0_0034(m, c, 0x0B27);
}

static void ovl_0031_07f2(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_process_combatant_movement_step, 0x07F2u, ovl_0031_07f2)
