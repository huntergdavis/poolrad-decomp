/* OVL_03C6_02D5, GAME.OVR unit 3C6h [02D5h,03A0h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(052B)
DOS16_CALL_NEAR(04BE)
DOS16_CALL_NEAR(071A)
DOS16_CALL_FAR(03E9, 0039)

/* Stack frame offsets relative to BP. */
enum {
    ARG_Y = 0x06,
    ARG_X = 0x08
};

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static void load_index_to_di(machine *m, cpu *c, uint16_t slot_off)
{
    set_al(c, rd8(m, c->ss, slot_off));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
}

static void load_index_x4_to_di(machine *m, cpu *c, uint16_t slot_off)
{
    load_index_to_di(m, c, slot_off);
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
}

static uint8_t read_delta(machine *m, cpu *c, uint16_t base_off, uint16_t arg_off)
{
    c->di = les(m, c, c->ds, 0x6716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + base_off)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    return get_al(c);
}

static bool body(machine *m, cpu *c)
{
    uint16_t loc_dx = (uint16_t)(c->bp - 1);
    uint16_t loc_dy = (uint16_t)(c->bp - 2);
    uint16_t loc_idx = (uint16_t)(c->bp - 3);
    uint16_t loc_out = (uint16_t)(c->bp - 4);

    /* Compute relative offsets from [0x6716]+2 and [0x6716]+3. */
    wr8(m, c->ss, loc_dx, read_delta(m, c, 2, ARG_X));
    wr8(m, c->ss, loc_dy, read_delta(m, c, 3, ARG_Y));

    push_al(m, c, rd8(m, c->ss, loc_dx));
    push_al(m, c, rd8(m, c->ss, loc_dy));
    push_al(m, c, 0);
    if (!call_near_052B(m, c, 0x0312)) /* 030F */
        return false;

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    c->di = loc_idx;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = loc_out;
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_04BE(m, c, 0x0328)) /* 0325 */
        return false;

    cmp8(c, rd8(m, c->ss, loc_idx), 0);
    if (flag_c(c) || flag_z(c)) /* 032C: jbe 039A */
        return true;

    load_index_x4_to_di(m, c, loc_idx);
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x65BB)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x65B9)));
    push_al(m, c, 0);
    if (!call_near_071A(m, c, 0x0348)) /* 0345 */
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (flag_z(c)) /* 034A: je 039A */
        return true;

    load_index_to_di(m, c, loc_idx);
    push_al(m, c, rd8(m, c->ds, (uint16_t)(c->di + 0x604A)));

    load_index_to_di(m, c, loc_idx);
    push_al(m, c, rd8(m, c->ds, (uint16_t)(c->di + 0x6092)));

    load_index_x4_to_di(m, c, loc_idx);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x65B9));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 9)));

    push_al(m, c, 0);

    load_index_x4_to_di(m, c, loc_idx);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x65B9));
    push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0xBF)));

    return call_03E9_0039(m, c, 0x039A); /* 0395 */
}

static void ovl_03c6_02d5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_03c6_02d5, 0x02D5u, ovl_03c6_02d5)
