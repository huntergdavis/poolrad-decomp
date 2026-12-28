/* OVL_03C6_0000: use two byte indices to copy a pair to separate far outputs.
 * A zero row skips both writes and returns AL=0. Otherwise reread the first
 * output as a signed byte after both writes. A nonnegative byte sets BP-1
 * to 1; a negative byte leaves BP-1 as it is (normally 0, but an output
 * may alias it). Return the byte at BP-1 in AL. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_SECOND_OUT = 6,
    ARG_FIRST_OUT = 0xA,
    ARG_PAIR_INDEX = 0xE,
    ARG_ROW_INDEX = 0x10,
    RESULT_BYTE = -1,
    PR_SHAPE_X_OFFSETS = 0x2844, /* Resolved: PR_SHAPE_X_OFFSETS - first table byte at displacement 8*row + 2*pair. */
    PR_SHAPE_Y_OFFSETS = 0x2845  /* Resolved: PR_SHAPE_Y_OFFSETS - second table byte at the same displacement. */
};

static void copy_pair_byte(machine *m, cpu *c, uint16_t base, int output)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_PAIR_INDEX));
    c->ax = shl16(c, c->ax, 1);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_ROW_INDEX));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(base + c->di)));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, output), 0);
}

static void ovl_03c6_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    frame_store8(m, c, RESULT_BYTE, 0);
    uint8_t row = frame_byte(m, c, ARG_ROW_INDEX);
    cmp8(c, row, 0);
    if (row != 0) {
        /* The first output may change an index used for the second lookup. */
        copy_pair_byte(m, c, PR_SHAPE_X_OFFSETS, ARG_FIRST_OUT);
        copy_pair_byte(m, c, PR_SHAPE_Y_OFFSETS, ARG_SECOND_OUT);

        c->di = les(m, c, c->ss, frame_address(c, ARG_FIRST_OUT));
        uint8_t first = rd8(m, c->es, c->di);
        cmp8(c, first, 0);
        if ((int8_t)first >= 0)
            frame_store8(m, c, RESULT_BYTE, 1);
    }
    set_al(c, frame_byte(m, c, RESULT_BYTE));
    LEAVE_FRAME(m, c, 0xC);
}

DOS16_HANDLER(pr_read_shape_cell_offset_pair, 0x0000u, ovl_03c6_0000)
