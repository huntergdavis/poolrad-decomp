#include "dos16.h"
#define DOS16_SEG_09FB 0x2345u
#define DOS16_SEG_0A2E 0x369Cu
#define DOS16_SEG_0A58 0x2345u
#define DOS16_SEG_0A68 0x2345u
#define DOS16_SEG_0A6D 0x2345u
#define DOS16_SEG_0A7C 0x2345u
#define DOS16_SEG_0A99 0x2345u
#define DOS16_SEG_0AC7 0x2345u
#define DOS16_SEG_0AD6 0x2345u
#define DOS16_SEG_0B34 0x2345u
#define DOS16_SEG_0B5E 0x2345u
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(05EB)
DOS16_CALL_NEAR(0626)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B57)
DOS16_CALL_FAR(0AF8, 182A)

static void push_buf(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static bool call_05eb_0_18_0_28(machine *m, cpu *c, uint16_t ret_ip)
{
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x28);
    push16(m, c, c->ax);
    return call_near_05EB(m, c, ret_ip);
}

static void res_0709_09e3(machine *m, cpu *c)
{
    enum {
        ARG_MAXLEN = 6,
        ARG_BYTE = 8,
        ARG_IN = 0x0A,
        ARG_OUT = 0x0E,
        LOCAL_BUF1_OFF = 0x29,
        LOCAL_POS_OFF = 0x2A,
        LOCAL_STR_OFF = 0x12A,
        LOCAL_CH_OFF = 0x12B,
        LOCAL_LEN_OFF = 0x12C,
        LOCAL_TMP1_OFF = 0x22B,
        LOCAL_TMP2_OFF = 0x32B
    };
    uint16_t local_buf1, local_pos, local_str, local_ch, local_len, local_tmp1, local_tmp2;

    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x32c);
    local_buf1 = (uint16_t)(c->bp - LOCAL_BUF1_OFF);
    local_pos = (uint16_t)(c->bp - LOCAL_POS_OFF);
    local_str = (uint16_t)(c->bp - LOCAL_STR_OFF);
    local_ch = (uint16_t)(c->bp - LOCAL_CH_OFF);
    local_len = (uint16_t)(c->bp - LOCAL_LEN_OFF);
    local_tmp1 = (uint16_t)(c->bp - LOCAL_TMP1_OFF);
    local_tmp2 = (uint16_t)(c->bp - LOCAL_TMP2_OFF);

    /* Copy input far pointer [bp+0x0A] into [bp-0x29], max 0x28 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_IN));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_buf(m, c, local_buf1);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x09FD))
        return;

    if (!call_05eb_0_18_0_28(m, c, 0x0A0D))
        return;

    /* Pass AL values 0, 18h, and the byte from [bp+8] to the initial call */
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0x18);
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE)));
    push16(m, c, c->ax);
    push_buf(m, c, local_buf1);
    if (!call_near_0626(m, c, 0x0A20))
        return;

    set_al(c, rd8(m, c->ss, local_buf1));
    wr8(m, c->ss, local_pos, get_al(c));
    wr8(m, c->ss, local_str, 0);

    for (;;) {
        uint8_t ch;
        uint16_t input_byte;

        if (!call_0899_0059(m, c, 0x0A30))
            return;
        wr8(m, c->ss, local_ch, get_al(c));

        ch = rd8(m, c->ss, local_ch);
        set_al(c, ch);
        cmp8(c, ch, 0x20);
        if (ch >= 0x20) {
            cmp8(c, ch, 0x7a);
        }
        if (ch >= 0x20 && ch <= 0x7a) {
            uint8_t cur_len = rd8(m, c->ss, local_str);
            set_al(c, cur_len);
            cmp8(c, cur_len, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MAXLEN)));
            if (cur_len < rd8(m, c->ss, (uint16_t)(c->bp + ARG_MAXLEN))) {
                /* Handle input on the non-control path */
                push_buf(m, c, local_tmp2);
                push_buf(m, c, local_str);
                if (!call_0AF8_0B0B(m, c, 0x0A5A))
                    return;

                push_buf(m, c, local_tmp1);
                set_al(c, rd8(m, c->ss, local_ch));
                push16(m, c, c->ax);
                if (!call_0AF8_0C3B(m, c, 0x0A6A))
                    return;

                if (!call_0AF8_0B98(m, c, 0x0A6F))
                    return;

                push_buf(m, c, local_str);
                c->ax = 0xff;
                push16(m, c, c->ax);
                if (!call_0AF8_0B25(m, c, 0x0A7E))
                    return;

                wr8(m, c->ss, local_pos, inc8(c, rd8(m, c->ss, local_pos)));

                set_al(c, rd8(m, c->ss, local_pos));
                push16(m, c, c->ax);
                set_al(c, 0x18);
                push16(m, c, c->ax);
                set_al(c, 0x0f);
                push16(m, c, c->ax);
                push_buf(m, c, local_tmp1);
                set_al(c, rd8(m, c->ss, local_ch));
                push16(m, c, c->ax);
                if (!call_0AF8_0C3B(m, c, 0x0A9B))
                    return;

                if (!call_near_0626(m, c, 0x0A9F))
                    return;
            }
        } else {
            cmp8(c, ch, 8);
            if (ch == 8) {
                uint8_t cur_len = rd8(m, c->ss, local_str);
                cmp8(c, cur_len, 0);
                if (cur_len > 0) {
                    /* Handle the input on the removal path */
                    push_buf(m, c, local_tmp1);
                    push_buf(m, c, local_str);
                    c->ax = 1;
                    push16(m, c, c->ax);
                    set_al(c, rd8(m, c->ss, local_str));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->ax = dec16(c, c->ax);
                    push16(m, c, c->ax);
                    if (!call_0AF8_0B57(m, c, 0x0AC9))
                        return;

                    push_buf(m, c, local_str);
                    c->ax = 0xff;
                    push16(m, c, c->ax);
                    if (!call_0AF8_0B25(m, c, 0x0AD8))
                        return;

                    set_al(c, rd8(m, c->ss, local_pos));
                    push16(m, c, c->ax);
                    set_al(c, 0x18);
                    push16(m, c, c->ax);
                    set_al(c, 0);
                    push16(m, c, c->ax);
                    set_al(c, 1);
                    push16(m, c, c->ax);
                    if (!call_near_05EB(m, c, 0x0AE9))
                        return;

                    wr8(m, c->ss, local_pos, dec8(c, rd8(m, c->ss, local_pos)));
                }
            }
        }

        input_byte = rd8(m, c->ss, local_ch);
        cmp8(c, (uint8_t)input_byte, 0xd);
        if ((uint8_t)input_byte == 0xd)
            break;
        cmp8(c, (uint8_t)input_byte, 0x1b);
        if ((uint8_t)input_byte == 0x1b)
            break;
    }

    if (!call_05eb_0_18_0_28(m, c, 0x0B0D))
        return;

    /* Transform characters 1..len via 0AF8:182A */
    set_al(c, rd8(m, c->ss, local_str));
    wr8(m, c->ss, local_len, get_al(c));
    set_al(c, 1);
    cmp8(c, 1, rd8(m, c->ss, local_len));
    if (1 <= rd8(m, c->ss, local_len)) {
        wr8(m, c->ss, local_pos, 1);
        for (;;) {
            uint8_t idx = rd8(m, c->ss, local_pos);
            set_al(c, idx);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - LOCAL_STR_OFF)));
            push16(m, c, c->ax);
            if (!call_0AF8_182A(m, c, 0x0B36))
                return;

            set_dl(c, get_al(c));
            idx = rd8(m, c->ss, local_pos);
            set_al(c, idx);
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            wr8(m, c->ss, (uint16_t)(c->bp + c->di - LOCAL_STR_OFF), get_dl(c));

            idx = rd8(m, c->ss, local_pos);
            set_al(c, idx);
            cmp8(c, idx, rd8(m, c->ss, local_len));
            if (idx == rd8(m, c->ss, local_len))
                break;
            wr8(m, c->ss, local_pos, inc8(c, rd8(m, c->ss, local_pos)));
        }
    }

    /* Copy result string [bp-0x12A] to output far pointer [bp+0x0E], max 0x28 */
    push_buf(m, c, local_str);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0B60))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_res_0709_09e3, 0x09E3u, res_0709_09e3)
