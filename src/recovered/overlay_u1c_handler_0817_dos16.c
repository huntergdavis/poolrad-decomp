/* OVL_001C_0817, GAME.OVR unit 1Ch [0817h,0851h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 0048)

/* Push AL (whole AX, AH kept from before) after MOV AL,value. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* The far pointer stored at ds:49D6h, loaded with LES (sets ES from +2). */
static uint16_t counter_off(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49D6);
    return (uint16_t)(c->di + 0x582);
}

/* Everything between prologue and the shared epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    uint16_t off = counter_off(m, c);
    uint16_t count = rd16(m, c->es, off);
    cmp16(c, count, 0);
    if (count == 0)       /* JBE after CMP ...,0 means the word is zero */
        return true;      /* jump straight to the epilogue at 0x84B */

    /* Reload the pointer, then DEC the word in place. */
    off = counter_off(m, c);
    wr16(m, c->es, off, dec16(c, rd16(m, c->es, off)));

    /* Push the three string/byte arguments. */
    push_al(m, c, rd8(m, c->ds, 0x6F81));
    push_al(m, c, rd8(m, c->ds, 0x6F82));
    off = counter_off(m, c);
    push_al(m, c, rd8(m, c->es, off));

    /* Then the far pointer ds:84C8h, segment first. */
    c->di = 0x84C8;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    return call_002B_0048(m, c, 0x084B);
}

static void ovl_001c_0817(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    if (!body(m, c))
        return;                                   /* a callee did not come back */

    /* Shared epilogue at 0x84B: INC the word at 49EDh, restore BP, far return. */
    wr16(m, c->ds, 0x49ED, inc16(c, rd16(m, c->ds, 0x49ED)));
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_0817, 0x0817u, ovl_001c_0817)
