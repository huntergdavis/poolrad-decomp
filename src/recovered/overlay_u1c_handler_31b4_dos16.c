/* OVL_001C_31B4, GAME.OVR unit 1Ch [31B4h,32F8h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03D5, 0034)
DOS16_CALL_NEAR(3171)
DOS16_CALL_FAR(0082, 002A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(03CA, 0025)
DOS16_CALL_FAR(00BA, 0767)

/* Frame offsets relative to BP. */
static const uint16_t LOCAL_PTR = (uint16_t)(-0x0004);
static const uint16_t LOCAL_STR = (uint16_t)(-0x0005);

static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    for (;;) {
        push_al(m, c, rd8(m, c->ds, 0x6AAD));
        push_al(m, c, rd8(m, c->ds, 0x6AAE));
        if (!call_03D5_0034(m, c, 0x31C7))
            return false;

        wr8(m, c->ds, 0x6AB1, get_al(c));
        c->di = les(m, c, c->ds, 0x49D6);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x05AA), c->ax);

        c->ax = rd16(m, c->ds, 0x5D92);
        c->dx = rd16(m, c->ds, 0x5D94);
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2), c->dx);

        set_al(c, rd8(m, c->ds, 0x49FA));
        wr8(m, c->ds, 0x49F9, get_al(c));
        wr8(m, c->ds, 0x49FA, 1);

        push16(m, c, rd16(m, c->ds, 0x49EB));
        if (!call_near_3171(m, c, 0x31F5))
            return false;

        wr8(m, c->ds, 0x49F3, 4);
        c->di = les(m, c, c->ds, 0x49D2);
        cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x01CC)), 0);
        if (flag_z(c)) {
            set_al(c, rd8(m, c->ds, 0x84DC));
            uint8_t al = get_al(c);
            cmp8(c, al, 0x19);
            if (flag_z(c)) {
                wr8(m, c->ds, 0x49FA, 2);
                wr8(m, c->ds, 0x49F3, 3);
            } else {
                cmp8(c, al, 0x1A);
                if (flag_z(c)) {
                    wr8(m, c->ds, 0x49FA, 3);
                    wr8(m, c->ds, 0x49F3, 3);
                    c->di = les(m, c, c->ds, 0x49D2);
                    cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x0366)), 0x00FE);
                    if (flag_z(c)) {
                        c->di = les(m, c, c->ds, 0x49D2);
                        cmp16(c, rd16(m, c->es, (uint16_t)(c->di + 0x0344)), 0);
                        if (flag_z(c)) {
                            push_al(m, c, 1);
                            if (!call_0082_002A(m, c, 0x3248))
                                return false;
                        }
                    }
                } else {
                    cmp8(c, al, 0x1B);
                    if (flag_z(c)) {
                        wr8(m, c->ds, 0x49FA, 4);
                        wr8(m, c->ds, 0x49F3, 3);
                    }
                }
            }
        }

        uint8_t prev = rd8(m, c->ds, 0x49F9);
        cmp8(c, prev, 1);
        if (prev > 1) {
            cmp8(c, rd8(m, c->ds, 0x49FA), 1);
            if (flag_z(c)) {
                push_al(m, c, 3);
                push_al(m, c, 3);
                push_al(m, c, 0x0D);
                push_al(m, c, 0x0D);
                push_al(m, c, 0);
                push_al(m, c, 0x0A);
                c->di = (uint16_t)(c->bp + LOCAL_STR);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = 0x31B3;
                push16(m, c, c->cs);
                push16(m, c, c->di);
                if (!call_0AF8_0B0B(m, c, 0x3287))
                    return false;
                if (!call_03F1_02E8(m, c, 0x328C))
                    return false;
            }
        }

        bool do_32af = false;
        prev = rd8(m, c->ds, 0x49F9);
        cmp8(c, prev, 1);
        if (prev > 1) {
            cmp8(c, rd8(m, c->ds, 0x4431), 0);
            if (!flag_z(c))
                do_32af = true;
        } else {
            cmp8(c, rd8(m, c->ds, 0x49FA), 1);
            if (flag_z(c)) {
                cmp8(c, rd8(m, c->ds, 0x4431), 0);
                if (!flag_z(c))
                    do_32af = true;
            }
        }

        if (!do_32af) {
            cmp8(c, rd8(m, c->ds, 0x49F9), 1);
            if (flag_z(c)) {
                cmp8(c, rd8(m, c->ds, 0x49FA), 1);
                if (flag_z(c))
                    do_32af = true;
            }
        }

        if (do_32af) {
            if (!call_03CA_0025(m, c, 0x32B4))
                return false;
        }

        wr8(m, c->ds, 0x442F, 0);
        push16(m, c, rd16(m, c->ds, 0x49E3));
        if (!call_near_3171(m, c, 0x32C1))
            return false;

        cmp8(c, rd8(m, c->ds, 0x442F), 0);
        if (flag_z(c)) {
            push16(m, c, rd16(m, c->ds, 0x49E5));
            if (!call_near_3171(m, c, 0x32D0))
                return false;

            c->ax = rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR));
            c->dx = rd16(m, c->ss, (uint16_t)(c->bp + LOCAL_PTR + 2));
            wr16(m, c->ds, 0x5D92, c->ax);
            wr16(m, c->ds, 0x5D94, c->dx);
            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            if (!call_00BA_0767(m, c, 0x32EA))
                return false;
        }

        cmp8(c, rd8(m, c->ds, 0x442F), 0);
        if (flag_z(c))
            break;
    }
    return true;
}

static void ovl_001c_31b4(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_31b4, 0x31B4u, ovl_001c_31b4)
