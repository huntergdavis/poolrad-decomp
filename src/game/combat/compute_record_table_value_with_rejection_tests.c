/* OVL_0031_128D: compute a byte value from two far records P and Q
 * and a 16-byte row selected by P. Return the adjusted value in AL,
 * or zero when any of the final record checks rejects it. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0A3F)

enum {
    PR_ARG_CANDIDATE_ITEM_FAR = 6,       /* Resolved: PR_ARG_CANDIDATE_ITEM_FAR - Far pointer to candidate inventory item on the U31 equipment-selection route. */
    ARG_A = 0xA,     /* UNKNOWN: ARG_A - far pointer Q supplying the link and comparison bytes. */
    RESULT = -1,
    VALUE = -2,
    ROW_COPY = -0x12,
    LOCAL_11 = ROW_COPY + 1,  /* UNKNOWN: LOCAL_11 - byte tested against 1 and added to Q[100h]. */
    LOCAL_D = ROW_COPY + 5,   /* UNKNOWN: LOCAL_D - byte decremented as a word before doubling. */
    LOCAL_9 = ROW_COPY + 9,   /* UNKNOWN: LOCAL_9 - first unsigned factor of the initial product. */
    LOCAL_8 = ROW_COPY + 10,  /* UNKNOWN: LOCAL_8 - second unsigned factor of the initial product. */
    LOCAL_7 = ROW_COPY + 11,  /* UNKNOWN: LOCAL_7 - signed byte doubled if positive. */
    LOCAL_4 = ROW_COPY + 14,  /* UNKNOWN: LOCAL_4 - bit 3 enables the adjustment from row byte 5. */
    PR_RECORD_VALUE_ROW_TABLE = 0x5582,         /* Resolved: PR_RECORD_VALUE_ROW_TABLE - table of 16-byte rows indexed by P[2Eh]. */

    PR_ITEM_TYPE = 0x2E,    /* Resolved: PR_ITEM_TYPE - Item type/table-row index, also tested for 0x55. */
    PR_ITEM_MODIFIER = 0x32,    /* Resolved: PR_ITEM_MODIFIER - Item modifier, added to intermediate value at eight times the reread byte. */
    PR_ITEM_CURSE_MARKER = 0x36,    /* Resolved: PR_ITEM_CURSE_MARKER - Item curse marker tested as final zeroing rejection on the table-derived value. */
    PR_ITEM_EFFECT_BYTE = 0x3D,    /* Resolved: PR_ITEM_EFFECT_BYTE - Item effect byte used in nibble and full-byte score rejection tests. */
    PR_ITEM_READY_EFFECT_SELECTOR = 0x3E,    /* Resolved: PR_ITEM_READY_EFFECT_SELECTOR - Item ready/unready effect selector byte tested for 84h in score rejection. */
    PR_CHARACTER_ALIGNMENT = 0xA0,    /* Resolved: PR_CHARACTER_ALIGNMENT - Character alignment code matched against inventory item's low effect nibble. */
    PR_CHARACTER_HANDS_IN_USE = 0x100,  /* Resolved: PR_CHARACTER_HANDS_IN_USE - Character hands-in-use byte contributing to item-score rejection. */
    PR_CHARACTER_RUNTIME_LINK = 0x108,  /* Resolved: PR_CHARACTER_RUNTIME_LINK - Owning character runtime far pointer used in the item-type-55h branch. */
    PR_SECOND_LINK_OFF = 0xA,      /* Resolved: PR_SECOND_LINK_OFF - Offset word of the second far link, tested before following it. */
    FIELD_76 = 0x76,    /* UNKNOWN: FIELD_76 - signed byte reached through both links. */
};

static bool copy_selected_row(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, PR_ARG_CANDIDATE_ITEM_FAR), PR_ITEM_TYPE);
    clear_ah(c);
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, PR_RECORD_VALUE_ROW_TABLE);
    push_far_pointer(m, c, c->ds, c->di);
    dos16_push_ss_di_offset(m, c, frame_address(c, ROW_COPY));
    push_word_arg(m, c, 16);
    return call_0AF8_0A3F(m, c, 0x12B6);  /* SYSTEM Move */
}

static uint8_t record_byte(machine *m, cpu *c, int argument, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, argument));
    return rd8(m, c->es, (uint16_t)(c->di + field));
}

static void add_term(machine *m, cpu *c)
{
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, VALUE));
    c->ax = add16(c, c->ax, c->dx);
    frame_store8(m, c, VALUE, get_al(c));
}

