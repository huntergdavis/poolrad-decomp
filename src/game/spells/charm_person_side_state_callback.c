/* OVL_0038_0400, slot 11: a nonzero selector (BP+6) copies bit 6
 * of the BP+8 object's byte +3 into the BP+0Ch record and clears B3h
 * at +84h. With selector zero, update both records and count the party
 * only if bit 5 is clear, then set DS:6825 to 64h in either case. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6825 - byte set to 64h on the zero-selector path */

DOS16_CALL_FAR(00BA, 23DB)

#define call_count_party_23db call_00BA_23DB

enum {
    ARG_SELECTOR = 6,
    ARG_8 = 8,         /* UNKNOWN: ARG_8 - far pointer to the source of the packed bits */
    ARG_RECORD = 0xC,
    FIELD_3 = 3,       /* UNKNOWN: FIELD_3 - object byte supplying bits 5, 6 and 7 */
    FIELD_84 = 0x84,   /* UNKNOWN: FIELD_84 - record byte conditionally set to B3h or cleared */
    FIELD_108 = 0x108, /* UNKNOWN: FIELD_108 - far pointer to the two words cleared before counting */
    FIELD_10E = 0x10E, /* UNKNOWN: FIELD_10E - byte used to index the party counts */
    FIELD_10F = 0x10F, /* UNKNOWN: FIELD_10F - byte set to 1 after copying bit 7 */
    FIELD_A = 0xA,     /* UNKNOWN: FIELD_A - word cleared through the pointer at +108h */
    FIELD_C = 0xC,     /* UNKNOWN: FIELD_C - second word cleared through that pointer */
};

static void copy_bit_6_to_record(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_8), FIELD_3);
    set_al(c, and8(c, get_al(c), 0x40));
    clear_ah(c);
    set_cl(c, 6);
    c->ax = shr16(c, c->ax, get_cl(c));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_RECORD), FIELD_10E);

    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t record_84 = rd8(m, c->es, (uint16_t)(c->di + FIELD_84));
    cmp8(c, record_84, 0xB3);
    if (record_84 == 0xB3) {
        c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
        wr8(m, c->es, (uint16_t)(c->di + FIELD_84), 0);
    }
}

static void update_packed_byte(machine *m, cpu *c)
{
    /* Add 20h and the sign-extended record byte shifted left six, keeping the low byte. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), FIELD_10E);
    cbw(c);
    set_cl(c, 6);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->dx = c->ax;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_8), FIELD_3);
    clear_ah(c);
    c->ax = add16(c, c->ax, 0x20);
    c->ax = add16(c, c->ax, c->dx);
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_8), FIELD_3);
}

static void copy_bit_7_to_record(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_8), FIELD_3);
    clear_ah(c);
    set_cl(c, 7);
    c->ax = shr16(c, c->ax, get_cl(c));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_RECORD), FIELD_10E);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    wr8(m, c->es, (uint16_t)(c->di + FIELD_10F), 1);

    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t record_84 = rd8(m, c->es, (uint16_t)(c->di + FIELD_84));
    cmp8(c, record_84, 0x7F);
    if (record_84 <= 0x7F) {
        c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
        wr8(m, c->es, (uint16_t)(c->di + FIELD_84), 0xB3);
    }
}

static void clear_linked_words(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = les(m, c, c->es, (uint16_t)(c->di + FIELD_108));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + FIELD_A), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + FIELD_C), c->ax);
}

static bool handle_slot_11(machine *m, cpu *c)
{
    uint8_t selector = frame_byte(m, c, ARG_SELECTOR);
    cmp8(c, selector, 0);
    if (selector != 0) {
        copy_bit_6_to_record(m, c);
        return true;
    }

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_8), FIELD_3);
    set_al(c, and8(c, get_al(c), 0x20));
    if (test_al(m, c) == 0) {
        update_packed_byte(m, c);
        copy_bit_7_to_record(m, c);
        clear_linked_words(m, c);
        /* No arguments or result test; the counts are written to DS:6814/6815. */
        if (!call_count_party_23db(m, c, 0x04B1))
            return false;
    }
    wr8(m, c->ds, PR_MORALE_SCORE, 0x64);
    return true;
}

static void ovl_0038_0400(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!handle_slot_11(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_charm_person_side_state_callback, 0x0400u, ovl_0038_0400)
