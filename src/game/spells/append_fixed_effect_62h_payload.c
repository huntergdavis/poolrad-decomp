/* OVL_0038_1472: append a nine-byte effect node to the supplied record.
 * Payload: key 62h, word zero, bytes FFh and zero. No result is tested.
 * The far pointer and three unused words are discarded on return. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0052)

#define effect_list_append call_00B0_0052

enum { ARG_RECORD = 0x0C, EFFECT_KEY = 0x62 };

static void push_fixed_payload(machine *m, cpu *c, uint8_t key)
{
    push_byte_arg(m, c, key);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    PUSH_BYTE_ARGS(m, c, 0xFF, 0);
}

static void ovl_0038_1472(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    push_frame_far_pointer(m, c, ARG_RECORD);
    push_fixed_payload(m, c, EFFECT_KEY);
    if (!effect_list_append(m, c, 0x148C))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0x0A);
}

DOS16_HANDLER(pr_append_fixed_effect_62h_payload, 0x1472u, ovl_0038_1472)
