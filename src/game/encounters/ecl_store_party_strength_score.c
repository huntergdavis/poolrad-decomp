/* OVL_001C_12C6: ECL PARTY STRENGTH. One script destination, no stack arguments.
 * Follow the party list to a nil link. Add the low byte of each member's
 * unsigned weighted sum divided by 10 to a wrapping byte total, then store
 * the zero-extended total at the address packed from operand 1. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(002B, 002A)
DOS16_CALL_FAR(002B, 004D)
DOS16_CALL_FAR(002B, 0052)

enum {
    INPUT_11B = -1,
    INPUT_110 = -2,
    INPUT_9B = -3,
    INPUT_96 = -4,
    INPUT_111 = -5,
    STRENGTH_TOTAL = -6,
    DESTINATION = -8,
    MEMBER_SEG = -0xA,
    MEMBER_OFF = -0xC,
    /* Resolved: PR_CHARACTER_CLERIC_LEVEL - Party character slot-zero (cleric) level as unsigned term in ECL score. */
    PR_CHARACTER_CLERIC_LEVEL = 0x96,
    /* Resolved: PR_CHARACTER_MAGIC_USER_LEVEL - Character's Magic-User level byte weighted eightfold in ECL 1Dh party aggregate. */
    PR_CHARACTER_MAGIC_USER_LEVEL = 0x9B,
    NEXT_MEMBER_OFF = 0x104,
    NEXT_MEMBER_SEG = 0x106,
    /* Resolved: PR_CHARACTER_ATTACK_RATING - Adjusted attack-rating byte used as a thresholded PARTYSTRENGTH input. */
    PR_CHARACTER_ATTACK_RATING = 0x110,
    /* Resolved: PR_CHARACTER_ARMOR_RATING - Adjusted armor-rating byte used as thresholded PARTY STRENGTH input. */
    PR_CHARACTER_ARMOR_RATING = 0x111,
    /* Resolved: PR_CHARACTER_CURRENT_HP - Live character current-HP byte as unscaled first input to PARTYSTRENGTH. */
    PR_CHARACTER_CURRENT_HP = 0x11B,
    PARTY_HEAD_OFF = 0x5D96,
    PARTY_HEAD_SEG = 0x5D98,
    SLOT_1_LOW = 0x7046,
    SLOT_1_HIGH = 0x7086
};

static bool load_ecl_operands(machine *m, cpu *c, uint8_t count, uint16_t return_ip)
{
    push_byte_arg(m, c, count);
    return call_002B_002A(m, c, return_ip);
}

/* U25:06AF assembles AX. Push the high byte before reading the low byte. */
static bool pack_ecl_word(machine *m, cpu *c, uint16_t high_offset,
                          uint16_t low_offset, uint16_t return_ip)
{
    push_byte_arg(m, c, rd8(m, c->ds, high_offset));
    push_byte_arg(m, c, rd8(m, c->ds, low_offset));
    return call_002B_004D(m, c, return_ip);
}

static bool store_ecl_byte_as_word(machine *m, cpu *c, int address_slot,
                                   int byte_slot, uint16_t return_ip)
{
    push_frame_word(m, c, (uint16_t)address_slot);
    push_zero_extended_byte(m, c, frame_byte(m, c, byte_slot));
    return call_002B_0052(m, c, return_ip);
}

static void start_party_walk(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFF);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);
}

static bool have_party_member(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, MEMBER_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEG));
    return c->ax != 0;
}

static void advance_party_member(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFF),
                            NEXT_MEMBER_OFF, NEXT_MEMBER_SEG);
    frame_store16(m, c, MEMBER_OFF, c->ax);
    frame_store16(m, c, MEMBER_SEG, c->dx);
}

static void read_strength_input(machine *m, cpu *c, uint16_t field, int slot)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER_OFF), field);
    frame_store8(m, c, slot, get_al(c));
}

static void keep_excess(machine *m, cpu *c, int slot, uint8_t threshold)
{
    uint8_t value = frame_byte(m, c, slot);
    cmp8(c, value, threshold);
    if (value <= threshold) {
        frame_store8(m, c, slot, 0);
        return;
    }

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, slot));
    c->ax = sub16(c, c->ax, threshold);
    frame_store8(m, c, slot, get_al(c));
}

static void load_five_times_byte(machine *m, cpu *c, int slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, slot));
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
}

static void add_member_strength(machine *m, cpu *c)
{
    /* Each byte load uses a fresh copy of the far pointer from the frame. */
    read_strength_input(m, c, PR_CHARACTER_CURRENT_HP, INPUT_11B);
    read_strength_input(m, c, PR_CHARACTER_ARMOR_RATING, INPUT_111);
    read_strength_input(m, c, PR_CHARACTER_ATTACK_RATING, INPUT_110);
    read_strength_input(m, c, PR_CHARACTER_MAGIC_USER_LEVEL, INPUT_9B);
    read_strength_input(m, c, PR_CHARACTER_CLERIC_LEVEL, INPUT_96);
    keep_excess(m, c, INPUT_111, 60);
    keep_excess(m, c, INPUT_110, 39);

    /* BX = 8 * [9B], CX and DX = 5 times the two excesses. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INPUT_9B));
    set_cl(c, 3);
    c->ax = shl16(c, c->ax, get_cl(c));
    c->bx = c->ax;
    load_five_times_byte(m, c, INPUT_110);
    c->cx = c->ax;
    load_five_times_byte(m, c, INPUT_111);
    c->dx = c->ax;

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INPUT_11B));
    c->ax = add16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    c->ax = add16(c, c->ax, c->bx);
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INPUT_96));
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->dx);

    /* The sum is at most 5370, so CWD supplies DX = 0 for unsigned division. */
    cwd(c);
    c->cx = 10;
    div16(c, c->cx);
    frame_store8(m, c, STRENGTH_TOTAL, add8(c, frame_byte(m, c, STRENGTH_TOTAL), get_al(c)));
}

static void ovl_001c_12c6(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);
    if (!load_ecl_operands(m, c, 1, 0x12D4))
        return;
    frame_store8(m, c, STRENGTH_TOTAL, 0);
    start_party_walk(m, c);
    while (have_party_member(m, c)) {
        add_member_strength(m, c);
        advance_party_member(m, c);
    }

    if (!pack_ecl_word(m, c, SLOT_1_HIGH, SLOT_1_LOW, 0x13C2))
        return;
    frame_store16(m, c, DESTINATION, c->ax);
    if (!store_ecl_byte_as_word(m, c, DESTINATION, STRENGTH_TOTAL, 0x13D3))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_ecl_store_party_strength_score, 0x12C6u, ovl_001c_12c6)
