/* OVL_0086_3058, GAME.OVR unit 86h [3058h,3092h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 004D)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* Push AL (whole AX, AH kept from before) after MOV AL,value. */
static void ovl_0086_3058(machine *m, cpu *c)
{
    /* Prologue: save BP, new frame, reserve 2 bytes. SUB SP sets FLAGS
     * that reach the first call. */
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    /* First far call: five words pushed, the callee removes only its two. */
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 2);
    push_byte_arg(m, c, 4);
    if (!call_00B0_004D(m, c, 0x3073))
        return;

    /* XOR AH,AH zeroes AH (FLAGS change), then INC AX twice, then push AX. */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 8);

    /* Argument: the far pointer ss:(bp-1h). LEA only computes the address. */
    c->di = (uint16_t)(c->bp - 1);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* Argument: the far pointer cs:3057h, an empty string. */
    c->di = 0x3057;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x308A))
        return;

    /* Push CS + near call is one far call helper; it removes 14 argument bytes. */
    if (!call_near_08C3(m, c, 0x308E))
        return;

    /* Epilogue: drop every push after the frame, restore BP, far return. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_roll_2d4_plus_two_damage_worker_caller, 0x3058u, ovl_0086_3058)
