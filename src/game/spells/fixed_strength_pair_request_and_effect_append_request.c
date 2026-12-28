/* OVL_0086_2EE5, GAME.OVR unit 86h [2EE5h,2F4Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 007A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_NEAR(07D6)
DOS16_CALL_FAR(00B0, 0052)

/* OVL_0086_2EE5 - Turbo Pascal routine, 0 arguments, 0Eh bytes of locals.
 * The far pointer stored at DS:0x6C95 (segment word at 6C97h) addresses the
 * same record used by the sibling routine; field offsets 15h appear elsewhere. */

/* PUSH the far pointer stored at DS:0x6C95: segment word first, then offset. */
static void push_global_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x6C97));
    push16(m, c, rd16(m, c->ds, 0x6C95));
}

/* LEA DI,[bp-N]; PUSH SS; PUSH DI - far pointer of a local slot. */
static void push_local_pointer(machine *m, cpu *c, int16_t frame_offset)
{
    c->di = (uint16_t)(c->bp + frame_offset);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV AL,value; PUSH AX (AX is pushed whole). */
/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* 00B0:007A: record pointer, 0x15, 0, local slot bp-1 (it removes these 12 bytes) */
    push_global_pointer(m, c);
    push_byte_arg(m, c, 0x15);
    push_byte_arg(m, c, 0);
    push_local_pointer(m, c, -1);
    if (!call_00B0_007A(m, c, 0x2F03))
        return false;

    /* OR AL,AL; JE - the extra block runs only when the result is non-zero */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        /* 0AF8:0B0B takes CS:2ED9h; the record pointer and the local
         * slot bp-0Dh stay on the stack for the call that follows. */
        push_global_pointer(m, c);
        push_local_pointer(m, c, -0x0D);
        c->di = 0x2ED9;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x2F1E))
            return false;
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 1);
        if (!call_00BA_16EC(m, c, 0x2F29))
            return false;
    }

    /* common tail: near call 07D6 takes byte [681Bh]; the record pointer and 26h stay for 00B0:0052 */
    push_global_pointer(m, c);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    if (!call_near_07D6(m, c, 0x2F3C))
        return false;

    /* callee's AX, the local byte at bp-1, then 1: 00B0:0052 */
    push16(m, c, c->ax);
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    push_byte_arg(m, c, 1);
    if (!call_00B0_0052(m, c, 0x2F49))
        return false;
    return true;
}

static void ovl_0086_2ee5(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x0E);   /* SUB SP,0Eh: FLAGS survive to the first call */
    if (!body(m, c))
        return;                            /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);                         /* no arguments */
}

DOS16_HANDLER(pr_fixed_strength_pair_request_and_effect_append_request, 0x2EE5u, ovl_0086_2ee5)
