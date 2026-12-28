/* OVL_03B4_0000, GAME.OVR unit 3B4h [0000h,00C7h).
 * Written by Gemini Helium from the disassembly, then made more readable;
 * checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(03E9, 0039)
DOS16_CALL_FAR(0464, 1B52)

/* DS addresses and window-0 field offsets read or written by this routine. */
enum {
    DS_TABLE_3C76 = 0x3C76,
    DS_WIN0_PTR   = 0x49D2,
    DS_INDEX_49FA = 0x49FA,
    DS_COUNTER    = 0x6DDC,

    WIN0_COORD1   = 0x0186,
    WIN0_COORD2   = 0x0188,
};

/* Signed remainder of ax / divisor, matching idiv + xchg dx, ax. */
static uint16_t rem_signed(cpu *c, uint16_t value, uint16_t divisor)
{
    c->ax = value;
    cwd(c);
    c->cx = divisor;
    idiv16(c, c->cx);
    uint16_t rem = c->dx;
    c->dx = c->ax;
    c->ax = rem;
    return rem;
}

static uint8_t band_first_coord(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, DS_INDEX_49FA));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TABLE_3C76)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, DS_WIN0_PTR);
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + WIN0_COORD1)));

    int8_t coord = (int8_t)get_al(c);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), (uint8_t)coord);

    cmp8(c, (uint8_t)coord, 2);
    if (coord >= 2) {
        cmp8(c, (uint8_t)coord, 0x2A);
        if (coord < 0x2A) {
            wr8(m, c->ss, (uint16_t)(c->bp - 1), 2);
        } else {
            cmp8(c, (uint8_t)coord, 0x2B);
            wr8(m, c->ss, (uint16_t)(c->bp - 1), (coord < 0x2B) ? 3 : 4);
        }
    }
    return rd8(m, c->ss, (uint16_t)(c->bp - 1));
}

static uint8_t band_second_coord(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_WIN0_PTR);
    uint16_t coord = rd16(m, c->es, (uint16_t)(c->di + WIN0_COORD2));
    cmp16(c, coord, 2);
    if (coord < 2) {
        c->di = les(m, c, c->ds, DS_WIN0_PTR);
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + WIN0_COORD2)));
        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
    } else {
        c->di = les(m, c, c->ds, DS_WIN0_PTR);
        coord = rd16(m, c->es, (uint16_t)(c->di + WIN0_COORD2));
        cmp16(c, coord, 0x22);
        if (coord < 0x22) {
            wr8(m, c->ss, (uint16_t)(c->bp - 2), 2);
        } else {
            c->di = les(m, c, c->ds, DS_WIN0_PTR);
            coord = rd16(m, c->es, (uint16_t)(c->di + WIN0_COORD2));
            cmp16(c, coord, 0x23);
            wr8(m, c->ss, (uint16_t)(c->bp - 2), (coord < 0x23) ? 3 : 4);
        }
    }
    return rd8(m, c->ss, (uint16_t)(c->bp - 2));
}

static bool body(machine *m, cpu *c)
{
    uint8_t band1 = band_first_coord(m, c);
    uint8_t band2 = band_second_coord(m, c);

    set_al(c, band1);
    push16(m, c, c->ax);
    set_al(c, band2);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ds, DS_COUNTER));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, rem_signed(c, c->ax, 2));          /* n % 2 */

    set_al(c, rd8(m, c->ds, DS_COUNTER));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    c->ax = add16(c, c->ax, 9);                     /* 9 + n / 2 */
    push16(m, c, c->ax);

    if (!call_03E9_0039(m, c, 0x00AE))
        return false;

    set_al(c, rd8(m, c->ds, DS_COUNTER));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    wr8(m, c->ds, DS_COUNTER, (uint8_t)rem_signed(c, c->ax, 6));   /* (n + 1) % 6 */

    return call_0464_1B52(m, c, 0x00C3);
}

static void ovl_03b4_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_draw_banded_map_position_overlay, 0x0000u, ovl_03b4_0000)
