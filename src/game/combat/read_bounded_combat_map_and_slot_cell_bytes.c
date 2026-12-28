/* OVL_03C6_04BE: look up a cell in the 50 by 25 grid.
 * Signed byte column and row select a map byte and a secondary byte.
 * Write them through far output pointers, or clear both if out of bounds. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_MAP_OUT = 6,
    ARG_SECONDARY_OUT = 0xA,
    ARG_ROW = 0xE,
    ARG_COLUMN = 0x10,
    ROW_STRIDE = 50,
    ROW_COUNT = 25,
    MAP_RECORD = 0x6716,
    MAP_CELLS = 7,
    SECONDARY_CELLS = 0x60DB
};

static bool signed_byte_in_range(machine *m, cpu *c, int argument, uint8_t maximum)
{
    uint8_t value = frame_byte(m, c, argument);
    cmp8(c, value, 0);
    if ((int8_t)value < 0)
        return false;

    value = frame_byte(m, c, argument);
    cmp8(c, value, maximum);
    return (int8_t)value <= (int8_t)maximum;
}

/* CX holds the sign-extended column; AX gets the low word of row * 50 (MUL). */
static void load_cell_offsets(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ARG_COLUMN));
    cbw(c);
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, ARG_ROW));
    cbw(c);
    c->dx = ROW_STRIDE;
    mul16(c, c->dx);
}

static void read_cell(machine *m, cpu *c)
{
    if (!signed_byte_in_range(m, c, ARG_COLUMN, ROW_STRIDE - 1) ||
        !signed_byte_in_range(m, c, ARG_ROW, ROW_COUNT - 1)) {
        /* On rejection the two outputs are written in the opposite order. */
        c->di = les(m, c, c->ss, frame_address(c, ARG_SECONDARY_OUT));
        wr8(m, c->es, c->di, 0);
        c->di = les(m, c, c->ss, frame_address(c, ARG_MAP_OUT));
        wr8(m, c->es, c->di, 0);
        return;
    }

    load_cell_offsets(m, c);
    c->di = les(m, c, c->ds, MAP_RECORD);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + MAP_CELLS)));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_MAP_OUT), 0);

    /* The first store can change the coordinates used for the second lookup. */
    load_cell_offsets(m, c);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + SECONDARY_CELLS)));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_SECONDARY_OUT), 0);
}

static void ovl_03c6_04be(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    read_cell(m, c);
    c->bp = pop16(m, c);
    retf(m, c, 0xC);
}

DOS16_HANDLER(pr_read_bounded_combat_map_and_slot_cell_bytes, 0x04BEu, ovl_03c6_04be)
