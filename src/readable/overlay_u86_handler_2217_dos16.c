/* OVL_0086_2217 (GAME.OVR unit 86h [2217h,2254h)): the Cure Blindness spell handler
 * (spell ID 37). If the target has effect 21h it is removed and "can see" is shown.
 * Readable form of src/recovered/overlay_u86_handler_2217_dos16.c; same machine code
 * (tools/readable/same_code.py). Names: docs/readable/NAMES.md. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "poolrad/recovered/names.h"

DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)

/* A Turbo Pascal routine with no arguments and 8 bytes of locals: the text buffer. */
enum { LOCALS = 8 };

/* PUSH the target, the far pointer kept at DS:6C95 (segment word first). */
static void push_target(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, PR_TARGET_PTR + 2));
    push16(m, c, rd16(m, c->ds, PR_TARGET_PTR));
}

/* Everything between the prologue and the shared epilogue. False = a callee never came
 * back. */
static bool body(machine *m, cpu *c)
{
    /* Stub 00B0:006B is remove_effect_with_message: it removes effect 21h from the target
     * and shows its own text; it returns 0 when there was no such effect. */
    push_target(m, c);
    push_al(m, c, PR_EFFECT_21H);
    if (!call_remove_effect_with_message(m, c, 0x222D))
        return false;

    if (test_al(m, c) == 0)
        return true;

    /* There was one: show "can see" for the target. The text is loaded into the local
     * buffer first (LEA DI,[bp-8] gives that address and its segment). */
    push_target(m, c);
    push_al(m, c, 1);
    push_frame_pointer(m, c, -LOCALS);
    push_cs_pointer(m, c, PR_LITERAL_CAN_SEE);
    if (!call_str_load(m, c, 0x224B))
        return false;

    return call_display_message(m, c, 0x2250);
}

static void spell_cure_blindness(machine *m, cpu *c)
{
    enter_frame(m, c, LOCALS);
    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */
    leave_frame(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_2217, 0x2217u, spell_cure_blindness)
