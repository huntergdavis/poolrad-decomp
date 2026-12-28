/* RES_0709_017C, START.EXE segment 709h [017Ch,01DFh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0802, 0716)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0AF8, 0254)

static uint16_t slot(machine *m, cpu *c, int off)
{
    return rd16(m, c->ss, (uint16_t)(c->bp + off));
}

/* LEA DI,[bp+off]; PUSH SS; PUSH DI - a local passed as a far pointer. */
static void push_local_address(machine *m, cpu *c, int off)
{
    c->di = (uint16_t)(c->bp + off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* The two arguments of the calls at 018Ch and 019Bh: a local's address, then
   DI holding a word inside this unit, pushed as CS then DI. */
static void push_local_and_unit_word(machine *m, cpu *c, int off, uint16_t word)
{
    push_local_address(m, c, off);
    c->di = word;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* A far pointer held in a slot: ES and DI are taken from LES, in that order. */
static void push_pointer_from_slot(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = les(m, c, seg, off);
    push16(m, c, c->es);
    push16(m, c, c->di);
}

/* 0182h-01D6h. Returns false when a callee did not come back. */
static bool body(machine *m, cpu *c)
{
    push_local_and_unit_word(m, c, -0x0C, 0x171);
    if (!call_0AF8_0B0B(m, c, 0x0191))
        return false;

    push_local_and_unit_word(m, c, -0x11, 0x177);
    if (!call_0AF8_0B0B(m, c, 0x01A0))
        return false;

    set_al(c, 0xC9);
    push16(m, c, c->ax);                     /* AX is pushed whole */
    push_local_address(m, c, -2);
    push_local_address(m, c, -6);
    if (!call_0802_0716(m, c, 0x01B2))
        return false;

    uint16_t count = slot(m, c, -2);
    cmp16(c, count, 0);
    if (count != 0) {
        push_pointer_from_slot(m, c, c->ss, (uint16_t)(c->bp - 6));
        push_pointer_from_slot(m, c, c->ds, 0x5E20);
        push16(m, c, slot(m, c, -2));
        if (!call_0AF8_1685(m, c, 0x01CD))
            return false;

        push16(m, c, slot(m, c, -4));
        push16(m, c, slot(m, c, -6));
        push16(m, c, slot(m, c, -2));
        if (!call_0AF8_0254(m, c, 0x01DB))
            return false;
    }
    return true;
}

static void res_0709_017c(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);

    if (!body(m, c))
        return;                                /* a callee did not come back */

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_load_ega_font_block, 0x017Cu, res_0709_017c)
