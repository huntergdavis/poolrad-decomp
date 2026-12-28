/* OVL_03B0_0B03: Step the index in the SS context at BP+6 past headings.
 * The byte at BP+8 selects forward (nonzero) or backward (zero). Stop
 * at a clear heading flag or when the signed count reaches the live page
 * limit. AX then holds the node offset or the count, respectively. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)

enum {
    ARG_CONTEXT = 6,
    ARG_DIRECTION = 8,
    STEP_COUNT = -2,
    CTX_PAGE_SIZE = -0x59,
    CTX_LIST_BOUND = -0x56,
    CTX_INDEX_PTR = 0x0A,
    CTX_HEAD = 0x14,
    NODE_HEADING = 0x29,
    LIST_BASE = 0x6B29
};

/* +0000 takes an index word followed by the live far head, segment first. */
static void push_list_selection(machine *m, cpu *c, uint16_t index)
{
    push16(m, c, index);
    c->di = frame_word(m, c, ARG_CONTEXT);
    push_far_pointer_at_ss(m, c, (uint16_t)(c->di + CTX_HEAD));
}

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

enum scan_result { PAGE_EXHAUSTED, SELECTOR_STOPPED, FOUND_TEXT, FOUND_HEADING };

static enum scan_result inspect_index(machine *m, cpu *c, uint16_t selector_return)
{
    c->ax = frame_word(m, c, STEP_COUNT);
    uint16_t limit = read_context_word(m, c, CTX_PAGE_SIZE);
    cmp16(c, c->ax, limit);
    if ((int16_t)c->ax >= (int16_t)limit)
        return PAGE_EXHAUSTED;

    load_index_pointer(m, c);
    push_list_selection(m, c, rd16(m, c->es, c->di));
    if (!call_near_0000(m, c, selector_return))
        return SELECTOR_STOPPED;

    /* A nil selector result still reads the flag at 0000:0029. */
    c->di = c->ax;
    c->es = c->dx;
    uint8_t heading = rd8(m, c->es, (uint16_t)(c->di + NODE_HEADING));
    cmp8(c, heading, 0);
    return heading == 0 ? FOUND_TEXT : FOUND_HEADING;
}

static void load_page_end(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, LIST_BASE);
    c->ax = add16(c, c->ax, read_context_word(m, c, CTX_PAGE_SIZE));
    c->ax = dec16(c, c->ax);
}

static void load_last_index(machine *m, cpu *c)
{
    c->ax = read_context_word(m, c, CTX_LIST_BOUND);
    c->ax = dec16(c, c->ax);
}

static bool index_exceeds_ax(machine *m, cpu *c)
{
    load_index_pointer(m, c);
    uint16_t index = rd16(m, c->es, c->di);
    cmp16(c, c->ax, index);
    return (int16_t)c->ax < (int16_t)index;
}

static void store_index(machine *m, cpu *c)
{
    load_index_pointer(m, c);
    wr16(m, c->es, c->di, c->ax);
}

static void wrap_to_base_if_past_ax(machine *m, cpu *c)
{
    if (index_exceeds_ax(m, c)) {
        c->ax = rd16(m, c->ds, LIST_BASE);
        store_index(m, c);
    }
}

static void step_forward(machine *m, cpu *c)
{
    load_index_pointer(m, c);
    wr16(m, c->es, c->di, inc16(c, rd16(m, c->es, c->di)));

    /* Either bound can wrap the index. The first store may change the second test. */
    load_page_end(m, c);
    wrap_to_base_if_past_ax(m, c);
    load_last_index(m, c);
    wrap_to_base_if_past_ax(m, c);
}

static void step_backward(machine *m, cpu *c)
{
    load_index_pointer(m, c);
    wr16(m, c->es, c->di, dec16(c, rd16(m, c->es, c->di)));

    /* Wrap below the base to the page end, then clamp to the last list index. */
    load_index_pointer(m, c);
    c->ax = rd16(m, c->es, c->di);
    uint16_t base = rd16(m, c->ds, LIST_BASE);
    cmp16(c, c->ax, base);
    if ((int16_t)c->ax < (int16_t)base) {
        load_page_end(m, c);
        store_index(m, c);
    }
    load_last_index(m, c);
    if (index_exceeds_ax(m, c)) {
        load_last_index(m, c);
        store_index(m, c);
    }
}

static void ovl_03b0_0b03(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, STEP_COUNT, c->ax);
    uint8_t direction = frame_byte(m, c, ARG_DIRECTION);
    cmp8(c, direction, 0);
    bool forward = direction != 0;

    for (;;) {
        enum scan_result result = inspect_index(m, c, forward ? 0x0B3C : 0x0BC7);
        /* The forward test reports a stop via machine status; the reverse call reports it directly. */
        /* Both arms stop on a failed selector call. Forward checks the host
         * status; backward checks the outcome reported by inspect_index. */
        if (forward ? m->status != PR_DOS16_OK : result == SELECTOR_STOPPED)
            return;
        if (result == PAGE_EXHAUSTED || result == FOUND_TEXT)
            break;

        frame_store16(m, c, STEP_COUNT, inc16(c, frame_word(m, c, STEP_COUNT)));
        if (forward)
            step_forward(m, c);
        else
            step_backward(m, c);
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_scan_list_cursor_to_unflagged_node_or_page_limit, 0x0B03u, ovl_03b0_0b03)
