/* OVL_0038_2814: Look up effect keys 62h and 3Bh in that order.
 * BP+Ch holds the record far pointer; the first three words are unused.
 * Only two misses append a 3Bh node with word 3 and bytes FFh and 1.
 * A hit leaves the lookup's nonzero AL; the append result is not tested. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(00B0, 0052)

enum {
    RECORD_PTR = 0xC,
    EFFECT_CURSOR = -4
};

static void push_record_effect_key(machine *m, cpu *c, uint8_t key)
{
    push_frame_far_pointer(m, c, RECORD_PTR);
    push_byte_arg(m, c, key);
}

static bool effect_list_find(machine *m, cpu *c, uint8_t key, uint16_t return_ip)
{
    push_record_effect_key(m, c, key);
    dos16_push_ss_di_offset(m, c, frame_address(c, EFFECT_CURSOR));
    return call_00BA_2199(m, c, return_ip);
}

static bool either_effect_present(machine *m, cpu *c)
{
    /* Both searches use the same cursor; a hit or a refused call stops the search. */
    if (!effect_list_find(m, c, 0x62, 0x282D))
        return false;
    if (test_al(m, c) != 0)
        return true;
    if (!effect_list_find(m, c, 0x3B, 0x2844))
        return false;
    return test_al(m, c) != 0;
}

static bool append_effect_3b(machine *m, cpu *c)
{
    push_record_effect_key(m, c, 0x3B);
    push_word_arg(m, c, 3);
    PUSH_BYTE_ARGS(m, c, 0xFF, 1);
    return call_00B0_0052(m, c, 0x2860);
}

static void ovl_0038_2814(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    bool found = either_effect_present(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (!found && !append_effect_3b(m, c))
        return;
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_append_effect_3bh_if_two_keys_absent, 0x2814u, ovl_0038_2814)
