/* OVL_006A_0000: Compute a weight for the far record at BP+6.
 * Accumulate descriptor bytes for tagged entries in the record and selected nodes.
 * Store the tier at record +2C and return 60*tier + 15*(both byte sums added) in AX. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0096, 003E)

enum {
    ARG_RECORD = 6,
    WEIGHT = -2,
    RECORD_MAX = -3, NODE_MAX = -4,
    RECORD_SUM = -5, NODE_SUM = -6,
    NODE_OFF = -0xA, NODE_SEG = -8,
    INDEX = -0xB, LOOKUP = -0xC, TIER = -0xD,

    FIELD_17 = 0x17, /* UNKNOWN: FIELD_17 - start of the record's tagged byte list */
    FIELD_2C = 0x2C, /* UNKNOWN: FIELD_2C - record byte holding the weight tier computed by +0000 */
    RECORD_HEAD_OFF = 0xC8, RECORD_HEAD_SEG = 0xCA,
    NODE_NEXT_OFF = 0x2A, NODE_NEXT_SEG = 0x2C,
    FIELD_3B = 0x3B, /* UNKNOWN: FIELD_3B - base for one-based tagged bytes on a node */
    DS_31FB = 0x31FB, /* UNKNOWN: DS_31FB - descriptor byte used in the maximum and sum */
};

/* AL's low seven bits select a 16-byte descriptor. */
static void load_descriptor_byte(machine *m, cpu *c, uint16_t column)
{
    set_al(c, and8(c, get_al(c), 0x7F));
    clear_ah(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + column)));
}

static uint8_t read_entry(machine *m, cpu *c, int pointer_slot, uint16_t field)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INDEX));
    c->di = les(m, c, c->ss, frame_address(c, pointer_slot));
    c->di = add16(c, c->di, c->ax);
    return rd8(m, c->es, (uint16_t)(c->di + field));
}

static void accumulate_lookup(machine *m, cpu *c, int maximum, int sum)
{
    load_descriptor_byte(m, c, DS_31FB);
    frame_store8(m, c, LOOKUP, get_al(c));

    set_al(c, frame_byte(m, c, LOOKUP));
    uint8_t previous_max = frame_byte(m, c, maximum);
    cmp8(c, get_al(c), previous_max);
    if (get_al(c) > previous_max) {
        set_al(c, frame_byte(m, c, LOOKUP));
        frame_store8(m, c, maximum, get_al(c));
    }

    set_al(c, frame_byte(m, c, LOOKUP));
    frame_store8(m, c, sum, add8(c, frame_byte(m, c, sum), get_al(c)));
}

static void scan_tagged_entries(machine *m, cpu *c, int pointer_slot, uint16_t field,
                                uint8_t first, uint8_t last, int maximum, int sum)
{
    frame_store8(m, c, INDEX, first);
    for (;;) {
        uint8_t entry = read_entry(m, c, pointer_slot, field);
        cmp8(c, entry, 0x7F);
        if (entry > 0x7F) {
            set_al(c, read_entry(m, c, pointer_slot, field));
            accumulate_lookup(m, c, maximum, sum);
        }

        uint8_t index = frame_byte(m, c, INDEX);
        cmp8(c, index, last);
        if (index == last)
            return;
        frame_store8(m, c, INDEX, inc8(c, frame_byte(m, c, INDEX)));
    }
}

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

static bool scan_nodes(machine *m, cpu *c)
{
    follow_link(m, c, ARG_RECORD, RECORD_HEAD_OFF, RECORD_HEAD_SEG);
    while (have_node(m, c)) {
        push_frame_far_pointer(m, c, (uint16_t)NODE_OFF);
        /* UNKNOWN: call_0096_003E - U86:+323D tests the far node pointer's referent;
         * nonzero AL selects this node. The predicate's criterion is undocumented. */
        if (!call_0096_003E(m, c, 0x008F))
            return false;
        if (test_al(m, c) != 0)
            scan_tagged_entries(m, c, NODE_OFF, FIELD_3B, 1, 3, NODE_MAX, NODE_SUM);
        follow_link(m, c, NODE_OFF, NODE_NEXT_OFF, NODE_NEXT_SEG);
    }
    return true;
}

static bool either_above(machine *m, cpu *c, int first, int second, uint8_t limit)
{
    uint8_t value = frame_byte(m, c, first);
    cmp8(c, value, limit);
    if (value > limit)
        return true;
    value = frame_byte(m, c, second);
    cmp8(c, value, limit);
    return value > limit;
}

static void store_tier(machine *m, cpu *c)
{
    frame_store8(m, c, TIER, 0);
    if (either_above(m, c, RECORD_SUM, NODE_SUM, 0))
        frame_store8(m, c, TIER, 4);
    if (either_above(m, c, RECORD_MAX, NODE_MAX, 2))
        frame_store8(m, c, TIER, 6);

    set_al(c, frame_byte(m, c, TIER));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_RECORD), FIELD_2C);
}

static void compute_weight(machine *m, cpu *c)
{
    /* Read the sums and tier after the record write, which may overlap the frame. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, NODE_SUM));
    c->dx = 15;
    mul16(c, c->dx);
    c->bx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, RECORD_SUM));
    c->dx = 15;
    mul16(c, c->dx);
    c->cx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TIER));
    c->dx = 60;
    mul16(c, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->ax = add16(c, c->ax, c->bx);
    frame_store16(m, c, WEIGHT, c->ax);
    c->ax = frame_word(m, c, WEIGHT);
}

static void ovl_006a_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xE);
    frame_store8(m, c, RECORD_MAX, 0);
    frame_store8(m, c, NODE_MAX, 0);
    frame_store8(m, c, RECORD_SUM, 0);
    frame_store8(m, c, NODE_SUM, 0);

    scan_tagged_entries(m, c, ARG_RECORD, FIELD_17, 0, 20, RECORD_MAX, RECORD_SUM);
    if (!scan_nodes(m, c))
        return;

    store_tier(m, c);
    compute_weight(m, c);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_weigh_tagged_record_entries_and_store_tier, 0x0000u, ovl_006a_0000)
