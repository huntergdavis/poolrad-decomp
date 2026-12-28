/* OVL_001C_1EF8, GAME.OVR unit 1Ch [1EF8h,25A8h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 0093)
DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(002B, 003E)
DOS16_CALL_FAR(002B, 0048)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(002B, 0061)
DOS16_CALL_FAR(002B, 0052)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0DD3)

/* Stack frame offsets below bp (use as (uint16_t)(c->bp - disp)). */
enum {
    LOC_CHOICE    = 0x001,
    LOC_MODES     = 0x006,
    LOC_TEXT_BUF  = 0x406,
    LOC_VAL_407   = 0x407,
    LOC_VAL_408   = 0x408,
    LOC_IDX       = 0x409,
    LOC_VAL_40A   = 0x40A,
    LOC_VAL_40B   = 0x40B,
    LOC_REPEAT    = 0x40C,
    LOC_HAS_TEXT  = 0x40D,
    LOC_FLAG_40E  = 0x40E,
    LOC_MENU_BUF  = 0x437,
    LOC_MENU_ARG  = 0x439,
    LOC_MODE      = 0x43A,
    LOC_SCAN      = 0x43B,
    LOC_HANDLE    = 0x43D,
    LOC_MSG_44E   = 0x44E,
    LOC_MSG_450   = 0x450,
    FRAME_SIZE    = 0x450
};

/* Global addresses in DS. */
enum {
    DS_49D2 = 0x49D2,
    DS_49D6 = 0x49D6,
    DS_5E24 = 0x5E24,
    DS_5E25 = 0x5E25,
    DS_6F81 = 0x6F81,
    DS_6F82 = 0x6F82,
    DS_6FC8 = 0x6FC8,
    DS_7049 = 0x7049,
    DS_7089 = 0x7089,
    DS_84C8 = 0x84C8,
    DS_84E1 = 0x84E1,
    DS_84E9 = 0x84E9
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool copy_str(machine *m, cpu *c, uint16_t src_seg, uint16_t src_off,
                     uint16_t dst_seg, uint16_t dst_off, uint16_t max_len, uint16_t ret_ip)
{
    push_ptr(m, c, src_seg, src_off);
    push_ptr(m, c, dst_seg, dst_off);
    c->ax = max_len;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool call_with_handle(machine *m, cpu *c, uint16_t code, uint16_t ret_ip)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_HANDLE)));
    c->ax = code ? code : xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    return call_002B_0052(m, c, ret_ip);
}

static bool update_display(machine *m, cpu *c, uint16_t ret_ip)
{
    push_byte_arg(m, c, rd8(m, c->ds, DS_6F81));
    push_byte_arg(m, c, rd8(m, c->ds, DS_6F82));
    c->di = les(m, c, c->ds, DS_49D6);
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x582)));
    push_ptr(m, c, c->ds, DS_84C8);
    return call_002B_0048(m, c, ret_ip);
}

static bool show_cs_msg(machine *m, cpu *c, uint16_t local_off, uint16_t cs_off,
                        uint16_t ret_copy, uint16_t ret_show)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - local_off));
    push_ptr(m, c, c->cs, cs_off);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;
    return call_0709_0768(m, c, ret_show);
}

static bool dec_and_update(machine *m, cpu *c, uint16_t ret_ip)
{
    c->di = les(m, c, c->ds, DS_49D6);
    uint16_t addr = (uint16_t)(c->di + 0x582);
    wr16(m, c->es, addr, dec16(c, rd16(m, c->es, addr)));
    return update_display(m, c, ret_ip);
}

