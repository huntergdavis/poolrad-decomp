/* OVL_006C_382D, GAME.OVR unit 6Ch [382Dh,3F31h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03E0, 002A)
DOS16_CALL_FAR(007C, 002F)
DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_NEAR(35BE)
DOS16_CALL_NEAR(34DF)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0AF8, 0CBC)
DOS16_CALL_FAR(0AF8, 0C68)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(03E9, 002F)
DOS16_CALL_FAR(03E9, 0034)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(03E0, 002F)

/* Stack frame offsets below bp (use as (uint16_t)(c->bp - disp)). */
enum {
    LOC_KEY        = 0x002,
    LOC_CANCEL     = 0x003,
    LOC_SAVED_BD   = 0x004,
    LOC_SAVED_BE   = 0x005,
    LOC_SAVED_C0   = 0x006,
    LOC_SAVED_BF   = 0x007,
    LOC_STATE      = 0x008,
    LOC_SUB_STR    = 0x00E,
    LOC_SAVED_C1   = 0x015,
    LOC_PART_IDX   = 0x016,
    LOC_HIGH_NIB   = 0x017,
    LOC_LO_VAL     = 0x018,
    LOC_HI_VAL     = 0x019,
    LOC_PREV_STATE = 0x01A,
    LOC_PREV_KEY   = 0x01B,
    LOC_TITLE_BUF  = 0x01C,
    LOC_REC_PTR    = 0x01F,
    LOC_MSG_BUF    = 0x020,
    LOC_TMP_PTR    = 0x023,
    LOC_CONFIRM_BF = 0x02D,
    LOC_LBL_BUF_2E = 0x02E,
    LOC_LONG_BUF   = 0x120,
    FRAME_SIZE     = 0x120
};

/* Global addresses in DS. */
enum {
    DS_07BF = 0x07BF,
    DS_083A = 0x083A,
    DS_49FA = 0x49FA,
    DS_5D92 = 0x5D92
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool call_007c(machine *m, cpu *c, uint16_t ret_ip)
{
    push_byte_arg(m, c, 0);
    return call_007C_002F(m, c, ret_ip);
}

static bool call_35be(machine *m, cpu *c, uint8_t a, uint8_t b, uint8_t d, uint16_t ret_ip)
{
    push_byte_arg(m, c, a);
    push_byte_arg(m, c, b);
    push_byte_arg(m, c, d);
    push16(m, c, c->bp);
    return call_near_35BE(m, c, ret_ip);
}

static bool call_34df(machine *m, cpu *c, uint8_t a, uint8_t b, uint16_t ret_ip)
{
    push_byte_arg(m, c, a);
    push_byte_arg(m, c, b);
    push16(m, c, c->bp);
    return call_near_34DF(m, c, ret_ip);
}

static bool draw_label(machine *m, cpu *c, uint8_t a, uint8_t b, uint8_t d,
                       uint16_t local_off, uint16_t cs_off, uint16_t r1, uint16_t r2)
{
    push_byte_arg(m, c, a);
    push_byte_arg(m, c, b);
    push_byte_arg(m, c, d);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - local_off));
    push_ptr(m, c, c->cs, cs_off);
    if (!call_0AF8_0B0B(m, c, r1))
        return false;
    return call_0709_0626(m, c, r2);
}

static bool key_in_37f6(machine *m, cpu *c, uint16_t ret_ip)
{
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    push_ptr(m, c, c->cs, 0x37F6);
    return call_0AF8_0DC0(m, c, ret_ip);
}

static bool copy_rec_c1(machine *m, cpu *c, bool to_local, uint16_t ret_ip)
{
    if (to_local) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        c->di = add16(c, c->di, 0xC1);
        push16(m, c, c->es);
        push16(m, c, c->di);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SAVED_C1));
    } else {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SAVED_C1));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        c->di = add16(c, c->di, 0xC1);
        push16(m, c, c->es);
        push16(m, c, c->di);
    }
    c->ax = 6;
    push16(m, c, c->ax);
    return call_0AF8_0A3F(m, c, ret_ip);
}

