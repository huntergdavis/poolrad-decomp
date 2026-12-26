/* OVL_0038_0C4B, GAME.OVR unit 38h [0C4Bh,0CA8h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

/* Stack-frame slots used by this routine. */
enum {
    POINTER_ARG = 0x08,
    RECORD_ARG  = 0x0C
};

/* Push a far pointer stored in the frame: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL,value; PUSH AX. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Everything between the prologue and the epilogue.
   Returns false if a called routine did not come back. */
static bool body(machine *m, cpu *c)
{
    /* 0C51: LES DI, PTR [BP + 8] */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + POINTER_ARG));

    /* 0C54: MOV AL, BYTE PTR ES:[DI + 3] */
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));

    /* 0C58: AND AL, 10H */
    set_al(c, and8(c, get_al(c), 0x10));

    /* 0C5A: OR AL, AL */
    set_al(c, or8(c, get_al(c), get_al(c)));

    /* 0C5C: JNE 0C98 -- execute the block only when ZF is set. */
    if (get_al(c) == 0) {
        /* 0C5E: LES DI, PTR [BP + 8] */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + POINTER_ARG));

        /* 0C61: MOV AL, BYTE PTR ES:[DI + 3] */
        set_al(c, rd8(m, c->es, (uint16_t)(c->di + 3)));

        /* 0C65: XOR AH, AH */
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));

        /* 0C67: ADD AX, 10H */
        c->ax = add16(c, c->ax, 0x10);

        /* 0C6A: LES DI, PTR [BP + 8] */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + POINTER_ARG));

        /* 0C6D: MOV BYTE PTR ES:[DI + 3], AL */
        wr8(m, c->es, (uint16_t)(c->di + 3), get_al(c));

        /* 0C71: PUSH WORD PTR [BP + 0E] */
        /* 0C74: PUSH WORD PTR [BP + 0C] */
        push_frame_pointer(m, c, RECORD_ARG);

        /* 0C77: LEA DI, [BP - 5]
           This loads the effective address of the local variable,
           not its contents. */
        c->di = (uint16_t)(c->bp - 5);

        /* 0C7A: PUSH SS */
        push16(m, c, c->ss);

        /* 0C7B: PUSH DI */
        push16(m, c, c->di);

        /* 0C7C: MOV DI, 0C46H */
        c->di = 0x0C46;

        /* 0C7F: PUSH CS */
        push16(m, c, c->cs);

        /* 0C80: PUSH DI */
        push16(m, c, c->di);

        /* 0C81: LCALL 0AF8:0B0B */
        if (!call_0AF8_0B0B(m, c, 0x0C86))
            return false;

        /* 0C86: MOV AL, 0AH; PUSH AX */
        push_al(m, c, 0x0A);

        /* 0C89: MOV AL, 1; PUSH AX */
        push_al(m, c, 0x01);

        /* 0C8C: LCALL 00BA:16EC */
        if (!call_00BA_16EC(m, c, 0x0C91))
            return false;

        /* 0C91: LES DI, PTR [BP + 0C] */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + RECORD_ARG));

        /* 0C94: INC WORD PTR ES:[DI + 30] */
        uint16_t count = rd16(m, c->es, (uint16_t)(c->di + 0x30));
        wr16(m, c->es, (uint16_t)(c->di + 0x30), inc16(c, count));
    }

    /* 0C98: MOV AL, BYTE PTR [681AH] */
    set_al(c, rd8(m, c->ds, 0x681A));

    /* 0C9B: XOR AH, AH */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));

    /* 0C9D: SHL AX, 1 */
    c->ax = shl16(c, c->ax, 1);

    /* 0C9F: MOV BYTE PTR [681AH], AL */
    wr8(m, c->ds, 0x681A, get_al(c));

    return true;
}

static void ovl_0038_0c4b(machine *m, cpu *c)
{
    /* 0C4B: PUSH BP */
    push16(m, c, c->bp);

    /* 0C4C: MOV BP, SP */
    c->bp = c->sp;

    /* 0C4E: SUB SP, 6 */
    c->sp = sub16(c, c->sp, 6);

    if (!body(m, c))
        return;

    /* 0CA2: MOV SP, BP */
    c->sp = c->bp;

    /* 0CA4: POP BP */
    c->bp = pop16(m, c);

    /* 0CA5: RETF 0AH */
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_0c4b, 0x0C4Bu, ovl_0038_0c4b)
