/* OVL_0038_23C2, GAME.OVR unit 38h [23C2h,23E0h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(2122)

/* Offsets in this routine's stack frame. */
enum { RECORD = 0x0C };

/* MOV AL,value; PUSH AX. AX is pushed whole, so AH keeps whatever it held. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Between prologue and epilogue. Returns false when a callee never came back. */
static bool body(machine *m, cpu *c)
{
    /* 23C5-23CD: follow the frame's record pointer to the record's word pair. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + RECORD));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));

    /* 23CD-23D7: push that far pointer, segment word first, then the flag argument. */
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0C)));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 0x0A)));
    push_al(m, c, 2);

    /* 23D8-23D9: push cs plus a near call is one far call inside this unit. */
    return call_near_2122(m, c, 0x23DC);
}

static void ovl_0038_23c2(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_23c2, 0x23C2u, ovl_0038_23c2)
