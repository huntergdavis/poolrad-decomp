/* OVL_0038_23EC: Check the linked record for effect 32h.
 * BP+Ch holds a far record pointer; the first three words are unused.
 * On a miss, append keys 32h and 39h and display the CS:23E0 message.
 * The second append uses the low byte of a 1d6 roll. No separate result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(00B0, 0052)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

enum {
    RECORD_PTR = 0xC,
    CHARACTER_LINK = 0x108,
    SECOND_LINK = 0xA,
    LINKED_RECORD_OFF = 0x6826, LINKED_RECORD_SEG = 0x6828,
    EFFECT_CURSOR = -4,
    MESSAGE_BUFFER = -0x10,
    CS_MESSAGE = 0x23E0
};

static void save_linked_record(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, RECORD_PTR));
    dos16_les_di_read_ax_dx(m, c, c->es, (uint16_t)(c->di + CHARACTER_LINK),
                            SECOND_LINK, SECOND_LINK + 2);
    wr16(m, c->ds, LINKED_RECORD_OFF, c->ax);
    wr16(m, c->ds, LINKED_RECORD_SEG, c->dx);
}

static void push_linked_effect_key(machine *m, cpu *c, uint8_t key)
{
    /* Reload the two words on every call; an append can change the pointer. */
    push_ds_pointer_6826(m, c);
    push_byte_arg(m, c, key);
}

static bool append_effects(machine *m, cpu *c)
{
    push_linked_effect_key(m, c, 0x32);
    push_word_arg(m, c, 0x3840);
    PUSH_BYTE_ARGS(m, c, 0xFF, 1);
    if (!call_00B0_0052(m, c, 0x243C))
        return false;

    /* Keep the first three append arguments on the stack across roll_dice. */
    push_linked_effect_key(m, c, 0x39);
    push_word_arg(m, c, 0xA8C0);
    PUSH_BYTE_ARGS(m, c, 1, 6);
    if (!call_00B0_0048(m, c, 0x2456))
        return false;

    /* The fourth argument is the full word 16 * zero-extended AL + 15. */
    clear_ah(c);
    set_cl(c, 4);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, 0xF);
    push16(m, c, c->ax);
    push_byte_arg(m, c, 1);
    return call_00B0_0052(m, c, 0x2468);
}

static bool display_message(machine *m, cpu *c)
{
    push_ds_pointer_6826(m, c);
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, MESSAGE_BUFFER),
                                             CS_MESSAGE, 0x247F, call_0AF8_0B0B))
        return false;
    PUSH_BYTE_ARGS(m, c, 0xA, 1);
    /* 23EC doc.md: 00BA:16EC displays the message using the record and
     * message pointers. No result is tested. */
    /* UNKNOWN: display_modes - the last two AX words carry AL=0Ah and AL=1. */
    return call_00BA_16EC(m, c, 0x248A);
}

static void ovl_0038_23ec(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x10);
    save_linked_record(m, c);

    /* effect_list_find writes the cursor and signals a hit with nonzero AL. */
    push_linked_effect_key(m, c, 0x32);
    dos16_push_ss_di_offset(m, c, frame_address(c, EFFECT_CURSOR));
    if (!call_00BA_2199(m, c, 0x241E))
        return;
    if (test_al(m, c) == 0) {
        if (!append_effects(m, c) || !display_message(m, c))
            return;
    }
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_conditional_paired_effect_list_attach_with_payload_roll, 0x23ECu, ovl_0038_23ec)
