/* OVL_0025_1951: Push the script PC on a linked list of six-byte nodes.
 * The low byte at BP+6 indexes the low and high byte tables for the new PC.
 * Save the previous PC in the new head and replace DS:49ED with the assembled word. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_NEAR(06AF)

enum {
    TABLE_INDEX = 6,
    SCRIPT_PC = 0x49ED,
    PC_LOW_BYTES = 0x7085,
    PC_HIGH_BYTES = 0x7045,

    HEAD_OFFSET = 0x6F70,
    HEAD_SEGMENT = 0x6F72,
    OLD_HEAD_OFFSET = 0x6F74,
    OLD_HEAD_SEGMENT = 0x6F76,
    NODE_BYTES = 6,
    SAVED_PC = 0,
    LINK_OFFSET = 2,
    LINK_SEGMENT = 4
};

static bool allocate_head(machine *m, cpu *c, uint16_t return_ip)
{
    /* SYSTEM GetMem returns the new node in DX:AX. */
    push_word_arg(m, c, NODE_BYTES);
    if (!call_0AF8_023F(m, c, return_ip))
        return false;
    wr16(m, c->ds, HEAD_OFFSET, c->ax);
    wr16(m, c->ds, HEAD_SEGMENT, c->dx);
    return true;
}

static bool prepend_node(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, HEAD_OFFSET);
    c->ax = or16(c, c->ax, rd16(m, c->ds, HEAD_SEGMENT));
    if (c->ax == 0) {
        if (!allocate_head(m, c, 0x1966))
            return false;
        c->di = les(m, c, c->ds, HEAD_OFFSET);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + LINK_OFFSET), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + LINK_SEGMENT), c->ax);
        return true;
    }

    /* Keep the old link in DS across GetMem and reload it after installing the head. */
    c->ax = rd16(m, c->ds, HEAD_OFFSET);
    c->dx = rd16(m, c->ds, HEAD_SEGMENT);
    wr16(m, c->ds, OLD_HEAD_OFFSET, c->ax);
    wr16(m, c->ds, OLD_HEAD_SEGMENT, c->dx);
    if (!allocate_head(m, c, 0x1994))
        return false;

    c->ax = rd16(m, c->ds, OLD_HEAD_OFFSET);
    c->dx = rd16(m, c->ds, OLD_HEAD_SEGMENT);
    dos16_les_di_write_ax(m, c, c->ds, HEAD_OFFSET, LINK_OFFSET);
    wr16(m, c->es, (uint16_t)(c->di + LINK_SEGMENT), c->dx);
    return true;
}

static void push_indexed_byte(machine *m, cpu *c, uint16_t table)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TABLE_INDEX));
    c->di = c->ax;
    push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + table)));
}

static void ovl_0025_1951(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!prepend_node(m, c))
        return;
    c->ax = rd16(m, c->ds, SCRIPT_PC);
    dos16_les_di_write_ax(m, c, c->ds, HEAD_OFFSET, SAVED_PC);

    /* +06AF returns (high << 8) + low in AX; fetch the index for each push. */
    push_indexed_byte(m, c, PC_LOW_BYTES);
    push_indexed_byte(m, c, PC_HIGH_BYTES);
    if (!call_near_06AF(m, c, 0x19D4))
        return;
    wr16(m, c->ds, SCRIPT_PC, c->ax);

    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_rec_ecl_push_call_frame_dos16, 0x1951u, ovl_0025_1951)
