/* OVL_0075_0006, GAME.OVR unit 75h [0006h,0114h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0709, 0C3F)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03D0, 002A)
DOS16_CALL_FAR(0464, 0D71)
DOS16_CALL_FAR(0464, 1B52)
DOS16_CALL_FAR(03D0, 0025)
DOS16_CALL_FAR(0AF8, 0A5B)
DOS16_CALL_FAR(03D0, 002F)

/*
 * The pair kept at bp-4Ah/bp-48h is the one already reached; the pair kept at
 * bp-46h/bp-44h is the one just found.  The byte at bp-41h counts rows, and
 * the byte at bp-4Bh counts the rounds that found something new.
 */
static void keep_reached(machine *m, cpu *c)
{
    wr16(m, c->ss, (uint16_t)(c->bp - 0x4a), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x48), c->dx);
}

static void keep_found(machine *m, cpu *c)
{
    wr16(m, c->ss, (uint16_t)(c->bp - 0x46), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x44), c->dx);
}

/*
 * MOV AL,[bp-41h]; XOR AH,AH; MOV DI,AX; MOV CL,3; SHL DI,CL.  The shift count
 * The row byte becomes the byte offset of that row, and the registers it uses
 * are left as the original leaves them.
 */
static uint16_t row_offset(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x41)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    return c->di;
}

/* The row byte is stepped, and a full row resets it and counts one round. */
static void step_row(machine *m, cpu *c)
{
    uint16_t row = (uint16_t)(c->bp - 0x41);
    wr8(m, c->ss, row, inc8(c, rd8(m, c->ss, row)));

    set_al(c, rd8(m, c->ss, row));
    uint8_t last = rd8(m, c->ss, (uint16_t)(c->bp - 0x42));
    cmp8(c, get_al(c), last);
    if (get_al(c) > last) {               /* JBE is the unsigned test */
        wr8(m, c->ss, row, 1);
        uint16_t rounds = (uint16_t)(c->bp - 0x4b);
        wr8(m, c->ss, rounds, inc8(c, rd8(m, c->ss, rounds)));
    }
}

/* The found pair is taken as the new reached pair. */
static void adopt_found(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x46));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 0x44));
    keep_reached(m, c);
}

/*
 * One round of the sweep from 74h.  Returns false only when a callee does not
 * come back.  When the new pair is not further ahead than the reached pair,
 * the round ends at once, which is the jump to 0F9h.
 */
static bool one_round(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0xc)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + 0xa)));
    set_al(c, 1);
    push16(m, c, c->ax);

    uint16_t off = row_offset(m, c);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off - 0x42)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off - 0x44)));
    if (!call_03D0_0025(m, c, 0x0093))
        return false;

    if (!call_0709_0C3F(m, c, 0x0098))
        return false;
    keep_found(m, c);

    /* The byte at 49E2h is widened to a word, has 3 added, and is kept by the 0A5Bh helper. */
    set_al(c, rd8(m, c->ds, 0x49e2));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, 3);
    cwd(c);
    push16(m, c, c->dx);
    push16(m, c, c->ax);

    off = row_offset(m, c);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + off - 0x48));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + off - 0x46));
    c->cx = pop16(m, c);
    c->bx = pop16(m, c);
    if (!call_0AF8_0A5B(m, c, 0x00c1))
        return false;

    /* The helper's answer is kept, and the reached pair is taken off it. */
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x46));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 0x44));
    c->ax = sub16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0x4a)));
    c->dx = sbb16(c, c->dx, rd16(m, c->ss, (uint16_t)(c->bp - 0x48)));

    cmp16(c, c->dx, c->bx);
    if ((int16_t)c->dx > (int16_t)c->bx) {      /* JG */
        step_row(m, c);
        adopt_found(m, c);
        return true;
    }
    if ((int16_t)c->dx < (int16_t)c->bx) {      /* JL */
        return true;
    }

    cmp16(c, c->ax, c->cx);
    if (c->ax <= c->cx)                     /* JBE */
        return true;

    step_row(m, c);
    adopt_found(m, c);
    return true;
}

static void ovl_0075_0006(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x52);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x4b), 0);

    if (!call_0709_0C3F(m, c, 0x0015))
        return;
    keep_reached(m, c);

    /* The 16A8h helper gets the address bp-42h, the size 42h and an empty byte. */
    c->di = (uint16_t)(c->bp - 0x42);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x42;
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    if (!call_0AF8_16A8(m, c, 0x002c))
        return;

    /* The 0B0Bh helper gets the address bp-51h, then CS and 0. */
    c->di = (uint16_t)(c->bp - 0x51);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x003b))
        return;

    /* The 02Ah helper gets the byte at bp+8, the size 2, and the address bp-42h. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));
    push16(m, c, c->ax);
    set_al(c, 2);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x42);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03D0_002A(m, c, 0x004c))
        return;

    /* Eight words go to the 0D71h helper: the two frame words less one, two empty
     * bytes, the two words at bp-3Ah and bp-3Ch, and the pointer kept at 4A20h. */
    c->ax = dec16(c, rd16(m, c->ss, (uint16_t)(c->bp + 0xc)));
    push16(m, c, c->ax);
    c->ax = dec16(c, rd16(m, c->ss, (uint16_t)(c->bp + 0xa)));
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x3a)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x3c)));
    push16(m, c, rd16(m, c->ds, 0x4a22));
    push16(m, c, rd16(m, c->ds, 0x4a20));
    if (!call_0464_0D71(m, c, 0x006f))
        return;
    if (!call_0464_1B52(m, c, 0x0074))
        return;

    for (;;) {
        if (!one_round(m, c))
            return;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x4b)));
        uint8_t arg = rd8(m, c->ss, (uint16_t)(c->bp + 6));
        cmp8(c, get_al(c), arg);
        if (get_al(c) == arg)               /* JE: the sweep is over */
            break;
    }

    c->di = (uint16_t)(c->bp - 0x42);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_03D0_002F(m, c, 0x010e))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_play_timed_picture_frame_sweep, 0x0006u, ovl_0075_0006)
