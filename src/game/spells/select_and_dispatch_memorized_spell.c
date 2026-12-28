/* OVL_006A_04A1, GAME.OVR unit 6Ah [04A1h,056Eh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(036C)
DOS16_CALL_FAR(0085, 005C)
DOS16_CALL_FAR(03F1, 0000)
DOS16_CALL_FAR(03F1, 0137)
DOS16_CALL_FAR(0096, 0039)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 27D9)

static void push_ss_off(machine *m, cpu *c, uint16_t addr)
{
    c->di = addr;
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 4), 0);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), 0xFFFF);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, PR_SPELL_TARGET_OFF, c->ax);
    wr16(m, c->ds, PR_SPELL_TARGET_SEG, c->ax);

    push_byte_arg(m, c, 1);
    if (!call_near_036C(m, c, 0x04BF))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        for (;;) {
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 1);
            push_ss_off(m, c, (uint16_t)(c->bp - 2));
            push_ss_off(m, c, (uint16_t)(c->bp - 3));
            if (!call_0085_005C(m, c, 0x04DB))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));

            uint8_t b6 = rd8(m, c->ss, (uint16_t)(c->bp - 6));
            cmp8(c, b6, 0);
            if (b6 != 0) {
                wr8(m, c->ss, (uint16_t)(c->bp - 4), 1);
                push_byte_arg(m, c, 1);
                push_byte_arg(m, c, 0x11);
                push_byte_arg(m, c, 0x26);
                push_byte_arg(m, c, 0x16);
                push_byte_arg(m, c, 0);
                if (!call_03F1_0000(m, c, 0x04FC))
                    return false;
                push_byte_arg(m, c, 1);
                push_byte_arg(m, c, 0x11);
                push_byte_arg(m, c, 0x26);
                push_byte_arg(m, c, 0x16);
                if (!call_03F1_0137(m, c, 0x050D))
                    return false;
                push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
                push_byte_arg(m, c, 0);
                push_byte_arg(m, c, 1);
                push_ss_off(m, c, (uint16_t)(c->bp - 5));
                if (!call_0096_0039(m, c, 0x0521))
                    return false;
                wr16(m, c->ss, (uint16_t)(c->bp - 2), 0xFFFF);
            } else {
                uint8_t b3 = rd8(m, c->ss, (uint16_t)(c->bp - 3));
                cmp8(c, b3, 0);
                if (b3 != 0) {
                    wr8(m, c->ss, (uint16_t)(c->bp - 4), 1);
                } else {
                    push16(m, c, rd16(m, c->ds, 0x5D94));
                    push16(m, c, rd16(m, c->ds, 0x5D92));
                    push_ss_off(m, c, (uint16_t)(c->bp - 0x1E));
                    c->di = 0x0489;
                    push16(m, c, c->cs);
                    push16(m, c, c->di);
                    if (!call_0AF8_0B0B(m, c, 0x054B))
                        return false;
                    push_byte_arg(m, c, 0x0A);
                    push_byte_arg(m, c, 1);
                    if (!call_00BA_16EC(m, c, 0x0556))
                        return false;
                }
            }

            b6 = rd8(m, c->ss, (uint16_t)(c->bp - 6));
            cmp8(c, b6, 0);
            if (b6 == 0)
                break;
        }
    }

    uint8_t b4 = rd8(m, c->ss, (uint16_t)(c->bp - 4));
    cmp8(c, b4, 0);
    if (b4 != 0)
        return call_00BA_27D9(m, c, 0x056A);
    return true;
}

static void ovl_006a_04a1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x1E);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_select_and_dispatch_memorized_spell, 0x04A1u, ovl_006a_04a1)
