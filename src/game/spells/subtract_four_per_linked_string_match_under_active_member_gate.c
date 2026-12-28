/* OVL_0038_11F9: follow the far record argument to a Pascal string.
 * If the live member passes both byte tests, compare that string with
 * DS:[03F2h + 16*i]. Subtract four from the byte at DS:6822 for each match.
 * After each comparison and any update, stop if the reread index byte equals 8.
 * Ordinarily i = 1..8, but the result byte can alias i and change the loop count.
 * The other three words are unused; return drops ten argument bytes. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6822 - byte decreased by four per equal string. */

DOS16_CALL_FAR(0AF8, 0C10)

#define compare_pascal_strings call_0AF8_0C10

enum {
    ARG_RECORD = 0x0C,
    FIELD_108 = 0x108, /* UNKNOWN: FIELD_108 - far pointer to the object holding the second pointer. */
    FIELD_0A = 0x0A,   /* UNKNOWN: FIELD_0A - offset word copied to the scratch pointer. */
    FIELD_0C = 0x0C,   /* UNKNOWN: FIELD_0C - segment word copied to the scratch pointer. */
    SCRATCH_OFF = 0x6826,
    SCRATCH_SEG = 0x6828,
    FIELD_9F = 0x9F, /* UNKNOWN: FIELD_9F - live member byte required to equal 1. */
    FIELD_6C = 0x6C, /* UNKNOWN: FIELD_6C - low seven bits of the live member byte must equal 2. */
    LOC_INDEX = -1,
    TABLE_BASE = 0x03F2,
    LAST_INDEX = 8,
    COMPARE_RETURN = 0x1255
};

static bool live_member_eligible(machine *m, cpu *c)
{
    load_live_member(m, c);
    uint8_t byte_9f = rd8(m, c->es, (uint16_t)(c->di + FIELD_9F));
    cmp8(c, byte_9f, 1);
    if (byte_9f != 1)
        return false;

    dos16_les_di_read_al(m, c, c->ds, PR_LIVE_MEMBER_PTR, FIELD_6C);
    set_al(c, and8(c, get_al(c), 0x7F));
    cmp8(c, get_al(c), 2);
    return get_al(c) == 2;
}

static bool compare_table_entry(machine *m, cpu *c)
{
    dos16_les_di_push_pointer(m, c, c->ds, SCRATCH_OFF);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOC_INDEX));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, TABLE_BASE);
    push_far_pointer(m, c, c->ds, c->di);
    return compare_pascal_strings(m, c, COMPARE_RETURN);
}

static bool scan_string_table(machine *m, cpu *c)
{
    frame_store8(m, c, LOC_INDEX, 1);
    for (;;) {
        if (!compare_table_entry(m, c))
            return false;
        /* FLAGS: this caller branches on the ZF that the comparator returns. */
        if (flag_z(c))
            wr8(m, c->ds, PR_MODIFIED_CHECK_ROLL, sub8(c, rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL), 4));

        /* The result byte and the stack index can alias. */
        uint8_t index = frame_byte(m, c, LOC_INDEX);
        cmp8(c, index, LAST_INDEX);
        if (index == LAST_INDEX)
            return true;
        frame_store8(m, c, LOC_INDEX, inc8(c, frame_byte(m, c, LOC_INDEX)));
    }
}

static void ovl_0038_11f9(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    /* Follow record+108h and publish the far pointer at the second object's +0Ah. */
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    dos16_les_di_read_ax_dx(m, c, c->es, (uint16_t)(c->di + FIELD_108), FIELD_0A, FIELD_0C);
    wr16(m, c->ds, SCRATCH_OFF, c->ax);
    wr16(m, c->ds, SCRATCH_SEG, c->dx);

    if (live_member_eligible(m, c) && !scan_string_table(m, c))
        return;
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_subtract_four_per_linked_string_match_under_active_member_gate, 0x11F9u, ovl_0038_11f9)
