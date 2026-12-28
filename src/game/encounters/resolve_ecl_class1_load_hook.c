/* OVL_0025_07BC: Handle class-1 ECL loads for +0E0C. Given an address word
 * and a far pointer to a found byte, set the byte to 1, clearing it on a miss.
 * AX reads the result word even on a miss, key 10Dh or an unmapped class,
 * where this hook does not assign the result. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0756)

enum {
    ARG_FOUND_PTR = 6,
    ARG_ADDRESS = 0xA,
    RESULT_WORD = -2,
    BYTE_INDEX = -3,

    ADDRESS_BASE = 0x6B00,
    WINDOW_1_PTR = 0x49D6,

    PR_CHARACTER_CONSTITUTION = 0x14,   /* Resolved: PR_CHARACTER_CONSTITUTION - Character Constitution byte returned unsigned by ECL key 18h. */
    MEMBER_CLASS = 0x15,
    PR_CHARACTER_SAVING_THROW_THRESHOLD_INDEX_ONE = 0x6E,   /* Resolved: PR_CHARACTER_SAVING_THROW_THRESHOLD_INDEX_ONE - Active character's category-index-one saving-throw threshold exposed to ECL. */
    PR_CHARACTER_MAX_CLASS_LEVEL = 0x73,   /* Resolved: PR_CHARACTER_MAX_CLASS_LEVEL - Character running maximum class-level byte exposed as signed ECL key A0h. */
    PR_CHARACTER_DERIVED_BYTES_BASE = 0x76,   /* Resolved: PR_CHARACTER_DERIVED_BYTES_BASE - Indexed readback of the character's eight derived bytes at C+77h..7Eh. */
    PR_CHARACTER_NPC_MORALE = 0x84,   /* Resolved: PR_CHARACTER_NPC_MORALE - Packed character NPC-morale byte returned unsigned by ECL key B8h. */
    MONEY_0 = 0x88,
    MONEY_1 = 0x8A,
    MONEY_2 = 0x8C,
    MONEY_3 = 0x8E,
    MONEY_4 = 0x90,
    PR_CHARACTER_ALIGNMENT = 0xA0,   /* Resolved: PR_CHARACTER_ALIGNMENT - Character alignment code sign-extended for rebased ECL key D8h. */
    FIELD_B8 = 0xB8,   /* UNKNOWN: FIELD_B8 - word returned for key F7h */
    FIELD_BA = 0xBA,   /* UNKNOWN: FIELD_BA - byte zero-extended for key F9h */
    PR_IS_CHARACTER_ACTIVE_IN_COMBAT = 0x10D, /* Resolved: PR_IS_CHARACTER_ACTIVE_IN_COMBAT - Combat-participation flag encoded by rebased ECL load key 100h. */
    PR_CHARACTER_COMBAT_SIDE = 0x10E, /* Resolved: PR_CHARACTER_COMBAT_SIDE - Live character combat-side byte in ECL 6C0Ch read encoding. */
    PR_IS_CHARACTER_TURN_AUTOMATIC = 0x10F, /* Resolved: PR_IS_CHARACTER_TURN_AUTOMATIC - Automatic-turn flag read in rebased ECL key 10Ch encoding. */
    PR_CHARACTER_MOVEMENT_RATE = 0x11C, /* Resolved: PR_CHARACTER_MOVEMENT_RATE - Working movement byte returned unsigned by class-1 load-hook key 11Bh. */
    PR_PARTY_SIZE = 0x67C  /* Resolved: PR_PARTY_SIZE - ECL window-1 party-size word read for absolute script address 6E3Eh. */
};

static void set_found(machine *m, cpu *c, uint8_t found)
{
    c->di = les(m, c, c->ss, frame_address(c, ARG_FOUND_PTR));
    wr8(m, c->es, c->di, found);
}

/* Keep the ordered comparisons: a match can leave its flags live at a call or return. */
static bool key_is(cpu *c, uint16_t key)
{
    cmp16(c, c->ax, key);
    return c->ax == key;
}

static bool indexed_byte_key(cpu *c)
{
    cmp16(c, c->ax, 0xA5);
    if (c->ax < 0xA5)
        return false;
    cmp16(c, c->ax, 0xAC);
    return c->ax <= 0xAC;
}

static void load_indexed_byte(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, ARG_ADDRESS);
    c->ax = sub16(c, c->ax, 0xA4);
    frame_store8(m, c, BYTE_INDEX, get_al(c));
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BYTE_INDEX));
    load_live_member(m, c);
    c->di = add16(c, c->di, c->ax);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_DERIVED_BYTES_BASE)));
}

static void load_unsigned_byte(machine *m, cpu *c, uint16_t field)
{
    dos16_les_di_read_al(m, c, c->ds, PR_LIVE_MEMBER_PTR, field);
    clear_ah(c);
}

static void load_signed_byte(machine *m, cpu *c, uint16_t field)
{
    dos16_les_di_read_al(m, c, c->ds, PR_LIVE_MEMBER_PTR, field);
    cbw(c);
}

static void load_member_word(machine *m, cpu *c, uint16_t field)
{
    dos16_les_di_read_ax(m, c, c->ds, PR_LIVE_MEMBER_PTR, field);
}

/* These tests read the record without replacing AL. */
static bool member_byte_is(machine *m, cpu *c, uint16_t field, uint8_t expected)
{
    load_live_member(m, c);
    uint8_t value = rd8(m, c->es, (uint16_t)(c->di + field));
    cmp8(c, value, expected);
    return value == expected;
}

