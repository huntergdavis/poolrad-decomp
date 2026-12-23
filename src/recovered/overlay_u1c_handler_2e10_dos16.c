/* OVL_001C_2E10, GAME.OVR unit 1Ch [2E10h,2E7Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(0078, 0025)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(0082, 0025)
DOS16_CALL_NEAR(2DD3)
DOS16_CALL_NEAR(0001)

/* OVL_001C_2E10 - Turbo Pascal routine, 0 arguments, 4 bytes of locals.
 * Dispatches on the byte the second library call returns (stored at bp-1):
 * 0 -> two calls, 8 -> one call, 9 -> save/restore a global pointer around
 * two local calls; everything else falls through. */

/* MOV AL,value; PUSH AX (AX is pushed whole). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* CMP byte [4430h],0; JE skips the pointer swap into 5D92h/5D94h */
    uint8_t marker = rd8(m, c->ds, 0x4430);
    cmp8(c, marker, 0);
    if (marker != 0) {
        c->ax = rd16(m, c->ds, 0x4436);
        c->dx = rd16(m, c->ds, 0x4438);
        wr16(m, c->ds, 0x5D92, c->ax);
        wr16(m, c->ds, 0x5D94, c->dx);
        wr8(m, c->ds, 0x4430, 0);
    }

    /* 002B:002A and 002B:0025, each with argument 1; keep the 2nd result */
    push_al(m, c, 1);
    if (!call_002B_002A(m, c, 0x2E38))
        return false;
    push_al(m, c, 1);
    if (!call_002B_0025(m, c, 0x2E40))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));

    /* CMP AL,0; JNE - branch on the stored byte */
    uint8_t result = get_al(c);
    cmp8(c, result, 0);
    if (result == 0) {
        if (!call_0078_0025(m, c, 0x2E4F))
            return false;
        if (!call_00BA_27D9(m, c, 0x2E54))
            return false;
    } else if (cmp8(c, result, 8), result == 8) {
        if (!call_0082_0025(m, c, 0x2E5F))
            return false;
    } else if (cmp8(c, result, 9), result == 9) {
        /* keep the word at 49EDh in the local at bp-3 across the call of 2DD3; put it back before the call of 0001 */
        c->ax = rd16(m, c->ds, 0x49ED);
        wr16(m, c->ss, (uint16_t)(c->bp - 3), c->ax);
        if (!call_near_2DD3(m, c, 0x2E6F))
            return false;
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 3));
        wr16(m, c->ds, 0x49ED, c->ax);
        if (!call_near_0001(m, c, 0x2E79))
            return false;
    }
    return true;
}

static void ovl_001c_2e10(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);       /* SUB SP,4 sets FLAGS that survive to the CMP */
    if (!body(m, c))
        return;                            /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);                         /* no arguments */
}

DOS16_HANDLER(pr_ovl_001c_2e10, 0x2E10u, ovl_001c_2e10)