static bool setup_outer(machine *m, cpu *c)
{
    if (!call_007c(m, c, 0x3867))
        return false;

    c->di = les(m, c, c->ds, DS_5D92);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_REC_PTR), c->di);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_REC_PTR + 2), c->es);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 1);

    if (!copy_rec_c1(m, c, true, 0x388C))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xBF)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_BF), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    wr8(m, c->es, (uint16_t)(c->di + 0xBF), 0x0C);
    if (!call_007c(m, c, 0x38A8))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_BF)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    wr8(m, c->es, (uint16_t)(c->di + 0xBF), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xBD)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_BD), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xBE)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_BE), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xC0)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_C0), get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    uint8_t bf = rd8(m, c->es, (uint16_t)(c->di + 0xBF));
    if (!call_35be(m, c, bf, 0x0C, 1, 0x38E8))
        return false;
    if (!call_34df(m, c, 1, 2, 0x38F3))
        return false;

    if (!draw_label(m, c, 8, 0x06, 0x0F, LOC_TMP_PTR,    0x37C9, 0x390B, 0x3910)) return false;
    if (!draw_label(m, c, 3, 0x0A, 0x0F, LOC_LBL_BUF_2E, 0x37CD, 0x3928, 0x392D)) return false;
    if (!draw_label(m, c, 8, 0x0C, 0x0F, LOC_TMP_PTR,    0x37DC, 0x3945, 0x394A)) return false;
    if (!draw_label(m, c, 3, 0x10, 0x0F, LOC_LBL_BUF_2E, 0x37CD, 0x3962, 0x3967)) return false;
    return true;
}

static bool prompt_inner(machine *m, cpu *c)
{
    if (!call_34df(m, c, 1, 4, 0x3972))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SUB_STR), 0);
    uint8_t st = rd8(m, c->ss, (uint16_t)(c->bp - LOC_STATE));
    cmp8(c, st, 4);
    if (st == 4) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        uint8_t v = rd8(m, c->es, (uint16_t)(c->di + 0xC0));
        cmp8(c, v, 2);
        uint16_t src = (v == 2) ? 0x37E0 : 0x37E6;
        uint16_t ret = (v == 2) ? 0x399A : 0x39AF;
        push_ptr(m, c, c->cs, src);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SUB_STR));
        c->ax = 5;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, ret))
            return false;
    }

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_BUF));
    push_ptr(m, c, c->cs, 0x37C8);
    if (!call_0AF8_0B0B(m, c, 0x39BE))
        return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LONG_BUF));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_SUB_STR));
    if (!call_0AF8_0B0B(m, c, 0x39CE))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STATE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = 0x0029;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, DS_07BF);
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B98(m, c, 0x39E5))
        return false;

    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CANCEL));
    if (!call_03C5_002A(m, c, 0x39FE))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));
    return true;
}

static bool handle_state_1(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE), 1);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    cmp8(c, get_al(c), 0x50);
    if (get_al(c) == 0x50) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 2);
        return true;
    }

    cmp8(c, get_al(c), 0x31);
    if (get_al(c) == 0x31) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 3);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_HIGH_NIB), 0);
        push_ptr(m, c, c->ds, DS_083A);
        c->ax = 0x0D; push16(m, c, c->ax);
        c->ax = 0x04; push16(m, c, c->ax);
        if (!call_0AF8_0CBC(m, c, 0x3A43))
            return false;
        push_ptr(m, c, c->cs, 0x37EC);
        push_ptr(m, c, c->ds, DS_083A);
        c->ax = 0x28; push16(m, c, c->ax);
        c->ax = 0x0D; push16(m, c, c->ax);
        return call_0AF8_0C68(m, c, 0x3A5A);
    }

    cmp8(c, get_al(c), 0x32);
    if (get_al(c) == 0x32) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 3);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_HIGH_NIB), 1);
        push_ptr(m, c, c->ds, DS_083A);
        c->ax = 0x0D; push16(m, c, c->ax);
        c->ax = 0x04; push16(m, c, c->ax);
        if (!call_0AF8_0CBC(m, c, 0x3A7A))
            return false;
        push_ptr(m, c, c->cs, 0x37F1);
        push_ptr(m, c, c->ds, DS_083A);
        c->ax = 0x28; push16(m, c, c->ax);
        c->ax = 0x0D; push16(m, c, c->ax);
        return call_0AF8_0C68(m, c, 0x3A91);
    }

    cmp8(c, get_al(c), 0x53);
    if (get_al(c) == 0x53)
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 4);
    return true;
}