static void compute_base_value(machine *m, cpu *c)
{
    /* Keep only the low byte of the product and of each later sum. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOCAL_9));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOCAL_8));
    mul16(c, c->dx);
    frame_store8(m, c, VALUE, get_al(c));

    uint8_t p32 = record_byte(m, c, PR_ARG_CANDIDATE_ITEM_FAR, PR_ITEM_MODIFIER);
    cmp8(c, p32, 0);
    if ((int8_t)p32 > 0) {
        dos16_les_di_read_al(m, c, c->ss, frame_address(c, PR_ARG_CANDIDATE_ITEM_FAR), PR_ITEM_MODIFIER);
        cbw(c);
        set_cl(c, 3);
        c->ax = shl16(c, c->ax, get_cl(c));
        add_term(m, c);
    }
    uint8_t row11 = frame_byte(m, c, LOCAL_7);
    cmp8(c, row11, 0);
    if ((int8_t)row11 > 0) {
        set_al(c, frame_byte(m, c, LOCAL_7));
        cbw(c);
        c->ax = shl16(c, c->ax, 1);
        add_term(m, c);
    }
}

static bool replace_with_eight(machine *m, cpu *c)
{
    uint8_t index = record_byte(m, c, PR_ARG_CANDIDATE_ITEM_FAR, PR_ITEM_TYPE);
    cmp8(c, index, 0x55);
    if (index != 0x55)
        return false;

    /* Test both words of the second pointer, then reload the chain. */
    c->di = les(m, c, c->ss, frame_address(c, ARG_A));
    c->di = les(m, c, c->es, (uint16_t)(c->di + PR_CHARACTER_RUNTIME_LINK));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + PR_SECOND_LINK_OFF));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + PR_SECOND_LINK_OFF + 2)));
    if (c->ax == 0)
        return false;

    c->di = les(m, c, c->ss, frame_address(c, ARG_A));
    c->di = les(m, c, c->es, (uint16_t)(c->di + PR_CHARACTER_RUNTIME_LINK));
    c->di = les(m, c, c->es, (uint16_t)(c->di + PR_SECOND_LINK_OFF));
    uint8_t linked_byte = rd8(m, c->es, (uint16_t)(c->di + FIELD_76));
    cmp8(c, linked_byte, 0);
    return (int8_t)linked_byte > 0;
}

static void apply_row_adjustments(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, LOCAL_4));
    set_al(c, and8(c, get_al(c), 8));
    if (test_al(m, c)) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOCAL_D));
        c->ax = dec16(c, c->ax);
        c->ax = shl16(c, c->ax, 1);
        add_term(m, c);
    }

    uint8_t row1 = frame_byte(m, c, LOCAL_11);
    cmp8(c, row1, 1);
    if (row1 <= 1) {
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, VALUE));
        c->ax = add16(c, c->ax, 3);
        frame_store8(m, c, VALUE, get_al(c));
    }
}

static bool nibble_mismatch(machine *m, cpu *c)
{
    uint8_t p3e = record_byte(m, c, PR_ARG_CANDIDATE_ITEM_FAR, PR_ITEM_READY_EFFECT_SELECTOR);
    cmp8(c, p3e, 0x84);
    if (p3e != 0x84)
        return false;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, PR_ARG_CANDIDATE_ITEM_FAR), PR_ITEM_EFFECT_BYTE);
    set_al(c, and8(c, get_al(c), 0xF));
    uint8_t qa0 = record_byte(m, c, ARG_A, PR_CHARACTER_ALIGNMENT);
    cmp8(c, get_al(c), qa0);
    return get_al(c) != qa0;
}

static void apply_rejections(machine *m, cpu *c)
{
    /* Each test still runs after a zero store: P and Q can alias the frame. */
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_A), PR_CHARACTER_HANDS_IN_USE);
    clear_ah(c);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LOCAL_11));
    c->ax = add16(c, c->ax, c->dx);
    cmp16(c, c->ax, 3);
    if ((int16_t)c->ax > 3)
        frame_store8(m, c, VALUE, 0);
    if (nibble_mismatch(m, c))
        frame_store8(m, c, VALUE, 0);

    uint8_t p3d = record_byte(m, c, PR_ARG_CANDIDATE_ITEM_FAR, PR_ITEM_EFFECT_BYTE);
    cmp8(c, p3d, 0x53);
    if (p3d == 0x53)
        frame_store8(m, c, VALUE, 0);
    uint8_t p36 = record_byte(m, c, PR_ARG_CANDIDATE_ITEM_FAR, PR_ITEM_CURSE_MARKER);
    cmp8(c, p36, 0);
    if (p36 != 0)
        frame_store8(m, c, VALUE, 0);
}

static void ovl_0031_128d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x12);
    if (!copy_selected_row(m, c))
        return;
    compute_base_value(m, c);
    if (replace_with_eight(m, c))
        frame_store8(m, c, VALUE, 8);
    apply_row_adjustments(m, c);
    apply_rejections(m, c);
    set_al(c, frame_byte(m, c, VALUE));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 8);
}

DOS16_HANDLER(pr_compute_record_table_value_with_rejection_tests, 0x128Du, ovl_0031_128d)
