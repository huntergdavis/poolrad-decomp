/* OVL_0038_0918, slot 25: look for effect key 18h on the live member.
 * The five caller words are unused. Set DS:681E on a miss; always
 * subtract four from DS:6822 after the lookup returns. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:681E - byte set to 1 on a miss, unchanged on a hit */
/* DS:6822 - byte reduced by 4 with wraparound */

DOS16_CALL_FAR(00BA, 2199)

#define call_effect_list_find call_00BA_2199

enum {
    CURSOR = -4,
    EFFECT_KEY = 0x18,
};

static void ovl_0038_0918(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);

    push_live_member(m, c);
    push_byte_arg(m, c, EFFECT_KEY);
    dos16_push_ss_di_offset(m, c, frame_address(c, CURSOR));
    if (!call_effect_list_find(m, c, 0x0933))
        return;

    if (test_al(m, c) == 0)
        wr8(m, c->ds, PR_IS_TARGET_VETOED, 1);
    wr8(m, c->ds, PR_MODIFIED_CHECK_ROLL, sub8(c, rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL), 4));

    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_set_veto_on_effect_18h_miss_and_reduce_check_byte, 0x0918u, ovl_0038_0918)
