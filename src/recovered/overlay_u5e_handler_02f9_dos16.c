/* OVL_005E_02F9, GAME.OVR unit 5Eh [02F9h,0627h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 1816)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(00BA, 2228)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(0709, 0DBE)
DOS16_CALL_FAR(00BA, 148B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(00B0, 0061)
DOS16_CALL_FAR(00B0, 002F)
DOS16_CALL_FAR(03E0, 0075)
DOS16_CALL_FAR(00BA, 17E3)

/* Positive stack-frame argument offsets. */
enum {
    ARG_FLAG_6 = 0x06,
    ARG_BYTE_8 = 0x08,
    ARG_BYTE_A = 0x0A,
    ARG_MODE_C = 0x0C,
    ARG_REC_E = 0x0E,
    ARG_REC_10 = 0x10,
    ARG_HDR_12 = 0x12,
    ARG_HDR_14 = 0x14
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_ROW = 0x01,
    LOC_STR_52 = 0x52,
    LOC_STR_5C = 0x5C,
    LOC_STR_5F = 0x5F,
    LOC_STR_152 = 0x152,
    LOC_STR_252 = 0x252
};

static uint16_t frame_off(cpu *c, uint16_t neg)
{
    return (uint16_t)(c->bp - neg);
}

static void push_al(machine *m, cpu *c, uint8_t val)
{
    set_al(c, val);
    push16(m, c, c->ax);
}

static void push_ss_local(machine *m, cpu *c, uint16_t neg)
{
    c->di = frame_off(c, neg);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

static void push_far_arg(machine *m, cpu *c, uint16_t lo_off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + lo_off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + lo_off)));
}

static bool copy_cs_to_52(machine *m, cpu *c, uint16_t cs_off, uint16_t ret_ip)
{
    push_cs_off(m, c, cs_off);
    push_ss_local(m, c, LOC_STR_52);
    c->ax = 0x0050;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool append_cs_to_52(machine *m, cpu *c, uint16_t cs_off,
                            uint16_t r_b0b, uint16_t r_b98, uint16_t r_b25)
{
    push_ss_local(m, c, LOC_STR_152);
    push_ss_local(m, c, LOC_STR_52);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_cs_off(m, c, cs_off);
    if (!call_0AF8_0B98(m, c, r_b98))
        return false;
    push_ss_local(m, c, LOC_STR_52);
    c->ax = 0x0050;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r_b25);
}

static bool show_rec_msg_16ec(machine *m, cpu *c, uint16_t str_neg, uint16_t cs_off,
                              bool use_local_row, uint8_t row, uint8_t flag,
                              uint16_t r_b0b, uint16_t r_16ec)
{
    push_far_arg(m, c, ARG_REC_E);
    push_ss_local(m, c, str_neg);
    push_cs_off(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_al(m, c, use_local_row ? rd8(m, c->ss, frame_off(c, LOC_ROW)) : row);
    push_al(m, c, flag);
    return call_00BA_16EC(m, c, r_16ec);
}

static bool format_result_line(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_C));
    cmp8(c, mode, 1);
    if (mode == 1) {
        if (!copy_cs_to_52(m, c, 0x0255, 0x0393))
            return false;
    } else {
        wr8(m, c->ss, frame_off(c, LOC_STR_52), 0);
    }

    uint8_t flag6 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG_6));
    cmp8(c, flag6, 0);
    if (flag6 != 0) {
        mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_C));
        cmp8(c, mode, 3);
        if (mode == 3) {
            if (!copy_cs_to_52(m, c, 0x0264, 0x03BB))
                return false;
        } else {
            push_ss_local(m, c, LOC_STR_152);
            push_ss_local(m, c, LOC_STR_52);
            if (!call_0AF8_0B0B(m, c, 0x03CE))
                return false;
            push_cs_off(m, c, 0x0278);
            if (!call_0AF8_0B98(m, c, 0x03D8))
                return false;
            push_ss_local(m, c, LOC_STR_252);
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_8)));
            if (!call_00BA_1037(m, c, 0x03E7))
                return false;
            if (!call_0AF8_0B98(m, c, 0x03EC))
                return false;
            push_ss_local(m, c, LOC_STR_52);
            c->ax = 0x0050;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x03FA))
                return false;

            uint8_t b8 = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_8));
            cmp8(c, b8, 1);
            if (b8 == 1) {
                if (!append_cs_to_52(m, c, 0x0285, 0x0410, 0x041A, 0x0428))
                    return false;
            } else {
                if (!append_cs_to_52(m, c, 0x028D, 0x043A, 0x0444, 0x0452))
                    return false;
            }
            if (!append_cs_to_52(m, c, 0x0296, 0x0462, 0x046C, 0x047A))
                return false;
        }
        push_far_arg(m, c, ARG_REC_E);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_A)));
        if (!call_00BA_2228(m, c, 0x0489))
            return false;
    } else {
        if (!append_cs_to_52(m, c, 0x02A0, 0x049B, 0x04A5, 0x04B3))
            return false;
    }

    push_al(m, c, 0x17);
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_ROW)));
    push_al(m, c, 0x26);
    set_al(c, rd8(m, c->ss, frame_off(c, LOC_ROW)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 3);
    push16(m, c, c->ax);
    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    push_ss_local(m, c, LOC_STR_52);
    return call_0709_0768(m, c, 0x04D6);
}

