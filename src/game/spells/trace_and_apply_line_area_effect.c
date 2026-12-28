/* OVL_0086_295B, GAME.OVR unit 86h [295Bh,2BB7h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 19DE)
DOS16_CALL_FAR(03E0, 003E)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(03DB, 002A)
DOS16_CALL_FAR(03DB, 002F)
DOS16_CALL_FAR(00BA, 1A29)
DOS16_CALL_NEAR(28BC)

/* Stack frame offsets. */
enum {
    ARG_FLAG_06  = 0x006,
    ARG_B08      = 0x008,
    ARG_B0A      = 0x00A,
    ARG_LEN_0C   = 0x00C,
    LOC_STEP_2   = 0x002,
    LOC_CX       = 0x004,
    LOC_CY       = 0x006,
    LOC_SEG_A    = 0x01A,
    LOC_DIST_1C  = 0x01C,
    LOC_SEG_B    = 0x034,
    LOC_SRC_X    = 0x035,
    LOC_SRC_Y    = 0x036,
    LOC_PREV_Y   = 0x037,
    LOC_PREV_X   = 0x038,
    LOC_DIR      = 0x039,
    LOC_HIT      = 0x03A,
    LOC_OK       = 0x03B,
    LOC_FLAG_3C  = 0x03C,
    LOC_CELL_3D  = 0x03D,
    LOC_CELL_3E  = 0x03E,
    LOC_CELL_3F  = 0x03F,
    LOC_REM      = 0x040,
    FRAME_SIZE   = 0x040
};

/* Global addresses in DS. */
enum {
    DS_2744 = 0x2744,
    DS_5D92 = 0x5D92,
    DS_5D94 = 0x5D94,
    DS_6820 = 0x6820,
    DS_6DB9 = 0x6DB9,
    DS_6DBA = 0x6DBA
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static void setup_segment_a(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, DS_6DB9));
    cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_A), c->ax);
    set_al(c, rd8(m, c->ds, DS_6DBA));
    cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_A + 2), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_REM)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->bx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    cbw(c);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SRC_X)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, DS_6DB9));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    mul16(c, c->cx);
    mul16(c, c->bx);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, DS_6DB9));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_A + 4), c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_REM)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->bx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    cbw(c);
    c->cx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SRC_Y)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, DS_6DBA));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    mul16(c, c->cx);
    mul16(c, c->bx);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, DS_6DBA));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_A + 6), c->ax);
}

static bool advance_ray(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_A));
    uint16_t end_x = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_A + 4));
    cmp16(c, c->ax, end_x);
    if (c->ax == end_x) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_A + 2));
        uint16_t end_y = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_A + 6));
        cmp16(c, c->ax, end_y);
        if (c->ax == end_y)
            return true;
    }

    for (;;) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SEG_A));
        if (!call_03DB_002F(m, c, 0x2A76))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_OK), get_al(c));

        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CY)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CX)));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CELL_3E));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CELL_3F));
        if (!call_03E0_003E(m, c, 0x2A90))
            return false;

        uint8_t ok = rd8(m, c->ss, (uint16_t)(c->bp - LOC_OK));
        cmp8(c, ok, 0);
        if (ok == 0) return true;

        uint8_t c3e = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_3E));
        cmp8(c, c3e, 0);
        if (c3e > 0) {
            set_al(c, c3e);
            uint8_t c3d = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_3D));
            cmp8(c, get_al(c), c3d);
            if (get_al(c) != c3d) return true;
        }

        uint8_t c3f = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_3F));
        cmp8(c, c3f, 0);
        if (c3f == 0) return true;

        set_al(c, c3f);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = shl16(c, c->ax, 1);
        c->di = shl16(c, c->di, 1);
        uint8_t b = rd8(m, c->ds, (uint16_t)(c->di + DS_2744));
        cmp8(c, b, 1);
        if (b > 1) return true;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_2)));
        uint8_t rem = rd8(m, c->ss, (uint16_t)(c->bp - LOC_REM));
        cmp8(c, get_al(c), rem);
        if (get_al(c) >= rem) return true;
    }
}

