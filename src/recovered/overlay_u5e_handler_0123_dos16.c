/* OVL_005E_0123, GAME.OVR unit 5Eh [0123h,0191h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 002F)

/* OVL_005E_0123 - Turbo Pascal routine, one argument, the far pointer at bp+6,
 * 2 bytes of locals. Clamps a byte (from record field 10Eh/11Ch) into
 * globals 681Ah/681Dh and asks 00B0:002F about it. */

/* MOV AL,value; PUSH AX (AX is pushed whole). */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* keep record field 11Ch in the local byte at bp-2 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11C)));
    wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));

    /* if field 10Eh is zero, add the word at es:[di+6E4h] to AX */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    uint8_t field = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
    cmp8(c, field, 0);
    if (field == 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));   /* XOR AH,AH */
        c->di = les(m, c, c->ds, 0x49D6);
        c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0x6E4)));
        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));
    }

    /* global flag 681Dh = 1; the local byte becomes 1 unless it is 1 to 60h */
    wr8(m, c->ds, 0x681D, 1);
    uint8_t v = rd8(m, c->ss, (uint16_t)(c->bp - 2));
    cmp8(c, v, 1);
    if (v < 1) {
        wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
    } else {
        cmp8(c, v, 0x60);
        if (v > 0x60)                           /* JBE skips the clamp */
            wr8(m, c->ss, (uint16_t)(c->bp - 2), 1);
    }

    /* the clamped byte doubled: MOV AL,[bp-2]; XOR AH,AH; SHL AX,1 -> global 681Ah */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 2)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shl16(c, c->ax, 1);
    wr8(m, c->ds, 0x681A, get_al(c));

    /* 00B0:002F with 12h and the caller's far pointer (bp+8 then bp+6) */
    push_al(m, c, 0x12);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 8)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 6)));
    if (!call_00B0_002F(m, c, 0x017D))
        return false;

    /* flag off; copy global 681Ah through the local at bp-1 back to AL */
    wr8(m, c->ds, 0x681D, 0);
    set_al(c, rd8(m, c->ds, 0x681A));
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_005e_0123(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_005e_0123, 0x0123u, ovl_005e_0123)
