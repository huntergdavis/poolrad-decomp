/* OVL_03B0_0000: follow the far list head at BP+6 to the zero-based
 * word index at BP+A. DX:AX returns that node's far pointer or nil
 * if the list ends first. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_HEAD_PTR = 6,
    ARG_INDEX = 0xA,
    LOC_RESULT_OFF = -4,
    LOC_RESULT_SEG = -2,
    LOC_NODE_OFF = -8,
    LOC_NODE_SEG = -6,
    LOC_VISITED = -0xA,
    NODE_NEXT_OFF = 0x2A,
    NODE_NEXT_SEG = 0x2C
};

static void copy_node_pointer(machine *m, cpu *c, int source, int destination)
{
    c->ax = frame_word(m, c, source);
    c->dx = frame_word(m, c, source + 2);
    frame_store16(m, c, destination, c->ax);
    frame_store16(m, c, destination + 2, c->dx);
}

static bool at_list_end(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LOC_NODE_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, LOC_NODE_SEG));
    return c->ax == 0;
}

static void advance_node(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, LOC_NODE_OFF),
                            NODE_NEXT_OFF, NODE_NEXT_SEG);
    frame_store16(m, c, LOC_NODE_OFF, c->ax);
    frame_store16(m, c, LOC_NODE_SEG, c->dx);
    frame_store16(m, c, LOC_VISITED, inc16(c, frame_word(m, c, LOC_VISITED)));
}

static bool at_requested_index(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LOC_VISITED);
    uint16_t index = frame_word(m, c, ARG_INDEX);
    cmp16(c, c->ax, index);
    return c->ax == index;
}

static void ovl_03b0_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, LOC_VISITED, c->ax);
    copy_node_pointer(m, c, ARG_HEAD_PTR, LOC_NODE_OFF);

    while (!at_list_end(m, c) && !at_requested_index(m, c))
        advance_node(m, c);

    /* Compare again even when the nil pointer ended the walk. */
    if (at_requested_index(m, c)) {
        copy_node_pointer(m, c, LOC_NODE_OFF, LOC_RESULT_OFF);
    } else {
        c->ax = xor16(c, c->ax, c->ax);
        frame_store16(m, c, LOC_RESULT_OFF, c->ax);
        frame_store16(m, c, LOC_RESULT_SEG, c->ax);
    }

    c->ax = frame_word(m, c, LOC_RESULT_OFF);
    c->dx = frame_word(m, c, LOC_RESULT_SEG);
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_get_list_node_by_zero_based_index, 0x0000u, ovl_03b0_0000)
