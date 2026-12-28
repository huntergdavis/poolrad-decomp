/* OVL_0038_12B2: Compare record B's bit 4 at +3 with record A's byte at +10Eh.
 * BP+8 and BP+Ch hold far pointers B and A; BP+6 supplies a forwarded byte.
 * A match increments both counters via +0C06; a mismatch decrements them here. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0C06)

enum {
    ARG_6 = 6,          /* UNKNOWN: ARG_6 - low byte forwarded on a match. */
    RECORD_B_PTR = 8,
    RECORD_A_PTR = 0xC,
    BIT_FOUR = -1,

    FIELD_3 = 3,        /* UNKNOWN: FIELD_3 - byte of B; only bit 4 is used. */
    FIELD_10E = 0x10E,  /* UNKNOWN: FIELD_10E - byte of A compared with zero or one. */
    DS_6816 = 0x6816,   /* UNKNOWN: DS_6816 - byte updated alongside the effect counter. */
    EFFECT_COUNTER = 0x6822
};

static bool record_bit_matches(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_B_PTR), FIELD_3);
    set_al(c, and8(c, get_al(c), 0x10));
    clear_ah(c);
    set_cl(c, 4);
    c->ax = shr16(c, c->ax, get_cl(c));
    frame_store8(m, c, BIT_FOUR, get_al(c));

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_A_PTR), FIELD_10E);
    uint8_t bit = frame_byte(m, c, BIT_FOUR);
    cmp8(c, get_al(c), bit);
    return get_al(c) == bit;
}

static void ovl_0038_12b2(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (record_bit_matches(m, c)) {
        push_frame_far_pointer(m, c, RECORD_A_PTR);
        push_frame_far_pointer(m, c, RECORD_B_PTR);
        push_byte_arg(m, c, frame_byte(m, c, ARG_6));
        /* 12B2 doc.md (Complete behavior): +0C06 increments the bytes at DS:6816
         * and DS:6822. It receives A, B and AX with ARG_6 in AL; no result is tested. */
        if (!call_near_0C06(m, c, 0x12EB))
            return;
    } else {
        wr8(m, c->ds, EFFECT_COUNTER, dec8(c, rd8(m, c->ds, EFFECT_COUNTER)));
        wr8(m, c->ds, DS_6816, dec8(c, rd8(m, c->ds, DS_6816)));
    }
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_dispatch_effect_update_on_bit_match_or_decrement_counters, 0x12B2u, ovl_0038_12b2)
