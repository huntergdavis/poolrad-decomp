/* RES_00BA_2686: pass the far record at BP+6 to 2637, set a linked byte
 * to 1 and pass the local copy of the Guarding literal to 1693.
 * Return the AL saved from 2637. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(2637)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(1693)

enum {
    ARG_RECORD = 6,
    LOCAL_SAVED_AL = -1,
    LOCAL_GUARDING_TEXT = -0xA,
    CS_GUARDING = 0x267D,
    PR_CHARACTER_RUNTIME_LINK = 0x108, /* Resolved: PR_CHARACTER_RUNTIME_LINK - Character runtime far pointer reloaded after turn reset for guard-state write. */
    /* Resolved: PR_COMBAT_LINK_GUARDING_FLAG - Combat-linked guarding flag set after returning action reset.
 */
    PR_COMBAT_LINK_GUARDING_FLAG = 7,
};

static void res_00ba_2686(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    push_frame_far_pointer(m, c, ARG_RECORD);
    /* Resolved: clear_four_character_runtime_target_bytes - receives the record pointer; its AL is the final result */
    if (!call_near_2637(m, c, 0x2696))
        return;
    frame_store8(m, c, LOCAL_SAVED_AL, get_al(c));

    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = les(m, c, c->es, (uint16_t)(c->di + PR_CHARACTER_RUNTIME_LINK));
    wr8(m, c->es, (uint16_t)(c->di + PR_COMBAT_LINK_GUARDING_FLAG), 1);

    /* Resolved: show_timed_status_line_message - takes the far address of the StrLoad copy; AL is discarded */
    if (!dos16_call_copy_cs_literal_then_call(
            m, c, frame_address(c, LOCAL_GUARDING_TEXT), CS_GUARDING,
            0x26B5, call_0AF8_0B0B, 0x26B9, call_near_1693))
        return;
    set_al(c, frame_byte(m, c, LOCAL_SAVED_AL));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_set_combatant_guarding, 0x2686u, res_00ba_2686)
