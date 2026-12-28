/* OVL_0077_0D70, GAME.OVR unit 77h [0D70h,0E63h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0096, 003E)
DOS16_CALL_FAR(00BA, 1816)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(03C5, 0039)
DOS16_CALL_FAR(03F1, 0137)

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    uint8_t b34 = rd8(m, c->es, (uint16_t)(c->di + 0x34));
    cmp8(c, b34, 0);
    if (b34 != 0) {
        c->di = (uint16_t)(c->bp - 0x13);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = 0x0D20;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0D93))
            return false;
        if (!call_00BA_1693(m, c, 0x0D98))
            return false;
    } else {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 6)));
        if (!call_0096_003E(m, c, 0x0DA6))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
        } else {
            bool any_hi = false;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
            uint8_t b = rd8(m, c->es, (uint16_t)(c->di + 0x3C));
            cmp8(c, b, 0x7F);
            if (b > 0x7F) {
                any_hi = true;
            } else {
                c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
                b = rd8(m, c->es, (uint16_t)(c->di + 0x3D));
                cmp8(c, b, 0x7F);
                if (b > 0x7F) {
                    any_hi = true;
                } else {
                    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
                    b = rd8(m, c->es, (uint16_t)(c->di + 0x3E));
                    cmp8(c, b, 0x7F);
                    if (b > 0x7F)
                        any_hi = true;
                }
            }

            if (any_hi) {
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                push_byte_arg(m, c, 1);
                push_byte_arg(m, c, 0x15);
                push_byte_arg(m, c, 0);
                if (!call_00BA_1816(m, c, 0x0DE5))
                    return false;
                c->di = les(m, c, c->ds, 0x5D92);
                set_al(c, rd8(m, c->es, c->di));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = inc16(c, c->ax);
                c->ax = inc16(c, c->ax);
                wr8(m, c->ds, 0x5E24, get_al(c));
                wr8(m, c->ds, 0x5E25, 0x15);

                push_byte_arg(m, c, 1);
                push_byte_arg(m, c, 0x15);
                push_byte_arg(m, c, 0x26);
                push_byte_arg(m, c, 0x16);
                push_byte_arg(m, c, 0x0E);
                push_byte_arg(m, c, 0);
                c->di = (uint16_t)(c->bp - 0x27);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = 0x0D32;
                push16(m, c, c->cs);
                push16(m, c, c->di);
                if (!call_0AF8_0B0B(m, c, 0x0E19))
                    return false;
                if (!call_0709_0768(m, c, 0x0E1E))
                    return false;

                c->di = (uint16_t)(c->bp - 0x19);
                push16(m, c, c->ss);
                push16(m, c, c->di);
                c->di = 0x0D58;
                push16(m, c, c->cs);
                push16(m, c, c->di);
                if (!call_0AF8_0B0B(m, c, 0x0E2D))
                    return false;
                push_byte_arg(m, c, 0x0D);
                push_byte_arg(m, c, 0x0A);
                push_byte_arg(m, c, 0x0F);
                if (!call_03C5_0039(m, c, 0x0E3B))
                    return false;
                cmp8(c, get_al(c), 0x59);
                if (get_al(c) == 0x59)
                    wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
            } else {
                wr8(m, c->ss, (uint16_t)(c->bp - 1), 1);
            }
        }
    }

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x15);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    if (!call_03F1_0137(m, c, 0x0E5A))
        return false;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_0077_0d70(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x28);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_gate_item_removal_with_spell_loss_prompt, 0x0D70u, ovl_0077_0d70)
