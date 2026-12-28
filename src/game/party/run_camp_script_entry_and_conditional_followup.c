/* OVL_001C_2DD3, GAME.OVR unit 1Ch [2DD3h,2E10h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(3171)
DOS16_CALL_FAR(0075, 0025)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(03CA, 0025)

/* ovl_001c_2dd3 reserves a 1-byte local at bp-1, calls a near routine with
 * a word read from ds:49E7, then passes the local's address (ss,di) to
 * 0075:0025. If the local is still 0 afterwards it skips ahead to the
 * 03CA:0025 call; otherwise it calls 00BA:27D9 and the near routine again. */
static void ovl_001c_2dd3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Reserve the local byte and clear it (frame slots live in SS). */
    c->sp = sub16(c, c->sp, 2);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0);

    /* Near far-call with the word stored at ds:49E7. */
    push16(m, c, rd16(m, c->ds, 0x49E7));
    if (!call_near_3171(m, c, 0x2DE5))
        return;

    /* LEA DI,[bp-1]: DI is the address, no memory read. Push SS then DI. */
    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0075_0025(m, c, 0x2DEF))
        return;

    /* CMP byte [bp-1], 0 / JE: a zero local jumps to the 03CA call. */
    uint8_t local = rd8(m, c->ss, (uint16_t)(c->bp - 1));
    cmp8(c, local, 0);
    if (local != 0) {
        if (!call_00BA_27D9(m, c, 0x2DFA))
            return;

        /* Same near routine again with the word at ds:49E9. */
        push16(m, c, rd16(m, c->ds, 0x49E9));
        if (!call_near_3171(m, c, 0x2E02))
            return;
    }

    if (!call_03CA_0025(m, c, 0x2E07))
        return;

    wr8(m, c->ds, 0x557D, 0);

    /* MOV SP,BP; POP BP; RETF. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_run_camp_script_entry_and_conditional_followup, 0x2DD3u, ovl_001c_2dd3)
