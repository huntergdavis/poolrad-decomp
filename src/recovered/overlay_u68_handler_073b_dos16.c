/* OVL_0068_073B, GAME.OVR unit 68h [073Bh,07F4h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(03D5, 002A)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(03D5, 0034)
DOS16_CALL_FAR(008C, 0025)
#include <stdint.h>
#include <stdbool.h>

/*
 * OVL_0068_073B (entry IP 073Bh, plain retf -- no arguments, no locals).
 *
 * DS:6AADh / DS:6AAEh are the party's x and y, DS:6AAFh its facing, and
 * DS:6AB0h / DS:6AB1h the two results written back. The routine
 *   1. calls 08AE:00DC with the word stored at DS:2628h;
 *   2. adds the step bytes at DS:(6AAF + 0x2736) and DS:(6AAF + 0x273F)
 *      into the two coordinates (the byte value in 6AAF is widened to a
 *      16-bit address offset by `xor ah,ah` + `mov di,ax`);
 *   3. wraps each coordinate into 0..0Fh: negative becomes 0Fh, and anything
 *      above 0Fh becomes 0;
 *   4. calls 03D5:002A with (x, y, facing) and stores AL at DS:6AB0h;
 *   5. calls 0AF8:16A8 with (DS, 6DDEh, 3, 1), which fills 3 bytes with 1;
 *   6. calls 03D5:0034 with (x, y) and stores AL at DS:6AB1h;
 *   7. reads the word at ES:(word@DS:49D6h + 594h), tests bit 0 and calls
 *      008C:0025 with (1,2) or (1,1) depending on that test.
 */

/* Global data slots used by this routine (all DS-relative). */
enum { PARTY_X = 0x6AAD, PARTY_Y = 0x6AAE, FACING = 0x6AAF,
       OUT_A = 0x6AB0, OUT_B = 0x6AB1,
       WORD_ARG = 0x2628, STR_BUFFER = 0x6DDE, PTR_SLOT = 0x49D6 };

/* Step tables, indexed by the facing. */
enum { STEP_X = 0x2736, STEP_Y = 0x273F };

/* MOV AL,v; PUSH AX -- the high byte pushed is whatever AH holds right now. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/*
 * add8 into a DS byte from a step table:
 *   MOV AL,[FACING]; XOR AH,AH; MOV DI,AX; MOV AL,[DI+off]; ADD [target],AL
 * The XOR zeroing of AH is what turns the byte into a 16-bit offset, and it
 * also leaves flags that the later compares overwrite anyway.
 */
static void add_step(machine *m, cpu *c, uint16_t target, uint16_t off)
{
    set_al(c, rd8(m, c->ds, FACING));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));   /* XOR AH,AH: 8-bit, flags too */
    c->di = c->ax;                              /* MOV DI,AX */
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + off)));
    wr8(m, c->ds, target,
        add8(c, rd8(m, c->ds, target), get_al(c)));
}

/* CMP [x],0 / JGE / MOV [x],0Fh / CMP [x],0Fh / JLE / MOV [x],0 */
static void wrap_coordinate(machine *m, cpu *c, uint16_t slot)
{
    uint8_t v = rd8(m, c->ds, slot);
    sub8(c, v, 0);                                /* CMP byte [x],0 */
    if (flag_s(c) != flag_o(c))                   /* JGE: SF==OF skips the write */
        wr8(m, c->ds, slot, 0x0F);

    v = rd8(m, c->ds, slot);                      /* the byte is read again */
    sub8(c, v, 0x0F);                             /* CMP byte [x],0Fh */
    if (flag_z(c) || flag_s(c) != flag_o(c))      /* JLE: <= 0Fh */
        return;
    wr8(m, c->ds, slot, 0);
}

/* Everything between the prologue and the epilogue. False = callee never
 * returned, in which case nothing else may change. */
static bool body(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, WORD_ARG));
    if (!call_08AE_00DC(m, c, 0x0747))
        return false;

    add_step(m, c, PARTY_X, STEP_X);
    add_step(m, c, PARTY_Y, STEP_Y);

    wrap_coordinate(m, c, PARTY_X);
    wrap_coordinate(m, c, PARTY_Y);

    push_al(m, c, rd8(m, c->ds, PARTY_X));
    push_al(m, c, rd8(m, c->ds, PARTY_Y));
    push_al(m, c, rd8(m, c->ds, FACING));
    if (!call_03D5_002A(m, c, 0x07A6))
        return false;

    wr8(m, c->ds, OUT_A, get_al(c));              /* MOV BYTE [6AB0h],AL */

    c->di = STR_BUFFER;                             /* MOV DI,6DDEh */
    push16(m, c, c->ds);
    push16(m, c, c->di);
    c->ax = 3;
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x07BA))
        return false;

    push_al(m, c, rd8(m, c->ds, PARTY_X));
    push_al(m, c, rd8(m, c->ds, PARTY_Y));
    if (!call_03D5_0034(m, c, 0x07C7))
        return false;

    wr8(m, c->ds, OUT_B, get_al(c));              /* MOV BYTE [6AB1h],AL */

    c->di = les(m, c, c->ds, PTR_SLOT);           /* LES DI,PTR [49D6h] */
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x594));
    c->ax = and16(c, c->ax, 1);
    c->ax = or16(c, c->ax, c->ax);                /* OR AX,AX: only FLAGS change */

    /* OR clears CF, so JBE jumps only when AX is 0. */
    if (flag_z(c)) {                              /* JBE 07E7 */
        set_al(c, 1);
        push16(m, c, c->ax);
        set_al(c, 1);
        push16(m, c, c->ax);
        return call_008C_0025(m, c, 0x07F2);
    }

    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 2);
    push16(m, c, c->ax);
    if (!call_008C_0025(m, c, 0x07E5))
        return false;
    return true;                                  /* JMP 07F2: the epilogue */
}

static void ovl_0068_073b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    if (!body(m, c))
        return;                                   /* a callee did not come back */

    c->bp = pop16(m, c);
    retf(m, c, 0);                                /* plain RETF: no arguments */
}

DOS16_HANDLER(pr_ovl_0068_073b, 0x073Bu, ovl_0068_073b)
