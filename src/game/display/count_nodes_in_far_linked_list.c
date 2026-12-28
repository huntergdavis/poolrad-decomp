/* OVL_03B0_0067: Count nodes from the far head at BP+6 until both
 * pointer words are zero. AX returns the wrapping word count; a nil
 * head gives zero. There is no cycle check. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_HEAD_OFF = 6,
    ARG_HEAD_SEG = 8,
    RESULT_COUNT = -2,
    NODE_SEG = -4,
    NODE_OFF = -6,
    NODE_COUNT = -8,
    NODE_NEXT_OFF = 0x2A,
    NODE_NEXT_SEG = 0x2C
};

static void ovl_03b0_0067(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, NODE_COUNT, c->ax);
    c->ax = frame_word(m, c, ARG_HEAD_OFF);
    c->dx = frame_word(m, c, ARG_HEAD_SEG);
    frame_store16(m, c, NODE_OFF, c->ax);
    frame_store16(m, c, NODE_SEG, c->dx);

    for (;;) {
        c->ax = frame_word(m, c, NODE_OFF);
        c->ax = or16(c, c->ax, frame_word(m, c, NODE_SEG));
        if (c->ax == 0)
            break;

        /* Reload the pointer after counting, then read both link words before advancing. */
        frame_store16(m, c, NODE_COUNT, inc16(c, frame_word(m, c, NODE_COUNT)));
        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, NODE_OFF),
                               NODE_NEXT_OFF, NODE_NEXT_SEG);
        frame_store16(m, c, NODE_OFF, c->ax);
        frame_store16(m, c, NODE_SEG, c->dx);
    }

    c->ax = frame_word(m, c, NODE_COUNT);
    frame_store16(m, c, RESULT_COUNT, c->ax);
    c->ax = frame_word(m, c, RESULT_COUNT);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_count_nodes_in_far_linked_list, 0x0067u, ovl_03b0_0067)
