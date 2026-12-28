/* OVL_006F_069E, GAME.OVR unit 6Fh [069Eh,0AC4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0010)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(01B8)
DOS16_CALL_FAR(03C5, 0043)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0802, 0356)
DOS16_CALL_FAR(0802, 0425)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(02AE)
DOS16_CALL_FAR(0AF8, 13E2)
DOS16_CALL_FAR(0AF8, 1419)
DOS16_CALL_FAR(0AF8, 04A2)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0709, 0BF5)
DOS16_CALL_FAR(0AF8, 1502)
DOS16_CALL_FAR(0AF8, 1491)
DOS16_CALL_FAR(0802, 02EB)
DOS16_CALL_FAR(0AF8, 161F)

/* Positive stack-frame argument offsets. */
enum {
    ARG_STR_6 = 0x06,
    ARG_REC_A = 0x0A
};

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_STR_9 = 0x09,
    LOC_STR_89 = 0x89,
    LOC_STR_B2 = 0xB2,
    LOC_STR_B7 = 0xB7,
    LOC_NODE_B_OFF = 0xBD,
    LOC_NODE_B_SEG = 0xBB,
    LOC_NODE_C_OFF = 0xC1,
    LOC_NODE_C_SEG = 0xBF,
    LOC_LIST_HEAD_OFF = 0xC5,
    LOC_LIST_HEAD_SEG = 0xC3,
    LOC_CUR_OFF = 0xC9,
    LOC_CUR_SEG = 0xC7,
    LOC_NEW_OFF = 0xCD,
    LOC_NEW_SEG = 0xCB,
    LOC_IO_ERR = 0xCF,
    LOC_STR_D1 = 0xD1,
    LOC_STR_1CF = 0x1CF,
    LOC_STR_1D1 = 0x1D1,
    LOC_STR_2CF = 0x2CF,
    LOC_STR_2D1 = 0x2D1,
    LOC_STR_3D1 = 0x3D1
};

static void push_les_arg(machine *m, cpu *c, uint16_t arg_off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + arg_off));
    push16(m, c, c->es);
    push16(m, c, c->di);
}

static bool copy_cs_str(machine *m, cpu *c, uint16_t cs_off, uint16_t dst_neg,
                        uint16_t len, uint16_t ret_ip)
{
    push_cs_pointer(m, c, cs_off);
    push_local_address_below(m, c, dst_neg);
    c->ax = len;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool prepare_new_record(machine *m, cpu *c)
{
    push_local_address_below(m, c, LOC_LIST_HEAD_OFF);
    if (!call_near_0010(m, c, 0x06CB))
        return false;

    c->ax = rd16(m, c->ss, frame_below(c, LOC_LIST_HEAD_OFF));
    c->dx = rd16(m, c->ss, frame_below(c, LOC_LIST_HEAD_SEG));
    wr16(m, c->ss, frame_below(c, LOC_CUR_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_CUR_SEG), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_below(c, LOC_CUR_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, LOC_CUR_SEG)));
        if (c->ax == 0)
            break;
        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x2C)));
        if (c->ax == 0)
            break;
        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x2A));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x2C));
        wr16(m, c->ss, frame_below(c, LOC_CUR_OFF), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_CUR_SEG), c->dx);
    }

    c->ax = 0x002E;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x0712))
        return false;
    wr16(m, c->ss, frame_below(c, LOC_NEW_OFF), c->ax);
    wr16(m, c->ss, frame_below(c, LOC_NEW_SEG), c->dx);

    c->di = les(m, c, c->ss, frame_below(c, LOC_NEW_OFF));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x002E;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x072C))
        return false;

    push_les_arg(m, c, ARG_REC_A);
    c->di = les(m, c, c->ss, frame_below(c, LOC_NEW_OFF));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0740))
        return false;

    c->ax = rd16(m, c->ss, frame_below(c, LOC_CUR_OFF));
    c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, LOC_CUR_SEG)));
    if (c->ax != 0) {
        c->ax = rd16(m, c->ss, frame_below(c, LOC_NEW_OFF));
        c->dx = rd16(m, c->ss, frame_below(c, LOC_NEW_SEG));
        c->di = les(m, c, c->ss, frame_below(c, LOC_CUR_OFF));
        wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);
    } else {
        c->ax = rd16(m, c->ss, frame_below(c, LOC_NEW_OFF));
        c->dx = rd16(m, c->ss, frame_below(c, LOC_NEW_SEG));
        wr16(m, c->ss, frame_below(c, LOC_LIST_HEAD_OFF), c->ax);
        wr16(m, c->ss, frame_below(c, LOC_LIST_HEAD_SEG), c->dx);
    }

    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_LIST_HEAD_SEG)));
    push16(m, c, rd16(m, c->ss, frame_below(c, LOC_LIST_HEAD_OFF)));
    if (!call_near_01B8(m, c, 0x077C))
        return false;
    push_local_address_below(m, c, LOC_LIST_HEAD_OFF);
    if (!call_03C5_0043(m, c, 0x0787))
        return false;

    if (!copy_cs_str(m, c, 0x0674, LOC_STR_B7, 4, 0x079B))
        return false;
    push_local_address_below(m, c, LOC_STR_3D1);
    c->di = 0x537A;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x07AB))
        return false;
    push_local_address_below(m, c, LOC_STR_2D1);
    push_local_address_below(m, c, LOC_STR_1D1);
    push_les_arg(m, c, ARG_REC_A);
    push_local_address_below(m, c, LOC_STR_D1);
    push_cs_pointer(m, c, 0x0679);
    if (!call_0AF8_0B0B(m, c, 0x07CC))
        return false;
    if (!call_0802_0356(m, c, 0x07D1))
        return false;
    if (!call_0802_0425(m, c, 0x07D6))
        return false;
    if (!call_0AF8_0B98(m, c, 0x07DB))
        return false;
    push_local_address_below(m, c, LOC_STR_B2);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x07EA);
}

