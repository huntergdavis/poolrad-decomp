/* RES_00BA_1892, START.EXE segment BAh [1892h,19DEh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0464, 248E)
DOS16_CALL_FAR(0464, 15C7)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0464, 2595)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_FLAG = 0x06,
    ARG_SLOT = 0x08,
    ARG_COL  = 0x0A,
    ARG_ROW  = 0x0C
};

/* Data segment globals and sprite record field offsets. */
enum {
    DS_DISPLAY_MODE = 0x4A1E,
    DS_SPRITE_TBL   = 0x5E5A,
    DS_CUR_SPRITE   = 0x6E36,
    SPR_PLANE_SIZE  = 0x11,
    SPR_MASK_PTR    = 0x13,
    SPR_DATA_OFF    = 0x17,
    FRAME_SZ        = 8
};

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Compute table offset DI = (row << 3) + (col << 2). */
static void compute_table_index(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->dx = c->ax;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, c->dx);
}

/* Push destination pointer in current sprite's data or mask plane, followed by plane size. */
static void push_cur_plane(machine *m, cpu *c, uint16_t size_disp, bool is_mask)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    mul16(c, rd16(m, c->ss, (uint16_t)(c->bp - size_disp)));
    c->di = les(m, c, c->ds, DS_CUR_SPRITE);
    if (is_mask) {
        c->di = les(m, c, c->es, (uint16_t)(c->di + SPR_MASK_PTR));
        c->di = add16(c, c->di, c->ax);
    } else {
        c->di = add16(c, c->di, c->ax);
        c->di = add16(c, c->di, SPR_DATA_OFF);
    }
    push16(m, c, c->es);
    push16(m, c, c->di);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - size_disp)));
}

/* Branch when flag != 0: allocate a temporary sprite, transform into it, copy planes, and free. */
static bool copy_transformed(machine *m, cpu *c)
{
    c->ax = 0x0018;
    push16(m, c, c->ax);
    c->ax = 0x0003;
    push16(m, c, c->ax);
    push_al(m, c, 1);
    push_al(m, c, 1);
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0464_248E(m, c, 0x18DB))
        return false;

    compute_table_index(m, c);
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_SPRITE_TBL + 2)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + DS_SPRITE_TBL)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    if (!call_0464_15C7(m, c, 0x1906))
        return false;

    /* Copy main data plane. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    c->di = add16(c, c->di, SPR_DATA_OFF);
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_cur_plane(m, c, 8, false);
    if (!call_0AF8_1685(m, c, 0x192B))
        return false;

    /* Copy mask plane. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    c->di = les(m, c, c->es, (uint16_t)(c->di + SPR_MASK_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_cur_plane(m, c, 6, true);
    if (!call_0AF8_1685(m, c, 0x1950))
        return false;

    /* Free temporary sprite. */
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_0464_2595(m, c, 0x195A);
}

/* Branch when flag == 0: copy data and mask planes directly from the sprite table. */
static bool copy_direct(machine *m, cpu *c)
{
    compute_table_index(m, c);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + DS_SPRITE_TBL));
    c->di = add16(c, c->di, SPR_DATA_OFF);
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_cur_plane(m, c, 8, false);
    if (!call_0AF8_1685(m, c, 0x199A))
        return false;

    compute_table_index(m, c);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + DS_SPRITE_TBL));
    c->di = les(m, c, c->es, (uint16_t)(c->di + SPR_MASK_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_cur_plane(m, c, 6, true);
    return call_0AF8_1685(m, c, 0x19D8);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);

    c->di = les(m, c, c->ds, DS_CUR_SPRITE);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + SPR_PLANE_SIZE));
    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 8));
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);

    uint8_t display_mode = rd8(m, c->ds, DS_DISPLAY_MODE);
    cmp8(c, display_mode, 1);
    if (display_mode == 1) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 6));
        c->ax = shr16(c, c->ax, 1);
        c->ax = shr16(c, c->ax, 1);
        wr16(m, c->ss, (uint16_t)(c->bp - 6), c->ax);
    }

    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    if (flag != 0)
        return copy_transformed(m, c);
    return copy_direct(m, c);
}

static void res_00ba_1892(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_res_00ba_1892, 0x1892u, res_00ba_1892)