static void store_key_10c(machine *m, cpu *c)
{
    if (member_byte_is(m, c, PR_CHARACTER_COMBAT_SIDE, 0) && !member_byte_is(m, c, PR_IS_CHARACTER_TURN_AUTOMATIC, 0)) {
        frame_store16(m, c, RESULT_WORD, 0x80);
    } else if (member_byte_is(m, c, PR_CHARACTER_COMBAT_SIDE, 1)) {
        frame_store16(m, c, RESULT_WORD, 0x81);
    } else {
        c->ax = xor16(c, c->ax, c->ax);
        frame_store16(m, c, RESULT_WORD, c->ax);
    }
}

static bool class_is(cpu *c, uint8_t value)
{
    cmp8(c, get_al(c), value);
    return get_al(c) == value;
}

static bool class_in_range(cpu *c, uint8_t first, uint8_t last)
{
    cmp8(c, get_al(c), first);
    if (get_al(c) < first)
        return false;
    cmp8(c, get_al(c), last);
    return get_al(c) <= last;
}

static void store_class_value(machine *m, cpu *c)
{
    dos16_les_di_read_al(m, c, c->ds, PR_LIVE_MEMBER_PTR, MEMBER_CLASS);
    uint16_t mapped;
    if (class_is(c, 3)) {
        c->ax = xor16(c, c->ax, c->ax);
        mapped = c->ax;
    } else if (class_is(c, 4))
        mapped = 5;
    else if (class_is(c, 5))
        mapped = 10;
    else if (class_is(c, 6))
        mapped = 15;
    else if (class_is(c, 7))
        mapped = 20;
    else if (class_in_range(c, 8, 12))
        mapped = 25;
    else if (class_is(c, 13))
        mapped = 30;
    else if (class_is(c, 14))
        mapped = 35;
    else if (class_is(c, 15))
        mapped = 40;
    else if (class_is(c, 16))
        mapped = 50;
    else if (class_is(c, 17))
        mapped = 55;
    else if (class_in_range(c, 18, 25))
        mapped = 60;
    else
        return;

    frame_store16(m, c, RESULT_WORD, mapped);
}

static bool store_party_index(machine *m, cpu *c, uint16_t return_ip)
{
    /* U25_SLOT_VALUE_0136 identifies +0756: pass the member pointer, use only AL. */
    push_live_member(m, c);
    if (!call_near_0756(m, c, return_ip))
        return false;
    clear_ah(c);
    frame_store16(m, c, RESULT_WORD, c->ax);
    return true;
}

static bool resolve_load_key(machine *m, cpu *c)
{
    if (key_is(c, 0x18))
        load_unsigned_byte(m, c, PR_CHARACTER_CONSTITUTION);
    else if (key_is(c, 0x9B))
        load_unsigned_byte(m, c, PR_CHARACTER_SAVING_THROW_THRESHOLD_INDEX_ONE);
    else if (key_is(c, 0xA0))
        load_signed_byte(m, c, PR_CHARACTER_MAX_CLASS_LEVEL);
    else if (indexed_byte_key(c))
        load_indexed_byte(m, c);
    else if (key_is(c, 0xB8))
        load_unsigned_byte(m, c, PR_CHARACTER_NPC_MORALE);
    else if (key_is(c, 0xBB))
        load_member_word(m, c, MONEY_0);
    else if (key_is(c, 0xBD))
        load_member_word(m, c, MONEY_1);
    else if (key_is(c, 0xBF))
        load_member_word(m, c, MONEY_2);
    else if (key_is(c, 0xC1))
        load_member_word(m, c, MONEY_3);
    else if (key_is(c, 0xC3))
        load_member_word(m, c, MONEY_4);
    else if (key_is(c, 0xD8))
        load_signed_byte(m, c, PR_CHARACTER_ALIGNMENT);
    else if (key_is(c, 0xF7))
        load_member_word(m, c, FIELD_B8);
    else if (key_is(c, 0xF9))
        load_unsigned_byte(m, c, FIELD_BA);
    else if (key_is(c, 0x100)) {
        bool zero = member_byte_is(m, c, PR_IS_CHARACTER_ACTIVE_IN_COMBAT, 0);
        frame_store16(m, c, RESULT_WORD, zero ? 0x80 : 1);
        return true;
    } else if (key_is(c, 0x10C)) {
        store_key_10c(m, c);
        return true;
    } else if (key_is(c, 0x10D))
        return true;
    else if (key_is(c, 0x11B))
        load_unsigned_byte(m, c, PR_CHARACTER_MOVEMENT_RATE);
    else if (key_is(c, 0x2B1))
        return store_party_index(m, c, 0x0984);
    else if (key_is(c, 0x2B4))
        return store_party_index(m, c, 0x099D);
    else if (key_is(c, 0x2CF)) {
        store_class_value(m, c);
        return true;
    } else if (key_is(c, 0x312))
        dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    else if (key_is(c, 0x33E))
        dos16_les_di_read_ax(m, c, c->ds, WINDOW_1_PTR, PR_PARTY_SIZE);
    else {
        set_found(m, c, 0);
        return true;
    }

    frame_store16(m, c, RESULT_WORD, c->ax);
    return true;
}

static void ovl_0025_07bc(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);

    /* The flag may alias the address. Replace the address with the key in the frame. */
    set_found(m, c, 1);
    c->ax = frame_word(m, c, ARG_ADDRESS);
    c->ax = sub16(c, c->ax, ADDRESS_BASE);
    frame_store16(m, c, ARG_ADDRESS, c->ax);
    c->ax = frame_word(m, c, ARG_ADDRESS);

    if (!resolve_load_key(m, c))
        return;
    c->ax = frame_word(m, c, RESULT_WORD);
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_resolve_ecl_class1_load_hook, 0x07BCu, ovl_0025_07bc)
