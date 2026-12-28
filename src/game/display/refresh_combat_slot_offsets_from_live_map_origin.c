/* OVL_03C6_0068: compute two offsets per slot. No arguments.
 * Skip the loop if 1 > count (unsigned byte comparison, so count is zero).
 * Start at 1 and stop when the index and count copy reread after both stores
 * are equal. Normally this visits slots 1 through the original count.
 * Store the low byte of each sign-extended table byte minus its sign-extended
 * record header byte in the corresponding offset array. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:5F27 - first table byte at four times the slot index. */
/* DS:5F28 - second table byte at four times the slot index. */

enum {
    SLOT_INDEX = -1,
    COUNT_COPY = -2,
    PR_COMBAT_MAP_VIEW_X = 2,       /* Resolved: PR_COMBAT_MAP_VIEW_X - Combat map view's X origin byte subtracted for slot-relative X. */
    PR_COMBAT_MAP_VIEW_Y = 3,       /* Resolved: PR_COMBAT_MAP_VIEW_Y - Combat map view-origin Y byte (scoped COMBAT_MAP_VIEW_Y). */
    SLOT_COUNT = 0x5F2A,
    FIRST_SLOT_OFFSETS = 0x604A,
    SECOND_SLOT_OFFSETS = 0x6092,
    MAP_RECORD = 0x6716
};

static void store_slot_offset(machine *m, cpu *c, uint16_t field,
                              uint16_t table, uint16_t offsets)
{
    dos16_les_di_read_al(m, c, c->ds, MAP_RECORD, field);
    cbw(c);
    c->dx = c->ax;

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SLOT_INDEX));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    set_al(c, rd8(m, c->ds, (uint16_t)(table + c->di)));
    cbw(c);
    c->ax = sub16(c, c->ax, c->dx);
    set_dl(c, get_al(c));

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SLOT_INDEX));
    c->di = c->ax;
    wr8(m, c->ds, (uint16_t)(offsets + c->di), get_dl(c));
}

static void compute_slot_offsets(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, SLOT_COUNT));
    frame_store8(m, c, COUNT_COPY, get_al(c));
    set_al(c, 1);
    uint8_t count = frame_byte(m, c, COUNT_COPY);
    cmp8(c, get_al(c), count);
    if (get_al(c) > count)
        return;

    frame_store8(m, c, SLOT_INDEX, get_al(c));
    for (;;) {
        store_slot_offset(m, c, PR_COMBAT_MAP_VIEW_X, PR_COMBAT_SLOT_X, FIRST_SLOT_OFFSETS);
        store_slot_offset(m, c, PR_COMBAT_MAP_VIEW_Y, PR_COMBAT_SLOT_Y, SECOND_SLOT_OFFSETS);

        /* Either offset store can overlap the frame's index or count. */
        set_al(c, frame_byte(m, c, SLOT_INDEX));
        count = frame_byte(m, c, COUNT_COPY);
        cmp8(c, get_al(c), count);
        if (get_al(c) == count)
            return;
        frame_store8(m, c, SLOT_INDEX, inc8(c, frame_byte(m, c, SLOT_INDEX)));
    }
}

static void ovl_03c6_0068(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    compute_slot_offsets(m, c);
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_refresh_combat_slot_offsets_from_live_map_origin, 0x0068u, ovl_03c6_0068)
