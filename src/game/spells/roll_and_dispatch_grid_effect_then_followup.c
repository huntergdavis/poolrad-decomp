/* OVL_0086_2F4D, GAME.OVR unit 86h [2F4Dh,2F8Ch).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(28BC)
DOS16_CALL_NEAR(295B)

/* ovl_0086_2f4d takes no arguments. It reserves a 1-byte local at bp-1,
 * then makes one far call and two near calls with CS pushed. The callees may modify AX and memory, so
 * every byte read from memory is re-read at the point the original reads it. */
static void ovl_0086_2f4d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Reserve the local byte (SUB SP,2 sets FLAGS which reach call 1). */
    c->sp = sub16(c, c->sp, 2);

    /* The bytes at ds:6DB9 and ds:6DBA, pushed as words, stay for call 2.
     * Call 1 (removes 4 bytes) takes the words with AL=1 and AL=6. */
    set_al(c, rd8(m, c->ds, 0x6DB9));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, 0x6DBA));
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 6);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x2F66))
        return;

    /* Call 2 (removes 12 bytes): the two words left before call 1; AX after XOR AH,AH then ADD AX,0x14;
     * AL=4; then the local's address pushed as SS then DI (LEA, no read). */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 0x0014);
    push16(m, c, c->ax);
    set_al(c, 4);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_28BC(m, c, 0x2F78))
        return;

    /* Call 3 (removes 8 bytes): words pushed with AL = 3, 0x14, 4 and 0. */
    set_al(c, 3);
    push16(m, c, c->ax);
    set_al(c, 0x14);
    push16(m, c, c->ax);
    set_al(c, 4);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_near_295B(m, c, 0x2F88))
        return;

    /* MOV SP,BP; POP BP; RETF. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_roll_and_dispatch_grid_effect_then_followup, 0x2F4Du, ovl_0086_2f4d)
