/* OVL_001C_2CCF, GAME.OVR unit 1Ch [2CCFh,2DD3h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "door_map_names.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(03D5, 0034)
DOS16_CALL_FAR(03CA, 0025)
DOS16_CALL_FAR(00BA, 290B)
DOS16_CALL_FAR(002B, 007A)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(002B, 007F)
DOS16_CALL_FAR(03D5, 002A)

/* The routine's AX minus 0x7FFF is kept at bp-4 and then chosen among the known keys. */
static const uint16_t flag_slots[5] = {PR_HAS_SCRIPT_PICTURE_REQUEST, 0x84e3, 0x84e5, 0x84e6, 0x84e8};

/* Each of the five bytes is compared with 0 until one is not zero. */
static bool any_flag_byte(machine *m, cpu *c)
{
    for (int i = 0; i < 5; ++i) {
        uint8_t v = rd8(m, c->ds, flag_slots[i]);
        cmp8(c, v, 0);
        if (v != 0)
            return true;
    }
    return false;
}

/* The branch taken when AX is 0xAC91. */
static bool special_case(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push16(m, c, c->ax);
    if (!call_03D5_0034(m, c, 0x2d0b))
        return false;

    /* AL comes back as the byte kept at 6AB1h. */
    wr8(m, c->ds, PR_PARTY_MAP_CELL_BYTE, get_al(c));

    uint8_t count = rd8(m, c->ds, 0x4431);
    cmp8(c, count, 0);
    if (count == 0)                     /* JE */
        return true;
    if (!any_flag_byte(m, c))
        return true;

    if (!call_03CA_0025(m, c, 0x2d3d))
        return false;
    if (!call_00BA_290B(m, c, 0x2d42))
        return false;

    /* All five flag bytes are cleared after the two calls. */
    for (int i = 0; i < 5; ++i)
        wr8(m, c->ds, flag_slots[i], 0);
    return true;
}

/* The branch taken when AX is 3A04h: the word at 84CCh picks which word is pushed. */
static bool by_record(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x84cc);

    cmp16(c, c->ax, 8);
    if (c->ax == 8) {
        push16(m, c, rd16(m, c->ds, 0x2628));
        return call_08AE_00DC(m, c, 0x2d91);
    }

    cmp16(c, c->ax, 0xa);
    if (c->ax == 0xa) {
        push16(m, c, rd16(m, c->ds, 0x262a));
        return call_08AE_00DC(m, c, 0x2da1);
    }
    return true;
}

/* The keys 1, 2, 3A04h, 401Fh and 4019h are compared in turn. */
static bool dispatch(machine *m, cpu *c)
{
    cmp16(c, c->ax, 1);
    if (c->ax == 1) {
        set_al(c, 1);
        push16(m, c, c->ax);
        return call_002B_007A(m, c, 0x2d6a);
    }

    cmp16(c, c->ax, 2);
    if (c->ax == 2) {
        set_al(c, 0);
        push16(m, c, c->ax);
        return call_002B_007A(m, c, 0x2d79);
    }

    cmp16(c, c->ax, 0x3a04);
    if (c->ax == 0x3a04)
        return by_record(m, c);

    cmp16(c, c->ax, 0x401f);
    if (c->ax == 0x401f)
        return call_002B_007F(m, c, 0x2dad);

    cmp16(c, c->ax, 0x4019);
    if (c->ax != 0x4019)
        return true;

    uint8_t mode = rd8(m, c->ds, 0x49fa);
    cmp8(c, mode, 1);
    if (mode != 1)                      /* JNE */
        return true;

    set_al(c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    push16(m, c, c->ax);
    if (!call_map_wall_nibble(m, c, 0x2dcc))
        return false;

    /* AL comes back as the byte kept at 6AB0h. */
    wr8(m, c->ds, PR_FACING_MAP_NIBBLE, get_al(c));
    return true;
}

static void ovl_001c_2ccf(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);

    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_002B_002A(m, c, 0x2cdd))
        return;

    set_al(c, rd8(m, c->ds, 0x7086));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, 0x7046));
    push16(m, c, c->ax);
    if (!call_002B_004D(m, c, 0x2cea))
        return;

    /* The word the call left in AX is kept at bp-2, then read back and kept again at bp-4 after 7FFFh is taken off it. */
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->ax);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 2));
    c->ax = sub16(c, c->ax, 0x7fff);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));

    cmp16(c, c->ax, 0xac91);
    if (c->ax == 0xac91) {
        if (!special_case(m, c))
            return;
    } else if (!dispatch(m, c)) {
        return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_dispatch_ecl_address_selected_actions, 0x2CCFu, ovl_001c_2ccf)
