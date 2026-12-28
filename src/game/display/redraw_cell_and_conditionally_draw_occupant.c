/* OVL_03C6_02D5, GAME.OVR unit 3C6h [02D5h,03A0h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(052B)
DOS16_CALL_NEAR(04BE)
DOS16_CALL_NEAR(071A)
DOS16_CALL_FAR(03E9, 0039)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_Y = 0x06,
    ARG_X = 0x08
};

/* Data-segment globals and local frame size. */
enum {
    DS_TBL_604A = 0x604A,
    DS_TBL_6092 = 0x6092,
    DS_PTR_65B9 = 0x65B9,
    DS_PTR_6716 = 0x6716,
    FRAME_SZ    = 4
};

/* Set AL to value and push AX (keeping whatever AH holds). */
/* DI = the byte at [bp - 3], times 4 for an index into the far pointers at DS:65B9. */
static uint16_t load_index(machine *m, cpu *c, bool times_4)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    if (times_4) {
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
    }
    return c->di;
}

/* Subtract byte at ES:[DI + ptr_off] from byte argument [bp + arg_off] (both sign-extended). */
static uint8_t compute_offset(machine *m, cpu *c, uint16_t ptr_off, uint16_t arg_off)
{
    c->di = les(m, c, c->ds, DS_PTR_6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + ptr_off)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    return get_al(c);
}

/* Call 052B with the two differences, then 04BE with the two argument bytes and the addresses of two local bytes. */
static bool lookup_slot(machine *m, cpu *c)
{
    uint8_t rel_x = compute_offset(m, c, 2, ARG_X);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), rel_x);

    uint8_t rel_y = compute_offset(m, c, 3, ARG_Y);
    wr8(m, c->ss, (uint16_t)(c->bp - 2), rel_y);

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    push_byte_arg(m, c, 0);
    if (!call_near_052B(m, c, 0x0312))
        return false;

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    c->di = (uint16_t)(c->bp - 3);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_near_04BE(m, c, 0x0328);
}

/* If the index at [bp - 3] is not 0 and 071A returns nonzero for its far pointer, call 03E9:0039. */
static bool invoke_for_slot(machine *m, cpu *c)
{
    uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - 3));
    cmp8(c, idx, 0);
    if (idx == 0)
        return true;

    uint16_t ptr_off = load_index(m, c, true);
    push16(m, c, rd16(m, c->ds, (uint16_t)(ptr_off + DS_PTR_65B9 + 2)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(ptr_off + DS_PTR_65B9)));
    push_byte_arg(m, c, 0);
    if (!call_near_071A(m, c, 0x0348))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    uint16_t tbl_off = load_index(m, c, false);
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(tbl_off + DS_TBL_604A)));

    tbl_off = load_index(m, c, false);
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(tbl_off + DS_TBL_6092)));

    ptr_off = load_index(m, c, true);
    c->di = les(m, c, c->ds, (uint16_t)(ptr_off + DS_PTR_65B9));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 9)));

    push_byte_arg(m, c, 0);

    ptr_off = load_index(m, c, true);
    c->di = les(m, c, c->ds, (uint16_t)(ptr_off + DS_PTR_65B9));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0xBF)));

    return call_03E9_0039(m, c, 0x039A);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    if (!lookup_slot(m, c))
        return false;
    return invoke_for_slot(m, c);
}

static void ovl_03c6_02d5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_redraw_cell_and_conditionally_draw_occupant, 0x02D5u, ovl_03c6_02d5)
