/* OVL_0086_206F, GAME.OVR unit 86h [206Fh,220Fh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 26C2)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 007A)
DOS16_CALL_FAR(00B0, 008E)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00B0, 0084)

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, 0x6820, 1);
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_00BA_26C2(m, c, 0x2083))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 3), get_al(c));
    wr8(m, c->ds, 0x6C94, 0);

    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - 7), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 5), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 7));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
        if (c->ax == 0)
            break;

        uint8_t rem = rd8(m, c->ss, (uint16_t)(c->bp - 3));
        cmp8(c, rem, 0);
        if (rem == 0)
            break;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
        uint8_t type = rd8(m, c->es, (uint16_t)(c->di + 0x010C));
        cmp8(c, type, 6);
        if (type == 6) {
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
            uint8_t st = rd8(m, c->es, (uint16_t)(c->di + 0x9F));
            cmp8(c, st, 0);
            if (st == 0) {
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
                if (!call_03E0_005C(m, c, 0x20D9))
                    return false;
                push16(m, c, c->ax);
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
                push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
                if (!call_03E0_0061(m, c, 0x20E5))
                    return false;
                push16(m, c, c->ax);
                push_byte_arg(m, c, 1);
                if (!call_03E0_007A(m, c, 0x20EE))
                    return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                if (get_al(c) != 0) {
                    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
                    if (!call_00BA_26C2(m, c, 0x20FE))
                        return false;
                    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                    c->dx = c->ax;
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x010E)));
                    cbw(c);
                    set_cl(c, 4);
                    c->ax = shl16(c, c->ax, get_cl(c));
                    c->ax = add16(c, c->ax, c->dx);
                    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));

                    c->di = les(m, c, c->ds, 0x5D92);
                    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x010E)));
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    wr8(m, c->es, (uint16_t)(c->di + 0x010E), get_al(c));
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    wr8(m, c->es, (uint16_t)(c->di + 0x010F), 1);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    wr8(m, c->es, (uint16_t)(c->di + 0x76), 2);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    wr8(m, c->es, (uint16_t)(c->di + 0x6B), 0);
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    wr8(m, c->es, (uint16_t)(c->di + 0x72), 6);

                    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
                    for (;;) {
                        /* the original reads the counter from the frame each time it uses it */
                        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
                        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                        c->di = add16(c, c->di, c->ax);
                        wr8(m, c->es, (uint16_t)(c->di + 0x17), 0);
                        uint8_t i = rd8(m, c->ss, (uint16_t)(c->bp - 1));
                        cmp8(c, i, 0x14);
                        if (i == 0x14)
                            break;
                        wr8(m, c->ss, (uint16_t)(c->bp - 1), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 1))));
                    }

                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    uint8_t b84 = rd8(m, c->es, (uint16_t)(c->di + 0x84));
                    cmp8(c, b84, 0x7F);
                    if (b84 > 0x7F) {
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                        wr8(m, c->es, (uint16_t)(c->di + 0x84), 0xB2);
                    } else {
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                        wr8(m, c->es, (uint16_t)(c->di + 0x84), 0xB3);
                    }

                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    wr8(m, c->es, (uint16_t)(c->di + 0x9F), 4);

                    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
                    cmp8(c, mode, 5);
                    if (mode == 5) {
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0108));
                        c->ax = xor16(c, c->ax, c->ax);
                        wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
                        wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->ax);
                    }

                    wr8(m, c->ss, (uint16_t)(c->bp - 3), dec8(c, rd8(m, c->ss, (uint16_t)(c->bp - 3))));

                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
                    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
                    if (!call_00B0_008E(m, c, 0x21BB))
                        return false;
                    set_al(c, or8(c, get_al(c), get_al(c)));
                    if (get_al(c) != 0) {
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 5)));
                        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 7)));
                        push_byte_arg(m, c, 0x20);
                        c->ax = xor16(c, c->ax, c->ax);
                        push16(m, c, c->ax);
                        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
                        push_byte_arg(m, c, 1);
                        push_byte_arg(m, c, 0);
                        push_byte_arg(m, c, 0);
                        c->di = (uint16_t)(c->bp - 0x13);
                        push16(m, c, c->ss);
                        push16(m, c, c->di);
                        c->di = 0x2063;
                        push16(m, c, c->cs);
                        push16(m, c, c->di);
                        if (!call_0AF8_0B0B(m, c, 0x21E7))
                            return false;
                        if (!call_00B0_0084(m, c, 0x21EC))
                            return false;
                        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
                        wr8(m, c->es, (uint16_t)(c->di + 0x010C), 1);
                    }
                }
            }
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 7));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x0104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x0106));
        wr16(m, c->ss, (uint16_t)(c->bp - 7), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 5), c->dx);
    }

    return true;
}

static void ovl_0086_206f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x14);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_animate_dead_spell_application, 0x206Fu, ovl_0086_206f)
