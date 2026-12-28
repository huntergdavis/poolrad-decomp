#include "dos16.h"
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

    uint8_t input = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, input, 0x13);
    if (input == 0x13) {
        uint8_t byte_5372 = rd8(m, c->ds, 0x5372);
        cmp8(c, byte_5372, 2);
        if (byte_5372 != 2) {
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
            if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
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
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
        input = rd8(m, c->ss, (uint16_t)(c->bp - 2));
        cmp8(c, input, 4);
        if (input == 4) {
            uint8_t byte_49f7 = rd8(m, c->ds, 0x49f7);
            cmp8(c, byte_49f7, 0);
            set_al(c, 0);
            if (byte_49f7 == 0) {
                c->ax = inc16(c, c->ax);
            }
            wr8(m, c->ds, 0x49f7, get_al(c));
        }
        input = rd8(m, c->ss, (uint16_t)(c->bp - 2));
        cmp8(c, input, 3);
        if (input == 3) {
            if (!call_near_0000(m, c, 0x00de)) {
                return;
            }
        }
    }

    input = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, input, 0);
    if (input != 0) {
        for (;;) {
            if (!call_0A40_02FD(m, c, 0x00e9)) {
                return;
            }
            or8(c, get_al(c), get_al(c));
            if (get_al(c) == 0) {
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

DOS16_HANDLER(pr_read_key_with_game_hotkeys, 0x0059u, res_0899_0059)
