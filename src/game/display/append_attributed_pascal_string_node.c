/* OVL_006A_0E37: Append a Pascal string node to the parent frame's list.
 * BP+6 is the parent's SS offset, BP+8 the far source string, BP+0C an
 * attribute word. The new tail holds up to 40 characters and the attribute's
 * low byte. No separate return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 023F)

enum {
    ARG_PARENT = 6, ARG_SOURCE = 8, ARG_ATTRIBUTE = 0xC,
    SNAPSHOT = -0x29,
    PARENT_TAIL_OFF = -0xC, PARENT_TAIL_SEG = -0xA,
    STRING_CAPACITY = 40, NODE_SIZE = 46,
    PR_STRING_NODE_HEADING_ATTRIBUTE = 0x29, /* Resolved: PR_STRING_NODE_HEADING_ATTRIBUTE - Pascal-string node heading attribute stored after fixed 41-byte string capacity. */
    NODE_NEXT_OFF = 0x2A, NODE_NEXT_SEG = 0x2C,
};

static void load_tail(machine *m, cpu *c)
{
    c->di = frame_word(m, c, ARG_PARENT);
    c->di = les(m, c, c->ss, (uint16_t)(c->di + PARENT_TAIL_OFF));
}

/* U6A_STRING_NODE_0E37: SYSTEM StrStore takes source and destination
 * far pointers already on the stack, followed by the capacity word. */
static bool store_string(machine *m, cpu *c, uint16_t return_ip)
{
    push_word_arg(m, c, STRING_CAPACITY);
    return call_0AF8_0B25(m, c, return_ip);
}

static void append_allocated_node(machine *m, cpu *c)
{
    /* Link GetMem's DX:AX through the old tail. */
    load_tail(m, c);
    wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_OFF), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_SEG), c->dx);

    /* Reread the link before advancing the parent tail: the stores can alias it. */
    load_tail(m, c);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + NODE_NEXT_OFF));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + NODE_NEXT_SEG));
    c->di = frame_word(m, c, ARG_PARENT);
    wr16(m, c->ss, (uint16_t)(c->di + PARENT_TAIL_OFF), c->ax);
    wr16(m, c->ss, (uint16_t)(c->di + PARENT_TAIL_SEG), c->dx);

    load_tail(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_OFF), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NODE_NEXT_SEG), c->ax);
}

static void ovl_006a_0e37(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x2A);

    /* Snapshot the source before allocation or list updates can change it. */
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_SOURCE));
    dos16_push_ss_di_offset(m, c, frame_address(c, SNAPSHOT));
    if (!store_string(m, c, 0x0E50))
        return;

    /* SYSTEM GetMem takes the node size in bytes and returns DX:AX. */
    push_word_arg(m, c, NODE_SIZE);
    if (!call_0AF8_023F(m, c, 0x0E59))
        return;
    append_allocated_node(m, c);

    dos16_push_ss_di_offset(m, c, frame_address(c, SNAPSHOT));
    load_tail(m, c);
    push_far_pointer(m, c, c->es, c->di);
    if (!store_string(m, c, 0x0EAA))
        return;

    set_al(c, frame_byte(m, c, ARG_ATTRIBUTE));
    load_tail(m, c);
    wr8(m, c->es, (uint16_t)(c->di + PR_STRING_NODE_HEADING_ATTRIBUTE), get_al(c));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_append_attributed_pascal_string_node, 0x0E37u, ovl_006a_0e37)
