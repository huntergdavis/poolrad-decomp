/* OVL_001E_02ED, GAME.OVR unit 1Eh [02EDh,03C6h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(00B0, 002A)

/* Bytes in this routine's frame, read and written through SS. */
static uint8_t frame_rd8(machine *m, cpu *c, int off)
{
    return rd8(m, c->ss, (uint16_t)(c->bp + off));
}

static void frame_wr8(machine *m, cpu *c, int off, uint8_t v)
{
    wr8(m, c->ss, (uint16_t)(c->bp + off), v);
}

/* INC byte [bp+N]: the helper only returns the new byte. */
static void frame_inc8(machine *m, cpu *c, int off)
{
    uint16_t slot = (uint16_t)(c->bp + off);
    wr8(m, c->ss, slot, inc8(c, rd8(m, c->ss, slot)));
}

/* LEA DI,[bp+N]; PUSH SS; PUSH DI - pushes the address of one frame slot. */
static void push_frame_address(machine *m, cpu *c, int off)
{
    c->di = (uint16_t)(c->bp + off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* PUSH WORD [0x5d94]; PUSH WORD [0x5d92] - the words read from DS:5d94 and DS:5d92. */
static void push_pointer_at_5d92(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5d94));
    push16(m, c, rd16(m, c->ds, 0x5d92));
}

/* AL becomes the byte at DS:<the byte at bp-0x106>+0x113; AH is cleared first. */
static void load_byte_at_113(machine *m, cpu *c)
{
    set_al(c, frame_rd8(m, c, -0x106));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x113)));
}

/* The last three instructions of the routine: MOV SP,BP; POP BP; RETF. */
static void finish(machine *m, cpu *c)
{
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

/* The first sweep: the byte at bp-0x106 is compared with 6 after every call. */
static bool sweep_one(machine *m, cpu *c)
{
    for (;;) {
        push_pointer_at_5d92(m, c);
        load_byte_at_113(m, c);
        push16(m, c, c->ax);
        push_frame_address(m, c, -4);
        if (!call_00BA_2199(m, c, 0x032d))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));        /* OR AL,AL */
        if (get_al(c) != 0)
            frame_wr8(m, c, -0x107, 1);                 /* JE not taken: AL is not zero */

        uint8_t counter = frame_rd8(m, c, -0x106);
        cmp8(c, counter, 6);
        if (counter == 6)
            return true;
        frame_inc8(m, c, -0x106);                     /* INC byte [bp-0x106], then the same calls repeat */
    }
}

/* The second sweep: call_00B0_002A again while byte [bp-0x106] is not 6, with AX and DX cleared. */
static bool sweep_two(machine *m, cpu *c)
{
    for (;;) {
        push_pointer_at_5d92(m, c);
        load_byte_at_113(m, c);
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        if (!call_00B0_002A(m, c, 0x03b6))
            return false;

        uint8_t counter = frame_rd8(m, c, -0x106);
        cmp8(c, counter, 6);
        if (counter == 6)
            return true;
        frame_inc8(m, c, -0x106);
    }
}

static void ovl_001e_02ed(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x118);

    /* The frame bytes this routine works with: bp-0x107, bp-0x104, bp-0x105, bp-0x106. */
    frame_wr8(m, c, -0x107, 0);
    frame_wr8(m, c, -0x104, 0);
    frame_wr8(m, c, -0x105, 0x59);
    frame_wr8(m, c, -0x106, 1);

    if (!sweep_one(m, c))
        return;

    uint8_t marker = frame_rd8(m, c, -0x107);
    cmp8(c, marker, 0);
    if (marker == 0) {
        /* Only when bp-0x107 is zero: the two calls, then AL goes back to bp-0x105. */
        push_frame_address(m, c, -0x118);
        push16(m, c, c->cs);
        c->di = 0x2cf;
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0354))
            return;
        if (!call_near_0013(m, c, 0x0358))
            return;
        frame_wr8(m, c, -0x105, get_al(c));
    }

    uint8_t first_result = frame_rd8(m, c, -0x105);
    cmp8(c, first_result, 0x59);
    if (first_result != 0x59) {
        finish(m, c);
        return;
    }

    /* bp-0x105 still holds 0x59: the second pair of calls. */
    push_frame_address(m, c, -0x114);
    push16(m, c, c->cs);
    c->di = 0x2e0;
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0373))
        return;
    c->ax = 0x3e8;
    push16(m, c, c->ax);
    if (!call_near_00BF(m, c, 0x037b))
        return;
    frame_wr8(m, c, -0x105, get_al(c));

    uint8_t second_result = frame_rd8(m, c, -0x105);
    cmp8(c, second_result, 0x59);
    if (second_result != 0x59) {
        finish(m, c);
        return;
    }

    wr8(m, c->ds, 0x681f, 1);
    frame_wr8(m, c, -0x106, 1);
    if (!sweep_two(m, c))
        return;
    wr8(m, c->ds, 0x681f, 0);

    finish(m, c);
}

DOS16_HANDLER(pr_temple_cure_disease, 0x02EDu, ovl_001e_02ed)
