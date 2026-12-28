/* OVL_002F_0D45, GAME.OVR unit 2Fh [0D45h,0DFEh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2E03)
DOS16_CALL_FAR(00BA, 2E46)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)
DOS16_CALL_FAR(0068, 0070)
DOS16_CALL_FAR(0068, 0043)
DOS16_CALL_FAR(0068, 0057)
DOS16_CALL_FAR(0068, 005C)

static bool body(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    if (!call_00BA_2E03(m, c, 0x0D56))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
        if (!call_00BA_2E46(m, c, 0x0D65))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0) {
            c->di = (uint16_t)(c->bp - 0x15);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->di = 0x0D30;
            push16(m, c, c->cs);
            push16(m, c, c->di);
            if (!call_0AF8_0B0B(m, c, 0x0D78))
                return false;
            return call_00BA_1693(m, c, 0x0D7D);
        }
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    if (!call_0068_0070(m, c, 0x0D90))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + 0x0A));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + 0x0C));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0E));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr16(m, c->es, (uint16_t)(c->di + 0x0A), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x0C), c->dx);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    if (!call_0068_0043(m, c, 0x0DBB))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
        wr8(m, c->es, c->di, 1);
        return true;
    }

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    if (!call_0068_0057(m, c, 0x0DD9))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x10)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    set_al(c, 0);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    return call_0068_005C(m, c, 0x0DF8);
}

static void ovl_002f_0d45(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x16);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0C);
}

DOS16_HANDLER(pr_gate_attack_and_store_runtime_target_pointer, 0x0D45u, ovl_002f_0d45)
