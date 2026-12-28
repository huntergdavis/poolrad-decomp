/* OVL_005E_3389, GAME.OVR unit 5Eh [3389h,3538h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(03E0, 0034)
DOS16_CALL_FAR(00BA, 1A29)

/* Frame offsets and SS-relative negative offsets from [bp+6]. */
enum {
    ARG_BASE_6  = 0x06,
    ARG_FLAG_8  = 0x08,
    ARG_DELTA_A = 0x0A,
    DS_TBL_65B9 = 0x65B9,
    DS_TBL_65BB = 0x65BB
};

static uint16_t base_off(machine *m, cpu *c, uint16_t neg)
{
    c->di = rd16(m, c->ss, (uint16_t)(c->bp + ARG_BASE_6));
    return (uint16_t)(c->di - neg);
}

/* Compute index di = (ss:[base-0xDB + 3*ss:[base-0xDB]]) * 4 into DS table. */
static uint16_t ds_table_index(machine *m, cpu *c)
{
    uint16_t b = base_off(m, c, 0xDB);
    set_al(c, rd8(m, c->ss, b));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->di = rd16(m, c->ss, (uint16_t)(c->bp + ARG_BASE_6));
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->di - 0xDB)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return c->di;
}

static void push_ss_byte(machine *m, cpu *c, uint16_t neg)
{
    set_al(c, rd8(m, c->ss, base_off(m, c, neg)));
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_8));
    cmp8(c, flag, 0);
    if (flag != 0) {
        /* Save current coordinates from DS tables into base-0xDE and base-0xDF. */
        uint16_t di1 = ds_table_index(m, c);
        set_al(c, rd8(m, c->ds, (uint16_t)(di1 + PR_COMBAT_SLOT_X)));
        wr8(m, c->ss, base_off(m, c, 0xDE), get_al(c));

        uint16_t di2 = ds_table_index(m, c);
        set_al(c, rd8(m, c->ds, (uint16_t)(di2 + PR_COMBAT_SLOT_Y)));
        wr8(m, c->ss, base_off(m, c, 0xDF), get_al(c));
    } else {
        /* Call 03E0:0034 with bytes at base-0xDE and base-0xDF. */
        push_ss_byte(m, c, 0xDE);
        push_ss_byte(m, c, 0xDF);
        if (!call_03E0_0034(m, c, 0x340A))
            return false;
    }

    /* Advance base-0xDB by [bp+0x0A] and wrap within 1..base-0xDA. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_DELTA_A)));
    uint16_t b_db = base_off(m, c, 0xDB);
    wr8(m, c->ss, b_db, add8(c, rd8(m, c->ss, b_db), get_al(c)));

    uint8_t cur = rd8(m, c->ss, base_off(m, c, 0xDB));
    cmp8(c, cur, 0);
    if (cur == 0) {
        set_al(c, rd8(m, c->ss, base_off(m, c, 0xDA)));
        wr8(m, c->ss, base_off(m, c, 0xDB), get_al(c));
    }

    uint8_t cur2 = rd8(m, c->ss, base_off(m, c, 0xDB));
    set_al(c, cur2);
    uint8_t maxv = rd8(m, c->ss, base_off(m, c, 0xDA));
    cmp8(c, cur2, maxv);
    if (cur2 > maxv) {
        wr8(m, c->ss, base_off(m, c, 0xDB), 1);
    }

    /* Read far pointer from DS table 0x65B9 into locals [bp-4]:[bp-2]. */
    uint16_t di_p = ds_table_index(m, c);
    c->ax = rd16(m, c->ds, (uint16_t)(di_p + DS_TBL_65B9));
    c->dx = rd16(m, c->ds, (uint16_t)(di_p + DS_TBL_65BB));
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->dx);

    /* Read new coordinates into base-0xE0 and base-0xE1. */
    uint16_t di_x = ds_table_index(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(di_x + PR_COMBAT_SLOT_X)));
    wr8(m, c->ss, base_off(m, c, 0xE0), get_al(c));

    uint16_t di_y = ds_table_index(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(di_y + PR_COMBAT_SLOT_Y)));
    wr8(m, c->ss, base_off(m, c, 0xE1), get_al(c));

    /* If [bp+8] != 0, call 00BA:1A29 and update base-0xDE/0xDF. */
    uint8_t flag2 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_8));
    cmp8(c, flag2, 0);
    if (flag2 != 0) {
        push_ss_byte(m, c, 0xDE);
        push_ss_byte(m, c, 0xDF);
        push_ss_byte(m, c, 0xE0);
        push_ss_byte(m, c, 0xE1);
        set_al(c, 1);
        push16(m, c, c->ax);
        set_al(c, 0);
        push16(m, c, c->ax);
        if (!call_00BA_1A29(m, c, 0x350C))
            return false;

        set_al(c, rd8(m, c->ss, base_off(m, c, 0xE0)));
        wr8(m, c->ss, base_off(m, c, 0xDE), get_al(c));
        set_al(c, rd8(m, c->ss, base_off(m, c, 0xE1)));
        wr8(m, c->ss, base_off(m, c, 0xDF), get_al(c));
    }

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
    return true;
}

static void ovl_005e_3389(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_cycle_combat_slot_list_and_optionally_trace_selection, 0x3389u, ovl_005e_3389)
