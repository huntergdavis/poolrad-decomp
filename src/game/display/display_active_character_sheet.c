/* OVL_0077_004A, GAME.OVR unit 77h [004Ah,050Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0709, 0CAB)
DOS16_CALL_FAR(03F1, 0000)
DOS16_CALL_FAR(00BA, 1816)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 1073)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(0901)
DOS16_CALL_NEAR(050D)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(00BA, 10AD)
DOS16_CALL_NEAR(0608)
DOS16_CALL_FAR(00BA, 0442)
DOS16_CALL_FAR(03D0, 0034)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_ROW = 0x02,
    LOC_CUR_Y = 0x03,
    LOC_IDX = 0x05,
    LOC_LIST_IDX = 0x06,
    LOC_STR_106 = 0x106,
    LOC_HAS_PREV = 0x107,
    LOC_STR_10D = 0x10D,
    LOC_STR_10E = 0x10E,
    LOC_STR_207 = 0x207,
    LOC_STR_307 = 0x307
};

static bool copy_ds_table_str(machine *m, cpu *c, uint16_t field_off, uint16_t stride,
                              uint16_t base_off, uint16_t ret_ip)
{
    c->di = les(m, c, c->ds, 0x4716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + field_off)));
    cbw(c);
    c->dx = stride;
    mul16(c, c->dx);
    c->di = add16(c, c->ax, base_off);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    push_local_address_below(m, c, LOC_STR_106);
    c->ax = 0x00FF;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool draw_line_and_advance(machine *m, cpu *c, uint16_t field_off, uint16_t stride,
                                  uint16_t base_off, uint16_t r_b25, uint16_t r_626)
{
    if (!copy_ds_table_str(m, c, field_off, stride, base_off, r_b25))
        return false;
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_CUR_Y)));
    push_byte_arg(m, c, 3);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_106);
    if (!call_0709_0626(m, c, r_626))
        return false;

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_STR_106)));
    set_ah(c, 0);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_CUR_Y)));
    set_ah(c, 0);
    c->ax = add16(c, c->ax, c->dx);
    c->ax = inc16(c, c->ax);
    wr8(m, c->ss, frame_below(c, LOC_CUR_Y), get_al(c));
    return true;
}

static bool draw_stat_rows(machine *m, cpu *c)
{
    static const uint16_t label_offs[6] = { 0x0B, 0x10, 0x15, 0x1A, 0x1F, 0x24 };
    static const uint16_t r_b25[6] = { 0x022F, 0x024A, 0x0264, 0x027E, 0x0298, 0x02B2 };

    wr8(m, c->ss, frame_below(c, LOC_IDX), 0);
    for (;;) {
        uint8_t idx = rd8(m, c->ss, frame_below(c, LOC_IDX));
        set_al(c, idx);
        for (uint8_t k = 0; k < 6; k++) {
            cmp8(c, idx, k);
            if (idx == k)
                break;
        }
        if (idx < 6) {
            push_cs_pointer(m, c, label_offs[idx]);
            push_local_address_below(m, c, LOC_STR_106);
            c->ax = 0x00FF;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, r_b25[idx]))
                return false;
        }

        push_byte_arg(m, c, 1);
        set_al(c, rd8(m, c->ss, frame_below(c, LOC_IDX)));
        cbw(c);
        c->ax = add16(c, c->ax, 7);
        push16(m, c, c->ax);
        push_byte_arg(m, c, 0x0A);
        push_local_address_below(m, c, LOC_STR_106);
        if (!call_0709_0626(m, c, 0x02CB))
            return false;

        push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_IDX)));
        push_byte_arg(m, c, 0);
        if (!call_near_0901(m, c, 0x02D6))
            return false;

        idx = rd8(m, c->ss, frame_below(c, LOC_IDX));
        cmp8(c, idx, 5);
        if (idx == 5)
            break;
        wr8(m, c->ss, frame_below(c, LOC_IDX), inc8(c, idx));
    }
    return true;
}

static bool draw_level_list(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_below(c, LOC_HAS_PREV), 0);
    wr8(m, c->ss, frame_below(c, LOC_STR_106), 0);
    wr8(m, c->ss, frame_below(c, LOC_LIST_IDX), 0);

    for (;;) {
        set_al(c, rd8(m, c->ss, frame_below(c, LOC_LIST_IDX)));
        cbw(c);
        c->di = les(m, c, c->ds, 0x4716);
        c->di = add16(c, c->di, c->ax);
        int8_t val = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x96));
        cmp8(c, (uint8_t)val, 0);
        if (val > 0) {
            uint8_t has_prev = rd8(m, c->ss, frame_below(c, LOC_HAS_PREV));
            cmp8(c, has_prev, 0);
            if (has_prev != 0) {
                push_local_address_below(m, c, LOC_STR_207);
                push_local_address_below(m, c, LOC_STR_106);
                if (!call_0AF8_0B0B(m, c, 0x033E))
                    return false;
                push_cs_pointer(m, c, 0x2F);
                if (!call_0AF8_0B98(m, c, 0x0348))
                    return false;
                push_local_address_below(m, c, LOC_STR_106);
                c->ax = 0x00FF;
                push16(m, c, c->ax);
                if (!call_0AF8_0B25(m, c, 0x0357))
                    return false;
            }

            push_local_address_below(m, c, LOC_STR_307);
            push_local_address_below(m, c, LOC_STR_106);
            if (!call_0AF8_0B0B(m, c, 0x0368))
                return false;
            push_local_address_below(m, c, LOC_STR_207);
            set_al(c, rd8(m, c->ss, frame_below(c, LOC_LIST_IDX)));
            cbw(c);
            c->di = les(m, c, c->ds, 0x4716);
            c->di = add16(c, c->di, c->ax);
            push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x96)));
            if (!call_00BA_1037(m, c, 0x0383))
                return false;
            if (!call_0AF8_0B98(m, c, 0x0388))
                return false;
            push_local_address_below(m, c, LOC_STR_106);
            c->ax = 0x00FF;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x0397))
                return false;
            wr8(m, c->ss, frame_below(c, LOC_HAS_PREV), 1);
        }

        uint8_t idx = rd8(m, c->ss, frame_below(c, LOC_LIST_IDX));
        cmp8(c, idx, 7);
        if (idx == 7)
            break;
        wr8(m, c->ss, frame_below(c, LOC_LIST_IDX), inc8(c, idx));
    }

    push_byte_arg(m, c, 7);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_106);
    return call_0709_0626(m, c, 0x03B9);
}

static bool draw_equipment_slot(machine *m, cpu *c, uint16_t field_off, uint8_t label_col,
                                uint16_t str_neg, uint16_t cs_off,
                                uint16_t r_b0b, uint16_t r_626, uint16_t r_442)
{
    c->di = les(m, c, c->ds, 0x4716);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + field_off));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + field_off + 2)));
    if (c->ax == 0)
        return true;

    push_byte_arg(m, c, label_col);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, str_neg);
    push_cs_pointer(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    if (!call_0709_0626(m, c, r_626))
        return false;

    push16(m, c, rd16(m, c->ds, 0x4718));
    push16(m, c, rd16(m, c->ds, 0x4716));
    c->di = les(m, c, c->ds, 0x4716);
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + field_off + 2)));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + field_off)));
    push_byte_arg(m, c, 8);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 1);
    return call_00BA_0442(m, c, r_442);
}

static bool body(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ds, 0x4716, c->ax);
    wr16(m, c->ds, 0x4718, c->dx);

    if (!call_0709_0CAB(m, c, 0x0064))
        return false;
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0);
    if (!call_03F1_0000(m, c, 0x0078))
        return false;

    push16(m, c, rd16(m, c->ds, 0x4718));
    push16(m, c, rd16(m, c->ds, 0x4716));
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0);
    if (!call_00BA_1816(m, c, 0x008E))
        return false;

    c->di = les(m, c, c->ds, 0x4716);
    uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
    cmp8(c, b84, 0x7F);
    if (b84 > 0x7F) {
        c->di = les(m, c, c->ds, 0x4716);
        set_al(c, rd8(m, c->es, c->di));
        set_ah(c, 0);
        c->ax = add16(c, c->ax, 3);
        push16(m, c, c->ax);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0x0A);
        push_local_address_below(m, c, LOC_STR_10D);
        push_cs_pointer(m, c, 0);
        if (!call_0AF8_0B0B(m, c, 0x00BD))
            return false;
        if (!call_0709_0626(m, c, 0x00C2))
            return false;
    }

    wr8(m, c->ss, frame_below(c, LOC_CUR_Y), 1);
    if (!draw_line_and_advance(m, c, 0x9E, 7, 0x0FEC, 0x00EC, 0x0101))
        return false;
    if (!draw_line_and_advance(m, c, 0x2E, 0x0A, 0x0F03, 0x0139, 0x014E))
        return false;

    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_CUR_Y)));
    push_byte_arg(m, c, 3);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_307);
    push_cs_pointer(m, c, 6);
    if (!call_0AF8_0B0B(m, c, 0x017B))
        return false;
    push_local_address_below(m, c, LOC_STR_207);
    c->di = les(m, c, c->ds, 0x4716);
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x30)));
    if (!call_00BA_1073(m, c, 0x018E))
        return false;
    if (!call_0AF8_0B98(m, c, 0x0193))
        return false;
    if (!call_0709_0626(m, c, 0x0198))
        return false;

    if (!copy_ds_table_str(m, c, 0xA0, 0x11, 0x0F53, 0x01BE))
        return false;
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 4);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_106);
    if (!call_0709_0626(m, c, 0x01D2))
        return false;

    if (!copy_ds_table_str(m, c, 0x2F, 0x1B, 0x0D38, 0x01F7))
        return false;
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 5);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_106);
    if (!call_0709_0626(m, c, 0x020B))
        return false;

    if (!draw_stat_rows(m, c))
        return false;
    if (!call_near_050D(m, c, 0x02E3))
        return false;

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_10D);
    push_cs_pointer(m, c, 0x29);
    if (!call_0AF8_0B0B(m, c, 0x02FC))
        return false;
    if (!call_0709_0626(m, c, 0x0301))
        return false;

    if (!draw_level_list(m, c))
        return false;

    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_307);
    push_cs_pointer(m, c, 0x31);
    if (!call_0AF8_0B0B(m, c, 0x03D2))
        return false;
    push_local_address_below(m, c, LOC_STR_207);
    c->di = les(m, c, c->ds, 0x4716);
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xAE)));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0xAC)));
    if (!call_00BA_10AD(m, c, 0x03EB))
        return false;
    if (!call_0AF8_0B98(m, c, 0x03F0))
        return false;
    if (!call_0709_0626(m, c, 0x03F5))
        return false;

    if (!call_near_0608(m, c, 0x03F9))
        return false;

    wr8(m, c->ss, frame_below(c, LOC_ROW), 0x14);
    if (!draw_equipment_slot(m, c, 0xCC, 1, LOC_STR_10E, 0x36, 0x0427, 0x042C, 0x0454))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_ROW), inc8(c, rd8(m, c->ss, frame_below(c, LOC_ROW))));
    if (!draw_equipment_slot(m, c, 0xD4, 2, LOC_STR_10D, 0x3D, 0x0481, 0x0486, 0x04AE))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_ROW), inc8(c, rd8(m, c->ss, frame_below(c, LOC_ROW))));

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_10E);
    push_cs_pointer(m, c, 0x43);
    if (!call_0AF8_0B0B(m, c, 0x04CB))
        return false;
    if (!call_0709_0626(m, c, 0x04D0))
        return false;

    push_byte_arg(m, c, 8);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    push_byte_arg(m, c, 0x0A);
    c->di = les(m, c, c->ds, 0x4716);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)));
    cbw(c);
    c->dx = 0x000D;
    mul16(c, c->dx);
    c->di = add16(c, c->ax, 0x1047);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0709_0626(m, c, 0x04F6))
        return false;

    uint8_t f = rd8(m, c->ds, 0x49F5);
    cmp8(c, f, 0);
    if (f != 0) {
        uint8_t b = rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER);
        cmp8(c, b, 3);
        if (b == 3)
            return call_03D0_0034(m, c, 0x0509);
    }
    return true;
}

static void ovl_0077_004a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0308);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_display_active_character_sheet, 0x004Au, ovl_0077_004a)
