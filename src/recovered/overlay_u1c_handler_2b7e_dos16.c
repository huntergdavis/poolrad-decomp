/* OVL_001C_2B7E, GAME.OVR unit 1Ch [2B7Eh,2C03h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 0025)
DOS16_CALL_FAR(007C, 0043)
DOS16_CALL_FAR(00BA, 0BB8)
DOS16_CALL_FAR(00BA, 0767)

/* OVL_001C_2B7E - Turbo Pascal routine, 0 arguments, 6 bytes of locals.
 * Reads two operand bytes. The second, halved and with bit 7 set (bp-6), goes to
 * field 84h of the record at the far pointer kept at 5D92h; the first (bp-5) goes
 * to 007C:0043 and selects field 10Eh: 1 if it is 18h, otherwise 0. */

/* MOV AL,value; PUSH AX (AX is pushed whole). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* LES the far pointer stored at DS:5D92h into DI (helper sets ES). */
static void load_rec_pointer(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x5D92);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* 002B:002A(2), 002B:0025(1); result byte -> local at bp-5 */
    push_al(m, c, 2);
    if (!call_002B_002A(m, c, 0x2B8C))
        return false;
    push_al(m, c, 1);
    if (!call_002B_0025(m, c, 0x2B94))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 5), get_al(c));

    /* 007C:0043 with that byte re-read and pushed in AX */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 5)));
    push16(m, c, c->ax);
    if (!call_007C_0043(m, c, 0x2BA0))
        return false;

    /* 002B:0025(2); result byte -> local at bp-6, then AH=0, SHR AX,1,
     * store AL back, re-read and OR with 80h, store and re-read again. */
    push_al(m, c, 2);
    if (!call_002B_0025(m, c, 0x2BA8))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shr16(c, c->ax, 1);
    wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));
    set_al(c, or8(c, get_al(c), 0x80));
    wr8(m, c->ss, (uint16_t)(c->bp - 6), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 6)));

    /* store it in field 84h of the record at 5D92h */
    load_rec_pointer(m, c);
    wr8(m, c->es, (uint16_t)(c->di + 0x84), get_al(c));

    /* the local at bp-5 selects field 10Eh: 18h -> 1, anything else -> 0 */
    uint8_t first = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    cmp8(c, first, 0x18);
    if (first == 0x18) {
        load_rec_pointer(m, c);
        wr8(m, c->es, (uint16_t)(c->di + 0x10E), 1);
    } else {
        load_rec_pointer(m, c);
        wr8(m, c->es, (uint16_t)(c->di + 0x10E), 0);
    }

    /* 00BA:0BB8 and 00BA:0767 each with the record pointer (segment first) */
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    if (!call_00BA_0BB8(m, c, 0x2BF2))
        return false;
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    if (!call_00BA_0767(m, c, 0x2BFF))
        return false;
    return true;
}

static void ovl_001c_2b7e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);   /* SUB SP,6 sets FLAGS that survive to call 1 */
    if (!body(m, c))
        return;                        /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_2b7e, 0x2B7Eu, ovl_001c_2b7e)
