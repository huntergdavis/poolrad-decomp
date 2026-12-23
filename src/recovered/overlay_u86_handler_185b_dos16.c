/* OVL_0086_185B, GAME.OVR unit 86h [185Bh,1904h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)
DOS16_CALL_FAR(00B0, 0025)
DOS16_CALL_FAR(00B0, 0052)

/* PUSH word [off + 2] ; PUSH word [off] -- far pointer, segment word first. */
static void push_far(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* MOV AL,value ; PUSH AX (AH keeps whatever it held). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

static bool body(machine *m, cpu *c)
{
    uint16_t ptrslot = (uint16_t)(c->bp - 8);

    /* Copy the two global words of the current far pointer into the frame. */
    c->ax = rd16(m, c->ds, 0x6C95);
    c->dx = rd16(m, c->ds, 0x6C97);
    wr16(m, c->ss, ptrslot, c->ax);
    wr16(m, c->ss, (uint16_t)(ptrslot + 2), c->dx);

    /* JNE 1883 when magic <> 1; only magic = 1 clears the globals, then jumps to the epilogue */
    c->di = les(m, c, c->ss, ptrslot);
    uint8_t magic = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, magic, 1);
    if (magic == 1) {
        c->ax = xor16(c, c->ax, c->ax);   /* XOR AX,AX */
        wr16(m, c->ds, 0x6C95, c->ax);
        wr16(m, c->ds, 0x6C97, c->ax);
        return true;
    }

    /* 1883: call 00BA:2199 with the pointer, $37 and a buffer pointer at bp-4 */
    push_far(m, c, ptrslot);
    push_al(m, c, 0x37);
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x1896))
        return false;

    /* OR AL,AL : JE -> epilogue */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    /* if rec^.locked = 0 then rec^.locked := 1 */
    c->di = les(m, c, c->ss, ptrslot);
    uint8_t locked = rd8(m, c->es, (uint16_t)(c->di + 0x11B));
    cmp8(c, locked, 0);
    if (locked == 0) {
        c->di = les(m, c, c->ss, ptrslot);
        wr8(m, c->es, (uint16_t)(c->di + 0x11B), 1);
    }

    /* 18AE: seven words for 08C3, plus the far pointer $184F for 0AF8:0B0B */
    set_al(c, rd8(m, c->ds, 0x681B));
    push16(m, c, c->ax);
    push_al(m, c, 0xFF);
    push_al(m, c, 0x01);
    push_al(m, c, 0x00);
    push_al(m, c, 0x00);
    c->di = (uint16_t)(c->bp - 0x14);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x184F;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x18CD))
        return false;

    if (!call_near_08C3(m, c, 0x18D1))   /* push cs + near call */
        return false;

    /* 18D1: call 00B0:0025 */
    push_al(m, c, 0x4E);
    push_far(m, c, ptrslot);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    push_al(m, c, 0x01);
    if (!call_00B0_0025(m, c, 0x18E8))
        return false;

    /* 18E8: call 00B0:0052, which returns into the epilogue */
    push_far(m, c, ptrslot);
    push_al(m, c, 0x0F);
    c->ax = 0x000A;
    push16(m, c, c->ax);
    push_al(m, c, 0xFF);
    push_al(m, c, 0x01);
    return call_00B0_0052(m, c, 0x1900);
}

static void ovl_0086_185b(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x14);   /* SUB SP,20 sets FLAGS that survive to the first call */
    if (!body(m, c))
        return;
    c->sp = c->bp;               /* 1900: MOV SP,BP */
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_185b, 0x185Bu, ovl_0086_185b)
