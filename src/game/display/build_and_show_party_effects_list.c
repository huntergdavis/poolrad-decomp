/* OVL_006A_0FBC, GAME.OVR unit 6Ah [0FBCh,13D1h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0E37)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_FAR(03C5, 0043)
DOS16_CALL_FAR(00BA, 27D9)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_NODE_OFF = 0x04,
    LOC_NODE_SEG = 0x02,
    LOC_HEAD_OFF = 0x08,
    LOC_HEAD_SEG = 0x06,
    LOC_CUR_OFF = 0x0C,
    LOC_CUR_SEG = 0x0A,
    LOC_OUTER_OFF = 0x10,
    LOC_OUTER_SEG = 0x0E,
    LOC_ITEM_TYPE = 0x11,
    LOC_TBL_IDX = 0x12,
    LOC_COUNT = 0x13,
    LOC_FOUND = 0x15,
    LOC_MATCH = 0x16,
    LOC_ARG_17 = 0x17,
    LOC_STR_40 = 0x40,
    LOC_ARG_42 = 0x42,
    LOC_RES_43 = 0x43,
    LOC_STR_44 = 0x44,
    LOC_STR_45 = 0x45,
    LOC_STR_4B = 0x4B,
    LOC_STR_57 = 0x57,
    LOC_STR_143 = 0x143,
    LOC_STR_243 = 0x243
};

static bool copy_cs_to_40(machine *m, cpu *c, uint16_t cs_off, uint16_t ret_ip)
{
    push_cs_pointer(m, c, cs_off);
    push_local_address_below(m, c, LOC_STR_40);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool is_table_item_type(uint8_t t)
{
    if (t == 1 || t == 2 || t == 5)
        return true;
    if (t >= 8 && t <= 0x0E)
        return true;
    if (t == 0x10 || t == 0x11)
        return true;
    if (t >= 0x13 && t <= 0x19)
        return true;
    if (t == 0x1C || t == 0x1D)
        return true;
    if (t >= 0x20 && t <= 0x22)
        return true;
    if (t >= 0x24 && t <= 0x27)
        return true;
    if (t == 0x29 || t == 0x2A || t == 0x2D || t == 0x2E || t == 0x31)
        return true;
    if (t >= 0x33 && t <= 0x35)
        return true;
    return false;
}

static bool resolve_item_name(machine *m, cpu *c, uint8_t type)
{
    if (is_table_item_type(type)) {
        wr8(m, c->ss, frame_below(c, LOC_TBL_IDX), 1);
        wr8(m, c->ss, frame_below(c, LOC_FOUND), 0);
        for (;;) {
            uint8_t idx = rd8(m, c->ss, frame_below(c, LOC_TBL_IDX));
            cmp8(c, idx, 0x38);
            if (idx > 0x38)
                break;
            uint8_t found = rd8(m, c->ss, frame_below(c, LOC_FOUND));
            cmp8(c, found, 0);
            if (found != 0)
                break;

            set_al(c, idx);
            set_ah(c, 0);
            c->di = c->ax;
            set_cl(c, 4);
            c->di = shl16(c, c->di, get_cl(c));
            uint8_t entry = rd8(m, c->ds, (uint16_t)(c->di + 0x3204));
            set_al(c, entry);
            cmp8(c, entry, type);
            if (entry == type) {
                set_al(c, idx);
                set_ah(c, 0);
                c->dx = 0x0029;
                mul16(c, c->dx);
                c->di = add16(c, c->ax, 0x28E9);
                push16(m, c, c->ds);
                push16(m, c, c->di);
                push_local_address_below(m, c, LOC_STR_40);
                c->ax = 0x0028;
                push16(m, c, c->ax);
                if (!call_0AF8_0B25(m, c, 0x1102))
                    return false;
                wr8(m, c->ss, frame_below(c, LOC_FOUND), 1);
            } else {
                wr8(m, c->ss, frame_below(c, LOC_TBL_IDX), inc8(c, idx));
            }
        }

        uint8_t found = rd8(m, c->ss, frame_below(c, LOC_FOUND));
        cmp8(c, found, 0);
        if (found == 0) {
            push_local_address_below(m, c, LOC_STR_243);
            push_cs_pointer(m, c, 0x0EC0);
            if (!call_0AF8_0B0B(m, c, 0x1123))
                return false;
            push_local_address_below(m, c, LOC_STR_143);
            push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ITEM_TYPE)));
            if (!call_00BA_1037(m, c, 0x1132))
                return false;
            if (!call_0AF8_0B98(m, c, 0x1137))
                return false;
            push_local_address_below(m, c, LOC_STR_40);
            c->ax = 0x0028;
            push16(m, c, c->ax);
            return call_0AF8_0B25(m, c, 0x1145);
        }
        return true;
    }

    static const struct { uint8_t type; uint16_t cs_off; uint16_t ret_ip; } map[14] = {
        { 0x04, 0x0EC8, 0x115F },
        { 0x07, 0x0EE9, 0x1179 },
        { 0x1B, 0x0F0F, 0x1193 },
        { 0x1F, 0x0F1C, 0x11AD },
        { 0x23, 0x0F25, 0x11C7 },
        { 0x2C, 0x0F2C, 0x11E1 },
        { 0x32, 0x0F3A, 0x11FB },
        { 0x36, 0x0F50, 0x1215 },
        { 0x37, 0x0F59, 0x122F },
        { 0x3B, 0x0F62, 0x1249 },
        { 0x3D, 0x0F6F, 0x1262 },
        { 0x47, 0x0F7F, 0x127B },
        { 0x48, 0x0F89, 0x1294 },
        { 0x59, 0x0F95, 0x12AD }
    };
    for (int i = 0; i < 14; i++) {
        cmp8(c, type, map[i].type);
        if (type == map[i].type)
            return copy_cs_to_40(m, c, map[i].cs_off, map[i].ret_ip);
    }
    wr8(m, c->ss, frame_below(c, LOC_MATCH), 0);
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->ax = 0x002E;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x0FCC))
        return false;
    wr16(m, c->ss, frame_below(c, LOC_HEAD_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_HEAD_SEG), c->dx);
    wr16(m, c->ss, frame_below(c, LOC_CUR_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_CUR_SEG), c->dx);

    c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
    wr8(m, c->es, (uint16_t)(c->di + 0x29), 0);
    push_cs_pointer(m, c, 0x0EBE);
    c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0FF9))
        return false;

    c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->ax);

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, frame_below(c, LOC_OUTER_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_OUTER_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_below(c, LOC_OUTER_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, LOC_OUTER_SEG)));
        if (c->ax == 0)
            break;

        wr8(m, c->ss, frame_below(c, LOC_COUNT), 0);
        push_byte_arg(m, c, 1);
        c->di = les(m, c, c->ss, frame_below(c, LOC_OUTER_OFF));
        push16(m, c, c->es);
        push16(m, c, c->di);
        push16(m, c, c->bp);
        if (!call_near_0E37(m, c, 0x102F))
            return false;

        c->di = les(m, c, c->ss, frame_below(c, LOC_OUTER_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x7F));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x81));
        wr16(m, c->ss, frame_below(c, LOC_NODE_OFF), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_NODE_SEG), c->dx);

        for (;;) {
            c->ax = rd16(m, c->ss, frame_below(c, LOC_NODE_OFF));
            c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, LOC_NODE_SEG)));
            if (c->ax == 0)
                break;

            wr8(m, c->ss, frame_below(c, LOC_MATCH), 1);
            c->di = les(m, c, c->ss, frame_below(c, LOC_NODE_OFF));
            set_al(c, rd8(m, c->es, c->di));
            wr8(m, c->ss, frame_below(c, LOC_ITEM_TYPE), get_al(c));

            if (!resolve_item_name(m, c, get_al(c)))
                return false;

            uint8_t match = rd8(m, c->ss, frame_below(c, LOC_MATCH));
            cmp8(c, match, 0);
            if (match != 0) {
                wr8(m, c->ss, frame_below(c, LOC_COUNT), inc8(c, rd8(m, c->ss, frame_below(c, LOC_COUNT))));
                push_byte_arg(m, c, 0);
                push_local_address_below(m, c, LOC_STR_143);
                push_cs_pointer(m, c, 0x0EBE);
                if (!call_0AF8_0B0B(m, c, 0x12CF))
                    return false;
                push_local_address_below(m, c, LOC_STR_40);
                if (!call_0AF8_0B98(m, c, 0x12D9))
                    return false;
                push16(m, c, c->bp);
                if (!call_near_0E37(m, c, 0x12DE))
                    return false;
            }

            c->di = les(m, c, c->ss, frame_below(c, LOC_NODE_OFF));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 5));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 7));
            wr16(m, c->ss, frame_below(c, LOC_NODE_OFF), c->ax);
            wr16(m, c->ss, frame_below(c, LOC_NODE_SEG), c->dx);
        }

        uint8_t cnt = rd8(m, c->ss, frame_below(c, LOC_COUNT));
        cmp8(c, cnt, 0);
        if (cnt == 0) {
            push_byte_arg(m, c, 0);
            push_local_address_below(m, c, LOC_STR_57);
            push_cs_pointer(m, c, 0x0F9F);
            if (!call_0AF8_0B0B(m, c, 0x130A))
                return false;
            push16(m, c, c->bp);
            if (!call_near_0E37(m, c, 0x130F))
                return false;
        }

        push_byte_arg(m, c, 0);
        push_local_address_below(m, c, LOC_STR_45);
        push_cs_pointer(m, c, 0x0EBE);
        if (!call_0AF8_0B0B(m, c, 0x1321))
            return false;
        push16(m, c, c->bp);
        if (!call_near_0E37(m, c, 0x1326))
            return false;

        c->di = les(m, c, c->ss, frame_below(c, LOC_OUTER_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, frame_below(c, LOC_OUTER_OFF), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_OUTER_SEG), c->dx);
    }

    wr8(m, c->ss, frame_below(c, LOC_ARG_17), 1);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, frame_below(c, LOC_ARG_42), c->ax);

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_4B);
    push_cs_pointer(m, c, 0x0FB3);
    if (!call_0AF8_0B0B(m, c, 0x1366))
        return false;
    if (!call_03F1_02E8(m, c, 0x136B))
        return false;

    push_local_address_below(m, c, LOC_STR_44);
    push_cs_pointer(m, c, 0x0FBB);
    if (!call_0AF8_0B0B(m, c, 0x137A))
        return false;
    push_local_address_below(m, c, LOC_STR_45);
    push_cs_pointer(m, c, 0x0FBB);
    if (!call_0AF8_0B0B(m, c, 0x1389))
        return false;

    push_byte_arg(m, c, 0x0B);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 4);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_HEAD_SEG)));
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_HEAD_OFF)));
    push_byte_arg(m, c, 1);
    push_local_address_below(m, c, LOC_ARG_17);
    push_local_address_below(m, c, LOC_ARG_42);
    push_local_address_below(m, c, LOC_CUR_OFF);
    if (!call_03C5_0034(m, c, 0x13BB))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_RES_43), get_al(c));

    push_local_address_below(m, c, LOC_HEAD_OFF);
    if (!call_03C5_0043(m, c, 0x13C8))
        return false;
    return call_00BA_27D9(m, c, 0x13CD);
}

static void ovl_006a_0fbc(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0244);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_build_and_show_party_effects_list, 0x0FBCu, ovl_006a_0fbc)
