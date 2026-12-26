/* OVL_005E_0712, GAME.OVR unit 5Eh [0712h,08B2h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_FAR(03E0, 0048)
DOS16_CALL_FAR(03E0, 0052)
DOS16_CALL_FAR(03E0, 0043)
DOS16_CALL_FAR(03E0, 0039)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_NEAR(0627)
DOS16_CALL_FAR(00BA, 0B73)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_DIR = 0x06,
    ARG_PTR = 0x08
};

/* Data-segment addresses and frame size. */
enum {
    DS_WORD_2628 = 0x2628,
    DS_TBL_2736  = 0x2736,
    DS_TBL_273F  = 0x273F,
    DS_TBL_5F27  = 0x5F27,
    DS_TBL_5F28  = 0x5F28,
    DS_PTR_6716  = 0x6716,
    FRAME_SZ     = 6
};

/* Push a far pointer stored at ss:(bp + off) (segment word first, then offset word). */
static void push_frame_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off)));
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Compute table offset DI = [bp - 2] * 4 for DS:5F27/5F28. */
static uint16_t idx_times_4(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return c->di;
}

/* Add sign-extended byte ds:tbl_off[ARG_DIR] to sign-extended byte [bp - old_disp]. */
static uint8_t stepped_coord(machine *m, cpu *c, uint16_t old_disp, uint16_t tbl_off)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + tbl_off)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - old_disp)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    return get_al(c);
}

/* Push (sign-extended [bp - coord_disp] - sign-extended [6716]+field_off). */
static void push_rel_coord(machine *m, cpu *c, uint16_t coord_disp, uint16_t field_off)
{
    c->di = les(m, c, c->ds, DS_PTR_6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + field_off)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - coord_disp)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    push16(m, c, c->ax);
}

/* Move the entry in DS:5F27/5F28 and call 03E0:0048, 0052, 0043, 0039, 0052. */
static bool move_and_redraw(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    uint8_t b10f = rd8(m, c->es, (uint16_t)(c->di + 0x10F));
    cmp8(c, b10f, 0);
    if (b10f != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 3);
        push_rel_coord(m, c, 3, 2);
        push_rel_coord(m, c, 4, 3);
        if (!call_03E0_0048(m, c, 0x07F5))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
            push_al(m, c, 2);
            push_al(m, c, 8);
            if (!call_03E0_0052(m, c, 0x080C))
                return false;
        }
    }

    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    if (!call_03E0_0043(m, c, 0x081B))
        return false;

    set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    uint16_t off = idx_times_4(m, c);
    wr8(m, c->ds, (uint16_t)(off + DS_TBL_5F27), get_dl(c));

    set_dl(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
    off = idx_times_4(m, c);
    wr8(m, c->ds, (uint16_t)(off + DS_TBL_5F28), get_dl(c));

    if (!call_03E0_0039(m, c, 0x0844))
        return false;

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push_al(m, c, 8);
    return call_03E0_0052(m, c, 0x0858);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DIR)));
    uint8_t dir = get_al(c);
    set_al(c, shr8(c, dir, 1));
    wr8(m, c->ss, (uint16_t)(c->bp - 1), (dir & 1) != 0 ? 3 : 2);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint8_t avail = rd8(m, c->es, (uint16_t)(c->di + 6));
    cmp8(c, get_al(c), avail);
    if (get_al(c) > avail) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 6), 0);
        return true;
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    uint16_t off6 = (uint16_t)(c->di + 6);
    wr8(m, c->es, off6, sub8(c, rd8(m, c->es, off6), get_al(c)));

    push_frame_ptr(m, c, ARG_PTR);
    if (!call_03E0_006B(m, c, 0x0764))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));

    uint16_t off = idx_times_4(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(off + DS_TBL_5F27)));
    wr8(m, c->ss, (uint16_t)(c->bp - 5), get_al(c));
    off = idx_times_4(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(off + DS_TBL_5F28)));
    wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));

    wr8(m, c->ss, (uint16_t)(c->bp - 3), stepped_coord(m, c, 5, DS_TBL_2736));
    wr8(m, c->ss, (uint16_t)(c->bp - 4), stepped_coord(m, c, 6, DS_TBL_273F));

    if (!move_and_redraw(m, c))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 0x0F), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 0x12), 0);

    push16(m, c, rd16(m, c->ds, DS_WORD_2628));
    if (!call_08AE_00DC(m, c, 0x087B))
        return false;
    push_frame_ptr(m, c, ARG_PTR);
    if (!call_near_0627(m, c, 0x0885))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, b10d, 0);
    if (b10d != 0) {
        push_frame_ptr(m, c, ARG_PTR);
        if (!call_00BA_0B73(m, c, 0x089B))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0)
            return true;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 6), 0);
    return true;
}

static void ovl_005e_0712(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_005e_0712, 0x0712u, ovl_005e_0712)
