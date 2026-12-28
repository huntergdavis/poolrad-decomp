/* OVL_001C_0450, GAME.OVR unit 1Ch [0450h,0817h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 0039)
DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03E9, 0034)
DOS16_CALL_FAR(0AF8, 023F)

enum {
    LOC_B1 = 0x01,
    LOC_COUNT = 0x02,
    LOC_B3 = 0x03,
    LOC_IDX = 0x04,
    LOC_TAIL = 0x08,
    LOC_NEW = 0x0C,
    LOC_FIRST = 0x10,
    LOC_SAVED_REC = 0x14,
    LOC_BUF_131 = 0x131,
    LOC_NAME = 0x13E,
    LOC_LIST_C8 = 0x142,
    LOC_PREV_C8 = 0x146,
    LOC_HEAD_C8 = 0x14A,
    LOC_LIST_7F = 0x14E,
    LOC_PREV_7F = 0x152,
    LOC_HEAD_7F = 0x156
};

static bool clone_list(machine *m, cpu *c, uint16_t cur_loc, uint16_t prev_loc,
                       uint16_t field_off, uint16_t next_off, uint16_t size,
                       uint16_t r_alloc_empty, uint16_t r_copy_empty,
                       uint16_t r_alloc_more, uint16_t r_copy_more)
{
    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - cur_loc));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - (cur_loc - 2))));
        if (c->ax == 0)
            return true;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + field_off));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + field_off + 2)));
        if (c->ax == 0) {
            c->ax = size;
            push16(m, c, c->ax);
            if (!call_0AF8_023F(m, c, r_alloc_empty))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            wr16(m, c->es, (uint16_t)(c->di + field_off), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + field_off + 2), c->dx);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - cur_loc));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            c->di = les(m, c, c->es, (uint16_t)(c->di + field_off));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = size;
            push16(m, c, c->ax);
            if (!call_0AF8_0A3F(m, c, r_copy_empty))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            c->di = les(m, c, c->es, (uint16_t)(c->di + field_off));
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->es, (uint16_t)(c->di + next_off), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + next_off + 2), c->ax);
        } else {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + field_off));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + field_off + 2));
            wr16(m, c->ss, (uint16_t)(c->bp - prev_loc), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - (prev_loc - 2)), c->dx);
            c->ax = size;
            push16(m, c, c->ax);
            if (!call_0AF8_023F(m, c, r_alloc_more))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            wr16(m, c->es, (uint16_t)(c->di + field_off), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + field_off + 2), c->dx);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - cur_loc));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            c->di = les(m, c, c->es, (uint16_t)(c->di + field_off));
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->ax = size;
            push16(m, c, c->ax);
            if (!call_0AF8_0A3F(m, c, r_copy_more))
                return false;
            c->ax = rd16(m, c->ss, (uint16_t)(c->bp - prev_loc));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (prev_loc - 2)));
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            c->di = les(m, c, c->es, (uint16_t)(c->di + field_off));
            wr16(m, c->es, (uint16_t)(c->di + next_off), c->ax);
            wr16(m, c->es, (uint16_t)(c->di + next_off + 2), c->dx);
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - cur_loc));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + next_off));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + next_off + 2));
        wr16(m, c->ss, (uint16_t)(c->bp - cur_loc), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (cur_loc - 2)), c->dx);
    }
}

static bool spawn_copies(machine *m, cpu *c)
{
    for (;;) {
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT));
        set_al(c, idx);
        cmp8(c, idx, count);
        if (idx > count)
            return true;
        uint8_t g4435 = rd8(m, c->ds, PR_LOADED_MONSTER_COUNT);
        cmp8(c, g4435, 0x3F);
        if (g4435 >= 0x3F)
            return true;

        c->ax = 0x11D;
        push16(m, c, c->ax);
        if (!call_0AF8_023F(m, c, 0x05C0))
            return false;
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NEW), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_NEW - 2)), c->dx);

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_NEW));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_NEW - 2)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        wr16(m, c->es, (uint16_t)(c->di + 0x104), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x106), c->dx);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_TAIL - 2)), c->dx);

        push_local_address(m, c, LOC_BUF_131);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 0x11D;
        push16(m, c, c->ax);
        if (!call_0AF8_0A3F(m, c, 0x0600))
            return false;

        set_al(c, rd8(m, c->ds, PR_MONSTER_PICTURE_SLOT));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        wr8(m, c->es, (uint16_t)(c->di + 0xBF), get_al(c));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x104), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x106), c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x7F), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x81), c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0xC8), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0xCA), c->ax);

        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
        wr8(m, c->ds, PR_LOADED_MONSTER_COUNT, inc8(c, rd8(m, c->ds, PR_LOADED_MONSTER_COUNT)));

        if (!clone_list(m, c, LOC_LIST_C8, LOC_PREV_C8, 0xC8, 0x2A, 0x3F,
                        0x0663, 0x0689, 0x06BB, 0x06E1))
            return false;
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_HEAD_C8));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_HEAD_C8 - 2)));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_LIST_C8), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_LIST_C8 - 2)), c->dx);

        if (!clone_list(m, c, LOC_LIST_7F, LOC_PREV_7F, 0x7F, 0x05, 9,
                        0x0744, 0x0768, 0x0798, 0x07BC))
            return false;
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_HEAD_7F));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_HEAD_7F - 2)));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_LIST_7F), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_LIST_7F - 2)), c->dx);
    }
}

static void ovl_001c_0450(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0156);

    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_REC), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (LOC_SAVED_REC - 2)), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
    push_byte_arg(m, c, 3);
    if (!call_002B_002A(m, c, 0x0470))
        return;

    uint8_t g4435 = rd8(m, c->ds, PR_LOADED_MONSTER_COUNT);
    cmp8(c, g4435, 0x3F);
    if (g4435 < 0x3F) {
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_TAIL - 2)), c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NEW), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_NEW - 2)), c->ax);

        push_byte_arg(m, c, 1);
        if (!call_002B_0025(m, c, 0x0492))
            return;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_B1), get_al(c));
        push_byte_arg(m, c, get_al(c));
        push_local_address(m, c, LOC_FIRST);
        push_local_address(m, c, LOC_LIST_C8);
        push_local_address(m, c, LOC_LIST_7F);
        if (!call_002B_0039(m, c, 0x04AF))
            return;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_FIRST));
        push16(m, c, c->es);
        push16(m, c, c->di);
        push_local_address(m, c, LOC_BUF_131);
        c->ax = 0x11D;
        push16(m, c, c->ax);
        if (!call_0AF8_0A3F(m, c, 0x04C3))
            return;

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_LIST_C8));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_LIST_C8 - 2)));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_HEAD_C8), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_HEAD_C8 - 2)), c->dx);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_LIST_7F));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_LIST_7F - 2)));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_HEAD_7F), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_HEAD_7F - 2)), c->dx);

        push_byte_arg(m, c, 2);
        if (!call_002B_0025(m, c, 0x04EB))
            return;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT), get_al(c));
        cmp8(c, get_al(c), 0);
        if (get_al(c) == 0)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT), 1);

        push_byte_arg(m, c, 3);
        if (!call_002B_0025(m, c, 0x0500))
            return;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_B3), get_al(c));
        c->ax = rd16(m, c->ds, 0x5D96);
        c->dx = rd16(m, c->ds, 0x5D98);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_TAIL - 2)), c->dx);

        c->di = 0x044B;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        push_local_address(m, c, LOC_NAME);
        c->ax = 0x0C;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x0524))
            return;

        push_local_address(m, c, LOC_NAME);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_B3)));
        push_byte_arg(m, c, rd8(m, c->ds, PR_MONSTER_PICTURE_SLOT));
        if (!call_03E9_0034(m, c, 0x0537))
            return;

        for (;;) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
            c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x106)));
            if (c->ax == 0)
                break;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - (LOC_TAIL - 2)), c->dx);
        }

        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_FIRST));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_FIRST - 2)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        wr16(m, c->es, (uint16_t)(c->di + 0x104), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x106), c->dx);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TAIL), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_TAIL - 2)), c->dx);

        set_al(c, rd8(m, c->ds, PR_MONSTER_PICTURE_SLOT));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        wr8(m, c->es, (uint16_t)(c->di + 0xBF), get_al(c));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TAIL));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x104), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x106), c->ax);

        wr8(m, c->ds, PR_LOADED_MONSTER_COUNT, inc8(c, rd8(m, c->ds, PR_LOADED_MONSTER_COUNT)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));

        if (!spawn_copies(m, c))
            return;

        wr8(m, c->ds, PR_MONSTER_PICTURE_SLOT, inc8(c, rd8(m, c->ds, PR_MONSTER_PICTURE_SLOT)));
        wr8(m, c->ds, PR_HAS_MONSTER_LOAD_SINCE_RESET, 1);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_REC));
        c->dx = rd16(m, c->ss, (uint16_t)(c->bp - (LOC_SAVED_REC - 2)));
        wr16(m, c->ds, 0x5D92, c->ax);
        wr16(m, c->ds, 0x5D94, c->dx);
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_load_monsters_and_append_party_records, 0x0450u, ovl_001c_0450)
