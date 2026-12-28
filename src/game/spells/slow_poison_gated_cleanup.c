/* OVL_0038_0775, GAME.OVR unit 38h [0775h,07D2h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0058)
DOS16_CALL_FAR(00B0, 002A)

/* Stack-frame slots used by this routine. */
enum {
    FRAME_E = 0x0E,
    FRAME_C = 0x0C,
    LOCAL_4 = 0x04,
    LOCAL_15 = 0x15,
    LOCAL_ALLOC = 0x16,
    FLAG_BYTE = 0x681F,
    RETF_ARGS = 10
};

/* PUSH WORD PTR [BP + offset] */
static void push_frame_word(machine *m, cpu *c, uint16_t offset)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + offset)));
}

/* MOV AL, value; PUSH AX */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* PUSH SS; PUSH DI */
static void push_ss_di(machine *m, cpu *c)
{
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Everything between the prologue and the epilogue.
 * Returns false if a callee did not come back. */
static bool body(machine *m, cpu *c)
{
    /* 077B: PUSH WORD PTR [BP + 0E] */
    push_frame_word(m, c, FRAME_E);

    /* 077E: PUSH WORD PTR [BP + 0C] */
    push_frame_word(m, c, FRAME_C);

    /* 0781: MOV AL, 37H
     * 0783: PUSH AX */
    push_al(m, c, 0x37);

    /* 0784: LEA DI, [BP - 4] */
    c->di = (uint16_t)(c->bp - LOCAL_4);

    /* 0787: PUSH SS
     * 0788: PUSH DI */
    push_ss_di(m, c);

    /* 0789: LCALL 0BAH:2199H */
    if (!call_00BA_2199(m, c, 0x078E))
        return false;

    /* 078E: OR AL, AL */
    or8(c, get_al(c), get_al(c));

    /* 0790: JE 07AEH
     * If AL was zero, skip the second call and the near call. */
    if (get_al(c) != 0) {
        /* 0792: PUSH WORD PTR [BP + 0E] */
        push_frame_word(m, c, FRAME_E);

        /* 0795: PUSH WORD PTR [BP + 0C] */
        push_frame_word(m, c, FRAME_C);

        /* 0798: MOV AL, 6
         * 079A: PUSH AX */
        push_al(m, c, 6);

        /* 079B: LEA DI, [BP - 15H] */
        c->di = (uint16_t)(c->bp - LOCAL_15);

        /* 079E: PUSH SS
         * 079F: PUSH DI */
        push_ss_di(m, c);

        /* 07A0: MOV DI, 764H
         * 07A3: PUSH CS
         * 07A4: PUSH DI */
        c->di = 0x764;
        push16(m, c, c->cs);
        push16(m, c, c->di);

        /* 07A5: LCALL 0AF8H:0B0BH
         * This call removes only its last two argument words. */
        if (!call_0AF8_0B0B(m, c, 0x07AA))
            return false;

        /* 07AA: PUSH CS
         * 07AB: CALL 0058H
         * call_near_0058 includes the PUSH CS above. */
        if (!call_near_0058(m, c, 0x07AE))
            return false;
    }

    /* 07AE: MOV BYTE PTR [681FH], 1 */
    wr8(m, c->ds, FLAG_BYTE, 1);

    /* 07B3: PUSH WORD PTR [BP + 0E] */
    push_frame_word(m, c, FRAME_E);

    /* 07B6: PUSH WORD PTR [BP + 0C] */
    push_frame_word(m, c, FRAME_C);

    /* 07B9: MOV AL, 0FH
     * 07BB: PUSH AX */
    push_al(m, c, 0x0F);

    /* 07BC: XOR AX, AX */
    c->ax = xor16(c, c->ax, c->ax);

    /* 07BE: XOR DX, DX */
    c->dx = xor16(c, c->dx, c->dx);

    /* 07C0: PUSH DX
     * 07C1: PUSH AX */
    push16(m, c, c->dx);
    push16(m, c, c->ax);

    /* 07C2: LCALL 0B0H:002AH */
    if (!call_00B0_002A(m, c, 0x07C7))
        return false;

    /* 07C7: MOV BYTE PTR [681FH], 0 */
    wr8(m, c->ds, FLAG_BYTE, 0);

    return true;
}

static void ovl_0038_0775(machine *m, cpu *c)
{
    /* 0775: PUSH BP */
    push16(m, c, c->bp);

    /* 0776: MOV BP, SP */
    c->bp = c->sp;

    /* 0778: SUB SP, 16H */
    c->sp = sub16(c, c->sp, LOCAL_ALLOC);

    if (!body(m, c))
        return;

    /* 07CC: MOV SP, BP */
    c->sp = c->bp;

    /* 07CE: POP BP */
    c->bp = pop16(m, c);

    /* 07CF: RETF 0AH */
    retf(m, c, RETF_ARGS);
}

DOS16_HANDLER(pr_slow_poison_gated_cleanup, 0x0775u, ovl_0038_0775)
