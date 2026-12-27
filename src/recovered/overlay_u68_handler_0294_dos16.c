/* OVL_0068_0294, GAME.OVR unit 68h [0294h,04DFh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "door_map_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03D5, 002F)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0109)
#define call_near_set_door_state_to_one call_near_0109

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_RESULT = 0x01,
    LOC_NODE_OFF = 0x05,
    LOC_NODE_SEG = 0x03,
    LOC_FOUND = 0x06,
    LOC_OBJ_OFF = 0x0A,
    LOC_OBJ_SEG = 0x08
};

static bool roll_and_check(machine *m, cpu *c, uint8_t max_val, uint8_t limit,
                           bool eq_only, uint16_t ret_ip)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, max_val);
    if (!call_roll_dice(m, c, ret_ip))
        return false;
    uint8_t r = get_al(c);
    cmp8(c, r, limit);
    if (eq_only ? (r == limit) : (r <= limit))
        wr8(m, c->ss, frame_below(c, LOC_FOUND), 1);
    return true;
}

static bool check_node_mode3(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_below(c, LOC_OBJ_OFF));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10)));
    uint8_t t = get_al(c);

    cmp8(c, t, 0x12);
    if (t == 0x12) {
        c->di = les(m, c, c->ss, frame_below(c, LOC_OBJ_OFF));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x16)));
        uint8_t sub = get_al(c);
        if ((cmp8(c, sub, 0x5B), sub >= 0x5B) && (cmp8(c, sub, 0x63), sub <= 0x63))
            return roll_and_check(m, c, 6, 1, true, 0x0305);
        cmp8(c, sub, 0x64);
        if (sub == 0x64)
            return roll_and_check(m, c, 6, 2, false, 0x031E);
        wr8(m, c->ds, PR_IS_BASH_MENU_OPTION_ENABLED, 0);
        return true;
    }

    if ((cmp8(c, t, 0x13), t == 0x13) || (cmp8(c, t, 0x14), t == 0x14))
        return roll_and_check(m, c, 6, 3, false, 0x0342);
    if ((cmp8(c, t, 0x15), t == 0x15) || (cmp8(c, t, 0x16), t == 0x16))
        return roll_and_check(m, c, 6, 4, false, 0x035F);
    cmp8(c, t, 0x17);
    if (t == 0x17)
        return roll_and_check(m, c, 6, 5, false, 0x0378);
    cmp8(c, t, 0x18);
    if (t == 0x18)
        return roll_and_check(m, c, 8, 7, false, 0x0391);
    cmp8(c, t, 0x19);
    if (t == 0x19) {
        wr8(m, c->ss, frame_below(c, LOC_FOUND), 1);
        return true;
    }
    wr8(m, c->ds, PR_IS_BASH_MENU_OPTION_ENABLED, 0);
    return true;
}

static bool check_node_other(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_below(c, LOC_OBJ_OFF));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10)));
    uint8_t t = get_al(c);

    if ((cmp8(c, t, 3), t >= 3) && (cmp8(c, t, 7), t <= 7))
        return roll_and_check(m, c, 6, 1, true, 0x03C7);
    if ((cmp8(c, t, 8), t >= 8) && (cmp8(c, t, 0x0F), t <= 0x0F))
        return roll_and_check(m, c, 6, 2, false, 0x03E5);
    if ((cmp8(c, t, 0x10), t >= 0x10) && (cmp8(c, t, 0x11), t <= 0x11))
        return roll_and_check(m, c, 6, 3, false, 0x0402);

    cmp8(c, t, 0x12);
    if (t == 0x12) {
        c->di = les(m, c, c->ss, frame_below(c, LOC_OBJ_OFF));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x16)));
        uint8_t sub = get_al(c);
        /* sub >= 0 is always true for unsigned byte (JB after CMP sub, 0 is never taken). */
        if ((cmp8(c, sub, 0), cmp8(c, sub, 0x32), sub <= 0x32))
            return roll_and_check(m, c, 6, 3, false, 0x042A);
        if ((cmp8(c, sub, 0x33), sub >= 0x33) && (cmp8(c, sub, 0x63), sub <= 0x63))
            return roll_and_check(m, c, 6, 4, false, 0x0447);
        cmp8(c, sub, 0x64);
        if (sub == 0x64)
            return roll_and_check(m, c, 6, 5, false, 0x0460);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_below(c, LOC_FOUND), 0);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, frame_below(c, LOC_NODE_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_NODE_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_below(c, LOC_NODE_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, LOC_NODE_SEG)));
        if (c->ax == 0)
            break;
        uint8_t found = rd8(m, c->ss, frame_below(c, LOC_FOUND));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        c->di = les(m, c, c->ss, frame_below(c, LOC_NODE_OFF));
        wr16(m, c->ss, frame_below(c, LOC_OBJ_OFF), c->di);
        wr16(m, c->ss, frame_below(c, LOC_OBJ_SEG), c->es);

        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
        if (!call_map_effective_door_state(m, c, 0x02D9))
            return false;

        cmp8(c, get_al(c), 3);
        if (get_al(c) == 3) {
            if (!check_node_mode3(m, c))
                return false;
        } else {
            if (!check_node_other(m, c))
                return false;
        }

        c->di = les(m, c, c->ss, frame_below(c, LOC_NODE_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0106));
        wr16(m, c->ss, frame_below(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_NODE_SEG), c->dx);
    }

    uint8_t found = rd8(m, c->ss, frame_below(c, LOC_FOUND));
    cmp8(c, found, 0);
    if (found != 0) {
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
        if (!call_near_set_door_state_to_one(m, c, 0x0494))
            return false;

        set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x2736)));
        cbw(c);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ds, PR_PARTY_MAP_X));
        cbw(c);
        c->ax = add16(c, c->ax, c->dx);
        push16(m, c, c->ax);

        set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x273F)));
        cbw(c);
        c->dx = c->ax;
        set_al(c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        cbw(c);
        c->ax = add16(c, c->ax, c->dx);
        push16(m, c, c->ax);

        set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 4);
        cwd(c);
        c->cx = 8;
        idiv16(c, c->cx);
        uint16_t tmp = c->dx;
        c->dx = c->ax;
        c->ax = tmp;
        push16(m, c, c->ax);
        if (!call_near_set_door_state_to_one(m, c, 0x04D2))
            return false;
    }

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_FOUND)));
    wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_RESULT)));
    return true;
}

static void ovl_0068_0294(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0068_0294, 0x0294u, ovl_0068_0294)
