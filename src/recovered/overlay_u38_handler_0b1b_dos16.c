/* OVL_0038_0B1B, GAME.OVR unit 38h [0B1Bh,0BACh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0058)

/* Stack-frame slots used by this routine. */
enum {
    ITEM = 0x08,      /* far pointer: offset at BP+8, segment at BP+A */
    RECORD = 0x0C,    /* far pointer: offset at BP+C, segment at BP+E */
    LOCALS = 0x0A     /* number of bytes allocated by SUB SP,0xA */
};

/* Push a far pointer stored in the current frame: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL,value; PUSH AX.  AH is left alone. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* LEA DI,[BP-0xA]; PUSH SS; PUSH DI.  This pushes a far pointer to the locals. */
static void push_locals_pointer(machine *m, cpu *c)
{
    c->di = (uint16_t)(c->bp - LOCALS);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* PUSH CS; MOV DI,0xB11; PUSH DI.  These are the two argument words for 0AF8:0B0B. */
static void push_const_pointer(machine *m, cpu *c)
{
    push16(m, c, c->cs);
    c->di = 0x0B11;
    push16(m, c, c->di);
}

/* Point DI/ES at the RECORD far pointer in the frame. */
static void point_to_record(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + RECORD));
}

/* Everything between the prologue and the epilogue.
 * Returns false if a callee did not come back. */
static bool body(machine *m, cpu *c)
{
    /* 0B21: LES DI, PTR [BP+8] */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));

    /* 0B24: MOV BYTE PTR ES:[DI+4], 0 */
    wr8(m, c->es, (uint16_t)(c->di + 4), 0);

    /* 0B29: CMP BYTE PTR [0x681F], 0 */
    uint8_t gate = rd8(m, c->ds, 0x681F);
    sub8(c, gate, 0);

    /* 0B2E: JNE 0xB4C -- execute the calls only when the byte is zero. */
    if (gate == 0) {
        /* Arguments for the later near call, pushed first. */
        push_frame_pointer(m, c, RECORD);
        push_al(m, c, 6);
        push_locals_pointer(m, c);

        /* Arguments for 0AF8:0B0B, pushed last. */
        push_const_pointer(m, c);

        /* 0B43: LCALL 0AF8:0B0B */
        if (!call_0AF8_0B0B(m, c, 0x0B48))
            return false;

        /* 0B48: PUSH CS; CALL 0x58 */
        if (!call_near_0058(m, c, 0x0B4C))
            return false;
    }

    /* 0B4C: LES DI, PTR [BP+8] */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));

    /* 0B4F: MOV AL, BYTE PTR ES:[DI+3] */
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));

    /* 0B53: XOR AH,AH */
    uint8_t ah = get_ah(c);
    set_ah(c, xor8(c, ah, ah));

    /* 0B55: MOV CL,4 */
    set_cl(c, 4);

    /* 0B57: SHR AX,CL */
    c->ax = shr16(c, c->ax, get_cl(c));

    /* 0B59: LES DI, PTR [BP+C] */
    point_to_record(m, c);

    /* 0B5C: MOV BYTE PTR ES:[DI+0x10E], AL */
    wr8(m, c->es, (uint16_t)(c->di + 0x10E), get_al(c));

    /* 0B61: LES DI, PTR [BP+C] */
    point_to_record(m, c);

    /* 0B64: MOV BYTE PTR ES:[DI+0x10F], 1 */
    wr8(m, c->es, (uint16_t)(c->di + 0x10F), 1);

    /* 0B6A: LES DI, PTR [BP+C] */
    point_to_record(m, c);

    /* 0B6D: MOV BYTE PTR ES:[DI+0x76], 0 */
    wr8(m, c->es, (uint16_t)(c->di + 0x76), 0);

    /* 0B72: LES DI, PTR [BP+C] */
    point_to_record(m, c);

    /* 0B75: MOV AL, BYTE PTR ES:[DI+0x98] */
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x98)));

    /* 0B7A: LES DI, PTR [BP+C] */
    point_to_record(m, c);

    /* 0B7D: MOV BYTE PTR ES:[DI+0x6B], AL */
    wr8(m, c->es, (uint16_t)(c->di + 0x6B), get_al(c));

    /* 0B81: LES DI, PTR [BP+C] */
    point_to_record(m, c);

    /* 0B84: MOV BYTE PTR ES:[DI+0x72], 0xC */
    wr8(m, c->es, (uint16_t)(c->di + 0x72), 0x0C);

    /* 0B89: LES DI, PTR [BP+C] */
    point_to_record(m, c);

    /* 0B8C: CMP BYTE PTR ES:[DI+0x84], 0xB3 */
    uint8_t marker = rd8(m, c->es, (uint16_t)(c->di + 0x84));
    sub8(c, marker, 0xB3);

    /* 0B92: JNE 0xB9D */
    if (marker == 0xB3) {
        /* 0B94: LES DI, PTR [BP+C] */
        point_to_record(m, c);

        /* 0B97: MOV BYTE PTR ES:[DI+0x84], 0 */
        wr8(m, c->es, (uint16_t)(c->di + 0x84), 0);
    }

    /* 0B9D: LES DI, PTR [BP+C] */
    point_to_record(m, c);

    /* 0BA0: MOV BYTE PTR ES:[DI+0x9F], 0 */
    wr8(m, c->es, (uint16_t)(c->di + 0x9F), 0);

    return true;
}

static void ovl_0038_0b1b(machine *m, cpu *c)
{
    /* 0B1B: PUSH BP */
    push16(m, c, c->bp);

    /* 0B1C: MOV BP,SP */
    c->bp = c->sp;

    /* 0B1E: SUB SP,0xA */
    c->sp = sub16(c, c->sp, LOCALS);

    if (!body(m, c))
        return;

    /* 0BA6: MOV SP,BP */
    c->sp = c->bp;

    /* 0BA8: POP BP */
    c->bp = pop16(m, c);

    /* 0BA9: RETF 0xA */
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_0b1b, 0x0B1Bu, ovl_0038_0b1b)
