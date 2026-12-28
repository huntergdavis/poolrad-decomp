/* OVL_03C6_00E3, GAME.OVR unit 3C6h [00E3h,0105h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0464, 2A0D)

/* OVL_03C6:00E3 -- Turbo Pascal prologue/epilogue with one guarded pair of
 * calls. A byte flag at DS:4A1E is compared with 1; only when it equals 1 do
 * the two calls to the 0464:2A0D helper happen. The helper removes 4 argument
 * bytes, so each call site pushes two argument words. */

enum { FLAG_ADDR = 0x4A1E };   /* byte compared with 1 at 00E6 */

/* Everything between the prologue and the shared epilogue. Returns false when
 * a callee never came back, in which case nothing more may change. */
static bool body(machine *m, cpu *c)
{
    uint8_t flag = rd8(m, c->ds, FLAG_ADDR); /* 00E6 MOV AL, byte ptr [4A1E] */
    set_al(c, flag);
    sub8(c, get_al(c), 1);              /* 00E9 CMP AL, 1 (an 8-bit compare) */
    if (flag != 1)                      /* 00EB JNE 0x103: skip both calls */
        return true;

    /* 00ED..00F3: PUSH 0, PUSH 8 then the first call. */
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 8);
    push16(m, c, c->ax);
    if (!call_0464_2A0D(m, c, 0x00F8))
        return false;

    /* 00F8..00FE: PUSH 8, PUSH 0 then the second call. */
    set_al(c, 8);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    return call_0464_2A0D(m, c, 0x0103);
}

static void ovl_03c6_00e3(machine *m, cpu *c)
{
    push16(m, c, c->bp);      /* 00E3 PUSH BP */
    c->bp = c->sp;            /* 00E4 MOV BP, SP */

    if (!body(m, c))
        return;               /* callee did not return: leave the machine alone */

    c->bp = pop16(m, c);      /* 0103 POP BP */
    retf(m, c, 0);            /* 0104 RETF (no arguments removed) */
}

DOS16_HANDLER(pr_apply_mode_one_crossed_palette_pairs, 0x00E3u, ovl_03c6_00e3)
