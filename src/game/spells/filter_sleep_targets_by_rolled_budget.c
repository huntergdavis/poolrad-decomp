/* OVL_0086_151B, GAME.OVR unit 86h [151Bh,1650h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

enum {
    LOC_I = 0x01,
    LOC_BUF_05 = 0x05,
    LOC_COUNT = 0x06,
    LOC_TXT_12 = 0x12
};

static uint16_t slot_offset(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_I)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return c->di;
}

static void update_cost(machine *m, cpu *c)
{
    uint16_t off = slot_offset(m, c);
    c->di = les(m, c, c->ds, (uint16_t)(off + 0x6C91));
    int8_t v = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x73));
    set_al(c, (uint8_t)v);
    cmp8(c, (uint8_t)v, 0);
    if (v >= 0) {
        cmp8(c, (uint8_t)v, 1);
        if (v <= 1) {
            wr8(m, c->ds, 0x4845, 1);
            return;
        }
    }
    cmp8(c, (uint8_t)v, 2);
    if (v == 2) {
        wr8(m, c->ds, 0x4845, 2);
        return;
    }
    cmp8(c, (uint8_t)v, 3);
    if (v == 3) {
        wr8(m, c->ds, 0x4845, 4);
        return;
    }
    cmp8(c, (uint8_t)v, 4);
    if (v == 4) {
        wr8(m, c->ds, 0x4845, 6);
        return;
    }
    cmp8(c, (uint8_t)v, 5);
    if (v == 5) {
        off = slot_offset(m, c);
        c->di = les(m, c, c->ds, (uint16_t)(off + 0x6C91));
        uint8_t b2e = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
        cmp8(c, b2e, 0);
        wr8(m, c->ds, 0x4845, b2e == 0 ? 0x0A : 0x14);
        return;
    }
    wr8(m, c->ds, 0x4845, 0x14);
}

static bool process_entries(machine *m, cpu *c)
{
    uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
    set_al(c, 1);
    cmp8(c, 1, count);
    if (1 > count)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), 1);
    for (;;) {
        update_cost(m, c);

        uint16_t off = slot_offset(m, c);
        c->di = les(m, c, c->ds, (uint16_t)(off + 0x6C91));
        uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, b10c, 1);
        bool clear_slot = (b10c == 1);
        if (!clear_slot) {
            off = slot_offset(m, c);
            push16(m, c, rd16(m, c->ds, (uint16_t)(off + 0x6C93)));
            push16(m, c, rd16(m, c->ds, (uint16_t)(off + 0x6C91)));
            push_byte_arg(m, c, 0x35);
            c->di = (uint16_t)(c->bp - LOC_BUF_05);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            if (!call_00BA_2199(m, c, 0x15F3))
                return false;
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0) {
                clear_slot = true;
            } else {
                uint8_t budget = rd8(m, c->ds, 0x4844);
                uint8_t cost = rd8(m, c->ds, 0x4845);
                set_al(c, budget);
                cmp8(c, budget, cost);
                if (budget < cost)
                    clear_slot = true;
                else
                    wr8(m, c->ds, 0x4844, sub8(c, budget, cost));
            }
        }

        if (clear_slot) {
            off = slot_offset(m, c);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->ds, (uint16_t)(off + 0x6C91), c->ax);
            wr16(m, c->ds, (uint16_t)(off + 0x6C93), c->ax);
        }

        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - LOC_I));
        count = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
        set_al(c, i);
        cmp8(c, i, count);
        if (i == count)
            return true;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_I), inc8(c, i));
    }
}

static void ovl_0086_151b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);

    wr8(m, c->ds, 0x6820, 1);
    push_byte_arg(m, c, 4);
    push_byte_arg(m, c, 4);
    if (!call_00B0_0048(m, c, 0x1531)) return;
    wr8(m, c->ds, 0x4844, get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT), rd8(m, c->ds, 0x6C94));

    if (!process_entries(m, c)) return;

    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    c->di = (uint16_t)(c->bp - LOC_TXT_12);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x150E;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1648)) return;
    if (!call_near_08C3(m, c, 0x164C)) return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_filter_sleep_targets_by_rolled_budget, 0x151Bu, ovl_0086_151b)
