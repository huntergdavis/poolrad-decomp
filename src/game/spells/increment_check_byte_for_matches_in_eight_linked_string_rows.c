/* OVL_0038_0947: follow the far record argument to a Pascal string.
 * If the pointed-to record passes both byte tests, compare that string with
 * DS:[0372h + 16*i]. Increment the byte at DS:6822 for each match.
 * After each comparison and any update, stop if the reread index byte equals 8.
 * Ordinarily i = 1..8, but the result byte can alias i and change the loop count.
 * The other three words are unused; return drops ten argument bytes. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:6822 - byte incremented once per equal string. */

DOS16_CALL_FAR(0AF8, 0C10)

#define compare_pascal_strings call_0AF8_0C10

enum {
    ARG_RECORD = 0x0C,
    PR_ARGUMENT_FIRST_FAR_LINK = 0x108, /* Resolved: PR_ARGUMENT_FIRST_FAR_LINK - Argument's first far link used to fetch the gated string-record pointer. */
    PR_COMPARISON_SOURCE_LINK_OFF = 0x0A,   /* Resolved: PR_COMPARISON_SOURCE_LINK_OFF - Linked comparison-source far pointer offset word. */
    PR_COMPARISON_SOURCE_LINK_SEG = 0x0C,   /* Resolved: PR_COMPARISON_SOURCE_LINK_SEG - Linked comparison-source far pointer segment word. */
    SCRATCH_OFF = 0x6826,
    SCRATCH_SEG = 0x6828,
    FIELD_9F = 0x9F, /* UNKNOWN: FIELD_9F - scratch record byte required to equal 1. */
    PR_CHARACTER_COMBAT_SHAPE_FLAGS = 0x6C, /* Resolved: PR_CHARACTER_COMBAT_SHAPE_FLAGS - Scratch-linked combat shape/flags octet required to equal 01h on the sibling gate. */
    LOC_INDEX = -1,
    TABLE_BASE = 0x0372,
    LAST_INDEX = 8,
    COMPARE_RETURN = 0x09A0
};

static bool scratch_record_eligible(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, SCRATCH_OFF);
    uint8_t byte_9f = rd8(m, c->es, (uint16_t)(c->di + FIELD_9F));
    cmp8(c, byte_9f, 1);
    if (byte_9f != 1)
        return false;

    c->di = les(m, c, c->ds, SCRATCH_OFF);
    uint8_t byte_6c = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_COMBAT_SHAPE_FLAGS));
    cmp8(c, byte_6c, 1);
    return byte_6c == 1;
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
            wr8(m, c->ds, PR_MODIFIED_CHECK_ROLL, inc8(c, rd8(m, c->ds, PR_MODIFIED_CHECK_ROLL)));

        /* The result byte and the stack index can alias. */
        uint8_t index = frame_byte(m, c, LOC_INDEX);
        cmp8(c, index, LAST_INDEX);
        if (index == LAST_INDEX)
            return true;
        frame_store8(m, c, LOC_INDEX, inc8(c, frame_byte(m, c, LOC_INDEX)));
    }
}

static void ovl_0038_0947(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    /* Follow record+108h and publish the far pointer at the second object's +0Ah. */
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    dos16_les_di_read_ax_dx(m, c, c->es, (uint16_t)(c->di + PR_ARGUMENT_FIRST_FAR_LINK), PR_COMPARISON_SOURCE_LINK_OFF, PR_COMPARISON_SOURCE_LINK_SEG);
    wr16(m, c->ds, SCRATCH_OFF, c->ax);
    wr16(m, c->ds, SCRATCH_SEG, c->dx);

    if (scratch_record_eligible(m, c) && !scan_string_table(m, c))
        return;
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_increment_check_byte_for_matches_in_eight_linked_string_rows, 0x0947u, ovl_0038_0947)
