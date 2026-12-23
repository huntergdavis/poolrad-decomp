/* OVL_0086_0F4F, GAME.OVR unit 86h [0F4Fh,1004h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_NEAR(08C3)

static bool body(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0F68))
        return false;

    wr8(m, c->ds, 0x6820, 1);
    set_al(c, rd8(m, c->ds, 0x6C94));
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2B), get_al(c));
    set_al(c, 1);
    cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp - 0x2B)));
    if (get_al(c) <= rd8(m, c->ss, (uint16_t)(c->bp - 0x2B))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0x2A), get_al(c));
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = c->ax;
            c->di = shl16(c, c->di, 1);
            c->di = shl16(c, c->di, 1);
            c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x6C91));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10E)));
            cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));

            bool clear = false;
            if (!flag_z(c)) {
                clear = true;
            } else {
                cmp8(c, rd8(m, c->ds, 0x681B), 1);
                if (flag_z(c)) {
                    cmp8(c, rd8(m, c->ds, 0x49F3), 5);
                    if (flag_z(c)) {
                        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
                        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                        c->di = c->ax;
                        c->di = shl16(c, c->di, 1);
                        c->di = shl16(c, c->di, 1);
                        push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x6C93)));
                        push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x6C91)));
                        set_al(c, 1);
                        push16(m, c, c->ax);
                        if (!call_00BA_2433(m, c, 0x0FC4))
                            return false;
                        set_al(c, or8(c, get_al(c), get_al(c)));
                        if (get_al(c) > 0)
                            clear = true;
                    }
                }
            }

            if (clear) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = c->ax;
                c->di = shl16(c, c->di, 1);
                c->di = shl16(c, c->di, 1);
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->ds, (uint16_t)(c->di + 0x6C91), c->ax);
                wr16(m, c->ds, (uint16_t)(c->di + 0x6C93), c->ax);
            }

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
            cmp8(c, get_al(c), rd8(m, c->ss, (uint16_t)(c->bp - 0x2B)));
            if (flag_z(c))
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - 0x2A),
                inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A))));
        }
    }

    set_al(c, rd8(m, c->ds, 0x681B));
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_near_08C3(m, c, 0x0FFE);
}

static void ovl_0086_0f4f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_0086_0f4f, 0x0F4Fu, ovl_0086_0f4f)
