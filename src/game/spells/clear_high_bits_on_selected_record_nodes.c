/* OVL_006A_019C: Walk the list at +C8 of the far record passed at BP+6.
 * On nodes selected by nonzero AL from +323D, clear bit 7 at +3B+index,
 * starting at 1 and stopping when the live index equals 3.
 * The walk ends at a null link. No separate return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0096, 003E)

enum {
    ARG_RECORD = 6,
    INDEX = -1,
    NODE_OFF = -5, NODE_SEG = -3,
    RECORD_HEAD_OFF = 0xC8, RECORD_HEAD_SEG = 0xCA,
    NODE_NEXT_OFF = 0x2A, NODE_NEXT_SEG = 0x2C,
    FIELD_3B = 0x3B, /* UNKNOWN: FIELD_3B - base for one-based tagged bytes on a node */
};

static void follow_link(machine *m, cpu *c, int source, uint16_t off, uint16_t seg)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, source), off, seg);
    frame_store16(m, c, NODE_OFF, c->ax);
    frame_store16(m, c, NODE_SEG, c->dx);
}

static bool have_node(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, NODE_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, NODE_SEG));
    return c->ax != 0;
}

static uint16_t node_entry_offset(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INDEX));
    c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + FIELD_3B);
}

static void clear_node_tags(machine *m, cpu *c)
{
    frame_store8(m, c, INDEX, 1);
    for (;;) {
        uint16_t offset = node_entry_offset(m, c);
        set_al(c, rd8(m, c->es, offset));
        set_al(c, and8(c, get_al(c), 0x7F));

        /* Keep the masked byte in DL while reloading the index through AL. */
        set_dl(c, get_al(c));
        offset = node_entry_offset(m, c);
        wr8(m, c->es, offset, get_dl(c));

        uint8_t index = frame_byte(m, c, INDEX);
        cmp8(c, index, 3);
        if (index == 3)
            return;
        frame_store8(m, c, INDEX, inc8(c, frame_byte(m, c, INDEX)));
    }
}

static void ovl_006a_019c(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    follow_link(m, c, ARG_RECORD, RECORD_HEAD_OFF, RECORD_HEAD_SEG);
    while (have_node(m, c)) {
        push_frame_far_pointer(m, c, (uint16_t)NODE_OFF);
        /* UNKNOWN: call_0096_003E - U86:+323D tests the far node pointer's referent;
         * nonzero AL selects this node. The predicate's criterion is undocumented. */
        if (!call_0096_003E(m, c, 0x01C8))
            return;
        if (test_al(m, c) != 0)
            clear_node_tags(m, c);
        follow_link(m, c, NODE_OFF, NODE_NEXT_OFF, NODE_NEXT_SEG);
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_clear_high_bits_on_selected_record_nodes, 0x019Cu, ovl_006a_019c)
