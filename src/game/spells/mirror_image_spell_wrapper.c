/* OVL_0086_1A8A, GAME.OVR unit 86h [1A8Ah,1AC0h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* Push AL (whole AX, AH kept from before) after MOV AL,value. */
static void ovl_0086_1a8a(machine *m, cpu *c)
{
    /* Prologue: save BP, new frame, reserve 0Eh bytes. The SUB SP sets FLAGS
     * and those FLAGS reach the first call. */
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0xE);

    /* First far call: three words pushed, the callee removes only its two. */
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 4);
    if (!call_00B0_0048(m, c, 0x1A9F))
        return;

    /* Push the AX the call left behind, then AX three times with AL 0. */
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);

    /* Argument: the far pointer ss:(bp-0Eh). LEA only computes the address. */
    c->di = (uint16_t)(c->bp - 0xE);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* Argument: the far pointer cs:1A7Ch, a string. */
    c->di = 0x1A7C;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x1AB8))
        return;

    /* Push CS + near call is one far call helper; it removes 14 argument bytes. */
    if (!call_near_08C3(m, c, 0x1ABC))
        return;

    /* Epilogue: drop every push after the frame, restore BP, far return. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_mirror_image_spell_wrapper, 0x1A8Au, ovl_0086_1a8a)
