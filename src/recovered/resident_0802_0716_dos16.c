#include "dos16.h"
#define DOS16_SEG_072E 0x2345u
#define DOS16_SEG_0741 0x2345u
#define DOS16_SEG_0751 0x2345u
#define DOS16_SEG_075B 0x2345u
#define DOS16_SEG_07AA 0x2345u
#define DOS16_SEG_07AF 0x2345u
#define DOS16_SEG_07C8 0x2345u
#define DOS16_SEG_07CD 0x2345u
#define DOS16_SEG_07E6 0x2345u
#define DOS16_SEG_07EB 0x2345u
#define DOS16_SEG_0804 0x2345u
#define DOS16_SEG_0809 0x2345u
#define DOS16_SEG_0829 0x2345u
#define DOS16_SEG_083C 0x2345u
#define DOS16_SEG_0847 0x2345u
#define DOS16_SEG_0850 0x369Cu
#define DOS16_SEG_0863 0x2345u
#define DOS16_SEG_0868 0x2345u
#define DOS16_SEG_08C8 0x2345u
#define DOS16_SEG_08EB 0x2345u
#define DOS16_SEG_08F0 0x2345u
#define DOS16_SEG_0909 0x2345u
#define DOS16_SEG_090E 0x2345u
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(05CD)
DOS16_CALL_FAR(0AF8, 14FB)
DOS16_CALL_FAR(0AF8, 04A9)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_NEAR(0193)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0AF8, 1593)
DOS16_CALL_NEAR(06E7)
DOS16_CALL_NEAR(0020)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 1563)
DOS16_CALL_NEAR(050F)
DOS16_CALL_NEAR(0000)

static void push_ss_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void push_ds_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->ds);
    push16(m, c, c->di);
}

static void push_les_arg(machine *m, cpu *c, uint16_t arg_off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + arg_off));
    push16(m, c, c->es);
    push16(m, c, c->di);
}

static bool read_field(machine *m, cpu *c, uint16_t handle_off, uint16_t dst_off,
                       bool dst_is_arg, uint16_t count, uint16_t err_off,
                       uint16_t ret_14fb, uint16_t ret_04a9)
{
    push_ss_off(m, c, handle_off);
    if (dst_is_arg)
        push_les_arg(m, c, dst_off);
    else
        push_ss_off(m, c, dst_off);
    c->ax = count;
    push16(m, c, c->ax);
    push_ss_off(m, c, err_off);
    if (!call_0AF8_14FB(m, c, ret_14fb))
        return false;
    return call_0AF8_04A9(m, c, ret_04a9);
}

static void clear_outputs(machine *m, cpu *c, uint16_t arg_out_w, uint16_t arg_out_dw)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + arg_out_w));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, c->di, c->ax);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + arg_out_dw));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2u), c->ax);
}

