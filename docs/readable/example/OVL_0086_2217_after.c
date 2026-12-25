/* AFTER: OVL_0086_2217, the Cure Blindness spell (spell ID 37): if the target has effect 21h it
 * is removed and "can see" is shown. Same machine code; names and sources: docs/readable/NAMES.md. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)

enum { LOCALS = 8 }; /* the text buffer */

static bool body(machine *m, cpu *c)
{
    /* Remove effect 21h from the target and say so; 0 means the target did not have it. */
    push_target(m, c);
    push_al(m, c, PR_EFFECT_21H);
    if (!call_remove_effect_with_message(m, c, 0x222D))
        return false;
    if (test_al(m, c) == 0)
        return true;

    /* It had: show "can see" for the target. */
    push_target(m, c);
    push_al(m, c, 1);
    push_frame_address16(m, c, -LOCALS);
    push_cs_pointer(m, c, PR_LITERAL_CAN_SEE);
    if (!call_str_load(m, c, 0x224B))
        return false;
    return call_display_message(m, c, 0x2250);
}

static void spell_cure_blindness(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, LOCALS);
    if (!body(m, c))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_2217, 0x2217u, spell_cure_blindness)
