/* OVL_0038_1363, slot 56: append an effect node to the record at BP+0Ch.
 * The other three argument words are unused. The new node has key 19h,
 * word value 1, payload byte 0Ch and mode 0. No result is tested. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0052)

#define call_effect_list_append call_00B0_0052

enum { ARG_RECORD = 0xC, EFFECT_KEY = 0x19 };

static void ovl_0038_1363(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Only the key push retains the incoming AH. */
    push_frame_far_pointer(m, c, ARG_RECORD);
    push_byte_arg(m, c, EFFECT_KEY);
    push_word_arg(m, c, 1);
    PUSH_BYTE_ARGS(m, c, 0x0C, 0);
    if (!call_effect_list_append(m, c, 0x137E))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_append_fixed_effect_19h_payload, 0x1363u, ovl_0038_1363)
