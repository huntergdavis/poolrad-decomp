/* OVL_0038_1A19, GAME.OVR unit 38h [1A19h,1A4Ch).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_FAR(00B0, 007F)

/* Stack-frame slot holding the far pointer to the record descriptor. */
enum { DESCRIPTOR = 0x0C };

/* LES DI,[bp+0xc] then LES DI,ES:[DI+0x108]: DI ends up the field list,
 * ES the segment that list lives in. The second LES re-reads ES, so the
 * segment set by the first one is what is dereferenced. */
static void load_field_list(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + DESCRIPTOR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
}

/* MOV AL,value; PUSH AX. AH is left alone, and AX is pushed whole. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Everything between the prologue and the epilogue. Returns false when a
 * callee never came back, in which case nothing more may change. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, 0x6819, 9);            /* mov byte ptr [0x6819], 9 */

    load_field_list(m, c);
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0C)));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0A)));
    push_al(m, c, 2);
    push_al(m, c, 0x0A);
    if (!call_00B0_004D(m, c, 0x1A3C))
        return false;

    push16(m, c, c->ax);                 /* the callee's AX, pushed as is */
    push_al(m, c, 0);
    push_al(m, c, 0);
    return call_00B0_007F(m, c, 0x1A48);
}

static void ovl_0038_1a19(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_1a19, 0x1A19u, ovl_0038_1a19)
