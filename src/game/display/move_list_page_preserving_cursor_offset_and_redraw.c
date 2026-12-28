/* OVL_03B0_0C33: Page the list in the SS context at BP+6, forward for
 * a nonzero byte at BP+8 and backward for zero. Update the base and
 * restore the index displacement, then skip headings and redraw the page. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0B03)
DOS16_CALL_NEAR(07A4)

enum {
    ARG_CONTEXT = 6,
    ARG_DIRECTION = 8,
    INDEX_DISPLACEMENT = -2,
    CTX_PAGE_SIZE = -0x59,
    CTX_LIST_BOUND = -0x56,
    CTX_INDEX_PTR = 0x0A,
    LIST_BASE = 0x6B29
};

static void load_index_pointer(machine *m, cpu *c)
{
    c->di = frame_word(m, c, ARG_CONTEXT);
    c->di = les(m, c, c->ss, (uint16_t)(c->di + CTX_INDEX_PTR));
}

static uint16_t read_context_word(machine *m, cpu *c, int field)
{
    c->di = frame_word(m, c, ARG_CONTEXT);
    return rd16(m, c->ss, (uint16_t)(c->di + field));
}

static void load_last_page_base(machine *m, cpu *c)
{
    c->ax = read_context_word(m, c, CTX_LIST_BOUND);
    c->ax = sub16(c, c->ax, read_context_word(m, c, CTX_PAGE_SIZE));
}

static void page_forward(machine *m, cpu *c)
{
    c->ax = read_context_word(m, c, CTX_PAGE_SIZE);
    wr16(m, c->ds, LIST_BASE, add16(c, rd16(m, c->ds, LIST_BASE), c->ax));

    /* Compare the wrapped words as signed, then recompute the bound for the store. */
    load_last_page_base(m, c);
    uint16_t base = rd16(m, c->ds, LIST_BASE);
    cmp16(c, c->ax, base);
    if ((int16_t)c->ax < (int16_t)base) {
        load_last_page_base(m, c);
        wr16(m, c->ds, LIST_BASE, c->ax);
    }
}

static void page_backward(machine *m, cpu *c)
{
    c->ax = read_context_word(m, c, CTX_PAGE_SIZE);
    wr16(m, c->ds, LIST_BASE, sub16(c, rd16(m, c->ds, LIST_BASE), c->ax));

    uint16_t base = rd16(m, c->ds, LIST_BASE);
    cmp16(c, base, 0);
    if ((int16_t)base < 0) {
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ds, LIST_BASE, c->ax);
    }
}

static void move_page(machine *m, cpu *c)
{
    load_index_pointer(m, c);
    c->ax = rd16(m, c->es, c->di);
    c->ax = sub16(c, c->ax, rd16(m, c->ds, LIST_BASE));
    frame_store16(m, c, INDEX_DISPLACEMENT, c->ax);

    uint8_t direction = frame_byte(m, c, ARG_DIRECTION);
    cmp8(c, direction, 0);
    if (direction != 0)
        page_forward(m, c);
    else
        page_backward(m, c);

    /* Reload the far pointer after changing the base; the context can alias the store. */
    c->ax = rd16(m, c->ds, LIST_BASE);
    c->ax = add16(c, c->ax, frame_word(m, c, INDEX_DISPLACEMENT));
    load_index_pointer(m, c);
    wr16(m, c->es, c->di, c->ax);
}

static void ovl_03b0_0c33(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    move_page(m, c);

    /* +0B03 scans in the live direction; +07A4 draws from the base after that scan. */
    push_byte_arg(m, c, frame_byte(m, c, ARG_DIRECTION));
    push_frame_word(m, c, ARG_CONTEXT);
    if (!call_near_0B03(m, c, 0x0CB4))
        return;
    push16(m, c, rd16(m, c->ds, LIST_BASE));
    push_frame_word(m, c, ARG_CONTEXT);
    if (!call_near_07A4(m, c, 0x0CBF))
        return;

    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_move_list_page_preserving_cursor_offset_and_redraw, 0x0C33u, ovl_03b0_0c33)
