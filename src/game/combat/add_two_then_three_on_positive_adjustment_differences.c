/* OVL_005E_1B1E, GAME.OVR unit 5Eh [1B1Eh,1BD8h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 255B)
DOS16_CALL_FAR(00BA, 2E03)

/* Compute sign-extended [bp-2] minus sign-extended [bp-1] into AX. */
static int16_t diff_locals(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    cbw(c);
    c->dx = c->ax;
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    return (int16_t)c->ax;
}

static bool body(machine *m, cpu *c)
{
    uint16_t bp_m1 = (uint16_t)(c->bp - 1);
    uint16_t bp_m2 = (uint16_t)(c->bp - 2);
    uint16_t bp_p6 = (uint16_t)(c->bp + 6);
    uint16_t bp_pE = (uint16_t)(c->bp + 0x0E);
    uint16_t bp_p10 = (uint16_t)(c->bp + 0x10);

    push16(m, c, rd16(m, c->ss, bp_p10));
    push16(m, c, rd16(m, c->ss, bp_pE));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0A)));
    if (!call_00BA_255B(m, c, 0x1B35))
        return false;
    wr8(m, c->ss, bp_m2, get_al(c));

    push16(m, c, rd16(m, c->ss, bp_p10));
    push16(m, c, rd16(m, c->ss, bp_pE));
    if (!call_00BA_2E03(m, c, 0x1B43))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        c->di = les(m, c, c->ss, bp_pE);
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0xCC));
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x2E)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        set_cl(c, 4);
        c->di = shl16(c, c->di, get_cl(c));
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x558E)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = dec16(c, c->ax);
        cwd(c);
        c->cx = 3;
        div16(c, c->cx);
        wr8(m, c->ss, bp_m1, get_al(c));
    } else {
        set_al(c, rd8(m, c->ss, bp_m2));
        wr8(m, c->ss, bp_m1, get_al(c));
    }

    int16_t d = diff_locals(m, c);
    c->ax = or16(c, c->ax, c->ax);
    if (d > 0) {
        diff_locals(m, c);
        wr8(m, c->ss, bp_m2, get_al(c));
        c->di = les(m, c, c->ss, bp_p6);
        set_al(c, rd8(m, c->es, c->di));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = inc16(c, c->ax);
        c->ax = inc16(c, c->ax);
        c->di = les(m, c, c->ss, bp_p6);
        wr8(m, c->es, c->di, get_al(c));
    }

    d = diff_locals(m, c);
    c->ax = or16(c, c->ax, c->ax);
    if (d > 0) {
        diff_locals(m, c);
        wr8(m, c->ss, bp_m2, get_al(c));
        c->di = les(m, c, c->ss, bp_p6);
        set_al(c, rd8(m, c->es, c->di));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 3);
        c->di = les(m, c, c->ss, bp_p6);
        wr8(m, c->es, c->di, get_al(c));
    }

    return true;
}

static void ovl_005e_1b1e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0C);
}

DOS16_HANDLER(pr_add_two_then_three_on_positive_adjustment_differences, 0x1B1Eu, ovl_005e_1b1e)
