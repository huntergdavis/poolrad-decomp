/* OVL_0038_04BA: Decode a source node's +3 byte into record bytes +10h and +16h.
 * BP+8 and BP+Ch hold the source and record far pointers; BP+6 is unused.
 * Do nothing if the unsigned source byte exceeds 127. If another node wins,
 * give it the encoded record pair and put its decoded pair in the record.
 * No separate result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0075)
DOS16_CALL_FAR(00B0, 0070)

enum {
    SOURCE_PTR = 8,
    RECORD_PTR = 0xC,
    PRIMARY = -1,
    SECONDARY = -2,
    SELECTED_PRIMARY = -3,
    SELECTED_SECONDARY = -4,
    NODE_OFF = -8, NODE_SEG = -6,
    SELECTED_OFF = -0xC, SELECTED_SEG = -0xA,

    NODE_KIND = 0,
    ENCODED_PAIR = 3,
    NEXT_OFF = 5, NEXT_SEG = 7,
    RECORD_PRIMARY = 0x10, RECORD_SECONDARY = 0x16,
    HEAD_OFF = 0x7F, HEAD_SEG = 0x81
};

static bool decode_node_pair(machine *m, cpu *c, int pointer_slot, uint16_t return_ip)
{
    push_far_pointer_at_ss(m, c, frame_address(c, pointer_slot));
    dos16_push_ss_di_offset(m, c, frame_address(c, PRIMARY));
    dos16_push_ss_di_offset(m, c, frame_address(c, SECONDARY));
    /* 04BA doc.md (ABI and behavior): 00B0:0075 (U9E +110D) decodes the
     * node's +3 byte into the primary and secondary bytes at the two addresses. */
    return call_00B0_0075(m, c, return_ip);
}

static void write_record_pair(machine *m, cpu *c, int primary_slot, int secondary_slot)
{
    set_al(c, frame_byte(m, c, primary_slot));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, RECORD_PTR), RECORD_PRIMARY);
    set_al(c, frame_byte(m, c, secondary_slot));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, RECORD_PTR), RECORD_SECONDARY);
}

static bool eligible_node(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
    uint8_t kind = rd8(m, c->es, (uint16_t)(c->di + NODE_KIND));
    cmp8(c, kind, 0x0C);
    if (kind != 0x0C) {
        c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
        kind = rd8(m, c->es, (uint16_t)(c->di + NODE_KIND));
        cmp8(c, kind, 0x26);
        if (kind != 0x26)
            return false;
    }

    /* Exclude the exact source pointer, not aliases of its physical address. */
    c->ax = frame_word(m, c, NODE_OFF);
    c->dx = frame_word(m, c, NODE_SEG);
    uint16_t source_seg = frame_word(m, c, SOURCE_PTR + 2);
    cmp16(c, c->dx, source_seg);
    if (c->dx != source_seg)
        return true;
    uint16_t source_off = frame_word(m, c, SOURCE_PTR);
    cmp16(c, c->ax, source_off);
    return c->ax != source_off;
}

static bool keep_selected_pair(machine *m, cpu *c)
{
    if (!decode_node_pair(m, c, NODE_OFF, 0x0557))
        return false;
    set_al(c, frame_byte(m, c, PRIMARY));
    uint8_t selected_primary = frame_byte(m, c, SELECTED_PRIMARY);
    cmp8(c, get_al(c), selected_primary);
    if (get_al(c) > selected_primary)
        return false;

    /* Only the previous primary must be 18; the two primaries need not tie. */
    selected_primary = frame_byte(m, c, SELECTED_PRIMARY);
    cmp8(c, selected_primary, 18);
    if (selected_primary != 18)
        return true;
    set_al(c, frame_byte(m, c, SECONDARY));
    uint8_t selected_secondary = frame_byte(m, c, SELECTED_SECONDARY);
    cmp8(c, get_al(c), selected_secondary);
    return get_al(c) <= selected_secondary;
}

static void select_current_node(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, PRIMARY));
    frame_store8(m, c, SELECTED_PRIMARY, get_al(c));
    set_al(c, frame_byte(m, c, SECONDARY));
    frame_store8(m, c, SELECTED_SECONDARY, get_al(c));
    c->ax = frame_word(m, c, NODE_OFF);
    c->dx = frame_word(m, c, NODE_SEG);
    frame_store16(m, c, SELECTED_OFF, c->ax);
    frame_store16(m, c, SELECTED_SEG, c->dx);
}

static bool choose_replacement(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, SELECTED_OFF, c->ax);
    frame_store16(m, c, SELECTED_SEG, c->ax);
    frame_store8(m, c, SELECTED_PRIMARY, 0);
    frame_store8(m, c, SELECTED_SECONDARY, 0);

    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, RECORD_PTR), HEAD_OFF, HEAD_SEG);
    frame_store16(m, c, NODE_OFF, c->ax);
    frame_store16(m, c, NODE_SEG, c->dx);
    for (;;) {
        c->ax = frame_word(m, c, NODE_OFF);
        c->ax = or16(c, c->ax, frame_word(m, c, NODE_SEG));
        if (c->ax == 0)
            return true;

        if (eligible_node(m, c)) {
            bool keep = keep_selected_pair(m, c);
            if (m->status != PR_DOS16_OK)
                return false;
            if (!keep)
                select_current_node(m, c);
        }

        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, NODE_OFF), NEXT_OFF, NEXT_SEG);
        frame_store16(m, c, NODE_OFF, c->ax);
        frame_store16(m, c, NODE_SEG, c->dx);
    }
}

static bool update_record_pair(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, SOURCE_PTR));
    uint8_t encoded = rd8(m, c->es, (uint16_t)(c->di + ENCODED_PAIR));
    cmp8(c, encoded, 0x7F);
    if (encoded > 0x7F)
        return true;
    if (!decode_node_pair(m, c, SOURCE_PTR, 0x04E2))
        return false;
    write_record_pair(m, c, PRIMARY, SECONDARY);

    if (!choose_replacement(m, c))
        return false;
    c->ax = frame_word(m, c, SELECTED_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, SELECTED_SEG));
    if (c->ax == 0)
        return true;

    /* Read the live record pair before replacing it with the selection. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_PTR), RECORD_PRIMARY);
    push16(m, c, c->ax);
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_PTR), RECORD_SECONDARY);
    push16(m, c, c->ax);
    /* 04BA doc.md (ABI and behavior): 00B0:0070 (U9E +10E4) encodes the
     * record pair from the low bytes of the two AX words, returning a byte in AL. */
    if (!call_00B0_0070(m, c, 0x05B5))
        return false;
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, SELECTED_OFF), ENCODED_PAIR);
    write_record_pair(m, c, SELECTED_PRIMARY, SELECTED_SECONDARY);
    return true;
}

static void ovl_0038_04ba(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);
    if (!update_record_pair(m, c))
        return;
    LEAVE_FRAME(m, c, 0xA);
}

DOS16_HANDLER(pr_decode_and_conditionally_exchange_record_byte_pair, 0x04BAu, ovl_0038_04ba)
