/* OVL_0025_0136: Resolve an ECL slot using the signed low byte of the index word.
 * AX receives the zero-extended low byte, a loaded word or an assembled word.
 * An unrecognized tag leaves the result slot unwritten; AX still reads it. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0E0C)
DOS16_CALL_NEAR(06AF)

enum {
    ARG_SLOT_INDEX = 6,
    RESULT_WORD = -2,
    LOW_BYTE = -9,
    HIGH_BYTE = -0xA,

    SLOT_TAGS = 0x7005,
    SLOT_HIGH_BYTES = 0x7045,
    SLOT_LOW_BYTES = 0x7085
};

/* Each table lookup sees the index after any preceding writes to the frame. */
static void read_slot_byte(machine *m, cpu *c, uint16_t table)
{
    set_al(c, frame_byte(m, c, ARG_SLOT_INDEX));
    cbw(c);
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(table + c->di)));
}

static bool tag_is(cpu *c, uint8_t tag)
{
    cmp8(c, get_al(c), tag);
    return get_al(c) == tag;
}

static bool load_at_slot_address(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOW_BYTE));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, HIGH_BYTE));
    set_cl(c, 8);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, c->dx);

    /* U25_SLOT_VALUE_0136: +0E0C takes the address word and returns the load in AX. */
    push16(m, c, c->ax);
    return call_near_0E0C(m, c, 0x0191);
}

static bool assemble_slot_word(machine *m, cpu *c)
{
    /* +06AF takes low then high in AL of separate words, preserving AH on both pushes. */
    push_byte_arg(m, c, frame_byte(m, c, LOW_BYTE));
    push_byte_arg(m, c, frame_byte(m, c, HIGH_BYTE));
    return call_near_06AF(m, c, 0x01AA);
}

static void ovl_0025_0136(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    read_slot_byte(m, c, SLOT_LOW_BYTES);
    frame_store8(m, c, LOW_BYTE, get_al(c));
    read_slot_byte(m, c, SLOT_HIGH_BYTES);
    frame_store8(m, c, HIGH_BYTE, get_al(c));
    read_slot_byte(m, c, SLOT_TAGS);

    if (tag_is(c, 0)) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOW_BYTE));
        frame_store16(m, c, RESULT_WORD, c->ax);
    } else if (tag_is(c, 1) || tag_is(c, 3) || tag_is(c, 0x80)) {
        if (!load_at_slot_address(m, c))
            return;
        frame_store16(m, c, RESULT_WORD, c->ax);
    } else if (tag_is(c, 2) || tag_is(c, 0x81)) {
        if (!assemble_slot_word(m, c))
            return;
        frame_store16(m, c, RESULT_WORD, c->ax);
    }

    c->ax = frame_word(m, c, RESULT_WORD);
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_read_tagged_ecl_operand_value, 0x0136u, ovl_0025_0136)