static bool prepare_existing_record(machine *m, cpu *c)
{
    if (!call_near_02AE(m, c, 0x07F0))
        return false;
    if (!copy_cs_str(m, c, 0x067B, LOC_STR_B7, 4, 0x0804))
        return false;
    push_local_address_below(m, c, LOC_STR_1CF);
    c->di = 0x537A;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0814))
        return false;
    push_local_address_below(m, c, LOC_STR_9);
    if (!call_0AF8_0B98(m, c, 0x081E))
        return false;
    push_local_address_below(m, c, LOC_STR_B2);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, 0x082D);
}

static bool open_main_file(machine *m, cpu *c)
{
    for (;;) {
        push_local_address_below(m, c, LOC_STR_89);
        push_local_address_below(m, c, LOC_STR_1CF);
        push_local_address_below(m, c, LOC_STR_B2);
        if (!call_0AF8_0B0B(m, c, 0x0844))
            return false;
        push_local_address_below(m, c, LOC_STR_B7);
        if (!call_0AF8_0B98(m, c, 0x084F))
            return false;
        if (!call_0AF8_13E2(m, c, 0x0854))
            return false;
        push_local_address_below(m, c, LOC_STR_89);
        c->ax = 0x0001;
        push16(m, c, c->ax);
        if (!call_0AF8_1419(m, c, 0x0863))
            return false;
        if (!call_0AF8_04A2(m, c, 0x0868))
            return false;

        wr16(m, c->ss, frame_below(c, LOC_IO_ERR), c->ax);
        uint16_t err = rd16(m, c->ss, frame_below(c, LOC_IO_ERR));
        cmp16(c, err, 0);
        if (err != 0) {
            push_byte_arg(m, c, 0x0E);
            push_local_address_below(m, c, LOC_STR_2CF);
            push_cs_pointer(m, c, 0x0680);
            if (!call_0AF8_0B0B(m, c, 0x0886))
                return false;
            push_local_address_below(m, c, LOC_STR_1CF);
            push_byte_arg(m, c, rd8(m, c->ds, 0x537B));
            if (!call_0AF8_0C3B(m, c, 0x0895))
                return false;
            if (!call_0AF8_0B98(m, c, 0x089A))
                return false;
            push_cs_pointer(m, c, 0x0692);
            if (!call_0AF8_0B98(m, c, 0x08A4))
                return false;
            if (!call_0709_0BF5(m, c, 0x08A9))
                return false;
        }
        err = rd16(m, c->ss, frame_below(c, LOC_IO_ERR));
        cmp16(c, err, 0);
        if (err == 0)
            break;
    }
    return true;
}

static bool write_optional_file(machine *m, cpu *c, uint16_t cs_ext,
                                uint16_t r_b0b1, uint16_t r_b981, uint16_t r_2eb,
                                uint16_t r_b0b2, uint16_t r_b982, uint16_t r_13e2a, uint16_t r_161f)
{
    push_local_address_below(m, c, LOC_STR_1CF);
    push_local_address_below(m, c, LOC_STR_B2);
    if (!call_0AF8_0B0B(m, c, r_b0b1))
        return false;
    push_cs_pointer(m, c, cs_ext);
    if (!call_0AF8_0B98(m, c, r_b981))
        return false;
    if (!call_0802_02EB(m, c, r_2eb))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_local_address_below(m, c, LOC_STR_89);
    push_local_address_below(m, c, LOC_STR_2CF);
    push_local_address_below(m, c, LOC_STR_B2);
    if (!call_0AF8_0B0B(m, c, r_b0b2))
        return false;
    push_cs_pointer(m, c, cs_ext);
    if (!call_0AF8_0B98(m, c, r_b982))
        return false;
    if (!call_0AF8_13E2(m, c, r_13e2a))
        return false;
    push_local_address_below(m, c, LOC_STR_89);
    return call_0AF8_161F(m, c, r_161f);
}

