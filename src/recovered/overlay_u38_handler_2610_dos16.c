/* OVL_0038_2610, GAME.OVR unit 38h [2610h,264Bh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0058)

/* Push the far pointer stored in the frame at bp+0Ch: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0E)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0x0C)));
}

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Body between prologue and the shared epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* Clear byte 4 of the record at bp+8. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 8));
    wr8(m, c->es, (uint16_t)(c->di + 4), 0);

    /* If the byte at 10Dh of the record at bp+0Ch is zero, skip everything. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    uint8_t marker = rd8(m, c->es, (uint16_t)(c->di + 0x10D));
    cmp8(c, marker, 0);
    if (marker == 0)              /* JE jumps to the epilogue at 0x2645 */
        return true;

    /* Push the frame's far pointer, then AL=6. */
    push_frame_pointer(m, c);
    push_al(m, c, 6);

    /* Argument: the far pointer ss:(bp-0Bh). LEA only computes the address. */
    c->di = (uint16_t)(c->bp - 0x0B);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* Argument: the far pointer cs:2605h. */
    c->di = 0x2605;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x2641))
        return false;

    /* Push CS + near call is one far call helper; it removes 10 argument bytes. */
    return call_near_0058(m, c, 0x2645);
}

static void ovl_0038_2610(machine *m, cpu *c)
{
    /* Prologue: save BP, new frame, reserve 0Ch bytes. SUB SP sets FLAGS
     * but the CMP at 2621h replaces them before the first call. */
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0C);

    if (!body(m, c))
        return;                                   /* a callee did not come back */

    /* Epilogue at 0x2645: drop every push after the frame, restore BP,
     * far return removing the caller's five argument words. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_2610, 0x2610u, ovl_0038_2610)
