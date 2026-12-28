/* OVL_005E_39D2, GAME.OVR unit 5Eh [39D2h,3A86h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(1884)
DOS16_CALL_FAR(00BA, 2637)

static bool body(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ds, 0x6823);
    cmp8(c, mode, 2);
    if (mode != 2)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x0A));
    uint8_t field = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, field, 0);
    if (field == 0)
        return true;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    wr8(m, c->es, (uint16_t)(c->di + 4), 2);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x114), 2);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x116), 2);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x118), 4);

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    wr8(m, c->es, (uint16_t)(c->di + 0x113), 0);

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    c->di = (uint16_t)(c->bp - 0x0A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x39C9;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x3A3F))
        return false;

    set_al(c, 0x0A);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_00BA_16EC(m, c, 0x3A4A))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0C)));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0A)));
    set_al(c, 0);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_1884(m, c, 0x3A72))
        return false;

    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
    if (!call_00BA_2637(m, c, 0x3A7D))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    return true;
}

static void ovl_005e_39d2(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0A);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_set_rake_parameters_and_dispatch_linked_target, 0x39D2u, ovl_005e_39d2)
