/* OVL_0038_2556: effect 91 clears the latch and opens the actor window
 * for DS:681B = 0Fh. Otherwise bit 2 of DS:6819 requests just the clear.
 * Forwards two caller words on the window path. Discards all five argument
 * words on return; no explicit result. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6819 - byte whose bit 2 enables the clear-only path */
/* DS:681B - byte compared with 0Fh to select the window path */

DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

enum {
    ACTOR_WORD_C = 0xC,
    ACTOR_WORD_E = 0xE,
    LOCAL_TEXT = -0xE,
    CS_TEXT_2548 = 0x2548,
};

/* +0000 clears DS:6817 and DS:6818 if the key is zero or matches DS:6817. */
static bool clear_latch_for_key(machine *m, cpu *c, uint8_t key, uint16_t return_ip)
{
    push_byte_arg(m, c, key); /* Retain AH from the preceding operation. */
    return call_near_0000(m, c, return_ip);
}

static bool open_actor_window(machine *m, cpu *c)
{
    push_frame_word(m, c, ACTOR_WORD_E);
    push_frame_word(m, c, ACTOR_WORD_C);

    /* StrLoad copies the Pascal literal, leaving the local text address on the stack. */
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, LOCAL_TEXT),
                                             CS_TEXT_2548, 0x257F, call_0AF8_0B0B))
        return false;

    PUSH_BYTE_ARGS(m, c, 10, 1);
    /* UNKNOWN: call_00BA_16EC - window call takes the actor words, text address and
     * two AX words with AL = 10 then 1; no result tested here */
    return call_00BA_16EC(m, c, 0x258A);
}

static bool handle_latch_and_window(machine *m, cpu *c)
{
    uint8_t window_test = rd8(m, c->ds, PR_CURRENT_SPELL_ID);
    cmp8(c, window_test, 0x0F);
    if (window_test == 0x0F) {
        if (!clear_latch_for_key(m, c, 0, 0x256A))
            return false;
        return open_actor_window(m, c);
    }

    set_al(c, rd8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS));
    set_al(c, and8(c, get_al(c), 0x04));
    if (test_al(m, c) == 0)
        return true;
    return clear_latch_for_key(m, c, 0, 0x259C);
}

static void ovl_0038_2556(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xE);
    if (!handle_latch_and_window(m, c))
        return;
    LEAVE_FRAME(m, c, 10);
}

DOS16_HANDLER(pr_magic_missile_or_damage_flag_pending_clear, 0x2556u, ovl_0038_2556)
