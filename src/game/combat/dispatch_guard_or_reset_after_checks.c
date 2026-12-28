/* OVL_0031_0F4F: clear the screen, then choose Guard or target reset
 * for the member passed by far pointer. Return the chosen routine's AL. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 17E3)
DOS16_CALL_FAR(00BA, 0B73)
DOS16_CALL_FAR(00BA, 2E03)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_FAR(00BA, 2686)

enum {
    ARG_MEMBER = 6,
    ACTION_RESULT = -1,
    COMBAT_RECORD = 0x108,
    COMBAT_ACTION = 3,
};

static bool should_guard(machine *m, cpu *c)
{
    /* Helplessness or a nonzero link test selects reset without reading the action. */
    push_frame_far_pointer(m, c, ARG_MEMBER);
    if (!call_00BA_0B73(m, c, 0x0F65) || test_al(m, c))
        return false;
    push_frame_far_pointer(m, c, ARG_MEMBER);
    if (!call_00BA_2E03(m, c, 0x0F74) || test_al(m, c))
        return false;

    c->di = les(m, c, c->ss, frame_address(c, ARG_MEMBER));
    c->di = les(m, c, c->es, (uint16_t)(c->di + COMBAT_RECORD));
    uint8_t action = rd8(m, c->es, (uint16_t)(c->di + COMBAT_ACTION));
    cmp8(c, action, 0);
    return action != 0;
}

static void ovl_0031_0f4f(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (!call_00BA_17E3(m, c, 0x0F5A))  /* Clear the screen. */
        return;
    bool guard = should_guard(m, c);
    if (m->status != PR_DOS16_OK)
        return;

    push_frame_far_pointer(m, c, ARG_MEMBER);
    if (guard) {
        if (!call_00BA_2686(m, c, 0x0FA2))
            return;
    } else {
        if (!call_00BA_2637(m, c, 0x0F92))
            return;
    }
    frame_store8(m, c, ACTION_RESULT, get_al(c));
    set_al(c, frame_byte(m, c, ACTION_RESULT));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_dispatch_guard_or_reset_after_checks, 0x0F4Fu, ovl_0031_0f4f)