static bool init_state(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_84E9, 1);
    wr8(m, c->ds, PR_IS_MESSAGE_AREA_CLEARED, 0);
    wr8(m, c->ds, PR_IS_GLYPH_DELAY_ENABLED, 1);

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_VAL_40A));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_VAL_40B));
    if (!call_002B_0093(m, c, 0x1F1F))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_MENU_ARG), 0);
    push_byte_arg(m, c, 0x0E);
    if (!call_002B_002A(m, c, 0x1F2C))
        return false;

    push_byte_arg(m, c, 1);
    if (!call_002B_0025(m, c, 0x1F34))
        return false;
    wr8(m, c->ds, DS_6F81, get_al(c));

    push_byte_arg(m, c, 2);
    if (!call_002B_0025(m, c, 0x1F3F))
        return false;
    c->di = les(m, c, c->ds, DS_49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x580), c->ax);

    push_byte_arg(m, c, 3);
    if (!call_002B_0025(m, c, 0x1F50))
        return false;
    wr8(m, c->ds, DS_6F82, get_al(c));

    push_byte_arg(m, c, rd8(m, c->ds, DS_7089));
    push_byte_arg(m, c, rd8(m, c->ds, DS_7049));
    if (!call_002B_004D(m, c, 0x1F60))
        return false;
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_HANDLE), c->ax);

    /* Load 5 mode bytes from call_002B_0025(5..9). */
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 5);
        push16(m, c, c->ax);
        if (!call_002B_0025(m, c, 0x1F7E))
            return false;
        set_dl(c, get_al(c));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        wr8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_MODES), get_dl(c));
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        cmp8(c, idx, 4);
        if (idx == 4)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, idx));
    }

    /* Copy 3 strings of 255 bytes each from DS:6FC8 + i*256. */
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_cl(c, 8);
        c->di = shl16(c, c->di, get_cl(c));
        c->di = add16(c, c->di, DS_6FC8);
        push16(m, c, c->ds);
        push16(m, c, c->di);

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_cl(c, 8);
        c->di = shl16(c, c->di, get_cl(c));
        c->di = (uint16_t)(c->bp + c->di - LOC_TEXT_BUF);
        push16(m, c, c->ss);
        push16(m, c, c->di);

        c->ax = 0x00FF;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x1FCA))
            return false;

        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        cmp8(c, idx, 3);
        if (idx == 3)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, idx));
    }

    push_byte_arg(m, c, 0x0D);
    if (!call_002B_0025(m, c, 0x1FD9))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_407), get_al(c));

    push_byte_arg(m, c, 0x0E);
    if (!call_002B_0025(m, c, 0x1FE5))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_408), get_al(c));

    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
    if (!call_002B_003E(m, c, 0x1FFA))
        return false;
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, DS_49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x582), c->ax);

    c->di = les(m, c, c->ds, DS_49D6);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x580));
    c->di = les(m, c, c->ds, DS_49D6);
    uint16_t cur = rd16(m, c->es, (uint16_t)(c->di + 0x582));
    cmp16(c, c->ax, cur);
    if (c->ax < cur) {
        c->di = les(m, c, c->ds, DS_49D6);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x580));
        c->di = les(m, c, c->ds, DS_49D6);
        wr16(m, c->es, (uint16_t)(c->di + 0x582), c->ax);
    }

    return update_display(m, c, 0x2047);
}

static bool pick_text(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_49D6);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x582));
    cmp16(c, c->ax, 0);
    if (c->ax == 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), 1);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_cl(c, 8);
            c->di = shl16(c, c->di, get_cl(c));
            uint16_t src = (uint16_t)(c->bp + c->di - LOC_TEXT_BUF);
            if (!copy_str(m, c, c->ss, src, c->ss, (uint16_t)(c->bp - LOC_TEXT_BUF), 0xFF, 0x20A7))
                return false;
            uint8_t next = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), next);
            uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TEXT_BUF));
            cmp8(c, len, 0);
            if (len != 0)
                break;
            cmp8(c, next, 3);
            if (next > 3)
                break;
        }
        return true;
    }

    cmp16(c, c->ax, 1);
    if (c->ax == 1) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), 2);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_cl(c, 8);
            c->di = shl16(c, c->di, get_cl(c));
            uint16_t src = (uint16_t)(c->bp + c->di - LOC_TEXT_BUF);
            if (!copy_str(m, c, c->ss, src, c->ss, (uint16_t)(c->bp - LOC_TEXT_BUF), 0xFF, 0x20E7))
                return false;
            uint8_t next = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), next);
            cmp8(c, next, 3);
            if (next > 3) {
                next = 1;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), next);
            }
            uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TEXT_BUF));
            cmp8(c, len, 0);
            if (len != 0)
                break;
            cmp8(c, next, 2);
            if (next == 2)
                break;
        }
        return true;
    }

    cmp16(c, c->ax, 2);
    if (c->ax == 2) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), 3);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_cl(c, 8);
            c->di = shl16(c, c->di, get_cl(c));
            uint16_t src = (uint16_t)(c->bp + c->di - LOC_TEXT_BUF);
            if (!copy_str(m, c, c->ss, src, c->ss, (uint16_t)(c->bp - LOC_TEXT_BUF), 0xFF, 0x2132))
                return false;
            uint8_t next = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN)));
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), next);
            cmp8(c, next, 3);
            if (next > 3) {
                next = 1;
                wr8(m, c->ss, (uint16_t)(c->bp - LOC_SCAN), next);
            }
            uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TEXT_BUF));
            cmp8(c, len, 0);
            if (len != 0)
                break;
            cmp8(c, next, 3);
            if (next == 3)
                break;
        }
    }
    return true;
}

