/* OVL_001C_19B0, GAME.OVR unit 1Ch [19B0h,1DB1h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0802, 0716)
DOS16_CALL_FAR(0709, 0BF5)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(008F, 0061)
DOS16_CALL_FAR(00BA, 0442)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_COUNT = 0x01,
    LOC_MODE = 0x02,
    LOC_IDX = 0x03,
    LOC_BUF_59 = 0x59,
    LOC_PREV_OFF = 0x5D,
    LOC_PREV_SEG = 0x5B,
    LOC_CUR_OFF = 0x61,
    LOC_CUR_SEG = 0x5F,
    LOC_SUB_ROLL = 0x62,
    LOC_ROLL = 0x63,
    LOC_ROLL2 = 0x64,
    LOC_ITEM_ID = 0x65,
    LOC_OFF_67 = 0x67,
    LOC_SIZE_69 = 0x69,
    LOC_STR_6B = 0x6B,
    LOC_PTR_OFF = 0x6F,
    LOC_PTR_SEG = 0x6D,
    LOC_LIMIT = 0x70,
    LOC_STR_88 = 0x88,
    LOC_STR_16F = 0x16F,
    LOC_STR_174 = 0x174
};

static bool roll_100(machine *m, cpu *c, uint16_t max_val, uint16_t ret_ip, uint8_t *out)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, (uint8_t)max_val);
    if (!call_00B0_0048(m, c, ret_ip))
        return false;
    *out = get_al(c);
    return true;
}

static bool append_buf59_to_list(machine *m, cpu *c, uint16_t r_alloc_empty, uint16_t r_copy_empty,
                                 uint16_t r_alloc_nonempty, uint16_t r_copy_nonempty, bool zero_empty_next)
{
    c->ax = rd16(m, c->ds, 0x6810);
    c->ax = or16(c, c->ax, rd16(m, c->ds, 0x6812));
    if (c->ax == 0) {
        c->ax = 0x003F;
        push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, r_alloc_empty))
            return false;
        wr16(m, c->ds, 0x6810, c->ax);
        wr16(m, c->ds, 0x6812, c->dx);
        push_local_address_below(m, c, LOC_BUF_59);
        c->di = les(m, c, c->ds, 0x6810);
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x003F;
        push16(m, c, c->ax);
        if (!call_0AF8_0A3F(m, c, r_copy_empty))
            return false;
        if (zero_empty_next) {
            c->di = les(m, c, c->ds, 0x6810);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->ax);
        }
        return true;
    }

    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, frame_below(c, LOC_PREV_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_PREV_SEG), c->dx);
    c->ax = 0x003F;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, r_alloc_nonempty))
        return false;
    wr16(m, c->ds, 0x6810, c->ax);
    wr16(m, c->ds, 0x6812, c->dx);
    push_local_address_below(m, c, LOC_BUF_59);
    c->di = les(m, c, c->ds, 0x6810);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x003F;
    push16(m, c, c->ax);
    if (!call_0AF8_0A3F(m, c, r_copy_nonempty))
        return false;
    c->ax = rd16(m, c->ss, frame_below(c, LOC_PREV_OFF));
    c->dx = rd16(m, c->ss, frame_below(c, LOC_PREV_SEG));
    c->di = les(m, c, c->ds, 0x6810);
    wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);
    return true;
}

static bool load_fixed_loot(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    set_ah(c, 0);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_local_address_below(m, c, LOC_STR_6B);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x1A20))
        return false;

    push_local_address_below(m, c, LOC_STR_16F);
    c->di = 0x198D;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1A30))
        return false;
    push_local_address_below(m, c, LOC_STR_6B);
    if (!call_0AF8_0B98(m, c, 0x1A3A))
        return false;
    push_local_address_below(m, c, LOC_STR_174);
    c->di = 0x1992;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1A4A))
        return false;

    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_MODE)));
    push_local_address_below(m, c, LOC_SIZE_69);
    push_local_address_below(m, c, LOC_PTR_OFF);
    if (!call_0802_0716(m, c, 0x1A5D))
        return false;

    uint16_t sz = rd16(m, c->ss, frame_below(c, LOC_SIZE_69));
    cmp16(c, sz, 0);
    if (sz == 0) {
        push_byte_arg(m, c, 0x0F);
        push_local_address_below(m, c, LOC_STR_88);
        c->di = 0x1997;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x1A76))
            return false;
        if (!call_0709_0BF5(m, c, 0x1A7B))
            return false;
        if (!call_0899_0000(m, c, 0x1A80))
            return false;
    }

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, frame_below(c, LOC_OFF_67), c->ax);
    for (;;) {
        c->ax = rd16(m, c->ss, frame_below(c, LOC_OFF_67));
        c->di = les(m, c, c->ss, frame_below(c, LOC_PTR_OFF));
        c->di = add16(c, c->di, c->ax);
        push16(m, c, c->es);
        push16(m, c, c->di);
        push_local_address_below(m, c, LOC_BUF_59);
        c->ax = 0x003F;
        push16(m, c, c->ax);
        if (!call_0AF8_1685(m, c, 0x1A9D))
            return false;

        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, frame_below(c, 0x2F), c->ax);
        wr16(m, c->ss, frame_below(c, 0x2D), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_OFF_67),
             add16(c, rd16(m, c->ss, frame_below(c, LOC_OFF_67)), 0x3F));

        if (!append_buf59_to_list(m, c, 0x1ABB, 0x1AD6, 0x1AEE, 0x1B09, false))
            return false;

        c->ax = rd16(m, c->ss, frame_below(c, LOC_OFF_67));
        sz = rd16(m, c->ss, frame_below(c, LOC_SIZE_69));
        cmp16(c, c->ax, sz);
        if (c->ax >= sz)
            break;
    }

    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_PTR_SEG)));
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_PTR_OFF)));
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_SIZE_69)));
    return call_0AF8_0254(m, c, 0x1B34);
}

static bool pick_random_item(machine *m, cpu *c)
{
    uint8_t r1 = 0;
    if (!roll_100(m, c, 0x64, 0x1B6E, &r1))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_ROLL), r1);

    if (cmp8(c, r1, 1), r1 >= 1 && (cmp8(c, r1, 0x3C), r1 <= 0x3C)) {
        uint8_t r2 = 0;
        if (!roll_100(m, c, 0x64, 0x1B8D, &r2))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_ROLL2), r2);

        if ((cmp8(c, r2, 1), r2 >= 1) && (cmp8(c, r2, 0x2F), r2 <= 0x2F)) {
            cmp8(c, r2, 0x2D);
            wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), (r2 == 0x2D) ? 0x3B : r2);
        } else if ((cmp8(c, r2, 0x32), r2 >= 0x32) && (cmp8(c, r2, 0x3B), r2 <= 0x3B)) {
            cmp8(c, r2, 0x2D);
            wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), (r2 == 0x2D) ? 0x3B : r2);
        } else if ((cmp8(c, r2, 0x3C), r2 >= 0x3C) && (cmp8(c, r2, 0x5A), r2 <= 0x5A)) {
            if (!roll_100(m, c, 0x0A, 0x1BCA, &r2))
                return false;
            wr8(m, c->ss, frame_below(c, LOC_ROLL2), r2);
            if ((cmp8(c, r2, 1), r2 >= 1) && (cmp8(c, r2, 4), r2 <= 4)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x24);
            else if ((cmp8(c, r2, 5), r2 >= 5) && (cmp8(c, r2, 7), r2 <= 7)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x23);
            else if ((cmp8(c, r2, 8), r2 == 8)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x22);
            else if ((cmp8(c, r2, 9), r2 == 9)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x25);
            else if ((cmp8(c, r2, 0x0A), r2 == 0x0A)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x26);
        } else if ((cmp8(c, r2, 0x5B), r2 >= 0x5B) && (cmp8(c, r2, 0x5E), r2 <= 0x5E)) {
            wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x49);
        } else if ((cmp8(c, r2, 0x5F), r2 >= 0x5F) && (cmp8(c, r2, 0x61), r2 <= 0x61)) {
            wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x5D);
        } else if ((cmp8(c, r2, 0x62), r2 >= 0x62) && (cmp8(c, r2, 0x64), r2 <= 0x64)) {
            wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x4D);
        }
        return true;
    }

    if (cmp8(c, r1, 0x3D), r1 >= 0x3D && (cmp8(c, r1, 0x55), r1 <= 0x55)) {
        wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x3D);
    } else if (cmp8(c, r1, 0x56), r1 >= 0x56 && (cmp8(c, r1, 0x5C), r1 <= 0x5C)) {
        wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x3E);
    } else if (cmp8(c, r1, 0x5B), r1 >= 0x5B && (cmp8(c, r1, 0x62), r1 <= 0x62)) {
        uint8_t r3 = 0;
        if (!roll_100(m, c, 0x10, 0x1C65, &r3))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_SUB_ROLL), r3);
        if ((cmp8(c, r3, 1), r3 >= 1) && (cmp8(c, r3, 7), r3 <= 7)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x47);
        else if ((cmp8(c, r3, 8), r3 >= 8) && (cmp8(c, r3, 9), r3 <= 9)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x46);
        else if ((cmp8(c, r3, 0x0A), r3 == 0x0A)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x54);
        else if ((cmp8(c, r3, 0x0B), r3 == 0x0B) || (cmp8(c, r3, 0x0C), r3 == 0x0C)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x4E);
        else if ((cmp8(c, r3, 0x0D), r3 == 0x0D) || (cmp8(c, r3, 0x0E), r3 == 0x0E)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x4F);
        else if ((cmp8(c, r3, 0x0F), r3 == 0x0F)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x5C);
        else if ((cmp8(c, r3, 0x10), r3 == 0x10)) wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x43);
    } else if ((cmp8(c, r1, 0x63), r1 == 0x63) || (cmp8(c, r1, 0x64), r1 == 0x64)) {
        wr8(m, c->ss, frame_below(c, LOC_ITEM_ID), 0x45);
    }
    return true;
}

static bool generate_random_loot(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_MODE)));
    set_ah(c, 0);
    c->ax = sub16(c, c->ax, 0x80);
    wr8(m, c->ss, frame_below(c, LOC_COUNT), get_al(c));
    wr8(m, c->ss, frame_below(c, LOC_LIMIT), get_al(c));

    set_al(c, 1);
    uint8_t lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
    cmp8(c, get_al(c), lim);
    if (get_al(c) <= lim) {
        wr8(m, c->ss, frame_below(c, LOC_IDX), get_al(c));
        for (;;) {
            if (!pick_random_item(m, c))
                return false;
            push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ITEM_ID)));
            push_local_address_below(m, c, LOC_BUF_59);
            if (!call_008F_0061(m, c, 0x1CDB))
                return false;
            if (!append_buf59_to_list(m, c, 0x1CED, 0x1D08, 0x1D2E, 0x1D49, true))
                return false;

            uint8_t idx = rd8(m, c->ss, frame_below(c, LOC_IDX));
            set_al(c, idx);
            lim = rd8(m, c->ss, frame_below(c, LOC_LIMIT));
            cmp8(c, idx, lim);
            if (idx == lim)
                break;
            wr8(m, c->ss, frame_below(c, LOC_IDX), inc8(c, idx));
        }
    }

    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, frame_below(c, LOC_CUR_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_CUR_SEG), c->dx);
    for (;;) {
        c->ax = rd16(m, c->ss, frame_below(c, LOC_CUR_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, LOC_CUR_SEG)));
        if (c->ax == 0)
            break;
        push16(m, c, rd16(m, c->ds, 0x5D94));
        push16(m, c, rd16(m, c->ds, 0x5D92));
        push16(m, c, rd16(m, c->ss, frame_below(c, LOC_CUR_SEG)));
        push16(m, c, rd16(m, c->ss, frame_below(c, LOC_CUR_OFF)));
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        if (!call_00BA_0442(m, c, 0x1D9A))
            return false;
        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_below(c, LOC_CUR_OFF), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_CUR_SEG), c->dx);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    push_byte_arg(m, c, 8);
    if (!call_002B_002A(m, c, 0x19BF))
        return false;

    wr8(m, c->ss, frame_below(c, LOC_COUNT), 0);
    for (;;) {
        set_al(c, rd8(m, c->ss, frame_below(c, LOC_COUNT)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = inc16(c, c->ax);
        push16(m, c, c->ax);
        if (!call_002B_0025(m, c, 0x19D4))
            return false;
        c->dx = xor16(c, c->dx, c->dx);
        c->cx = c->ax;
        c->bx = c->dx;
        set_al(c, rd8(m, c->ss, frame_below(c, LOC_COUNT)));
        cbw(c);
        c->di = shl16(c, c->ax, 1);
        c->di = shl16(c, c->di, 1);
        wr16(m, c->ds, (uint16_t)(c->di + 0x67F4), c->cx);
        wr16(m, c->ds, (uint16_t)(c->di + 0x67F6), c->bx);

        uint8_t idx = rd8(m, c->ss, frame_below(c, LOC_COUNT));
        cmp8(c, idx, 6);
        if (idx == 6)
            break;
        wr8(m, c->ss, frame_below(c, LOC_COUNT), inc8(c, idx));
    }

    push_byte_arg(m, c, 8);
    if (!call_002B_0025(m, c, 0x19FA))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_MODE), get_al(c));

    uint8_t mode = rd8(m, c->ss, frame_below(c, LOC_MODE));
    cmp8(c, mode, 0x80);
    if (mode < 0x80)
        return load_fixed_loot(m, c);

    cmp8(c, mode, 0xFF);
    if (mode != 0xFF)
        return generate_random_loot(m, c);
    return true;
}

static void ovl_001c_19b0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0174);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_populate_treasure_totals_and_items, 0x19B0u, ovl_001c_19b0)
