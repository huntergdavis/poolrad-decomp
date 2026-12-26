#include "dos16.h"
#define DOS16_SEG_0063 0x2345u
#define DOS16_SEG_0082 0x369Cu
#define DOS16_SEG_0097 0x49F3u
#define DOS16_SEG_00A4 0x369Cu
#define DOS16_SEG_00B3 0x49F3u
#define DOS16_SEG_00BD 0x49F3u
#define DOS16_SEG_00E7 0x2345u
#define DOS16_SEG_00F0 0x2345u
DOS16_CALL_FAR(0A40, 030F)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(08AE, 017B)
DOS16_CALL_FAR(0AF8, 16BC)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(0A40, 02FD)

static void res_0899_0059(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x102);

    if (!call_0A40_030F(m, c, 0x0065)) {
        return;
    }
    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));

    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), 0x13);
    if (flag_z(c)) {
        cmp8(c, rd8(m, c->ds, 0x5372), 2);
        if (!flag_z(c)) {
            set_al(c, rd8(m, c->ds, 0x5372));
            wr8(m, c->ds, 0x5373, get_al(c));
            push16(m, c, rd16(m, c->ds, 0x2612));
            if (!call_08AE_00DC(m, c, 0x0084)) {
                return;
            }
            wr8(m, c->ds, 0x5372, 2);
        } else {
            set_al(c, rd8(m, c->ds, 0x5373));
            push16(m, c, c->ax);
            c->di = 0x0033;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0DC0(m, c, 0x0099)) {
                return;
            }
            if (!flag_z(c)) {
                set_al(c, rd8(m, c->ds, 0x5373));
                wr8(m, c->ds, 0x5372, get_al(c));
                if (!call_08AE_017B(m, c, 0x00a6)) {
                    return;
                }
            }
        }
    }

    c->di = (uint16_t)(c->bp - 0x102);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_0AF8_16BC(m, c, 0x00b5)) {
        return;
    }
    c->di = 0x0053;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0C10(m, c, 0x00bf)) {
        return;
    }
    if (flag_z(c)) {
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), 4);
        if (flag_z(c)) {
            cmp8(c, rd8(m, c->ds, 0x49f7), 0);
            set_al(c, 0);
            if (flag_z(c)) {
                c->ax = inc16(c, c->ax);
            }
            wr8(m, c->ds, 0x49f7, get_al(c));
        }
        cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), 3);
        if (flag_z(c)) {
            if (!call_near_0000(m, c, 0x00de)) {
                return;
            }
        }
    }

    cmp8(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), 0);
    if (!flag_z(c)) {
        for (;;) {
            if (!call_0A40_02FD(m, c, 0x00e9)) {
                return;
            }
            or8(c, get_al(c), get_al(c));
            if (flag_z(c)) {
                break;
            }
            if (!call_0A40_030F(m, c, 0x00f2)) {
                return;
            }
            wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_res_0899_0059, 0x0059u, res_0899_0059)
