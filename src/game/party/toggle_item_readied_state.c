/* OVL_0077_14D0, GAME.OVR unit 77h [14D0h,1718h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(00B0, 0025)
DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(0AF8, 0B98)

enum {
    ARG_ITEM = 0x06,
    LOC_OVER_7F = 0x01,
    LOC_REASON = 0x02,
    LOC_SLOT = 0x03,
    LOC_REC = 0x07,
    LOC_BUF_13 = 0x13,
    LOC_BUF_1C = 0x1C,
    LOC_BUF_107 = 0x107
};

static void push_far_at(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

static bool show_cs_text(machine *m, cpu *c, uint16_t buf_loc, uint16_t cs_off, uint16_t ret_copy, uint16_t ret_show)
{
    c->di = (uint16_t)(c->bp - buf_loc);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;
    return call_00BA_1693(m, c, ret_show);
}

static bool call_b0_0025_with_flag(machine *m, cpu *c, uint8_t flag, uint16_t ret_ip)
{
    c->di = les(m, c, c->ss, ARG_ITEM + c->bp);
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x3E)));
    push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    push_far_at(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    push_byte_arg(m, c, flag);
    return call_00B0_0025(m, c, ret_ip);
}

static uint16_t item_table_offset(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    return c->di;
}

static bool handle_already_set(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    uint8_t flag36 = rd8(m, c->es, (uint16_t)(c->di + 0x36));
    cmp8(c, flag36, 0);
    if (flag36 != 0)
        return show_cs_text(m, c, LOC_BUF_13, 0x1494, 0x1517, 0x151C);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    wr8(m, c->es, (uint16_t)(c->di + 0x34), 0);
    uint8_t over = rd8(m, c->ss, (uint16_t)(c->bp - LOC_OVER_7F));
    cmp8(c, over, 0);
    if (over != 0)
        return call_b0_0025_with_flag(m, c, 1, 0x1548);
    return true;
}

static void check_restrictions(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_REASON), 0);

    uint16_t tbl = item_table_offset(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(tbl + PR_ITEM_HANDS_REQUIRED)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x100)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, c->dx);
    cmp16(c, c->ax, 2);
    if ((int16_t)c->ax > 2)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REASON), 3);

    tbl = item_table_offset(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(tbl + 0x5582)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), get_al(c));

    uint8_t slot = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT));
    set_al(c, slot);
    cmp8(c, slot, 0);
    if (slot <= 8) {
        cmp8(c, slot, 8);
        set_al(c, slot);
        cbw(c);
        c->ax = shl16(c, c->ax, 1);
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        c->di = add16(c, c->di, c->ax);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
        if (c->ax != 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_REASON), 2);
    } else {
        cmp8(c, slot, 8);
        cmp8(c, slot, 9);
        if (slot == 9) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xF4));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xF6)));
            if (c->ax != 0)
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_REASON), 2);
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    uint8_t kind = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
    cmp8(c, kind, 0x49);
    if (kind == 0x49) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xF8));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xFA)));
        if (c->ax != 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_REASON), 2);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), 0x0B);
        }
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    kind = rd8(m, c->es, (uint16_t)(c->di + 0x2E));
    cmp8(c, kind, 0x1C);
    if (kind == 0x1C) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xFC));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xFE)));
        if (c->ax != 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_REASON), 2);
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), 0x0C);
        }
    }

    tbl = item_table_offset(m, c);
    set_al(c, rd8(m, c->ds, (uint16_t)(tbl + 0x558F)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, and8(c, get_al(c), rd8(m, c->es, (uint16_t)(c->di + 0xB0))));
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REASON), 1);
}

static bool handle_slot_occupied(machine *m, cpu *c)
{
    push_far_at(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    c->di = add16(c, c->di, c->ax);
    push_far_at(m, c, c->es, (uint16_t)(c->di + 0xCC));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    if (!call_00BA_0442(m, c, 0x16B8))
        return false;

    c->di = (uint16_t)(c->bp - LOC_BUF_107);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x14AC;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x16C8))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
    c->di = add16(c, c->di, c->ax);
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0xCC));
    push16(m, c, c->es);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x16E1))
        return false;
    return call_00BA_1693(m, c, 0x16E6);
}

static bool handle_reason(machine *m, cpu *c)
{
    uint8_t reason = rd8(m, c->ss, (uint16_t)(c->bp - LOC_REASON));
    set_al(c, reason);
    cmp8(c, reason, 0);
    if (reason == 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
        wr8(m, c->es, (uint16_t)(c->di + 0x34), 1);
        uint8_t over = rd8(m, c->ss, (uint16_t)(c->bp - LOC_OVER_7F));
        cmp8(c, over, 0);
        if (over != 0)
            return call_b0_0025_with_flag(m, c, 0, 0x1668);
        return true;
    }

    cmp8(c, reason, 1);
    if (reason == 1)
        return show_cs_text(m, c, LOC_BUF_13, 0x14A0, 0x167E, 0x1683);

    cmp8(c, reason, 2);
    if (reason == 2)
        return handle_slot_occupied(m, c);

    cmp8(c, reason, 3);
    if (reason == 3) {
        uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
        cmp8(c, mode, 5);
        if (mode == 5) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC));
            uint8_t b10f = rd8(m, c->es, (uint16_t)(c->di + 0x10F));
            cmp8(c, b10f, 0);
            if (b10f != 0)
                return true;
        }
        return show_cs_text(m, c, LOC_BUF_1C, 0x14BB, 0x170D, 0x1712);
    }
    return true;
}

static void ovl_0077_14d0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x108);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    uint8_t b3e = rd8(m, c->es, (uint16_t)(c->di + 0x3E));
    cmp8(c, b3e, 0x7F);
    set_al(c, 0);
    if (b3e > 0x7F)
        c->ax = inc16(c, c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_OVER_7F), get_al(c));

    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_REC), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (LOC_REC - 2)), c->dx);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_ITEM));
    uint8_t flag34 = rd8(m, c->es, (uint16_t)(c->di + 0x34));
    cmp8(c, flag34, 0);
    bool ok;
    if (flag34 != 0) {
        ok = handle_already_set(m, c);
    } else {
        check_restrictions(m, c);
        ok = handle_reason(m, c);
    }
    if (!ok)
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_toggle_item_readied_state, 0x14D0u, ovl_0077_14d0)
