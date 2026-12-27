/* OVL_001C_0A9F: ECL RETURN, no arguments. Advance the script PC.
 * If the return stack is nonempty, replace the PC with the saved word,
 * free the six-byte head node and install the saved link as the new head. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0254)

enum {
    SAVED_PC = 0,
    NEXT_NODE_OFF = 2,
    NEXT_NODE_SEG = 4,
    RETURN_NODE_SIZE = 6,
    ECL_PC = 0x49ED,
    RETURN_HEAD_OFF = 0x6F70,
    RETURN_HEAD_SEG = 0x6F72,
    SAVED_LINK_OFF = 0x6F74,
    SAVED_LINK_SEG = 0x6F76
};

static bool free_head_node(machine *m, cpu *c, uint16_t head_offset,
                           uint16_t size, uint16_t return_ip)
{
    push_far_pointer_at(m, c, c->ds, head_offset);
    push_word_arg(m, c, size);
    return call_0AF8_0254(m, c, return_ip);
}

static bool pop_return_address(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, RETURN_HEAD_OFF);
    c->ax = or16(c, c->ax, rd16(m, c->ds, RETURN_HEAD_SEG));
    if (c->ax == 0)
        return true;

    dos16_les_di_read_ax(m, c, c->ds, RETURN_HEAD_OFF, SAVED_PC);
    wr16(m, c->ds, ECL_PC, c->ax);

    /* Reload the head after the PC write, then save the link before FreeMem. */
    dos16_les_di_read_ax_dx(m, c, c->ds, RETURN_HEAD_OFF, NEXT_NODE_OFF, NEXT_NODE_SEG);
    wr16(m, c->ds, SAVED_LINK_OFF, c->ax);
    wr16(m, c->ds, SAVED_LINK_SEG, c->dx);
    if (!free_head_node(m, c, RETURN_HEAD_OFF, RETURN_NODE_SIZE, 0x0ADD))
        return false;

    /* Heap writes can alias the saved link. */
    c->ax = rd16(m, c->ds, SAVED_LINK_OFF);
    c->dx = rd16(m, c->ds, SAVED_LINK_SEG);
    wr16(m, c->ds, RETURN_HEAD_OFF, c->ax);
    wr16(m, c->ds, RETURN_HEAD_SEG, c->dx);
    return true;
}

static void ovl_001c_0a9f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    wr16(m, c->ds, ECL_PC, inc16(c, rd16(m, c->ds, ECL_PC)));
    if (!pop_return_address(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001c_0a9f, 0x0A9Fu, ovl_001c_0a9f)
