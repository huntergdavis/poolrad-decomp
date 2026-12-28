/* OVL_03B0_0711: walk from the far head at BP+8 while non-nil and
 * the signed visit count is below the signed word at BP+C. DX:AX
 * returns the last node with a nonzero +29 byte. If none, retest the
 * head and return it if flagged, otherwise nil. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_6 = 6, /* Not used here; RETF 8 discards this word. */
    ARG_HEAD_PTR = 8,
    ARG_BOUND = 0xC,
    LOC_RESULT_OFF = -4,
    LOC_RESULT_SEG = -2,
    LOC_NODE_OFF = -8,
    LOC_NODE_SEG = -6,
    LOC_CANDIDATE_OFF = -0xC,
    LOC_CANDIDATE_SEG = -0xA,
    LOC_VISITED = -0xE,
    PR_DISPLAY_LIST_HEADING_MARKER = 0x29, /* Resolved: PR_DISPLAY_LIST_HEADING_MARKER - Display-list heading marker used to remember last heading in signed bounded walk. */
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

static bool below_visit_bound(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LOC_VISITED);
    uint16_t bound = frame_word(m, c, ARG_BOUND);
    cmp16(c, c->ax, bound);
    return (int16_t)c->ax < (int16_t)bound;
}

static bool node_is_flagged(machine *m, cpu *c, int pointer_slot)
{
    c->di = les(m, c, c->ss, frame_address(c, pointer_slot));
    uint8_t flag = rd8(m, c->es, (uint16_t)(c->di + PR_DISPLAY_LIST_HEADING_MARKER));
    cmp8(c, flag, 0);
    return flag != 0;
}

static bool use_head_as_fallback(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LOC_CANDIDATE_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, LOC_CANDIDATE_SEG));
    if (c->ax != 0)
        return false;

    /* A nil head still requires a read at 0000:0029. */
    return node_is_flagged(m, c, ARG_HEAD_PTR);
}

static void ovl_03b0_0711(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xE);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, LOC_VISITED, c->ax);
    copy_node_pointer(m, c, ARG_HEAD_PTR, LOC_NODE_OFF);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, LOC_CANDIDATE_OFF, c->ax);
    frame_store16(m, c, LOC_CANDIDATE_SEG, c->ax);

    while (!at_list_end(m, c) && below_visit_bound(m, c)) {
        if (node_is_flagged(m, c, LOC_NODE_OFF))
            copy_node_pointer(m, c, LOC_NODE_OFF, LOC_CANDIDATE_OFF);
        advance_node(m, c);
    }

    int result = use_head_as_fallback(m, c) ? ARG_HEAD_PTR : LOC_CANDIDATE_OFF;
    copy_node_pointer(m, c, result, LOC_RESULT_OFF);
    c->ax = frame_word(m, c, LOC_RESULT_OFF);
    c->dx = frame_word(m, c, LOC_RESULT_SEG);
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_get_last_flagged_list_node_before_bound, 0x0711u, ovl_03b0_0711)
