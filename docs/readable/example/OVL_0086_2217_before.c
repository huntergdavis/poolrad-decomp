/* BEFORE: src/recovered/overlay_u86_handler_2217_dos16.c without comments; 3 lines joined to fit 40. */
#include "dos16.h"
DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)
enum { LOCALS = 8, PTR_OFF = 0x6C95, PTR_SEG = 0x6C97 };
static void push_global_pointer(machine *m, cpu *c) { push16(m, c, rd16(m, c->ds, PTR_SEG)); push16(m, c, rd16(m, c->ds, PTR_OFF)); }
static void push_al_value(machine *m, cpu *c, uint8_t value) { set_al(c, value); push16(m, c, c->ax); }
static bool body(machine *m, cpu *c)
{
    push_global_pointer(m, c);
    push_al_value(m, c, 0x21);
    if (!call_00B0_006B(m, c, 0x222D))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;
    push_global_pointer(m, c);
    push_al_value(m, c, 1);
    c->di = (uint16_t)(c->bp - LOCALS);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x220F;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x224B))
        return false;
    return call_00BA_1FEB(m, c, 0x2250);
}
static void ovl_0086_2217(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, LOCALS);
    if (!body(m, c)) return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}
DOS16_HANDLER(pr_ovl_0086_2217, 0x2217u, ovl_0086_2217)
