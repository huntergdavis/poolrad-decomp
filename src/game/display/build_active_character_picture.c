/* OVL_006F_0482, GAME.OVR unit 6Fh [0482h,0674h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0802, 094A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03E9, 0034)
DOS16_CALL_NEAR(032F)
DOS16_CALL_FAR(0464, 1E5C)
DOS16_CALL_FAR(03E9, 002F)
DOS16_CALL_FAR(0802, 095D)
DOS16_CALL_FAR(0899, 0104)

/* Frame offsets relative to BP. */
static const uint16_t ARG_FLAG    = 0x0006;
static const uint16_t LOCAL_PTR   = (uint16_t)(-0x0029);
static const uint16_t LOCAL_IDX   = (uint16_t)(-0x0024);
static const uint16_t LOCAL_DST   = (uint16_t)(-0x0023);
static const uint16_t LOCAL_SRC   = (uint16_t)(-0x0013);
static const uint16_t LOCAL_STR1  = (uint16_t)(-0x0229);
static const uint16_t LOCAL_STR2  = (uint16_t)(-0x0129);

static bool load_and_draw_name(machine *m, cpu *c, uint16_t name_off,
                               uint16_t ret_b0b, uint16_t ret_c3b, uint16_t ret_b98)
{
    c->di = (uint16_t)(c->bp + LOCAL_STR1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = name_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_b0b))
        return false;

    c->di = (uint16_t)(c->bp + LOCAL_STR2);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x00C0)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x08C5)));
    push16(m, c, c->ax);
    if (!call_0AF8_0C3B(m, c, ret_c3b))
        return false;

    return call_0AF8_0B98(m, c, ret_b98);
}

static bool call_near_with_table(machine *m, cpu *c,
                                 uint16_t hi_addr, uint16_t lo_addr,
                                 uint16_t tbl_hi, uint16_t tbl_lo,
                                 uint16_t ret_ip)
{
    push16(m, c, rd16(m, c->ds, hi_addr));
    push16(m, c, rd16(m, c->ds, lo_addr));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x00BF)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + tbl_hi)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + tbl_lo)));
    return call_near_032F(m, c, ret_ip);
}

static bool call_remap(machine *m, cpu *c, uint16_t tbl_hi, uint16_t tbl_lo, uint16_t ret_ip)
{
    c->di = (uint16_t)(c->bp + LOCAL_SRC);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp + LOCAL_DST);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x00BF)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + tbl_hi)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + tbl_lo)));
    return call_0464_1E5C(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    set_al(c, 3);
    push16(m, c, c->ax);
    if (!call_0802_094A(m, c, 0x0491))
        return false;

    c->di = les(m, c, c->ds, 0x5D92);
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2), c->es);

    if (!load_and_draw_name(m, c, 0x0476, 0x04AB, 0x04C7, 0x04CC))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x00BD)));
    push16(m, c, c->ax);
    set_al(c, 0x0B);
    push16(m, c, c->ax);
    if (!call_03E9_0034(m, c, 0x04DD))
        return false;

    if (!load_and_draw_name(m, c, 0x047C, 0x04ED, 0x0509, 0x050E))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x00BE)));
    push16(m, c, c->ax);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x00BF)));
    push16(m, c, c->ax);
    if (!call_03E9_0034(m, c, 0x0525))
        return false;

    if (!call_near_with_table(m, c, 0x5EB4, 0x5EB2, 0x5E5C, 0x5E5A, 0x0549))
        return false;
    if (!call_near_with_table(m, c, 0x5EB8, 0x5EB6, 0x5E60, 0x5E5E, 0x056D))
        return false;

    uint8_t arg_flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, arg_flag, 0);
    if (arg_flag != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX), 0);
        for (;;) {
            uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX));
            set_dl(c, idx);
            set_al(c, idx);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di + LOCAL_SRC), get_dl(c));

            idx = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX));
            set_dl(c, idx);
            set_al(c, idx);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di + LOCAL_DST), get_dl(c));

            uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX));
            cmp8(c, cur, 0x0F);
            if (cur == 0x0F)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX), inc8(c, cur));
        }

        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX), 1);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
            c->di = add16(c, c->di, c->ax);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x00C0)));
            set_al(c, and8(c, get_al(c), 0x0F));
            set_dl(c, get_al(c));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3CF5)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di + LOCAL_DST), get_dl(c));

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
            c->di = add16(c, c->di, c->ax);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x00C0)));
            set_al(c, and8(c, get_al(c), 0xF0));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->cx = 4;
            c->ax = shr16(c, c->ax, get_cl(c));
            set_dl(c, get_al(c));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x3CF5)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 8);
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di + LOCAL_DST), get_dl(c));

            uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX));
            cmp8(c, cur, 6);
            if (cur == 6)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_IDX), inc8(c, cur));
        }

        if (!call_remap(m, c, 0x5E5C, 0x5E5A, 0x062F))
            return false;
        if (!call_remap(m, c, 0x5E60, 0x5E5E, 0x065C))
            return false;
    }

    set_al(c, 0x0B);
    push16(m, c, c->ax);
    if (!call_03E9_002F(m, c, 0x0664))
        return false;
    if (!call_0802_095D(m, c, 0x0669))
        return false;
    return call_0899_0104(m, c, 0x066E);
}

static void ovl_006f_0482(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x022A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_build_active_character_picture, 0x0482u, ovl_006f_0482)
