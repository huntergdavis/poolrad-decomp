/* OVL_0033_0221, GAME.OVR [0221h,02BAh). Grid dimensions, inherited
 * frame and glyph encoding: docs/re/U33_CLIPPED_WRITER_0221.md. */
#include "dos16.h"

enum {
    ARG_FRAME = 6, ARG_GLYPH = 8, ARG_DY = 10, ARG_DX = 12,
    LOCAL_COLUMN = 1, LOCAL_ROW = 2,
    GRID_PTR = 0x6716, GRID_HEADER = 7, GRID_WIDTH = 50, GRID_HEIGHT = 25
};

/* A word or far return frame can span offset FFFFh contiguously. */
static uint16_t word_at(machine *m, size_t address)
{
    const size_t mask = PR_DOS16_RAM_SIZE - 1u;
    return (uint16_t)(m->ram[address & mask] | m->ram[(address + 1u) & mask] << 8);
}

static int inherited_byte(machine *m, cpu *c, uint16_t distance)
{
    c->di = word_at(m, dos16_at(c->ss, (uint16_t)(c->bp + ARG_FRAME)));
    uint8_t value = rd8(m, c->ss, (uint16_t)(c->di - distance));
    return value < 128 ? value : value - 256;
}

static bool in_bounds(machine *m, cpu *c, uint16_t local, uint8_t last)
{
    /* The first failing comparison supplies the return FLAGS. */
    uint8_t coordinate = rd8(m, c->ss, local);
    cmp8(c, coordinate, 0);
    if (coordinate >= 0x80)
        return false;
    coordinate = rd8(m, c->ss, local);
    cmp8(c, coordinate, last);
    return coordinate <= last;
}

static void write_glyph(machine *m, cpu *c, uint16_t column_slot, uint16_t row_slot)
{
    uint8_t glyph = rd8(m, c->ss, (uint16_t)(c->bp + ARG_GLYPH));
    set_bl(c, (uint8_t)(glyph + 1u));
    uint8_t column = rd8(m, c->ss, column_slot);
    c->cx = column;
    c->ax = rd8(m, c->ss, row_slot);
    mul16(c, GRID_WIDTH);

    c->di = les(m, c, c->ds, GRID_PTR);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, column);
    wr8(m, c->es, (uint16_t)(c->di + GRID_HEADER), get_bl(c));
}

static void plot_clipped(machine *m, cpu *c)
{
    c->cx = rd8(m, c->ss, (uint16_t)(c->bp + ARG_DX));
    int a = inherited_byte(m, c, 2);
    int b = inherited_byte(m, c, 1);
    uint8_t column = (uint8_t)(5 * a + 6 * b + 21 + c->cx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_COLUMN), column);

    /* The column can overwrite a. Keep the full row sum in AX even
     * when the low byte wraps or the point is clipped. */
    c->dx = rd8(m, c->ss, (uint16_t)(c->bp + ARG_DY));
    a = inherited_byte(m, c, 2);
    c->si = (uint16_t)a;
    c->ax = (uint16_t)(5 * a + 10 + c->dx);
    uint8_t row = get_al(c);
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_ROW), row);

    const uint16_t column_slot = (uint16_t)(c->bp - LOCAL_COLUMN);
    const uint16_t row_slot = (uint16_t)(c->bp - LOCAL_ROW);
    if (in_bounds(m, c, column_slot, GRID_WIDTH - 1) &&
        in_bounds(m, c, row_slot, GRID_HEIGHT - 1))
        write_glyph(m, c, column_slot, row_slot);
}

static void ovl_0033_0221(machine *m, cpu *c)
{
    c->sp = (uint16_t)(c->sp - 2u);
    size_t saved_bp = dos16_at(c->ss, c->sp);
    m->ram[saved_bp] = (uint8_t)c->bp;
    m->ram[(saved_bp + 1u) & (PR_DOS16_RAM_SIZE - 1u)] = (uint8_t)(c->bp >> 8);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    plot_clipped(m, c);

    /* The grid may alias the saved BP or either return word. */
    c->sp = (uint16_t)(c->bp + 2u);
    c->bp = word_at(m, saved_bp);
    size_t frame = dos16_at(c->ss, c->sp);
    c->ip = word_at(m, frame);
    c->cs = word_at(m, frame + 2u);
    c->sp = (uint16_t)(c->sp + 12u);
}

DOS16_HANDLER(pr_store_encoded_glyph_in_bounded_grid_cell, 0x0221u, ovl_0033_0221)