static bool bounce_on_hit(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CY)));
    wr8(m, c->ds, DS_6DB9, get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CX)));
    wr8(m, c->ds, DS_6DBA, get_al(c));

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SEG_B));
    c->ax = 0x1A;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x2B2B))
        return false;

    set_al(c, rd8(m, c->ds, DS_6DB9)); cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_B), c->ax);
    set_al(c, rd8(m, c->ds, DS_6DBA)); cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_B + 2), c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SRC_X))); cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_B + 4), c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SRC_Y))); cbw(c);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SEG_B + 6), c->ax);

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SEG_B));
    if (!call_03DB_002A(m, c, 0x2B51))
        return false;
    do {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SEG_B));
        if (!call_03DB_002F(m, c, 0x2B5B))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
    } while (get_al(c) != 0);

    uint8_t f3c = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_3C));
    cmp8(c, f3c, 0);
    if (f3c != 0) {
        uint8_t d1c = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIST_1C));
        cmp8(c, d1c, 8);
        if (d1c <= 8)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_2),
                add8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_2)), 8));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_DIR)));
    cbw(c);
    c->dx = c->ax;
    c->ax = xor16(c, c->ax, c->ax);
    c->ax = sub16(c, c->ax, c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_3C), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_3D), 0);
    return true;
}

static bool body(machine *m, cpu *c)
{
    push_byte_arg(m, c, 0x13);
    if (!call_00BA_19DE(m, c, 0x2969))
        return false;

    push_byte_arg(m, c, rd8(m, c->ds, DS_6DB9));
    push_byte_arg(m, c, rd8(m, c->ds, DS_6DBA));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CELL_3D));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CELL_3F));
    if (!call_03E0_003E(m, c, 0x2980))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DIR), 1);
    push16(m, c, rd16(m, c->ds, DS_5D94));
    push16(m, c, rd16(m, c->ds, DS_5D92));
    if (!call_03E0_005C(m, c, 0x2991))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SRC_X), get_al(c));

    push16(m, c, rd16(m, c->ds, DS_5D94));
    push16(m, c, rd16(m, c->ds, DS_5D92));
    if (!call_03E0_0061(m, c, 0x29A1))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SRC_Y), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_06)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_3C), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SRC_X)));
    uint8_t tx = rd8(m, c->ds, DS_6DB9);
    cmp8(c, get_al(c), tx);
    if (get_al(c) == tx) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SRC_Y)));
        uint8_t ty = rd8(m, c->ds, DS_6DBA);
        cmp8(c, get_al(c), ty);
        if (get_al(c) == ty)
            return true;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_LEN_0C)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shl16(c, c->ax, 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_REM), get_al(c));
    wr8(m, c->ds, DS_6820, 1);

    for (;;) {
        uint8_t rem = rd8(m, c->ss, (uint16_t)(c->bp - LOC_REM));
        cmp8(c, rem, 0);
        if (rem == 0)
            break;

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SEG_A));
        c->ax = 0x1A;
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0);
        if (!call_0AF8_16A8(m, c, 0x29E8))
            return false;

        setup_segment_a(m, c);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SEG_A));
        if (!call_03DB_002A(m, c, 0x2A50))
            return false;

        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CY)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_Y), get_al(c));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CX)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_X), get_al(c));

            if (!advance_ray(m, c))
                return false;

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_3E)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_3D), get_al(c));
            uint8_t c3f = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CELL_3F));
            cmp8(c, c3f, 0);
            if (c3f == 0)
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_REM), 0);

            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_Y)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_X)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CY)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CX)));
            push_byte_arg(m, c, 4);
            push_byte_arg(m, c, 0x32);
            if (!call_00BA_1A29(m, c, 0x2AEF))
                return false;

            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CY)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CX)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_B0A)));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_B08)));
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HIT));
            if (!call_near_28BC(m, c, 0x2B08))
                return false;

            uint8_t hit = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HIT));
            cmp8(c, hit, 0);
            if (hit != 0) {
                if (!bounce_on_hit(m, c))
                    return false;
            }

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STEP_2)));
            rem = rd8(m, c->ss, (uint16_t)(c->bp - LOC_REM));
            cmp8(c, get_al(c), rem);
            if (get_al(c) < rem)
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_REM), sub8(c, rem, get_al(c)));
            else
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_REM), 0);

            hit = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HIT));
            cmp8(c, hit, 0);
            if (hit != 0)
                break;
            rem = rd8(m, c->ss, (uint16_t)(c->bp - LOC_REM));
            cmp8(c, rem, 0);
            if (rem == 0)
                break;
        }
    }

    wr8(m, c->ds, DS_6820, 0);
    return true;
}

static void ovl_0086_295b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_trace_and_apply_line_area_effect, 0x295Bu, ovl_0086_295b)
