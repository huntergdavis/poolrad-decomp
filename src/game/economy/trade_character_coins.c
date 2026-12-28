/* OVL_0077_2156, GAME.OVR unit 77h [2156h,2476h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 2C48)
DOS16_CALL_NEAR(004A)
DOS16_CALL_NEAR(050D)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 0034)
DOS16_CALL_FAR(008F, 0039)
DOS16_CALL_FAR(008F, 003E)
DOS16_CALL_FAR(008F, 0043)
DOS16_CALL_FAR(03C5, 0043)

static bool body(machine *m, cpu *c)
{
    for (;;) {
        c->ax = rd16(m, c->ds, 0x471A);
        c->dx = rd16(m, c->ds, 0x471C);
        wr16(m, c->ss, frame_below(c, 0x04), c->ax);
        wr16(m, c->ss, frame_below(c, 0x02), c->dx);

        if (!call_00BA_27D9(m, c, 0x216F))
            return false;

        push_local_address_below(m, c, 0x13D);
        push_cs_pointer(m, c, 0x211A);
        if (!call_0AF8_0B0B(m, c, 0x217F))
            return false;

        push_byte_arg(m, c, 1);
        push_local_address_below(m, c, 0x04);
        if (!call_00BA_2C48(m, c, 0x218C))
            return false;

        c->ax = rd16(m, c->ss, frame_below(c, 0x04));
        c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, 0x02)));
        if (c->ax == 0) {
            wr8(m, c->ss, frame_below(c, 0x131), 1);
            cmp8(c, rd8(m, c->ss, frame_below(c, 0x131)), 0);
            return true;
        }

        if (!call_near_004A(m, c, 0x21A0))
            return false;

        for (;;) {
            if (!call_near_050D(m, c, 0x21A4))
                return false;

            c->ax = rd16(m, c->ss, frame_below(c, 0x04));
            c->dx = rd16(m, c->ss, frame_below(c, 0x02));
            wr16(m, c->ds, 0x471A, c->ax);
            wr16(m, c->ds, 0x471C, c->dx);

            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->ss, frame_below(c, 0x0C), c->ax);
            wr16(m, c->ss, frame_below(c, 0x0A), c->ax);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->ss, frame_below(c, 0x10), c->ax);
            wr16(m, c->ss, frame_below(c, 0x0E), c->ax);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->ss, frame_below(c, 0x14), c->ax);
            wr16(m, c->ss, frame_below(c, 0x12), c->ax);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->ss, frame_below(c, 0x16), c->ax);

            wr8(m, c->ss, frame_below(c, 0x05), 0);
            for (;;) {
                set_al(c, rd8(m, c->ss, frame_below(c, 0x05)));
                cbw(c);
                c->ax = shl16(c, c->ax, 1);
                c->di = les(m, c, c->ds, 0x5D92);
                c->di = add16(c, c->di, c->ax);
                uint16_t slot = rd16(m, c->es, (uint16_t)(c->di + 0x88));
                cmp16(c, slot, 0);
                if (slot != 0) {
                    wr16(m, c->ss, frame_below(c, 0x16), inc16(c, rd16(m, c->ss, frame_below(c, 0x16))));

                    c->ax = rd16(m, c->ss, frame_below(c, 0x0C));
                    c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, 0x0A)));
                    if (c->ax == 0) {
                        c->ax = 0x2E;
                        push16(m, c, c->ax);
                        if (!call_0AF8_023F(m, c, 0x2202))
                            return false;
                        wr16(m, c->ss, frame_below(c, 0x0C), c->ax);
                        wr16(m, c->ss, frame_below(c, 0x0A), c->dx);
                        c->di = les(m, c, c->ss, frame_below(c, 0x0C));
                        c->ax = xor16(c, c->ax, c->ax);
                        wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
                        wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->ax);
                    } else {
                        c->ax = rd16(m, c->ss, frame_below(c, 0x0C));
                        c->dx = rd16(m, c->ss, frame_below(c, 0x0A));
                        wr16(m, c->ss, frame_below(c, 0x10), c->ax);
                        wr16(m, c->ss, frame_below(c, 0x0E), c->dx);
                        c->ax = 0x2E;
                        push16(m, c, c->ax);
                        if (!call_0AF8_023F(m, c, 0x222C))
                            return false;
                        wr16(m, c->ss, frame_below(c, 0x0C), c->ax);
                        wr16(m, c->ss, frame_below(c, 0x0A), c->dx);
                        c->ax = rd16(m, c->ss, frame_below(c, 0x10));
                        c->dx = rd16(m, c->ss, frame_below(c, 0x0E));
                        c->di = les(m, c, c->ss, frame_below(c, 0x0C));
                        wr16(m, c->es, (uint16_t)(c->di + 0x2A), c->ax);
                        wr16(m, c->es, (uint16_t)(c->di + 0x2C), c->dx);
                    }

                    set_al(c, rd8(m, c->ss, frame_below(c, 0x05)));
                    cbw(c);
                    c->ax = shl16(c, c->ax, 1);
                    c->di = les(m, c, c->ds, 0x5D92);
                    c->di = add16(c, c->di, c->ax);
                    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x88));
                    c->dx = xor16(c, c->dx, c->dx);
                    push16(m, c, c->dx);
                    push16(m, c, c->ax);
                    c->ax = xor16(c, c->ax, c->ax);
                    push16(m, c, c->ax);
                    push_local_address_below(m, c, 0x28);
                    c->ax = 0x0F;
                    push16(m, c, c->ax);
                    if (!call_0AF8_1366(m, c, 0x2269))
                        return false;

                    set_al(c, rd8(m, c->ss, frame_below(c, 0x05)));
                    cbw(c);
                    c->dx = 0x0B;
                    mul16(c, c->dx);
                    c->di = c->ax;
                    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x0FFA)));
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->dx = c->ax;
                    c->ax = 8;
                    c->ax = sub16(c, c->ax, c->dx);
                    wr8(m, c->ss, frame_below(c, 0x08), get_al(c));
                    wr8(m, c->ss, frame_below(c, 0x2D), 0);
                    uint8_t pad = rd8(m, c->ss, frame_below(c, 0x08));
                    set_al(c, pad);
                    wr8(m, c->ss, frame_below(c, 0x2D), pad);
                    pad = rd8(m, c->ss, frame_below(c, 0x08));
                    set_al(c, pad);
                    wr8(m, c->ss, frame_below(c, 0x134), pad);

                    set_al(c, 1);
                    cmp8(c, get_al(c), pad);
                    if (get_al(c) <= pad) {
                        wr8(m, c->ss, frame_below(c, 0x07), get_al(c));
                        for (;;) {
                            set_al(c, rd8(m, c->ss, frame_below(c, 0x07)));
                            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                            c->di = c->ax;
                            wr8(m, c->ss, (uint16_t)(c->bp + c->di - 0x2D), 0x20);
                            uint8_t cur = rd8(m, c->ss, frame_below(c, 0x07));
                            uint8_t lim = rd8(m, c->ss, frame_below(c, 0x134));
                            set_al(c, cur);
                            cmp8(c, cur, lim);
                            if (cur == lim)
                                break;
                            wr8(m, c->ss, frame_below(c, 0x07), inc8(c, cur));
                        }
                    }

                    push_local_address_below(m, c, 0x233);
                    push_local_address_below(m, c, 0x2D);
                    if (!call_0AF8_0B0B(m, c, 0x22C9))
                        return false;

                    set_al(c, rd8(m, c->ss, frame_below(c, 0x05)));
                    cbw(c);
                    c->dx = 0x0B;
                    mul16(c, c->dx);
                    c->di = c->ax;
                    c->di = add16(c, c->di, 0x0FFA);
                    push16(m, c, c->ds);
                    push16(m, c, c->di);
                    if (!call_0AF8_0B98(m, c, 0x22DF))
                        return false;

                    push_cs_pointer(m, c, 0x2124);
                    if (!call_0AF8_0B98(m, c, 0x22E9))
                        return false;

                    push_local_address_below(m, c, 0x28);
                    if (!call_0AF8_0B98(m, c, 0x22F3))
                        return false;

                    c->di = les(m, c, c->ss, frame_below(c, 0x0C));
                    push16(m, c, c->es);
                    push16(m, c, c->di);
                    c->ax = 0x28;
                    push16(m, c, c->ax);
                    if (!call_0AF8_0B25(m, c, 0x2301))
                        return false;

                    c->di = les(m, c, c->ss, frame_below(c, 0x0C));
                    wr8(m, c->es, (uint16_t)(c->di + 0x29), 0);
                }

                uint8_t idx = rd8(m, c->ss, frame_below(c, 0x05));
                cmp8(c, idx, 6);
                if (idx == 6)
                    break;
                wr8(m, c->ss, frame_below(c, 0x05), inc8(c, idx));
            }

            c->ax = rd16(m, c->ss, frame_below(c, 0x0C));
            c->dx = rd16(m, c->ss, frame_below(c, 0x0A));
            wr16(m, c->ss, frame_below(c, 0x14), c->ax);
            wr16(m, c->ss, frame_below(c, 0x12), c->dx);
            c->ax = xor16(c, c->ax, c->ax);
            wr16(m, c->ss, frame_below(c, 0x18), c->ax);
            wr8(m, c->ss, frame_below(c, 0x133), 1);

            push_local_address_below(m, c, 0x147);
            push_cs_pointer(m, c, 0x2126);
            if (!call_0AF8_0B0B(m, c, 0x2338))
                return false;

            push_local_address_below(m, c, 0x148);
            push_cs_pointer(m, c, 0x213A);
            if (!call_0AF8_0B0B(m, c, 0x2348))
                return false;

            push_byte_arg(m, c, 0x0D);
            push_byte_arg(m, c, 0x0A);
            push_byte_arg(m, c, 0x0F);
            push_byte_arg(m, c, 0x0C);
            push_byte_arg(m, c, 0x07);
            push_byte_arg(m, c, 0x19);
            push_byte_arg(m, c, 0x0D);
            push16(m, c, rd16(m, c->ss, frame_below(c, 0x0A)));
            push16(m, c, rd16(m, c->ss, frame_below(c, 0x0C)));
            push_byte_arg(m, c, 1);
            push_local_address_below(m, c, 0x133);
            push_local_address_below(m, c, 0x18);
            push_local_address_below(m, c, 0x10);
            if (!call_03C5_0034(m, c, 0x237B))
                return false;

            wr8(m, c->ss, frame_below(c, 0x12E), get_al(c));
            c->ax = rd16(m, c->ss, frame_below(c, 0x10));
            c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, 0x0E)));
            if (c->ax == 0) {
                wr8(m, c->ss, frame_below(c, 0x132), 1);
            } else {
                wr8(m, c->ss, frame_below(c, 0x12D), 0);
                c->di = les(m, c, c->ss, frame_below(c, 0x10));
                push16(m, c, c->es);
                push16(m, c, c->di);
                push_local_address_below(m, c, 0x12D);
                if (!call_008F_0039(m, c, 0x23A4))
                    return false;
                wr8(m, c->ss, frame_below(c, 0x06), get_al(c));

                push_local_address_below(m, c, 0x233);
                push_cs_pointer(m, c, 0x213B);
                if (!call_0AF8_0B0B(m, c, 0x23B7))
                    return false;

                push_local_address_below(m, c, 0x12D);
                if (!call_0AF8_0B98(m, c, 0x23C2))
                    return false;

                push_cs_pointer(m, c, 0x2145);
                if (!call_0AF8_0B98(m, c, 0x23CC))
                    return false;

                push_local_address_below(m, c, 0x12D);
                c->ax = 0xFF;
                push16(m, c, c->ax);
                if (!call_0AF8_0B25(m, c, 0x23DB))
                    return false;

                set_al(c, rd8(m, c->ss, frame_below(c, 0x06)));
                cbw(c);
                c->ax = shl16(c, c->ax, 1);
                c->di = les(m, c, c->ds, 0x5D92);
                c->di = add16(c, c->di, c->ax);
                push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x88)));
                push_local_address_below(m, c, 0x12D);
                push_byte_arg(m, c, 0x0A);
                if (!call_008F_003E(m, c, 0x23FA))
                    return false;
                wr16(m, c->ss, frame_below(c, 0x130), c->ax);

                c->di = 0x5D92;
                push16(m, c, c->ds);
                push16(m, c, c->di);
                push_local_address_below(m, c, 0x04);
                push16(m, c, rd16(m, c->ss, frame_below(c, 0x130)));
                push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, 0x06)));
                if (!call_008F_0043(m, c, 0x2415))
                    return false;

                wr8(m, c->ss, frame_below(c, 0x132), 1);
                wr8(m, c->ss, frame_below(c, 0x131), 1);
                wr8(m, c->ss, frame_below(c, 0x05), 0);
                for (;;) {
                    set_al(c, rd8(m, c->ss, frame_below(c, 0x05)));
                    cbw(c);
                    c->ax = shl16(c, c->ax, 1);
                    c->di = les(m, c, c->ds, 0x5D92);
                    c->di = add16(c, c->di, c->ax);
                    uint16_t val = rd16(m, c->es, (uint16_t)(c->di + 0x88));
                    cmp16(c, val, 0);
                    if (val > 0) {
                        wr8(m, c->ss, frame_below(c, 0x131), 0);
                        wr8(m, c->ss, frame_below(c, 0x132), 0);
                    }
                    uint8_t idx = rd8(m, c->ss, frame_below(c, 0x05));
                    cmp8(c, idx, 6);
                    if (idx == 6)
                        break;
                    wr8(m, c->ss, frame_below(c, 0x05), inc8(c, idx));
                }
            }

            c->ax = rd16(m, c->ss, frame_below(c, 0x14));
            c->ax = or16(c, c->ax, rd16(m, c->ss, frame_below(c, 0x12)));
            if (c->ax != 0) {
                push_local_address_below(m, c, 0x14);
                if (!call_03C5_0043(m, c, 0x245E))
                    return false;
            }

            uint8_t done_inner = rd8(m, c->ss, frame_below(c, 0x132));
            cmp8(c, done_inner, 0);
            if (done_inner != 0)
                break;
        }

        uint8_t done_outer = rd8(m, c->ss, frame_below(c, 0x131));
        cmp8(c, done_outer, 0);
        if (done_outer != 0)
            return true;
    }
}

static void ovl_0077_2156(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x234);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_trade_character_coins, 0x2156u, ovl_0077_2156)
