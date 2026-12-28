/* OVL_007F_0F7E: write byte flags through two far output pointers.
 * BP+Ah reports any nonzero resource total; BP+6 reports a nonzero head pair.
 * AX retains the OR of the two head words. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_HEAD_OUT = 6,
    ARG_TOTALS_OUT = 0xA,
    RESOURCE_INDEX = -1,
    RESOURCE_TOTALS = 0x67F4,
    LAST_RESOURCE = 6,
    /* doc.md identifies a separate list head, not the list's game role. */
    LIST_HEAD_OFF = 0x6810,
    LIST_HEAD_SEG = 0x6812
};

static void write_flag(machine *m, cpu *c, int output, uint8_t value)
{
    c->di = les(m, c, c->ss, frame_address(c, output));
    wr8(m, c->es, c->di, value);
}

static void ovl_007f_0f7e(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    write_flag(m, c, ARG_TOTALS_OUT, 0);
    write_flag(m, c, ARG_HEAD_OUT, 0);

    /* Repeat the output write for every nonzero total: it can alias the index. */
    frame_store8(m, c, RESOURCE_INDEX, 0);
    for (;;) {
        set_al(c, frame_byte(m, c, RESOURCE_INDEX));
        cbw(c);
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        c->ax = rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di));
        c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(RESOURCE_TOTALS + c->di + 2)));
        if (c->ax != 0)
            write_flag(m, c, ARG_TOTALS_OUT, 1);

        uint8_t index = frame_byte(m, c, RESOURCE_INDEX);
        cmp8(c, index, LAST_RESOURCE);
        if (index == LAST_RESOURCE)
            break;
        frame_store8(m, c, RESOURCE_INDEX, inc8(c, frame_byte(m, c, RESOURCE_INDEX)));
    }

    c->ax = rd16(m, c->ds, LIST_HEAD_OFF);
    c->ax = or16(c, c->ax, rd16(m, c->ds, LIST_HEAD_SEG));
    if (c->ax != 0)
        write_flag(m, c, ARG_HEAD_OUT, 1);
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_write_pool_and_item_list_presence_flags, 0x0F7Eu, ovl_007f_0f7e)
