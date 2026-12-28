/* OVL_0077_299C, GAME.OVR unit 77h [299Ch,2B0Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0096, 002A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(00BA, 1816)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0096, 0025)

static bool copy_label(machine *m, cpu *c, uint16_t src_off, uint16_t ret_ip)
{
    c->di = src_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x2A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

static bool body(machine *m, cpu *c)
{
    uint8_t kind = rd8(m, c->ss, (uint16_t)(c->bp + 0x10));
    set_al(c, kind);

    bool matched = true;
    cmp8(c, kind, 0);
    if (kind == 0) {
        if (!copy_label(m, c, 0x2939, 0x29BD)) return false;
    } else if ((cmp8(c, kind, 1), kind == 1)) {
        if (!copy_label(m, c, 0x2943, 0x29D7)) return false;
    } else if ((cmp8(c, kind, 2), kind == 2)) {
        if (!copy_label(m, c, 0x2951, 0x29F1)) return false;
    } else if ((cmp8(c, kind, 3), kind == 3)) {
        if (!copy_label(m, c, 0x295B, 0x2A0A)) return false;
    } else if ((cmp8(c, kind, 4), kind == 4)) {
        if (!copy_label(m, c, 0x2966, 0x2A23)) return false;
    } else if ((cmp8(c, kind, 5), kind == 5)) {
        if (!copy_label(m, c, 0x2975, 0x2A3C)) return false;
    } else if ((cmp8(c, kind, 6), kind == 6)) {
        if (!copy_label(m, c, 0x2985, 0x2A55)) return false;
    } else {
        matched = false;
    }
    if (!matched)
        wr8(m, c->ss, (uint16_t)(c->bp - 0x2A), 0);

    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x10)));
    if (!call_0096_002A(m, c, 0x2A64))
        return false;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    wr8(m, c->es, c->di, get_al(c));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    uint8_t ok = rd8(m, c->es, c->di);
    cmp8(c, ok, 0);
    if (ok == 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);
    } else {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
        int16_t count = (int16_t)rd16(m, c->es, c->di);
        cmp16(c, (uint16_t)count, 0);
        if (count < 0) {
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 0x26);
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 0);
            push_byte_arg(m, c, 0);
            c->di = (uint16_t)(c->bp - 0x2B);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x2993;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x2AA0))
                return false;
            if (!call_03F1_02E8(m, c, 0x2AA5))
                return false;

            push16(m, c, rd16(m, c->ds, 0x5D94));
            push16(m, c, rd16(m, c->ds, 0x5D92));
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 1);
            if (!call_00BA_1816(m, c, 0x2ABB))
                return false;

            c->di = les(m, c, c->ds, 0x5D92);
            set_al(c, rd8(m, c->es, c->di));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 4);
            push16(m, c, c->ax);
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 0x0A);
            c->di = (uint16_t)(c->bp - 0x12A);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x2994;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x2ADE))
                return false;
            c->di = (uint16_t)(c->bp - 0x2A);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            if (!call_0AF8_0B98(m, c, 0x2AE8))
                return false;
            if (!call_0709_0626(m, c, 0x2AED))
                return false;
        }

        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0E)));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_0096_0025(m, c, 0x2AFB))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_0077_299c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x012A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0C);
}

DOS16_HANDLER(pr_show_spell_list_and_return_selection, 0x299Cu, ovl_0077_299c)
