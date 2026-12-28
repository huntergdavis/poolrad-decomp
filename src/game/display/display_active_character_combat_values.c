/* OVL_0077_0608, GAME.OVR unit 77h [0608h,08F8h).
 * Written by Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(00BA, 08EF)
DOS16_CALL_FAR(00BA, 0973)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 1073)
DOS16_CALL_FAR(00BA, 2199)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_REC_OFF = 0x04,
    LOC_REC_SEG = 0x02,
    LOC_ROW = 0x05,
    LOC_COL = 0x06,
    LOC_SPEED = 0x07,
    LOC_STR_30 = 0x30,
    LOC_BUF_34 = 0x34,
    LOC_STR_3B = 0x3B,
    LOC_STR_3D = 0x3D,
    LOC_STR_40 = 0x40,
    LOC_STR_43 = 0x43,
    LOC_STR_46 = 0x46,
    LOC_STR_134 = 0x134,
    LOC_STR_234 = 0x234
};

static void push_rec(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_REC_SEG)));
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_REC_OFF)));
}

static bool draw_cs_label(machine *m, cpu *c, uint8_t col, uint8_t row,
                          uint16_t str_neg, uint16_t cs_off,
                          uint16_t r_b0b, uint16_t r_626)
{
    push_byte_arg(m, c, col);
    push_byte_arg(m, c, row);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, str_neg);
    push_cs_pointer(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    return call_0709_0626(m, c, r_626);
}

static bool body(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x5D92);
    c->dx = rd16(m, c->ds, 0x5D94);
    wr16(m, c->ss, frame_below(c, LOC_REC_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_REC_SEG), c->dx);

    push_rec(m, c);
    if (!call_00BA_0BB8(m, c, 0x0627))
        return false;

    wr8(m, c->ss, frame_below(c, LOC_ROW), 0x11);
    if (!draw_cs_label(m, c, 1, 0x11, LOC_STR_3B, 0x05BE, 0x0644, 0x0649))
        return false;

    push_rec(m, c);
    push_byte_arg(m, c, 4);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    if (!call_00BA_08EF(m, c, 0x065B))
        return false;

    push_byte_arg(m, c, 1);
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_3B);
    push_cs_pointer(m, c, 0x05C5);
    if (!call_0AF8_0B0B(m, c, 0x0677))
        return false;
    if (!call_0709_0626(m, c, 0x067C))
        return false;

    push_rec(m, c);
    push_byte_arg(m, c, 4);
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_00BA_0973(m, c, 0x0694))
        return false;

    wr8(m, c->ss, frame_below(c, LOC_COL), 8);
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    if (!draw_cs_label(m, c, get_al(c), rd8(m, c->ss, frame_below(c, LOC_ROW)),
                       LOC_STR_3D, 0x05CC, 0x06B5, 0x06BA))
        return false;

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 7);
    push16(m, c, c->ax);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    push_byte_arg(m, c, 0x0A);
    push_local_address_below(m, c, LOC_STR_134);
    c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x0110)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    c->ax = sub16(c, 0x003C, c->dx);
    push16(m, c, c->ax);
    if (!call_00BA_1037(m, c, 0x06E7))
        return false;
    if (!call_0709_0626(m, c, 0x06EC))
        return false;

    push_local_address_below(m, c, LOC_STR_134);
    c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x0115)));
    if (!call_00BA_1037(m, c, 0x0700))
        return false;
    push_cs_pointer(m, c, 0x05D5);
    if (!call_0AF8_0B98(m, c, 0x070A))
        return false;
    push_local_address_below(m, c, LOC_STR_234);
    c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x0117)));
    if (!call_00BA_1037(m, c, 0x071E))
        return false;
    if (!call_0AF8_0B98(m, c, 0x0723))
        return false;
    push_local_address_below(m, c, LOC_STR_30);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0731))
        return false;

    c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
    int8_t mod = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x0119));
    cmp8(c, (uint8_t)mod, 0);
    if (mod > 0) {
        push_local_address_below(m, c, LOC_STR_134);
        push_local_address_below(m, c, LOC_STR_30);
        if (!call_0AF8_0B0B(m, c, 0x074C))
            return false;
        push_cs_pointer(m, c, 0x05D7);
        if (!call_0AF8_0B98(m, c, 0x0756))
            return false;
        push_local_address_below(m, c, LOC_STR_234);
        c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
        push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x0119)));
        if (!call_00BA_1037(m, c, 0x076A))
            return false;
        if (!call_0AF8_0B98(m, c, 0x076F))
            return false;
        push_local_address_below(m, c, LOC_STR_30);
        c->ax = 0x0028;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x077D))
            return false;
    }

    c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
    mod = (int8_t)rd8(m, c->es, (uint16_t)(c->di + 0x0119));
    cmp8(c, (uint8_t)mod, 0);
    if (mod < 0) {
        push_local_address_below(m, c, LOC_STR_134);
        push_local_address_below(m, c, LOC_STR_30);
        if (!call_0AF8_0B0B(m, c, 0x0798))
            return false;
        push_cs_pointer(m, c, 0x05D9);
        if (!call_0AF8_0B98(m, c, 0x07A2))
            return false;
        push_local_address_below(m, c, LOC_STR_234);
        c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x0119)));
        cbw(c);
        cwd(c);
        c->ax = xor16(c, c->ax, c->dx);
        c->ax = sub16(c, c->ax, c->dx);
        push16(m, c, c->ax);
        if (!call_00BA_1037(m, c, 0x07BC))
            return false;
        if (!call_0AF8_0B98(m, c, 0x07C1))
            return false;
        push_local_address_below(m, c, LOC_STR_30);
        c->ax = 0x0028;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x07CF))
            return false;
    }

    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_COL)));
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_43);
    push_cs_pointer(m, c, 0x05DB);
    if (!call_0AF8_0B0B(m, c, 0x07EC))
        return false;
    if (!call_0709_0626(m, c, 0x07F1))
        return false;

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 7);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0x0A);
    push_local_address_below(m, c, LOC_STR_30);
    if (!call_0709_0626(m, c, 0x080E))
        return false;

    wr8(m, c->ss, frame_below(c, LOC_COL), 0x16);
    if (!draw_cs_label(m, c, 0x16, rd8(m, c->ss, frame_below(c, LOC_ROW)),
                       LOC_STR_46, 0x05EA, 0x082C, 0x0831))
        return false;

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x0C);
    push16(m, c, c->ax);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    push_byte_arg(m, c, 0x0A);
    push_local_address_below(m, c, LOC_STR_134);
    c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0102)));
    if (!call_00BA_1073(m, c, 0x0854))
        return false;
    if (!call_0709_0626(m, c, 0x0859))
        return false;

    c->di = les(m, c, c->ss, frame_below(c, LOC_REC_OFF));
    wr8(m, c->ss, frame_below(c, LOC_SPEED), rd8(m, c->es, (uint16_t)(c->di + 0x011C)));

    push_rec(m, c);
    push_byte_arg(m, c, 0x2A);
    push_local_address_below(m, c, LOC_BUF_34);
    if (!call_00BA_2199(m, c, 0x0877))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        set_al(c, rd8(m, c->ss, frame_below(c, LOC_SPEED)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = shl16(c, c->ax, 1);
        wr8(m, c->ss, frame_below(c, LOC_SPEED), get_al(c));
    }

    push_rec(m, c);
    push_byte_arg(m, c, 0x27);
    push_local_address_below(m, c, LOC_BUF_34);
    if (!call_00BA_2199(m, c, 0x0898))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        set_al(c, rd8(m, c->ss, frame_below(c, LOC_SPEED)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = shr16(c, c->ax, 1);
        wr8(m, c->ss, frame_below(c, LOC_SPEED), get_al(c));
    }

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0x0F);
    push_local_address_below(m, c, LOC_STR_40);
    push_cs_pointer(m, c, 0x05FC);
    if (!call_0AF8_0B0B(m, c, 0x08C8))
        return false;
    if (!call_0709_0626(m, c, 0x08CD))
        return false;

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_COL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x0C);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0x0A);
    push_local_address_below(m, c, LOC_STR_134);
    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_SPEED)));
    if (!call_00BA_1037(m, c, 0x08EF))
        return false;
    return call_0709_0626(m, c, 0x08F4);
}

static void ovl_0077_0608(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0234);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_display_active_character_combat_values, 0x0608u, ovl_0077_0608)
