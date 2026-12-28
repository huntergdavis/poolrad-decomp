/* OVL_0038_133F: Reset the target linked to the character at far pointer BP+Ch.
 * The first three argument words are unused. Return the resident's AL (1)
 * with flags from testing that byte. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 2637)

enum { CHARACTER_PTR = 0xC };

static void ovl_0038_133f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    push_frame_far_pointer(m, c, CHARACTER_PTR);
    /* 133F doc.md (Raw contracts): 00BA:2637 follows the character's +108h
     * link before each target byte reset (+3, +0, +7, +6) and normally returns AL=1. */
    if (!call_00BA_2637(m, c, 0x134D))
        return;

    /* Both outcomes at 134Fh resume at 1351h. */
    test_al(m, c);
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_shared_character_target_reset, 0x133Fu, ovl_0038_133f)
