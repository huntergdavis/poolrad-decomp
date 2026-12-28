/* OVL_0038_2976: Run the +2915 roll gate with base threshold 50.
 * All five argument words are unused. The pushed AX retains incoming AH.
 * Return without testing or replacing the callee's result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(2915)

static void ovl_0038_2976(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    push_byte_arg(m, c, 0x32);
    if (!call_near_2915(m, c, 0x2980))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_class_adjusted_pending_clear_base_50, 0x2976u, ovl_0038_2976)