static bool handle_state_2(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE), 2);
    if (!key_in_37f6(m, c, 0x3AB4))
        return false;
    if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 1);
    } else {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_KEY), get_al(c));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 5);
    }
    return true;
}

static bool handle_state_3(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE), 3);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    uint8_t part = 1;
    cmp8(c, get_al(c), 0x57);
    if (get_al(c) == 0x57) {
        part = 6;
    } else {
        cmp8(c, get_al(c), 0x42);
        if (get_al(c) == 0x42) {
            part = 1;
        } else {
            cmp8(c, get_al(c), 0x48);
            if (get_al(c) == 0x48) {
                part = 4;
            } else {
                cmp8(c, get_al(c), 0x46);
                if (get_al(c) == 0x46) {
                    part = 4;
                } else {
                    cmp8(c, get_al(c), 0x53);
                    if (get_al(c) == 0x53) {
                        part = 5;
                    } else {
                        cmp8(c, get_al(c), 0x41);
                        if (get_al(c) == 0x41) {
                            part = 2;
                        } else {
                            cmp8(c, get_al(c), 0x4C);
                            if (get_al(c) == 0x4C)
                                part = 3;
                        }
                    }
                }
            }
        }
    }
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_PART_IDX), part);

    if (!key_in_37f6(m, c, 0x3B2C))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE),
        /* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c) ? 5 : 1);
    return true;
}

static bool handle_state_4(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    cmp8(c, get_al(c), 0x4C);
    if (get_al(c) == 0x4C) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), 2);
        if (!call_007c(m, c, 0x3B57))
            return false;
        return call_007c(m, c, 0x3BAC);
    }

    cmp8(c, get_al(c), 0x53);
    if (get_al(c) == 0x53) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), 1);
        if (!call_007c(m, c, 0x3B6E))
            return false;
        return call_007c(m, c, 0x3BAC);
    }

    cmp8(c, get_al(c), 0x4B);
    if (get_al(c) == 0x4B) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xC0)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_C0), get_al(c));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 1);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
        return call_007c(m, c, 0x3BAC);
    }

    cmp8(c, get_al(c), 0x45);
    if (get_al(c) != 0x45)
        cmp8(c, get_al(c), 0);
    if (get_al(c) == 0x45 || get_al(c) == 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_C0)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        wr8(m, c->es, (uint16_t)(c->di + 0xC0), get_al(c));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), 1);
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
    }
    return call_007c(m, c, 0x3BAC);
}

static bool adjust_byte_field(machine *m, cpu *c, uint16_t field_off, uint16_t saved_off,
                              uint8_t max_val, uint16_t ret_ip)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    cmp8(c, get_al(c), 0x50);
    if (get_al(c) == 0x50) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        uint8_t v = rd8(m, c->es, (uint16_t)(c->di + field_off));
        cmp8(c, v, 0);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        if (v > 0)
            wr8(m, c->es, (uint16_t)(c->di + field_off), dec8(c, rd8(m, c->es, (uint16_t)(c->di + field_off))));
        else
            wr8(m, c->es, (uint16_t)(c->di + field_off), max_val);
        return call_007c(m, c, ret_ip);
    }

    cmp8(c, get_al(c), 0x4E);
    if (get_al(c) == 0x4E) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        uint8_t v = rd8(m, c->es, (uint16_t)(c->di + field_off));
        cmp8(c, v, max_val);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        if (v < max_val)
            wr8(m, c->es, (uint16_t)(c->di + field_off), inc8(c, rd8(m, c->es, (uint16_t)(c->di + field_off))));
        else
            wr8(m, c->es, (uint16_t)(c->di + field_off), 0);
        return call_007c(m, c, ret_ip);
    }

    cmp8(c, get_al(c), 0x4B);
    if (get_al(c) == 0x4B) {
        c->di = les(m, c, c->ds, DS_5D92);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TMP_PTR), c->di);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_TMP_PTR + 2), c->es);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_PTR));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + field_off)));
        wr8(m, c->ss, (uint16_t)(c->bp - saved_off), get_al(c));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), get_al(c));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
        return call_007c(m, c, ret_ip);
    }

    cmp8(c, get_al(c), 0x45);
    if (get_al(c) != 0x45)
        cmp8(c, get_al(c), 0);
    if (get_al(c) == 0x45 || get_al(c) == 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - saved_off)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
        wr8(m, c->es, (uint16_t)(c->di + field_off), get_al(c));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), get_al(c));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
    }
    return call_007c(m, c, ret_ip);
}

static void write_packed_nibbles(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LO_VAL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_HI_VAL)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = 4;
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, c->dx);
    set_dl(c, get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PART_IDX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    c->di = add16(c, c->di, c->ax);
    wr8(m, c->es, (uint16_t)(c->di + 0xC0), get_dl(c));
}

static bool handle_state_5_nibbles(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PART_IDX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    c->di = add16(c, c->di, c->ax);
    set_al(c, and8(c, rd8(m, c->es, (uint16_t)(c->di + 0xC0)), 0x0F));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LO_VAL), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PART_IDX)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    c->di = add16(c, c->di, c->ax);
    set_al(c, and8(c, rd8(m, c->es, (uint16_t)(c->di + 0xC0)), 0xF0));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->cx = 4;
    c->ax = shr16(c, c->ax, get_cl(c));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_HI_VAL), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    cmp8(c, get_al(c), 0x4E);
    if (get_al(c) == 0x4E) {
        uint8_t hi = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HIGH_NIB));
        cmp8(c, hi, 0);
        uint16_t off = (hi != 0) ? LOC_HI_VAL : LOC_LO_VAL;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - off)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = inc16(c, c->ax);
        cwd(c);
        c->cx = 0x10;
        idiv16(c, c->cx);
        uint16_t tmp = c->dx; c->dx = c->ax; c->ax = tmp;
        wr8(m, c->ss, (uint16_t)(c->bp - off), get_al(c));
        write_packed_nibbles(m, c);
        return true;
    }

    cmp8(c, get_al(c), 0x50);
    if (get_al(c) == 0x50) {
        uint8_t hi = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HIGH_NIB));
        cmp8(c, hi, 0);
        uint16_t off = (hi != 0) ? LOC_HI_VAL : LOC_LO_VAL;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - off)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = dec16(c, c->ax);
        c->ax = and16(c, c->ax, 0x0F);
        wr8(m, c->ss, (uint16_t)(c->bp - off), get_al(c));
        write_packed_nibbles(m, c);
        return true;
    }

    cmp8(c, get_al(c), 0x4B);
    if (get_al(c) == 0x4B) {
        if (!copy_rec_c1(m, c, true, 0x3DF2))
            return false;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), get_al(c));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
        return true;
    }

    cmp8(c, get_al(c), 0x45);
    if (get_al(c) != 0x45)
        cmp8(c, get_al(c), 0);
    if (get_al(c) == 0x45 || get_al(c) == 0) {
        if (!copy_rec_c1(m, c, false, 0x3E1D))
            return false;
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_STATE), get_al(c));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), 0x20);
    }
    return true;
}

static bool handle_state_5(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE)));
    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_KEY)));
        cmp8(c, get_al(c), 0x48);
        if (get_al(c) == 0x48)
            return adjust_byte_field(m, c, 0xBD, LOC_SAVED_BD, 0x0D, 0x3C5F);
        cmp8(c, get_al(c), 0x57);
        if (get_al(c) == 0x57)
            return adjust_byte_field(m, c, 0xBE, LOC_SAVED_BE, 0x1F, 0x3CFE);
        return true;
    }
    cmp8(c, get_al(c), 3);
    if (get_al(c) == 3)
        return handle_state_5_nibbles(m, c);
    return true;
}

static bool finish_inner(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_BD)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    wr8(m, c->es, (uint16_t)(c->di + 0xBD), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_BE)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    wr8(m, c->es, (uint16_t)(c->di + 0xBE), get_al(c));

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_C0)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    wr8(m, c->es, (uint16_t)(c->di + 0xC0), get_al(c));

    if (!copy_rec_c1(m, c, false, 0x3E8F))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    if (!call_35be(m, c, rd8(m, c->es, (uint16_t)(c->di + 0xBF)), 0x0C, 1, 0x3EA3))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
    if (!call_35be(m, c, 0x0C, rd8(m, c->es, (uint16_t)(c->di + 0xBF)), 0, 0x3EB7))
        return false;

    if (!call_03C5_002F(m, c, 0x3EBC))
        return false;

    push_byte_arg(m, c, 0x0C);
    if (!call_03E9_002F(m, c, 0x3EC4))
        return false;

    uint8_t n = rd8(m, c->ds, DS_49FA);
    cmp8(c, n, 1);
    if (n > 1) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_BUF));
        push_ptr(m, c, c->cs, 0x3816);
        if (!call_0AF8_0B0B(m, c, 0x3EDA))
            return false;
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0x0B);
        if (!call_03E9_0034(m, c, 0x3EE5))
            return false;

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_BUF));
        push_ptr(m, c, c->cs, 0x3816);
        if (!call_0AF8_0B0B(m, c, 0x3EF4))
            return false;
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0x0C);
        if (!call_03E9_0034(m, c, 0x3EFF))
            return false;
    }

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CONFIRM_BF));
    push_ptr(m, c, c->cs, 0x381B);
    if (!call_0AF8_0B0B(m, c, 0x3F0E))
        return false;

    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    if (!call_03C5_0039(m, c, 0x3F1C))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));
    return true;
}

static bool body(machine *m, cpu *c)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TITLE_BUF));
    push_ptr(m, c, c->cs, 0x37C8);
    if (!call_0AF8_0B0B(m, c, 0x3855))
        return false;
    if (!call_03F1_02E8(m, c, 0x385A))
        return false;
    if (!call_03E0_002A(m, c, 0x385F))
        return false;

    for (;;) {
        if (!setup_outer(m, c))
            return false;

        for (;;) {
            if (!prompt_inner(m, c))
                return false;

            uint8_t cancel = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CANCEL));
            cmp8(c, cancel, 0);
            if (cancel == 0) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_STATE)));
                cmp8(c, get_al(c), 1);
                if (get_al(c) == 1) {
                    if (!handle_state_1(m, c)) return false;
                } else {
                    cmp8(c, get_al(c), 2);
                    if (get_al(c) == 2) {
                        if (!handle_state_2(m, c)) return false;
                    } else {
                        cmp8(c, get_al(c), 3);
                        if (get_al(c) == 3) {
                            if (!handle_state_3(m, c)) return false;
                        } else {
                            cmp8(c, get_al(c), 4);
                            if (get_al(c) == 4) {
                                if (!handle_state_4(m, c)) return false;
                            } else {
                                cmp8(c, get_al(c), 5);
                                if (get_al(c) == 5) {
                                    if (!handle_state_5(m, c)) return false;
                                }
                            }
                        }
                    }
                }
            }

            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_PTR));
            if (!call_35be(m, c, rd8(m, c->es, (uint16_t)(c->di + 0xBF)), 0x0C, 1, 0x3E3B))
                return false;

            uint8_t prev = rd8(m, c->ss, (uint16_t)(c->bp - LOC_PREV_STATE));
            cmp8(c, prev, 1);
            if (prev != 1)
                continue;

            if (!key_in_37f6(m, c, 0x3E52))
                return false;
            if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
                break;
        }

        if (!finish_inner(m, c))
            return false;

        uint8_t ans = rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY));
        cmp8(c, ans, 0x59);
        if (ans == 0x59)
            break;
    }

    return call_03E0_002F(m, c, 0x3F2D);
}

static void ovl_006c_382d(machine *m, cpu *c)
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

DOS16_HANDLER(pr_run_active_character_icon_editor, 0x382Du, ovl_006c_382d)
