/* OVL_006A_0159: Clear each byte above 0x7F in the far record at BP+6.
 * Start at record +17 with index zero and stop when the live index equals 20.
 * Clear the record's tier byte at +2C as well. No separate return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_RECORD = 6,
    INDEX = -1,
    FIELD_17 = 0x17, /* UNKNOWN: FIELD_17 - start of the record's tagged byte list */
    FIELD_2C = 0x2C, /* UNKNOWN: FIELD_2C - record byte holding the weight tier computed by +0000 */
};

static uint16_t record_entry_offset(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INDEX));
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + FIELD_17);
}

static void ovl_006a_0159(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    frame_store8(m, c, INDEX, 0);
    for (;;) {
        uint16_t offset = record_entry_offset(m, c);
        uint8_t entry = rd8(m, c->es, offset);
        cmp8(c, entry, 0x7F);
        if (entry > 0x7F) {
            offset = record_entry_offset(m, c);
            wr8(m, c->es, offset, 0);
        }

        /* The record can overlap the index or the far argument. */
        uint8_t index = frame_byte(m, c, INDEX);
        cmp8(c, index, 20);
        if (index == 20)
            break;
        frame_store8(m, c, INDEX, inc8(c, frame_byte(m, c, INDEX)));
    }

    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    wr8(m, c->es, (uint16_t)(c->di + FIELD_2C), 0);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_zero_tagged_record_entries_and_tier, 0x0159u, ovl_006a_0159)
