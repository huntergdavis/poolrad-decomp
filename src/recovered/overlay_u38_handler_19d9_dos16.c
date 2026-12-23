/* OVL_0038_19D9, GAME.OVR unit 38h [19D9h,1A19h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 008E)
DOS16_CALL_NEAR(001F)

/* OVL_0038:19D9 -- a Turbo Pascal routine that takes 5 words of arguments (`retf 0xa`)
 * and reserves 2 bytes of locals. Frame slots: the record far pointer at bp+0xc,
 * the item far pointer at bp+8. */

enum { ITEM = 0x08, RECORD = 0x0C, LOCAL = 1 };

/* Push the far pointer stored in the frame: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL,value; PUSH AX -- AX is pushed whole, so AH keeps whatever it held. */
static void push_al_value(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Everything between the prologue and the shared epilogue at 1A13h. Returns false
 * when a callee never came back. */
static bool body(machine *m, cpu *c)
{
    push_frame_pointer(m, c, RECORD);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + RECORD));
    push_al_value(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    if (!call_00B0_008E(m, c, 0x19F3))         /* its 3 pushed words = 6 argument bytes */
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));    /* OR AL,AL: AL stays, FLAGS change */
    if (get_al(c) != 0)
        return true;                             /* JNE 1A13h skips the second block */

    push_frame_pointer(m, c, RECORD);
    push_al_value(m, c, 0x4E);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
    push_al_value(m, c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_near_001F(m, c, 0x1A10))         /* its 5 pushed words = 10 argument bytes */
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL), get_al(c));   /* MOV BYTE [bp-1],AL */
    return true;
}

static void ovl_0038_19d9(machine *m, cpu *c)
{
    push16(m, c, c->bp);                     /* PUSH BP */
    c->bp = c->sp;                        /* MOV BP,SP */
    c->sp = sub16(c, c->sp, 2);            /* SUB SP,2 -- its FLAGS reach the first call */
    if (!body(m, c))
        return;                            /* a callee did not come back: change nothing more */
    c->sp = c->bp;                    /* MOV SP,BP: drop the locals and leftover words */
    c->bp = pop16(m, c);              /* POP BP */
    retf(m, c, 10);                    /* RETF 0xa: removes the caller's 5 argument words */
}

DOS16_HANDLER(pr_ovl_0038_19d9, 0x19D9u, ovl_0038_19d9)