static bool body(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE_C)));
    uint8_t mode = get_al(c);
    cmp8(c, mode, 2);
    if (mode == 2) {
        if (!copy_cs_to_52(m, c, 0x0232, 0x031A))
            return false;
    } else if (cmp8(c, mode, 3), mode == 3) {
        if (!copy_cs_to_52(m, c, 0x023E, 0x0333))
            return false;
    } else {
        if (!copy_cs_to_52(m, c, 0x024D, 0x0348))
            return false;
    }

    push_far_arg(m, c, ARG_HDR_12);
    push_ss_local(m, c, LOC_STR_52);
    push_al(m, c, 0x0A);
    push_al(m, c, 0);
    if (!call_00BA_16EC(m, c, 0x035E))
        return false;

    wr8(m, c->ss, frame_off(c, LOC_ROW), 0x0C);
    push_far_arg(m, c, ARG_REC_E);
    push_al(m, c, 0x17);
    push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_ROW)));
    push_al(m, c, 0);
    if (!call_00BA_1816(m, c, 0x0377))
        return false;
    wr8(m, c->ss, frame_off(c, LOC_ROW), inc8(c, rd8(m, c->ss, frame_off(c, LOC_ROW))));

    if (!format_result_line(m, c))
        return false;

    set_al(c, rd8(m, c->ds, 0x5E25));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    wr8(m, c->ss, frame_off(c, LOC_ROW), get_al(c));

    uint8_t ba = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_A));
    cmp8(c, ba, 0);
    if (ba > 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_E));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 1), 0);

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_E));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t b0 = rd8(m, c->es, c->di);
        cmp8(c, b0, 0);
        if (b0 > 0) {
            if (!call_0709_0DBE(m, c, 0x0505))
                return false;
            if (!show_rec_msg_16ec(m, c, LOC_STR_5F, 0x02AB, false, 0x0C, 1, 0x051A, 0x0525))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_E));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            push_al(m, c, rd8(m, c->es, c->di));
            if (!call_00BA_148B(m, c, 0x0536))
                return false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_E));
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            wr8(m, c->es, c->di, 0);
        } else {
            if (!call_0709_0DBE(m, c, 0x0549))
                return false;
        }
    } else {
        if (!call_0709_0DBE(m, c, 0x0550))
            return false;
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_E));
    uint8_t b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, b10d, 0);
    if (b10d == 0) {
        if (!show_rec_msg_16ec(m, c, LOC_STR_5C, 0x02B8, true, 0, 0, 0x0573, 0x057F))
            return false;
        wr8(m, c->ss, frame_off(c, LOC_ROW), add8(c, rd8(m, c->ss, frame_off(c, LOC_ROW)), 2));

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_E));
        uint8_t b10c = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
        cmp8(c, b10c, 5);
        if (b10c == 5) {
            push_al(m, c, 0x17);
            push_al(m, c, rd8(m, c->ss, frame_off(c, LOC_ROW)));
            push_al(m, c, 0x0A);
            push_ss_local(m, c, LOC_STR_5F);
            push_cs_off(m, c, 0x02C2);
            if (!call_0AF8_0B0B(m, c, 0x05A7))
                return false;
            if (!call_0709_0626(m, c, 0x05AC))
                return false;
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_E));
        push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x10C)));
        push_cs_off(m, c, 0x02CF);
        if (!call_0AF8_0DC0(m, c, 0x05BF))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
            if (!show_rec_msg_16ec(m, c, LOC_STR_5C, 0x02EF, true, 0, 0, 0x05D6, 0x05E2))
                return false;
        }
        wr8(m, c->ss, frame_off(c, LOC_ROW), add8(c, rd8(m, c->ss, frame_off(c, LOC_ROW)), 2));

        push_far_arg(m, c, ARG_REC_E);
        if (!call_00B0_0061(m, c, 0x05F1))
            return false;
        push_al(m, c, 0x0D);
        push_far_arg(m, c, ARG_REC_E);
        if (!call_00B0_002F(m, c, 0x05FF))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_E));
        b10d = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
        cmp8(c, b10d, 0);
        if (b10d == 0) {
            push_far_arg(m, c, ARG_REC_E);
            if (!call_03E0_0075(m, c, 0x0615))
                return false;
        } else {
            if (!call_0709_0DBE(m, c, 0x061C))
                return false;
        }
    }

    return call_00BA_17E3(m, c, 0x0621);
}

static void ovl_005e_02f9(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0252);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x10);
}

DOS16_HANDLER(pr_ovl_005e_02f9, 0x02F9u, ovl_005e_02f9)
