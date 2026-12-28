/* OVL_0038_27D9: append effect 66h with a 3d6 roll as its word value
 * only when bits 0 and 4 of DS:6819 are clear. BP+0Ch holds the far
 * record pointer; the other three words are unused. No append result is tested. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6819 - byte tested first for bit 0, then for bit 4 */

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 0052)

#define call_roll_dice call_00B0_0048
#define call_effect_list_append call_00B0_0052

enum {
    ARG_RECORD = 0xC,
    EFFECT_KEY = 0x66,
};

static bool append_blocked(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS));
    set_al(c, and8(c, get_al(c), 1));
    if (test_al(m, c) != 0)
        return true;

    set_al(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS));
    set_al(c, and8(c, get_al(c), 0x10));
    return test_al(m, c) != 0;
}

static bool append_rolled_effect(machine *m, cpu *c)
{
    /* The dice call consumes only 3 and 6, leaving the record and key in place. */
    push_frame_far_pointer(m, c, ARG_RECORD);
    PUSH_BYTE_ARGS(m, c, EFFECT_KEY, 3, 6);
    if (!call_roll_dice(m, c, 0x2802))
        return false;

    clear_ah(c);
    push16(m, c, c->ax);
    PUSH_BYTE_ARGS(m, c, 0xFF, 1);
    return call_effect_list_append(m, c, 0x2810);
}

static void ovl_0038_27d9(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!append_blocked(m, c) && !append_rolled_effect(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_roll_3d6_and_request_effect_66h_if_flags_clear, 0x27D9u, ovl_0038_27d9)