static void res_0802_0716(machine *m, cpu *c)
{
    enum {
        ARG_OUT_DW = 0x06,
        ARG_OUT_W = 0x0A,
        ARG_TAG = 0x0E,
        ARG_NAME2 = 0x10,
        ARG_NAME1 = 0x14,
        LOCAL_NAME1_OFF = 0x15,
        LOCAL_NAME2_OFF = 0x2A,
        LOCAL_LEN_OFF = 0x2C,
        LOCAL_OFF_HI_OFF = 0x2E,
        LOCAL_OFF_LO_OFF = 0x30,
        LOCAL_TAG_OFF = 0x31,
        LOCAL_ERR_OFF = 0x33,
        LOCAL_OBJ_OFF = 0xB3,
        LOCAL_HDR_OFF = 0x133,
        LOCAL_BASE_OFF = 0x135,
        LOCAL_NUM_OFF = 0x13D,
        LOCAL_MSG_OFF = 0x23D,
        DS_MSG = 0x547C,
        DS_PTR = 0x557E,
        CS_STR = 0x070C
    };
    uint16_t local_name1, local_name2, local_len, local_off_lo, local_off_hi;
    uint16_t local_tag, local_err, local_obj, local_hdr, local_base, local_num, local_msg;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x23e);
    local_name1 = (uint16_t)(c->bp - LOCAL_NAME1_OFF);
    local_name2 = (uint16_t)(c->bp - LOCAL_NAME2_OFF);
    local_len = (uint16_t)(c->bp - LOCAL_LEN_OFF);
    local_off_hi = (uint16_t)(c->bp - LOCAL_OFF_HI_OFF);
    local_off_lo = (uint16_t)(c->bp - LOCAL_OFF_LO_OFF);
    local_tag = (uint16_t)(c->bp - LOCAL_TAG_OFF);
    local_err = (uint16_t)(c->bp - LOCAL_ERR_OFF);
    local_obj = (uint16_t)(c->bp - LOCAL_OBJ_OFF);
    local_hdr = (uint16_t)(c->bp - LOCAL_HDR_OFF);
    local_base = (uint16_t)(c->bp - LOCAL_BASE_OFF);
    local_num = (uint16_t)(c->bp - LOCAL_NUM_OFF);
    local_msg = (uint16_t)(c->bp - LOCAL_MSG_OFF);

    /* Prepare the local operands from the entry arguments before the calls */
    push_les_arg(m, c, ARG_NAME1);
    push_ss_off(m, c, local_name1);
    c->ax = 0x14;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0730))
        return;

    push_les_arg(m, c, ARG_NAME2);
    push_ss_off(m, c, local_name2);
    c->ax = 0x14;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0743))
        return;

    push_ss_off(m, c, local_msg);
    push_ds_off(m, c, DS_MSG);
    if (!call_0AF8_0B0B(m, c, 0x0753))
        return;

    push_ss_off(m, c, local_name1);
    if (!call_0AF8_0B98(m, c, 0x075D))
        return;

    push_ss_off(m, c, local_name2);
    push_ss_off(m, c, local_base);
    push_ss_off(m, c, local_obj);
    push_ss_off(m, c, local_hdr);
    if (!call_near_05CD(m, c, 0x0778))
        return;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0) {
        clear_outputs(m, c, ARG_OUT_W, ARG_OUT_DW);
        c->sp = c->bp;
        c->bp = pop16(m, c);
        retf(m, c, 0x12);
        return;
    }

    for (;;) {
        uint16_t len;

        /* Read 1-byte tag, 4-byte offset, 2-byte output word, 2-byte length */
        if (!read_field(m, c, local_hdr, local_tag, false, 1, local_err, 0x07AC, 0x07B1))
            return;
        if (!read_field(m, c, local_hdr, local_off_lo, false, 4, local_err, 0x07CA, 0x07CF))
            return;
        if (!read_field(m, c, local_hdr, ARG_OUT_W, true, 2, local_err, 0x07E8, 0x07ED))
            return;
        if (!read_field(m, c, local_hdr, local_len, false, 2, local_err, 0x0806, 0x080B))
            return;

        len = rd16(m, c->ss, local_len);
        cmp16(c, len, 0x8ca0);
        if (len > 0x8ca0) {
            c->ax = len;
            c->dx = xor16(c, c->dx, c->dx);
            push16(m, c, c->dx);
            push16(m, c, c->ax);
            c->ax = xor16(c, c->ax, c->ax);
            push16(m, c, c->ax);
            push_ss_off(m, c, local_num);
            c->ax = 6;
            push16(m, c, c->ax);
            if (!call_0AF8_1366(m, c, 0x082B))
                return;

            set_al(c, 0x0e);
            push16(m, c, c->ax);
            push_ss_off(m, c, local_msg);
            c->di = CS_STR;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x083E))
                return;

            push_ss_off(m, c, local_num);
            if (!call_0AF8_0B98(m, c, 0x0849))
                return;

            if (!call_near_0193(m, c, 0x084D))
                return;
            if (!call_0899_0000(m, c, 0x0852))
                return;
        }

        set_al(c, rd8(m, c->ss, local_tag));
        cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp + ARG_TAG)));
        if (get_al(c) == rd8(m, c->ss, (uint16_t)(c->bp + ARG_TAG)))
            break;

        push_ss_off(m, c, local_hdr);
        if (!call_0AF8_1593(m, c, 0x0865))
            return;
        if (!call_0AF8_04A9(m, c, 0x086A))
            return;

        c->cx = c->ax;
        c->bx = c->dx;
        c->ax = rd16(m, c->ss, local_base);
        c->dx = xor16(c, c->dx, c->dx);
        cmp16(c, c->dx, c->bx);
        if ((int16_t)c->dx < (int16_t)c->bx)
            break;
        if ((int16_t)c->dx == (int16_t)c->bx) {
            cmp16(c, c->ax, c->cx);
            if (c->ax <= c->cx)
                break;
        }
    }

    set_al(c, rd8(m, c->ss, local_tag));
    cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp + ARG_TAG)));
    if (get_al(c) != rd8(m, c->ss, (uint16_t)(c->bp + ARG_TAG))) {
        clear_outputs(m, c, ARG_OUT_W, ARG_OUT_DW);
        push_ss_off(m, c, local_obj);
        push_ss_off(m, c, local_hdr);
        if (!call_near_06E7(m, c, 0x08B0))
            return;
        c->sp = c->bp;
        c->bp = pop16(m, c);
        retf(m, c, 0x12);
        return;
    }

    /* Matching tag: call the external sequence with the stored offset and length; effects UNKNOWN here */
    push_ds_off(m, c, DS_PTR);
    push16(m, c, rd16(m, c->ss, local_len));
    if (!call_near_0020(m, c, 0x08BF))
        return;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_W));
    push16(m, c, rd16(m, c->es, c->di));
    if (!call_0AF8_023F(m, c, 0x08CA))
        return;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT_DW));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2u), c->dx);

    push_ss_off(m, c, local_obj);
    c->ax = rd16(m, c->ss, local_base);
    c->dx = xor16(c, c->dx, c->dx);
    c->ax = add16(c, c->ax, rd16(m, c->ss, local_off_lo));
    c->dx = adc16(c, c->dx, rd16(m, c->ss, local_off_hi));
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    if (!call_0AF8_1563(m, c, 0x08ED))
        return;
    if (!call_0AF8_04A9(m, c, 0x08F2))
        return;

    push_ss_off(m, c, local_obj);
    c->di = les(m, c, c->ds, DS_PTR);
    push16(m, c, c->es);
    push16(m, c, c->di);
    push16(m, c, rd16(m, c->ss, local_len));
    push_ss_off(m, c, local_err);
    if (!call_0AF8_14FB(m, c, 0x090B))
        return;
    if (!call_0AF8_04A9(m, c, 0x0910))
        return;

    push_ss_off(m, c, local_obj);
    push_ss_off(m, c, local_hdr);
    if (!call_near_06E7(m, c, 0x0920))
        return;

    push_ds_off(m, c, DS_PTR);
    push_les_arg(m, c, ARG_OUT_DW);
    push_ss_off(m, c, local_len);
    push_les_arg(m, c, ARG_OUT_W);
    if (!call_near_050F(m, c, 0x0938))
        return;

    push_ds_off(m, c, DS_PTR);
    push16(m, c, rd16(m, c->ss, local_len));
    if (!call_near_0000(m, c, 0x0944))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x12);
}

DOS16_HANDLER(pr_res_0802_0716, 0x0716u, res_0802_0716)
