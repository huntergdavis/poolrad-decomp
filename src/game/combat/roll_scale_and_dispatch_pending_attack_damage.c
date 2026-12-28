/* OVL_005E_0191, GAME.OVR unit 5Eh [0191h,0232h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_NEAR(2574)
DOS16_CALL_FAR(00B0, 002F)

enum {
    ARG_IDX = 0x06,
    ARG_B = 0x08,
    ARG_A = 0x0C
};

static void push_far_at(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

static uint16_t indexed_a_addr(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_IDX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_A));
    c->di = add16(c, c->di, c->ax);
    return c->di;
}

static bool body(machine *m, cpu *c)
{
    uint16_t off = indexed_a_addr(m, c);
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(off + 0x114)));
    off = indexed_a_addr(m, c);
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(off + 0x116)));
    if (!call_00B0_004D(m, c, 0x01B9))
        return false;

    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    off = indexed_a_addr(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(off + 0x118)));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
    cmp8(c, rd8(m, c->ds, PR_PENDING_DAMAGE), 0);

    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_A));
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_B));
    if (!call_near_2574(m, c, 0x01EE))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_A));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x9C)));
        cbw(c);
        c->ax = shr16(c, c->ax, 1);
        c->ax = shr16(c, c->ax, 1);
        c->ax = inc16(c, c->ax);
        c->ax = inc16(c, c->ax);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ds, PR_PENDING_DAMAGE));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        mul16(c, c->dx);
        wr8(m, c->ds, PR_PENDING_DAMAGE, get_al(c));
    }

    wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0);
    push_byte_arg(m, c, 4);
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_A));
    if (!call_00B0_002F(m, c, 0x0220))
        return false;

    push_byte_arg(m, c, 5);
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_B));
    return call_00B0_002F(m, c, 0x022E);
}

static void ovl_005e_0191(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_roll_scale_and_dispatch_pending_attack_damage, 0x0191u, ovl_005e_0191)
