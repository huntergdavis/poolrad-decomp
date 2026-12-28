/* OVL_0020_0355: Add an adjusted award to each eligible party member.
 * The argument is a signed LongInt (low word at BP+6, high at BP+8).
 * Follow the far links until nil; update the members in place, no scalar result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0A76)

enum {
    BASE_LOW = 6, BASE_HIGH = 8,
    MEMBER_OFFSET = -4, MEMBER_SEGMENT = -2,
    AWARD_LOW = -8, AWARD_HIGH = -6,
    PARTY_HEAD_OFFSET = 0x5D96, PARTY_HEAD_SEGMENT = 0x5D98,
    NEXT_OFFSET = 0x104, NEXT_SEGMENT = 0x106,

    PR_CHARACTER_STRENGTH = 0x10,   /* Resolved: PR_CHARACTER_STRENGTH - Party-member Strength byte for selector-2 award bonus. */
    PR_CHARACTER_INTELLIGENCE = 0x11,   /* Resolved: PR_CHARACTER_INTELLIGENCE - Party character Intelligence byte used in selector-5 award bonus test. */
    PR_CHARACTER_WISDOM = 0x12,   /* Resolved: PR_CHARACTER_WISDOM - Party character Wisdom byte used in selector-zero award bonus test. */
    PR_CHARACTER_DEXTERITY = 0x13,   /* Resolved: PR_CHARACTER_DEXTERITY - Party-member Dexterity byte tested for selector-6 award bonus. */
    PR_CHARACTER_CLASS_CODE = 0x2F,   /* Resolved: PR_CHARACTER_CLASS_CODE - Party character class-selection code choosing the award adjustment. */
    PR_CHARACTER_EXPERIENCE_LOW_WORD = 0xAC,   /* Resolved: PR_CHARACTER_EXPERIENCE_LOW_WORD - Low word of character experience total credited by party award. */
    PR_CHARACTER_CONDITION = 0x10C, /* Resolved: PR_CHARACTER_CONDITION - Character condition byte used in the party award gate. */
    PR_IS_CHARACTER_ACTIVE_IN_COMBAT = 0x10D  /* Resolved: PR_IS_CHARACTER_ACTIVE_IN_COMBAT - Combat-participation flag admits a member to the award gate. */
};

static uint8_t member_byte(machine *m, cpu *c, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFFSET));
    return rd8(m, c->es, (uint16_t)(c->di + field));
}

static bool eligible_for_award(machine *m, cpu *c)
{
    uint8_t value = member_byte(m, c, PR_IS_CHARACTER_ACTIVE_IN_COMBAT);
    cmp8(c, value, 0);
    if (value == 0)
        return false;

    value = member_byte(m, c, PR_CHARACTER_CONDITION);
    cmp8(c, value, 1);
    return value != 1;
}

static void load_base_award(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, BASE_LOW);
    c->dx = frame_word(m, c, BASE_HIGH);
}

static void save_member_award(machine *m, cpu *c)
{
    frame_store16(m, c, AWARD_LOW, c->ax);
    frame_store16(m, c, AWARD_HIGH, c->dx);
}

/* SYSTEM LongInt divide (U20_PARTY_AWARD_0355): DX:AX / BX:CX,
 * signed, with the quotient returned in DX:AX. */
static bool divide_base_award(machine *m, cpu *c, uint16_t divisor, uint16_t return_ip)
{
    load_base_award(m, c);
    c->cx = divisor;
    c->bx = xor16(c, c->bx, c->bx);
    return call_0AF8_0A76(m, c, return_ip);
}

static bool apply_tenth_bonus(machine *m, cpu *c, uint16_t field, uint16_t return_ip)
{
    uint8_t value = member_byte(m, c, field);
    cmp8(c, value, 15);
    if (value <= 15)
        return true;

    if (!divide_base_award(m, c, 10, return_ip))
        return false;
    /* The addition reads the argument again after the divide. */
    c->ax = add16(c, c->ax, frame_word(m, c, BASE_LOW));
    c->dx = adc16(c, c->dx, frame_word(m, c, BASE_HIGH));
    save_member_award(m, c);
    return true;
}

static bool award_code_is(cpu *c, uint8_t code)
{
    cmp8(c, get_al(c), code);
    return get_al(c) == code;
}

static bool receives_half(cpu *c)
{
    if (award_code_is(c, 8))
        return true;
    cmp8(c, get_al(c), 10);
    if ((int8_t)get_al(c) >= 10) {
        cmp8(c, get_al(c), 14);
        if ((int8_t)get_al(c) <= 14)
            return true;
    }
    return award_code_is(c, 16);
}

static bool calculate_member_award(machine *m, cpu *c)
{
    load_base_award(m, c);
    save_member_award(m, c);
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, MEMBER_OFFSET), PR_CHARACTER_CLASS_CODE);

    if (award_code_is(c, 0))
        return apply_tenth_bonus(m, c, PR_CHARACTER_WISDOM, 0x03C0);
    if (award_code_is(c, 2))
        return apply_tenth_bonus(m, c, PR_CHARACTER_STRENGTH, 0x03ED);
    if (award_code_is(c, 5))
        return apply_tenth_bonus(m, c, PR_CHARACTER_INTELLIGENCE, 0x041A);
    if (award_code_is(c, 6))
        return apply_tenth_bonus(m, c, PR_CHARACTER_DEXTERITY, 0x0446);

    if (receives_half(c)) {
        if (!divide_base_award(m, c, 2, 0x0474))
            return false;
    } else if (award_code_is(c, 9) || award_code_is(c, 15)) {
        if (!divide_base_award(m, c, 3, 0x0494))
            return false;
    } else {
        return true;
    }
    save_member_award(m, c);
    return true;
}

static void add_member_award(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, AWARD_LOW);
    c->dx = frame_word(m, c, AWARD_HIGH);
    c->di = les(m, c, c->ss, frame_address(c, MEMBER_OFFSET));
    uint16_t low = (uint16_t)(c->di + PR_CHARACTER_EXPERIENCE_LOW_WORD);
    uint16_t high = (uint16_t)(low + 2);
    wr16(m, c->es, low, add16(c, rd16(m, c->es, low), c->ax));
    wr16(m, c->es, high, adc16(c, rd16(m, c->es, high), c->dx));
}

static void ovl_0020_0355(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    c->ax = rd16(m, c->ds, PARTY_HEAD_OFFSET);
    c->dx = rd16(m, c->ds, PARTY_HEAD_SEGMENT);
    for (;;) {
        frame_store16(m, c, MEMBER_OFFSET, c->ax);
        frame_store16(m, c, MEMBER_SEGMENT, c->dx);
        c->ax = frame_word(m, c, MEMBER_OFFSET);
        c->ax = or16(c, c->ax, frame_word(m, c, MEMBER_SEGMENT));
        if (c->ax == 0)
            break;

        if (eligible_for_award(m, c)) {
            if (!calculate_member_award(m, c))
                return;
            add_member_award(m, c);
        }
        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, MEMBER_OFFSET),
                                NEXT_OFFSET, NEXT_SEGMENT);
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_add_adjusted_award_to_eligible_party_records, 0x0355u, ovl_0020_0355)