static bool has_valid_target(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_49D6);
    uint16_t v1 = rd16(m, c->es, (uint16_t)(c->di + 0x582));
    cmp16(c, v1, 0);
    if (v1 == 0)
        return false;
    c->di = les(m, c, c->ds, DS_49D2);
    uint16_t v2 = rd16(m, c->es, (uint16_t)(c->di + 0x1CC));
    cmp16(c, v2, 0);
    return v2 != 0;
}

static bool prompt_choice(machine *m, cpu *c)
{
    uint8_t b84e0 = rd8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST);
    cmp8(c, b84e0, 0);
    if (b84e0 == 0) {
        set_al(c, 0);
    } else {
        uint8_t b84e1 = rd8(m, c->ds, DS_84E1);
        cmp8(c, b84e1, 0);
        set_al(c, b84e1 == 0 ? 0 : 1);
    }
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_40E), get_al(c));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TEXT), 1);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_REPEAT), 0);
    wr8(m, c->ds, DS_5E24, 1);
    wr8(m, c->ds, DS_5E25, 0x11);

    if (!pick_text(m, c))
        return false;

    uint8_t len = rd8(m, c->ss, (uint16_t)(c->bp - LOC_TEXT_BUF));
    cmp8(c, len, 0);
    if (len == 0)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TEXT), 0);

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_TEXT)));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TEXT_BUF));
    if (!call_0709_0768(m, c, 0x217B))
        return false;

    if (!has_valid_target(m, c)) {
        if (!copy_str(m, c, c->cs, 0x1E9B, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF), 0x28, 0x21A7))
            return false;
    } else {
        if (!copy_str(m, c, c->cs, 0x1EB7, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF), 0x28, 0x21BD))
            return false;
    }

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_ARG));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_40E)));
    if (!call_002B_0061(m, c, 0x21DF))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE), get_al(c));
    if (!has_valid_target(m, c)) {
        uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE));
        cmp8(c, ch, 3);
        if (ch == 3)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE), 4);
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOC_MODES)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_MODE), get_al(c));
    return true;
}

static bool handle_mode_0(machine *m, cpu *c)
{
    uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE));
    cmp8(c, ch, 2);
    if (ch != 2)
        return call_with_handle(m, c, 1, 0x222D);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_40B)));
    uint8_t v407 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_407));
    cmp8(c, get_al(c), v407);
    if (get_al(c) >= v407)
        return call_with_handle(m, c, 2, 0x2246);
    return call_with_handle(m, c, 1, 0x2255);
}

static bool handle_mode_1(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE)));
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0)
        return call_with_handle(m, c, 1, 0x2273);

    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REPEAT), 1);
        return show_cs_msg(m, c, LOC_MSG_44E, 0x1ED4, 0x22A1, 0x22A6);
    }

    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2)
        return call_with_handle(m, c, 2, 0x22BA);

    cmp8(c, get_al(c), 3);
    if (get_al(c) == 3) {
        c->di = les(m, c, c->ds, DS_49D6);
        uint16_t count = rd16(m, c->es, (uint16_t)(c->di + 0x582));
        cmp16(c, count, 0);
        if (count != 0) {
            if (!dec_and_update(m, c, 0x22F2))
                return false;
        } else {
            if (!show_cs_msg(m, c, LOC_MSG_44E, 0x1ED4, 0x2316, 0x231B))
                return false;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REPEAT), 1);
        return true;
    }

    cmp8(c, get_al(c), 4);
    if (get_al(c) == 4) {
        c->di = les(m, c, c->ds, DS_49D6);
        uint16_t count = rd16(m, c->es, (uint16_t)(c->di + 0x582));
        cmp16(c, count, 0);
        if (count == 0)
            return call_with_handle(m, c, 3, 0x233F);
        if (!dec_and_update(m, c, 0x2366))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REPEAT), 1);
    }
    return true;
}

