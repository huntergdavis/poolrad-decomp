/* OVL_006C_3F31: sum table bytes and conditional increments for a far record.
 * Start at index zero and stop after the live index equals seven. Each positive
 * signed entry selects a contribution; AL returns the total modulo 256. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    RECORD_ARG = 6, SAVED_RECORD = -8,
    INDEX = -3, TOTAL = -2, RESULT = -1,
    FIELD_96 = 0x96, /* UNKNOWN: FIELD_96 - indexed signed bytes; only positive entries contribute */
    FIELD_14 = 0x14, /* UNKNOWN: FIELD_14 - unsigned selector for the table and both thresholds */
    FIELD_2F = 0x2F, /* UNKNOWN: FIELD_2F - byte required to equal 2 for each increment */
    DS_408E = 0x408E /* UNKNOWN: DS_408E - byte table indexed by FIELD_14 */
};

/* Both the signed byte index and the far pointer are live frame data. */
static uint8_t read_record_entry(machine *m, cpu *c, int record, int index)
{
    set_al(c, frame_byte(m, c, index));
    cbw(c);
    c->di = les(m, c, c->ss, frame_address(c, record));
    c->di = add16(c, c->di, c->ax);
    return rd8(m, c->es, (uint16_t)(c->di + FIELD_96));
}

static bool advance_record_index(machine *m, cpu *c, int index)
{
    uint8_t current = frame_byte(m, c, index);
    cmp8(c, current, 7);
    if (current == 7)
        return false;
    frame_store8(m, c, index, inc8(c, frame_byte(m, c, index)));
    return true;
}

static void add_table_byte(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, SAVED_RECORD), FIELD_14);
    clear_ah(c);
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_408E)));
    frame_store8(m, c, TOTAL, add8(c, frame_byte(m, c, TOTAL), get_al(c)));
}

static void increment_above_threshold(machine *m, cpu *c, uint8_t threshold)
{
    c->di = les(m, c, c->ss, frame_address(c, SAVED_RECORD));
    uint8_t selector = rd8(m, c->es, (uint16_t)(c->di + FIELD_14));
    cmp8(c, selector, threshold);
    if (selector <= threshold)
        return;

    c->di = les(m, c, c->ss, frame_address(c, SAVED_RECORD));
    uint8_t field_2f = rd8(m, c->es, (uint16_t)(c->di + FIELD_2F));
    cmp8(c, field_2f, 2);
    if (field_2f == 2)
        frame_store8(m, c, TOTAL, inc8(c, frame_byte(m, c, TOTAL)));
}

static void ovl_006c_3f31(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    frame_store8(m, c, TOTAL, 0);
    c->di = les(m, c, c->ss, frame_address(c, RECORD_ARG));
    frame_store16(m, c, SAVED_RECORD, c->di);
    frame_store16(m, c, SAVED_RECORD + 2, c->es);

    frame_store8(m, c, INDEX, 0);
    do {
        uint8_t entry = read_record_entry(m, c, SAVED_RECORD, INDEX);
        cmp8(c, entry, 0);
        if ((int8_t)entry > 0) {
            /* Each threshold rereads the record after the preceding total update. */
            add_table_byte(m, c);
            increment_above_threshold(m, c, 16);
            increment_above_threshold(m, c, 17);
        }
    } while (advance_record_index(m, c, INDEX));

    set_al(c, frame_byte(m, c, TOTAL));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_sum_record_table_bytes_with_threshold_increments, 0x3F31u, ovl_006c_3f31)