static bool write_linked_list(machine *m, cpu *c, uint16_t head_off,
                              uint16_t cs_ext, uint16_t node_loc, uint16_t node_seg_loc,
                              uint16_t rec_size, uint16_t next_off,
                              uint16_t r_b0b, uint16_t r_b98, uint16_t r_13e2,
                              uint16_t r_1419, uint16_t r_1502, uint16_t r_1491)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_A));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + head_off));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + head_off + 2)));
    if (c->ax == 0)
        return true;

    push_local_address_below(m, c, LOC_STR_89);
    push_local_address_below(m, c, LOC_STR_1CF);
    push_local_address_below(m, c, LOC_STR_B2);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_cs_pointer(m, c, cs_ext);
    if (!call_0AF8_0B98(m, c, r_b98))
        return false;
    if (!call_0AF8_13E2(m, c, r_13e2))
        return false;
    push_local_address_below(m, c, LOC_STR_89);
    c->ax = 0x0001;
    push16(m, c, c->ax);
    if (!call_0AF8_1419(m, c, r_1419))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_REC_A));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + head_off));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + head_off + 2));
    wr16(m, c->ss, frame_below(c, node_loc), c->ax);
    wr16(m, c->ss, frame_below(c, node_seg_loc), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, frame_below(c, node_loc));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, node_seg_loc)));
        if (c->ax == 0)
            break;
        push_local_address_below(m, c, LOC_STR_89);
        c->di = les(m, c, c->ss, frame_below(c, node_loc));
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = rec_size;
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        push16(m, c, c->ax);
        if (!call_0AF8_1502(m, c, r_1502))
            return false;
        c->di = les(m, c, c->ss, frame_below(c, node_loc));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + next_off));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + next_off + 2));
        wr16(m, c->ss, frame_below(c, node_loc), c->ax);
        wr16(m, c->ss, frame_below(c, node_seg_loc), c->dx);
    }

    push_local_address_below(m, c, LOC_STR_89);
    return call_0AF8_1491(m, c, r_1491);
}

static bool body(machine *m, cpu *c)
{
    push_les_arg(m, c, ARG_STR_6);
    push_local_address_below(m, c, LOC_STR_9);
    c->ax = 0x0008;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x06B8))
        return false;

    uint8_t flag = rd8(m, c->ss, frame_below(c, LOC_STR_9));
    cmp8(c, flag, 0);
    if (flag == 0) {
        if (!prepare_new_record(m, c))
            return false;
    } else {
        if (!prepare_existing_record(m, c))
            return false;
    }

    if (!open_main_file(m, c))
        return false;

    push_local_address_below(m, c, LOC_STR_89);
    push_les_arg(m, c, ARG_REC_A);
    c->ax = 0x011D;
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push16(m, c, c->ax);
    if (!call_0AF8_1502(m, c, 0x08CB))
        return false;

    push_local_address_below(m, c, LOC_STR_89);
    if (!call_0AF8_1491(m, c, 0x08D6))
        return false;

    if (!write_optional_file(m, c, 0x0694, 0x08E7, 0x08F1, 0x08F6,
                             0x0911, 0x091B, 0x0920, 0x092B))
        return false;
    if (!write_linked_list(m, c, 0xC8, 0x0694, LOC_NODE_B_OFF, LOC_NODE_B_SEG,
                           0x3F, 0x2A, 0x0954, 0x095E, 0x0963, 0x0972, 0x09AA, 0x09CB))
        return false;
    if (!write_optional_file(m, c, 0x0699, 0x09DC, 0x09E6, 0x09EB,
                             0x0A06, 0x0A10, 0x0A15, 0x0A20))
        return false;
    return write_linked_list(m, c, 0x7F, 0x0699, LOC_NODE_C_OFF, LOC_NODE_C_SEG,
                             9, 5, 0x0A48, 0x0A52, 0x0A57, 0x0A66, 0x0A9D, 0x0ABE);
}

static void ovl_006f_069e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x03D2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_write_character_files, 0x069Eu, ovl_006f_069e)
