/* OVL_03B0_0CC5: step the cursor word through the parent frame at
 * SS:[BP+6], then scan from the new index with +0B03. The direction
 * byte at BP+8 selects forward when nonzero, backward when zero.
 * The cursor changes in place; bounds are compared as signed words. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0B03)

enum {
    ARG_PARENT_BP = 6,
    ARG_DIRECTION = 8,
    PARENT_INDEX_PTR = 0xA,
    PARENT_SPAN = -0x59,
    PARENT_BOUND = -0x56,
    DS_FIRST_INDEX = 0x6B29
};

/* A cursor store may change the parent link or the pointer it contains. */
static void locate_cursor(machine *m, cpu *c)
{
    c->di = frame_word(m, c, ARG_PARENT_BP);
    c->di = les(m, c, c->ss, (uint16_t)(c->di + PARENT_INDEX_PTR));
}

static void store_cursor_ax(machine *m, cpu *c)
{
    locate_cursor(m, c);
    wr16(m, c->es, c->di, c->ax);
}

static bool cursor_above_ax(machine *m, cpu *c)
{
    locate_cursor(m, c);
    uint16_t index = rd16(m, c->es, c->di);
    cmp16(c, c->ax, index);
    return (int16_t)c->ax < (int16_t)index;
}

static void load_span_end(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_FIRST_INDEX);
    c->di = frame_word(m, c, ARG_PARENT_BP);
    c->ax = add16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->di + PARENT_SPAN)));
    c->ax = dec16(c, c->ax);
}

static void load_bound_minus_one(machine *m, cpu *c)
{
    c->di = frame_word(m, c, ARG_PARENT_BP);
    c->ax = rd16(m, c->ss, (uint16_t)(c->di + PARENT_BOUND));
    c->ax = dec16(c, c->ax);
}

static void wrap_if_past_end(machine *m, cpu *c)
{
    if (cursor_above_ax(m, c)) {
        c->ax = rd16(m, c->ds, DS_FIRST_INDEX);
        store_cursor_ax(m, c);
    }
}

static void step_forward(machine *m, cpu *c)
{
    locate_cursor(m, c);
    wr16(m, c->es, c->di, inc16(c, rd16(m, c->es, c->di)));

    /* Test the second bound even if the first test wrapped the index. */
    load_span_end(m, c);
    wrap_if_past_end(m, c);
    load_bound_minus_one(m, c);
    wrap_if_past_end(m, c);
}

static void step_backward(machine *m, cpu *c)
{
    locate_cursor(m, c);
    wr16(m, c->es, c->di, dec16(c, rd16(m, c->es, c->di)));

    locate_cursor(m, c);
    c->ax = rd16(m, c->es, c->di);
    uint16_t first = rd16(m, c->ds, DS_FIRST_INDEX);
    cmp16(c, c->ax, first);
    if ((int16_t)c->ax < (int16_t)first) {
        load_span_end(m, c);
        store_cursor_ax(m, c);
    }

    /* Backward motion clamps to bound - 1 rather than wrapping to first. */
    load_bound_minus_one(m, c);
    if (cursor_above_ax(m, c)) {
        load_bound_minus_one(m, c);
        store_cursor_ax(m, c);
    }
}

static void ovl_03b0_0cc5(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    uint8_t direction = frame_byte(m, c, ARG_DIRECTION);
    cmp8(c, direction, 0);
    if (direction != 0)
        step_forward(m, c);
    else
        step_backward(m, c);

    /* The step scan gets the reread direction in AL with AH from the step. */
    push_byte_arg(m, c, frame_byte(m, c, ARG_DIRECTION));
    push_frame_word(m, c, ARG_PARENT_BP);
    if (!call_near_0B03(m, c, 0x0D82))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_step_list_cursor_with_wrap_then_scan, 0x0CC5u, ovl_03b0_0cc5)