static bool handle_mode_2(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE)));
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_408)));
        uint8_t v40a = rd8(m, c->ss, (uint16_t)(c->bp - LOC_VAL_40A));
        cmp8(c, get_al(c), v40a);
        if (get_al(c) <= v40a)
            return call_with_handle(m, c, 1, 0x23D2);
        if (!call_with_handle(m, c, 0, 0x2392))
            return false;
        wr8(m, c->ds, DS_5E24, 1);
        wr8(m, c->ds, DS_5E25, 0x11);
        return show_cs_msg(m, c, LOC_MSG_450, 0x1EE5, 0x23BE, 0x23C3);
    }

    cmp8(c, get_al(c), 1);
    if (get_al(c) < 1)
        return true;
    cmp8(c, get_al(c), 4);
    if (get_al(c) > 4)
        return true;

    if (!call_with_handle(m, c, 0, 0x23E8))
        return false;
    wr8(m, c->ds, DS_5E24, 1);
    wr8(m, c->ds, DS_5E25, 0x11);
    return show_cs_msg(m, c, LOC_MSG_450, 0x1EE5, 0x2414, 0x2419);
}

static bool handle_mode_3(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE)));
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0)
        return call_with_handle(m, c, 1, 0x2437);

    cmp8(c, get_al(c), 1);
    if (get_al(c) != 1)
        cmp8(c, get_al(c), 3);
    if (get_al(c) == 1 || get_al(c) == 3) {
        c->di = les(m, c, c->ds, DS_49D6);
        uint16_t count = rd16(m, c->es, (uint16_t)(c->di + 0x582));
        cmp16(c, count, 0);
        if (count != 0) {
            if (!dec_and_update(m, c, 0x2473))
                return false;
        } else {
            if (!show_cs_msg(m, c, LOC_MSG_44E, 0x1ED4, 0x2497, 0x249C))
                return false;
        }
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REPEAT), 1);
        return true;
    }

    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2)
        return call_with_handle(m, c, 2, 0x24B4);

    cmp8(c, get_al(c), 4);
    if (get_al(c) == 4) {
        c->di = les(m, c, c->ds, DS_49D6);
        uint16_t count = rd16(m, c->es, (uint16_t)(c->di + 0x582));
        cmp16(c, count, 0);
        if (count == 0)
            return call_with_handle(m, c, 3, 0x24D3);
        if (!dec_and_update(m, c, 0x24FA))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REPEAT), 1);
    }
    return true;
}

static bool handle_mode_4(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE)));
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0)
        return call_with_handle(m, c, 1, 0x2519);

    cmp8(c, get_al(c), 1);
    if (get_al(c) != 1) {
        cmp8(c, get_al(c), 3);
        if (get_al(c) != 3)
            cmp8(c, get_al(c), 4);
    }
    if (get_al(c) == 1 || get_al(c) == 3 || get_al(c) == 4) {
        c->di = les(m, c, c->ds, DS_49D6);
        uint16_t count = rd16(m, c->es, (uint16_t)(c->di + 0x582));
        cmp16(c, count, 0);
        if (count == 0)
            return call_with_handle(m, c, 3, 0x2540);
        if (!dec_and_update(m, c, 0x2567))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_REPEAT), 1);
        return true;
    }

    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2)
        return call_with_handle(m, c, 2, 0x257F);
    return true;
}

static bool body(machine *m, cpu *c)
{
    if (!init_state(m, c))
        return false;

    for (;;) {
        if (!prompt_choice(m, c))
            return false;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_MODE)));
        cmp8(c, get_al(c), 0);
        if (get_al(c) == 0) {
            if (!handle_mode_0(m, c))
                return false;
        } else {
            cmp8(c, get_al(c), 1);
            if (get_al(c) == 1) {
                if (!handle_mode_1(m, c))
                    return false;
            } else {
                cmp8(c, get_al(c), 2);
                if (get_al(c) == 2) {
                    if (!handle_mode_2(m, c))
                        return false;
                } else {
                    cmp8(c, get_al(c), 3);
                    if (get_al(c) == 3) {
                        if (!handle_mode_3(m, c))
                            return false;
                    } else {
                        cmp8(c, get_al(c), 4);
                        if (get_al(c) == 4) {
                            if (!handle_mode_4(m, c))
                                return false;
                        }
                    }
                }
            }
        }

        uint8_t rep = rd8(m, c->ss, (uint16_t)(c->bp - LOC_REPEAT));
        cmp8(c, rep, 0);
        if (rep == 0)
            break;
    }

    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0x18);
    push_byte_arg(m, c, 0x27);
    push_byte_arg(m, c, 0x18);
    if (!call_0709_0DD3(m, c, 0x259A))
        return false;

    wr8(m, c->ds, PR_IS_GLYPH_DELAY_ENABLED, 0);
    wr8(m, c->ds, DS_84E9, 0);
    return true;
}

static void ovl_001c_1ef8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ecl_run_encounter_choice_loop, 0x1EF8u, ovl_001c_1ef8)
