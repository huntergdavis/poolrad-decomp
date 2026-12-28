/* OVL_03CE_0022, GAME.OVR unit 3CEh [0022h,00F1h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0464, 00FF)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0464, 0111)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0464, 2595)
DOS16_CALL_FAR(0899, 0104)

/* Stack slots in this routine's frame:
 *   bp+8   byte argument 3 (a mode/limit flag)
 *   bp+0xa/0xc  far pointer argument (offset at bp+0xa, segment at bp+0xc)
 *   bp-0x100 0x100-byte local buffer reserved by the SP - 0x108 prologue
 *   bp-0x104/bp-0x102 a far pointer the routine fills in
 *   bp-0x106/bp-0x108 two product words
 */

/* Push a far pointer the way the original does: segment word first, then offset. */
static void push_far(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, seg);
    push16(m, c, off);
}

/* PUSH AX after MOV AL,value; AX goes on the stack whole, so AH stays whatever it was. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* XOR AH,AH: clears the high byte and sets FLAGS. */
static void clear_ah(cpu *c)
{
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
}

/* Everything between the prologue and the epilogue. False = a callee never came back. */
static bool body(machine *m, cpu *c)
{
    /* 0029: the caller's far pointer, straight from the frame. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0A));
    push_far(m, c, c->es, c->di);

    /* 002E: read up to 0xFF bytes into the local buffer. */
    c->di = (uint16_t)(c->bp - 0x100);
    push_far(m, c, c->ss, c->di);
    c->ax = 0xFF;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x003D))
        return false;

    /* 003D: CMP byte [bp+8],0x7F; JBE jumps to 0064, skipping the whole block below. */
    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + 8));
    sub8(c, mode, 0x7F);
    if (mode > 0x7F) {
        if (!call_0464_00FF(m, c, 0x0048))
            return false;

        /* 0048: store an empty string (nil far pointer, length 0) at 0x8608. */
        c->di = 0x8608;
        push_far(m, c, c->ds, c->di);
        c->di = 0;
        push_far(m, c, c->cs, c->di);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        if (!call_0AF8_0919(m, c, 0x005A))
            return false;
        if (!call_0AF8_084A(m, c, 0x005F))
            return false;
        if (!call_0899_0000(m, c, 0x0064))
            return false;
    }

    /* 0064: clear the pointer slot and the two product words. */
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x104), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x102), c->ax);

    /* 006E: buffer + nil far pointer + three words for the 7-argument routine. */
    c->di = (uint16_t)(c->bp - 0x100);
    push_far(m, c, c->ss, c->di);
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_al(m, c, 0);
    c->di = (uint16_t)(c->bp - 0x104);
    push_far(m, c, c->ss, c->di);
    if (!call_0464_0111(m, c, 0x0088))
        return false;

    /* 0088: length byte * the record size at +0x11 -> first product word. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x104));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 8)));
    clear_ah(c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x104));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + 0x11)));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x106), c->ax);

    /* 009E: mode byte * the same record size -> second product word. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 8)));
    clear_ah(c);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x104));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + 0x11)));
    wr16(m, c->ss, (uint16_t)(c->bp - 0x108), c->ax);

    /* 00AF: when the two words at 0x5E52/0x5E54 are not both zero, copy the records. */
    c->ax = rd16(m, c->ds, 0x5E52);
    c->ax = or16(c, c->ax, rd16(m, c->ds, 0x5E54));
    if (c->ax != 0) {
        /* The offset half of the far pointer stored at bp-0x104; ES keeps its
         * segment from the LES at 00A3, so this pair pushes that pointer +0x17. */
        c->di = rd16(m, c->ss, (uint16_t)(c->bp - 0x104));
        c->di = add16(c, c->di, 0x17);
        push_far(m, c, c->es, c->di);
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0x108));
        c->di = les(m, c, c->ds, 0x5E52);
        c->di = add16(c, c->di, c->ax);
        c->di = add16(c, c->di, 0x17);
        push_far(m, c, c->es, c->di);
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x106)));
        if (!call_0AF8_1685(m, c, 0x00DB))
            return false;
    }

    /* 00DB: release the buffer, then the tail call. */
    c->di = (uint16_t)(c->bp - 0x104);
    push_far(m, c, c->ss, c->di);
    if (!call_0464_2595(m, c, 0x00E6))
        return false;
    return call_0899_0104(m, c, 0x00EB);
}

static void ovl_03ce_0022(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x108);   /* SUB SP sets FLAGS that reach the first call */
    if (!body(m, c))
        return;                          /* the callee did not come back */
    c->sp = c->bp;                      /* 00EB: drop the locals' space */
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_load_picture_block_into_24x24_tile_set, 0x0022u, ovl_03ce_0022)
