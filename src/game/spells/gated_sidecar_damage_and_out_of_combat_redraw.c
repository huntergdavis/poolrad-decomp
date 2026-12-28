/* OVL_0038_05EB, slot 15: pass the record (BP+0Ch) and payload
 * from the pointer at BP+8 to +001F. If AL is nonzero and record
 * byte +11Bh exceeds 1, clear DS:6819 and call 007F. Only modes
 * other than 5 also pass the live member to 0767. BP+6 is unused. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6819 - byte cleared before 007F */

DOS16_CALL_NEAR(001F)
DOS16_CALL_FAR(00B0, 007F)
DOS16_CALL_FAR(00BA, 0767)

enum {
    ARG_8 = 8,       /* UNKNOWN: ARG_8 - far pointer whose record type varies by caller */
    ARG_RECORD = 0xC,
    FIELD_3 = 3,     /* UNKNOWN: FIELD_3 - payload byte at ARG_8 + 3, passed in AL with AH retained */
    FIELD_11B = 0x11B, /* UNKNOWN: FIELD_11B - unsigned byte compared with 1; sources disagree on meaning */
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

static bool handle_slot_15(machine *m, cpu *c)
{
    if (!call_with_payload(m, c, 0x0F, 0x0A, 0x0607))
        return false;
    if (test_al(m, c) == 0)
        return true;

    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t record_11b = rd8(m, c->es, (uint16_t)(c->di + FIELD_11B));
    cmp8(c, record_11b, 1);
    if (record_11b <= 1)
        return true;

    wr8(m, c->ds, PR_DAMAGE_EFFECT_FLAGS, 0);
    push_frame_far_pointer(m, c, ARG_RECORD);
    PUSH_BYTE_ARGS(m, c, 1, 0, 0);
    /* UNKNOWN: call_00B0_007F - record and three AX words with AL = 1, 0, 0; no result tested */
    if (!call_00B0_007F(m, c, 0x062F))
        return false;

    uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, mode, 5);
    if (mode == 5)
        return true;

    push_live_member(m, c);
    /* UNKNOWN: call_00BA_0767 - live member far pointer, no result tested */
    return call_00BA_0767(m, c, 0x0643);
}

static void ovl_0038_05eb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!handle_slot_15(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_gated_sidecar_damage_and_out_of_combat_redraw, 0x05EBu, ovl_0038_05eb)
