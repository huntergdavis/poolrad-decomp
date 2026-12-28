/* OVL_0038_10DE, GAME.OVR unit 38h [10DEh,1168h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(001F)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(00B0, 0052)

/* Stack-frame slots for this routine's arguments.
 * The far pointer (offset low, segment high) lives at bp+0x0C / bp+0x0E;
 * another far pointer lives at bp+0x08 / bp+0x0A. */
enum { POINTER = 0x0C, ITEM = 0x08, LOCALS = 0x10 };

/* Push the far pointer stored at bp+0x0C: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + POINTER + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + POINTER)));
}

/* MOV AL, value; PUSH AX (the high byte pushed is whatever AH still holds). */
/* The 1134 block: the low-count path, reached by the JBE at 1109.
 * Returns false if a callee never came back. */
static bool low_count_path(machine *m, cpu *c)
{
    push_frame_pointer(m, c);
    push_byte_arg(m, c, 0x1F);

    /* LEA DI, [BP - 4]: a stack slot address, no memory read. */
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x1147))
        return false;

    uint8_t found = or8(c, get_al(c), get_al(c)); /* OR AL,AL: only FLAGS change */
    if (found != 0)                                /* JNE 0x1162 */
        return true;

    push_frame_pointer(m, c);
    push_byte_arg(m, c, 0x1F);
    c->ax = xor16(c, c->ax, c->ax);                /* XOR AX,AX: AX = 0, FLAGS set */
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0xFF);
    push_byte_arg(m, c, 0);
    return call_00B0_0052(m, c, 0x1162);
}

/* Everything between the prologue and the shared epilogue. */
static bool body(machine *m, cpu *c)
{
    /* 10E4-10FA: call 001F with the frame pointer, 43, one byte of the item, 60. */
    push_frame_pointer(m, c);
    push_byte_arg(m, c, 0x2B);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
    push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    c->ax = 0x003C;
    push16(m, c, c->ax);
    if (!call_near_001F(m, c, 0x10FD))
        return false;

    uint8_t first = or8(c, get_al(c), get_al(c));  /* 10FD OR AL,AL */
    if (first == 0)                                /* 10FF JE 0x1162 */
        return true;

    /* 1101: read the item's far pointer again, then compare its 0x10 byte. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + POINTER));
    uint8_t count = rd8(m, c->es, (uint16_t)(c->di + 0x10));
    sub8(c, count, 3);                                 /* 1104 CMP BYTE ES:[DI+0x10], 3 */
    if (count <= 3)                                  /* 1109 JBE 0x1134 (unsigned) */
        return low_count_path(m, c);

    /* 110B: call 0AF8:0B0B with the frame pointer, then ss:(bp-0x10), then cs:10D2h. */
    push_frame_pointer(m, c);
    c->di = (uint16_t)(c->bp - LOCALS);              /* 1111 LEA DI, [BP - 0x10] */
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x10D2;                                  /* 1116 MOV DI, 0x10D2 */
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1120))
        return false;

    /* 1120: call 00BA:16EC with 10 and 1 more. */
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x112B))
        return false;

    /* 112B: DEC BYTE PTR ES:[DI + 0x10], reading the pointer fresh again. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + POINTER));
    uint16_t slot = (uint16_t)(c->di + 0x10);
    wr8(m, c->es, slot, dec8(c, rd8(m, c->es, slot)));
    return true;                                  /* 1132 JMP 0x1162 */
}

static void ovl_0038_10de(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, LOCALS);              /* 10E1 SUB SP, 0x10: reserves locals */

    if (!body(m, c))
        return;                                  /* a callee never came back */

    c->sp = c->bp;                                /* 1162 MOV SP, BP */
    c->bp = pop16(m, c);
    retf(m, c, 10);                                /* 1165 RETF 0xA */
}

DOS16_HANDLER(pr_disease_linked_strength_loss_stage, 0x10DEu, ovl_0038_10de)
