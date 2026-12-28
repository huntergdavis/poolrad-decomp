/* OVL_0038_3134: with gate byte BP+6 clear, test the far pointer
 * at BP+0Ch. If its unsigned byte +10h is below 13h, clear byte
 * +34h through the saved BP+8 pointer and display the CS:311B message.
 * Neither call's result is tested. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)

#define call_str_load call_0AF8_0B0B
#define call_display_1693 call_00BA_1693

enum {
    ARG_GATE = 6,
    ARG_8 = 8,       /* UNKNOWN: ARG_8 - offset of the far pointer copied before testing the gate */
    ARG_A = 0xA,     /* UNKNOWN: ARG_A - segment of that pointer */
    ARG_C = 0xC,     /* UNKNOWN: ARG_C - far pointer used for the unsigned threshold test */
    SAVED_OFF = -4,
    SAVED_SEG = -2,
    MESSAGE_BUFFER = -0x1D,
    CS_MESSAGE = 0x311B,
    PR_CHARACTER_STRENGTH = 0x10, /* Resolved: PR_CHARACTER_STRENGTH - Character Strength byte used in the slot-135 gate, for typed inventory ingress. */
    PR_ITEM_READIED = 0x34, /* Resolved: PR_ITEM_READIED - Readied-state byte cleared on the slot-135 notice path, for typed inventory ingress. */
};

static bool message_allowed(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, ARG_8);
    c->dx = frame_word(m, c, ARG_A);
    frame_store16(m, c, SAVED_OFF, c->ax);
    frame_store16(m, c, SAVED_SEG, c->dx);

    uint8_t gate = frame_byte(m, c, ARG_GATE);
    cmp8(c, gate, 0);
    if (gate != 0)
        return false;

    c->di = les(m, c, c->ss, frame_address(c, ARG_C));
    uint8_t byte_10 = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_STRENGTH));
    cmp8(c, byte_10, 0x13);
    return byte_10 < 0x13;
}

static void ovl_0038_3134(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x1E);
    if (message_allowed(m, c)) {
        c->di = les(m, c, c->ss, frame_address(c, SAVED_OFF));
        wr8(m, c->es, (uint16_t)(c->di + PR_ITEM_READIED), 0);

        if (!dos16_call_copy_cs_literal_then_call(
                m, c, frame_address(c, MESSAGE_BUFFER), CS_MESSAGE,
                0x316F, call_str_load, 0x3174, call_display_1693))
            return;
    }
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_clear_record_byte_34h_and_show_gated_notice, 0x3134u, ovl_0038_3134)
