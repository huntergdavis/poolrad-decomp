/* OVL_0038_14EB, slot 62: pass the record (BP+0Ch) and payload
 * from the pointer at BP+8 to +001F. Nonzero AL allows healing;
 * nonzero AL from healing passes the record on to 234A.
 * BP+6 is unused. No result from the final call is tested. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(001F)
DOS16_CALL_FAR(00B0, 0089)
DOS16_CALL_FAR(00BA, 234A)

#define call_apply_healing call_00B0_0089

enum {
    ARG_8 = 8,       /* UNKNOWN: ARG_8 - far pointer whose record type varies by caller */
    ARG_RECORD = 0xC,
    FIELD_3 = 3,     /* UNKNOWN: FIELD_3 - payload byte at ARG_8 + 3, passed in AL with AH retained */
};

static bool call_with_payload(machine *m, cpu *c, uint8_t slot,
                              uint16_t last_word, uint16_t return_ip)
{
    push_frame_far_pointer(m, c, ARG_RECORD);
    push_byte_arg(m, c, slot);
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_8), FIELD_3);
    push16(m, c, c->ax);
    push_word_arg(m, c, last_word);
    /* UNKNOWN: call_near_001F - takes record, slot, payload and last word; zero AL stops the handler */
    return call_near_001F(m, c, return_ip);
}

static bool handle_slot_62(machine *m, cpu *c)
{
    if (!call_with_payload(m, c, 0x3E, 0x3C, 0x1507))
        return false;
    if (test_al(m, c) == 0)
        return true;

    push_frame_far_pointer(m, c, ARG_RECORD);
    PUSH_BYTE_ARGS(m, c, 1, 1);
    if (!call_apply_healing(m, c, 0x151C))
        return false;
    if (test_al(m, c) == 0)
        return true;

    push_frame_far_pointer(m, c, ARG_RECORD);
    /* UNKNOWN: call_00BA_234A - record far pointer only, no result tested */
    return call_00BA_234A(m, c, 0x152B);
}

static void ovl_0038_14eb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!handle_slot_62(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_request_gated_healing_and_healed_notice, 0x14EBu, ovl_0038_14eb)
