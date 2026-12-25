/* OVL_0086_2E4D (GAME.OVR unit 86h [2E4Dh,2ED9h)): the healing spell handler (spell ID 58).
 * Readable form of src/recovered/overlay_u86_handler_2e4d_dos16.c; same machine code
 * (tools/readable/same_code.py). Names: docs/readable/NAMES.md. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "poolrad/recovered/names.h"

DOS16_CALL_FAR(00B0, 006B)
DOS16_CALL_FAR(00B0, 002A)
DOS16_CALL_NEAR(228A)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 0089)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1FEB)

/* Turbo Pascal routine, no arguments, 0Ch bytes of locals (the text buffer is at bp-0Bh). */
enum { LOCALS = 0x0C, LOCAL_TEXT = -0x0B, HEALING_BONUS = 8 };

/* PUSH the target, the far pointer kept at DS:6C95 (segment word first). */
static void push_target(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, PR_TARGET_PTR + 2));
    push16(m, c, rd16(m, c->ds, PR_TARGET_PTR));
}

/* Everything between prologue and epilogue. False = a callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* Does the target have effect 37h? (00B0:006B also removes it and shows its text.) */
    push_target(m, c);
    push_al(m, c, PR_EFFECT_37H);
    if (!call_remove_effect_with_message(m, c, 0x2E63))
        return false;

    if (test_al(m, c) != 0) {
        /* Yes: raise the removal flag, remove effect 16h (null node: the list is searched),
         * lower the flag, done. */
        wr8(m, c->ds, PR_REMOVAL_FLAG, 1);
        push_target(m, c);
        push_al(m, c, PR_EFFECT_16H);
        push_nil_pointer(m, c);
        if (!call_effect_list_remove(m, c, 0x2E82))
            return false;
        wr8(m, c->ds, PR_REMOVAL_FLAG, 0);
        return true;
    }

    /* No: the disease removal helper may deal with the case and end it. */
    if (!call_near_remove_disease(m, c, 0x2E8D))
        return false;
    if (test_al(m, c) != 0)
        return true;

    /* Otherwise heal 1d4 + 8: roll_dice (count 1, sides 4), then apply_healing with the
     * target, the amount and mode 0. */
    push_target(m, c);
    push_al(m, c, 1);
    push_al(m, c, 4);
    if (!call_roll_dice(m, c, 0x2EA4))
        return false;
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, HEALING_BONUS);
    push16(m, c, c->ax);
    push_al(m, c, 0);
    if (!call_apply_healing(m, c, 0x2EB2))
        return false;

    /* Something was healed: show "is Healed" for the target. */
    if (test_al(m, c) != 0) {
        push_target(m, c);
        push_al(m, c, 1);
        push_frame_pointer(m, c, LOCAL_TEXT);
        push_cs_pointer(m, c, PR_LITERAL_IS_HEALED);
        if (!call_str_load(m, c, 0x2ED0))
            return false;
        if (!call_display_message(m, c, 0x2ED5))
            return false;
    }
    return true;
}

static void spell_healing(machine *m, cpu *c)
{
    enter_frame(m, c, LOCALS);
    if (!body(m, c))
        return; /* a callee did not come back */
    leave_frame(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_2e4d, 0x2E4Du, spell_healing)
