/* OVL_0086_2F99 - Paralysis message caller (dispatch ID 61).
 * No stack arguments. Pass the live spell ID, four options and a local
 * copy of the Pascal string to +08C3. No return value is inspected. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

#define str_load call_0AF8_0B0B

static void ovl_0086_2f99(machine *m, cpu *c)
{
    enum {
        FRAME_SIZE = 0x0E,
        LOCAL_TEXT = -0x0D,
        CS_TEXT = 0x2F8C
    };

    ENTER_FRAME(m, c, FRAME_SIZE);

    /* The ID and the four options occupy AL; all five pushes retain AH. */
    push_byte_arg(m, c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));

    /* StrLoad leaves the far pointer to the local copy on the stack. */
    /* Resolved: apply_spell_to_target_list - consumes the five words and the pointer;
       the option meanings and the worker's effects are not established. */
    if (!DOS16_CALL_LITERAL_WITH_BYTE_ARGS(
            m, c, frame_address(c, LOCAL_TEXT), CS_TEXT,
            0x2FBE, str_load, 0x2FC2, call_near_08C3,
            0, 0, 0, 0))
        return;

    LEAVE_FRAME(m, c, 0);
}

#undef str_load

DOS16_HANDLER(pr_dispatch_paralysis_notice_with_zero_options, 0x2F99u, ovl_0086_2f99)
