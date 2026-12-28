/* OVL_03C6_052B, GAME.OVR unit 3C6h [052Bh,06E9h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(04BE)
DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(06E9)
DOS16_CALL_FAR(03E9, 002A)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_SLOT = 0x06,
    ARG_Y    = 0x08,
    ARG_X    = 0x0A
};

/* Data-segment addresses and constants. */
enum {
    DS_TBL_5F2A = 0x5F2A,
    DS_TBL_604A = 0x604A,
    DS_TBL_6092 = 0x6092,
    DS_PTR_6716 = 0x6716,
    FRAME_SZ    = 8,
    ROW_STRIDE  = 0x32
};

/* Set AL to value and push AX (keeping whatever AH holds). */
/* Compute sign-extended [6716]+field_off + sign-extended ss:(bp + arg_off) in AX. */
static uint8_t add_origin_byte(machine *m, cpu *c, uint16_t field_off, uint16_t arg_off)
{
    c->di = les(m, c, c->ds, DS_PTR_6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + field_off)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    return get_al(c);
}

/* Compute sign-extended ss:(bp - disp) + sign-extended ss:(bp + arg_off) in AX. */
static uint16_t add_local_and_arg(machine *m, cpu *c, uint16_t disp, uint16_t arg_off)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - disp)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    return c->ax;
}

/* Compute AX * 3 using SI as in the original and push AX. */
static void push_times_3(machine *m, cpu *c, uint16_t val)
{
    c->ax = val;
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    push16(m, c, c->ax);
}

/* Look up tile byte at [6716] + my*0x32 + mx + 7, index DS:2747[*4], and call 03E9:002A. */
static bool draw_cell(machine *m, cpu *c, uint16_t gx, uint16_t gy,
                      uint16_t mx, uint16_t my, uint16_t ret_ip)
{
    push_times_3(m, c, gx);
    push_times_3(m, c, gy);

    c->cx = mx;
    c->ax = my;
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
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + PR_COMBAT_TILE_CODE)));
    push_byte_arg(m, c, 0);
    return call_03E9_002A(m, c, ret_ip);
}

/* Branch when ARG_SLOT > 0: load slot coords from DS:604A/6092 and draw sub-cells 0..3. */
static bool draw_slot_cells(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_604A)));
    wr8(m, c->ss, (uint16_t)(c->bp + ARG_X), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_6092)));
    wr8(m, c->ss, (uint16_t)(c->bp + ARG_Y), get_al(c));

    wr8(m, c->ss, (uint16_t)(c->bp - 1), add_origin_byte(m, c, 2, ARG_X));
    wr8(m, c->ss, (uint16_t)(c->bp - 2), add_origin_byte(m, c, 3, ARG_Y));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_5F2A)));
    wr8(m, c->ss, (uint16_t)(c->bp - 7), get_al(c));

    for (uint8_t i = 0; ; i = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 5), i);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 7)));
        push_byte_arg(m, c, i);
        c->di = (uint16_t)(c->bp - 3);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - 4);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_near_0000(m, c, 0x05F3))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push16(m, c, add_local_and_arg(m, c, 3, ARG_X));
            push16(m, c, add_local_and_arg(m, c, 4, ARG_Y));
            if (!call_near_06E9(m, c, 0x0618))
                return false;

            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0) {
                uint16_t gx = add_local_and_arg(m, c, 3, ARG_X);
                uint16_t gy = add_local_and_arg(m, c, 4, ARG_Y);
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
                cbw(c);
                c->dx = c->ax;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
                cbw(c);
                uint16_t mx = add16(c, c->ax, c->dx);
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 4)));
                cbw(c);
                c->dx = c->ax;
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
                cbw(c);
                uint16_t my = add16(c, c->ax, c->dx);
                if (!draw_cell(m, c, gx, gy, mx, my, 0x0682))
                    return false;
            }
        }

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - 5));
        cmp8(c, cur, 3);
        if (cur == 3)
            break;
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);

    uint8_t slot = rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT));
    cmp8(c, slot, 0);
    if (slot == 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), add_origin_byte(m, c, 2, ARG_X));
        wr8(m, c->ss, (uint16_t)(c->bp - 2), add_origin_byte(m, c, 3, ARG_Y));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
        c->di = (uint16_t)(c->bp + ARG_SLOT);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - 6);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_near_04BE(m, c, 0x0575))
            return false;
    }

    slot = rd8(m, c->ss, (uint16_t)(c->bp + ARG_SLOT));
    cmp8(c, slot, 0);
    if (slot > 0)
        return draw_slot_cells(m, c);

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    if (!call_near_06E9(m, c, 0x0699))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    cbw(c);
    uint16_t gx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    cbw(c);
    uint16_t gy = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    cbw(c);
    uint16_t mx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    cbw(c);
    uint16_t my = c->ax;
    return draw_cell(m, c, gx, gy, mx, my, 0x06E3);
}

static void ovl_03c6_052b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_redraw_combat_slot_cells_or_single_square, 0x052Bu, ovl_03c6_052b)
