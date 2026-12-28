/* OVL_0038_1730: roll 1d100 and append effect key 19h to the supplied
 * record only when the unsigned result in AL is at most 95. The append
 * result is not tested. Return drops the far pointer and three unused words. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 0052)

#define roll_dice call_00B0_0048
#define effect_list_append call_00B0_0052

enum { ARG_RECORD = 0x0C, EFFECT_KEY = 0x19, MAX_ROLL = 95 };

static bool append_on_roll(machine *m, cpu *c)
{
    PUSH_BYTE_ARGS(m, c, 1, 100);
    if (!roll_dice(m, c, 0x173E))
        return false;
    cmp8(c, get_al(c), MAX_ROLL);
    if (get_al(c) > MAX_ROLL)
        return true;

    /* Read the record pointer after the roll, then pass key, word and two bytes. */
    push_frame_far_pointer(m, c, ARG_RECORD);
    push_byte_arg(m, c, EFFECT_KEY);
    push_word_arg(m, c, 1);
    PUSH_BYTE_ARGS(m, c, 0x0C, 0);
    return effect_list_append(m, c, 0x175A);
}

static void ovl_0038_1730(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!append_on_roll(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_append_effect_19h_on_percentile_roll_at_most_95, 0x1730u, ovl_0038_1730)
