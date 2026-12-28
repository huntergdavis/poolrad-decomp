/* OVL_007F_1010: initialize a 63-byte item record at the output far pointer.
 * The low byte of the item-type argument selects defaults, rolls and table
 * entries. Some types replace selected fields from the live DS:0970 table.
 * The result is written to the record; no separate return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_NEAR(0FD2)
DOS16_CALL_FAR(00B0, 0048)

enum {
    ARG_OUTPUT = 6,
    ARG_ITEM_TYPE = 0xA,
    ROLL = -1,
    ROLLED_COUNT = -2,
    INDEX = -3,
    TABLE_INDEX = -4,
    ROLLED_TAIL_BYTE = -5,
    ITEM_SEGMENT = -7,
    ITEM_OFFSET = -9,
    LOOP_LIMIT = -0xA,

    ITEM_TABLE = 0x0970,
    ITEM_SIZE = 0x3F,
    FIELD_2A = 0x2A, /* UNKNOWN: FIELD_2A - word cleared with the word at +2C. */
    FIELD_2C = 0x2C, /* UNKNOWN: FIELD_2C - second word cleared using the same ES:DI. */
    ITEM_TYPE = 0x2E,
    FIELD_2F = 0x2F, /* UNKNOWN: FIELD_2F - first of three bytes filled by type or from the table. */
    FIELD_30 = 0x30, /* UNKNOWN: FIELD_30 - middle byte, often derived from +32. */
    FIELD_31 = 0x31, /* UNKNOWN: FIELD_31 - last byte, often a copy of the type. */
    FIELD_32 = 0x32, /* UNKNOWN: FIELD_32 - byte used to scale the word at +3A.
                      * GUESS: item class; because +0FD2 supplies it and its evidence filename says ROLL_CLASS. */
    FIELD_33 = 0x33, /* UNKNOWN: FIELD_33 - byte set to match +32 on the table path. */
    FIELD_34 = 0x34, /* UNKNOWN: FIELD_34 - byte cleared at initialization. */
    FIELD_35 = 0x35, /* UNKNOWN: FIELD_35 - byte initially 6, set to 4 for types 32h..3Ah. */
    FIELD_36 = 0x36, /* UNKNOWN: FIELD_36 - byte cleared after setting +35. */
    FIELD_37 = 0x37, /* UNKNOWN: FIELD_37 - word selected by type or read from the table.
                      * GUESS: weight; because the documented weight could be the word\n                      * chosen by type rather than scaled by the roll. */
    FIELD_39 = 0x39, /* UNKNOWN: FIELD_39 - byte set to 0, 5 or 10 alongside +37. */
    FIELD_3A = 0x3A, /* UNKNOWN: FIELD_3A - word scaled, accumulated or copied from the table.
                      * GUESS: value; because the documented value could be the word\n                      * computed from roll multiples. */
    FIELD_3C = 0x3C, /* UNKNOWN: FIELD_3C - three trailing bytes filled from rolls or table bytes. */
};

/* Short-circuit tests keep each comparison in the original order. */
static bool al_equals(cpu *c, uint8_t value)
{
    cmp8(c, get_al(c), value);
    return get_al(c) == value;
}

static bool al_in_range(cpu *c, uint8_t low, uint8_t high)
{
    cmp8(c, get_al(c), low);
    if (get_al(c) < low)
        return false;
    cmp8(c, get_al(c), high);
    return get_al(c) <= high;
}

/* Reload the saved output pointer, not the argument, for each new LES. */
static void load_item(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, ITEM_OFFSET));
}

static void read_item_al(machine *m, cpu *c, uint16_t field)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ITEM_OFFSET), field);
}

static void store_item_al(machine *m, cpu *c, uint16_t field)
{
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, ITEM_OFFSET), field);
}

static void store_item_ax(machine *m, cpu *c, uint16_t field)
{
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, ITEM_OFFSET), field);
}

static void set_item_byte(machine *m, cpu *c, uint16_t field, uint8_t value)
{
    load_item(m, c);
    wr8(m, c->es, (uint16_t)(c->di + field), value);
}

static void set_item_word(machine *m, cpu *c, uint16_t field, uint16_t value)
{
    load_item(m, c);
    wr16(m, c->es, (uint16_t)(c->di + field), value);
}

/* SYSTEM FillChar (U7F_CALLER_1010): destination already pushed, then count and zero. */
static bool fill_with_zero(machine *m, cpu *c, uint16_t count, uint16_t return_ip)
{
    push_word_arg(m, c, count);
    push_byte_arg(m, c, 0);
    return call_0AF8_16A8(m, c, return_ip);
}

static bool clear_three_bytes(machine *m, cpu *c, uint16_t field, uint16_t return_ip)
{
    load_item(m, c);
    c->di = add16(c, c->di, field);
    push_far_pointer(m, c, c->es, c->di);
    return fill_with_zero(m, c, 3, return_ip);
}

static bool initialize_defaults(machine *m, cpu *c)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_OUTPUT));
    if (!fill_with_zero(m, c, ITEM_SIZE, 0x1027))
        return false;

    frame_store8(m, c, TABLE_INDEX, 0);
    c->di = les(m, c, c->ss, frame_address(c, ARG_OUTPUT));
    frame_store16(m, c, ITEM_OFFSET, c->di);
    frame_store16(m, c, ITEM_SEGMENT, c->es);
    if (!clear_three_bytes(m, c, FIELD_3C, 0x1049))
        return false;

    load_item(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + FIELD_2A), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + FIELD_2C), c->ax);
    set_item_byte(m, c, FIELD_34, 0);
    set_item_byte(m, c, FIELD_35, 6);
    set_item_byte(m, c, FIELD_36, 0);
    set_al(c, frame_byte(m, c, ARG_ITEM_TYPE));
    store_item_al(m, c, ITEM_TYPE);
    return clear_three_bytes(m, c, FIELD_2F, 0x108D);
}

/* roll_dice takes count and sides in the low bytes of two words; callers use AL. */
static bool roll_one_die(machine *m, cpu *c, uint8_t sides, uint16_t return_ip)
{
    PUSH_BYTE_ARGS(m, c, 1, sides);
    return call_00B0_0048(m, c, return_ip);
}

static void store_biased_byte(machine *m, cpu *c, uint16_t field)
{
    read_item_al(m, c, FIELD_32);
    cbw(c);
    c->ax = add16(c, c->ax, 0xA1);
    store_item_al(m, c, field);
}

static void set_type_4d_bytes(machine *m, cpu *c)
{
    set_item_byte(m, c, FIELD_31, 0x4F);
    set_item_byte(m, c, FIELD_30, 0xA7);

    /* Use the stored low byte of twice the sign-extended roll plus two. */
    read_item_al(m, c, FIELD_32);
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->ax = inc16(c, c->ax);
    c->ax = inc16(c, c->ax);
    store_item_al(m, c, FIELD_32);
    read_item_al(m, c, FIELD_32);
    if (al_equals(c, 4))
        set_item_byte(m, c, FIELD_2F, 0xDD);
    else if (al_equals(c, 6))
        set_item_byte(m, c, FIELD_2F, 0xDE);
    else if (al_equals(c, 8))
        set_item_byte(m, c, FIELD_2F, 0xDC);
}

static void copy_type_to_31(machine *m, cpu *c)
{
    read_item_al(m, c, ITEM_TYPE);
    store_item_al(m, c, FIELD_31);
}

static void set_types_32_to_3a(machine *m, cpu *c, uint8_t middle_byte)
{
    copy_type_to_31(m, c);
    set_item_byte(m, c, FIELD_30, middle_byte);
    store_biased_byte(m, c, FIELD_2F);
    set_item_byte(m, c, FIELD_35, 4);
}

static bool set_bytes_after_roll(machine *m, cpu *c)
{
    read_item_al(m, c, ITEM_TYPE);
    if (al_equals(c, 0x15)) {
        /* On a five, the table will overwrite selected fields after this path. */
        if (!roll_one_die(m, c, 5, 0x10CC))
            return false;
        frame_store8(m, c, ROLL, get_al(c));
        uint8_t roll = frame_byte(m, c, ROLL);
        cmp8(c, roll, 5);
        if (roll == 5)
            frame_store8(m, c, TABLE_INDEX, 0x90);
        set_item_byte(m, c, FIELD_31, 0x15);
        store_biased_byte(m, c, FIELD_30);
    } else if (al_equals(c, 0x1C)) {
        set_item_byte(m, c, FIELD_31, 0x1C);
        store_biased_byte(m, c, FIELD_30);
    } else if (al_equals(c, 0x32) || al_equals(c, 0x33)) {
        set_types_32_to_3a(m, c, 0x31);
    } else if (al_equals(c, 0x34)) {
        set_types_32_to_3a(m, c, 0x32);
    } else if (al_in_range(c, 0x35, 0x3A)) {
        set_types_32_to_3a(m, c, 0x30);
    } else if (al_equals(c, 0x49)) {
        set_item_byte(m, c, FIELD_31, 0x3D);
        store_biased_byte(m, c, FIELD_30);
    } else if (al_equals(c, 0x4D)) {
        set_type_4d_bytes(m, c);
    } else if (al_equals(c, 0x5D)) {
        set_item_byte(m, c, FIELD_31, 0x42);
        set_item_byte(m, c, FIELD_30, 0xE0);
        store_biased_byte(m, c, FIELD_2F);
    } else {
        copy_type_to_31(m, c);
        store_biased_byte(m, c, FIELD_30);
    }
    return true;
}

static void set_type_word_and_bytes(machine *m, cpu *c)
{
    /* Keep the comparison order, including 2Fh in both the 80 and 1 groups. */
    static const struct {
        uint8_t type;
        uint16_t word;
    } choices[] = {
        {0x01, 75}, {0x0D, 75}, {0x0E, 75}, {0x23, 75},
        {0x02, 50}, {0x14, 50}, {0x1D, 50}, {0x1F, 50}, {0x20, 50}, {0x21, 50},
        {0x27, 50}, {0x2A, 50}, {0x2C, 50}, {0x2E, 50}, {0x3B, 50},
        {0x03, 125}, {0x18, 125}, {0x28, 125},
        {0x04, 100}, {0x0F, 100}, {0x17, 100}, {0x22, 100},
        {0x2B, 100}, {0x2D, 100}, {0x33, 100},
        {0x05, 150}, {0x0C, 150}, {0x11, 150}, {0x13, 150}, {0x32, 150},
        {0x06, 15}, {0x07, 30}, {0x08, 10}, {0x4D, 10}, {0x09, 25},
        {0x0A, 60}, {0x1A, 60}, {0x24, 60},
        {0x0B, 80}, {0x10, 80}, {0x19, 80}, {0x1B, 80}, {0x29, 80}, {0x2F, 80},
        {0x12, 175}, {0x15, 20}, {0x16, 40}, {0x1E, 40}, {0x25, 35},
        {0x26, 250}, {0x35, 250}, {0x34, 200}, {0x36, 400}, {0x38, 400},
        {0x37, 300}, {0x39, 350}, {0x3A, 450}, {0x2F, 1}, {0x5D, 1}
    };

    set_item_byte(m, c, FIELD_33, 0);
    set_item_byte(m, c, FIELD_39, 0);
    read_item_al(m, c, ITEM_TYPE);
    for (unsigned i = 0; i < sizeof choices / sizeof choices[0]; ++i) {
        if (!al_equals(c, choices[i].type))
            continue;
        set_item_word(m, c, FIELD_37, choices[i].word);
        if (choices[i].type == 9)
            set_item_byte(m, c, FIELD_39, 5);
        return;
    }
    set_item_word(m, c, FIELD_37, 40);
    set_item_byte(m, c, FIELD_39, 10);
}

static uint16_t multiplier_for_type(cpu *c)
{
    if (al_equals(c, 0x3B))
        return 2500;
    if (al_equals(c, 0x49) || al_equals(c, 0x1C))
        return 150;
    if (al_equals(c, 0x35) || al_equals(c, 0x36))
        return 3000;
    if (al_equals(c, 0x37) || al_equals(c, 0x38))
        return 3500;
    if (al_equals(c, 0x39))
        return 4000;
    if (al_equals(c, 0x3A))
        return 5000;
    if (al_equals(c, 0x4D))
        return 3000;
    return 2000;
}

static bool initialize_from_roll(machine *m, cpu *c)
{
    /* UNKNOWN: call_near_0FD2 - no stack arguments; AL supplies +32.
     * GUESS: rolls the item class; because U7F_CALLER_1010 documents a dice call
     * within +0FD2 and callees.txt cites U7F_ROLL_CLASS_0FD2_CPU.md. */
    if (!call_near_0FD2(m, c, 0x10AF))
        return false;
    store_item_al(m, c, FIELD_32);
    if (!set_bytes_after_roll(m, c))
        return false;
    set_type_word_and_bytes(m, c);

    /* Sign-extend the +32 byte before unsigned MUL; store only the low word. */
    read_item_al(m, c, ITEM_TYPE);
    uint16_t multiplier = multiplier_for_type(c);
    read_item_al(m, c, FIELD_32);
    cbw(c);
    c->dx = multiplier;
    mul16(c, c->dx);
    store_item_ax(m, c, FIELD_3A);
    return true;
}

static bool item_is_3d(machine *m, cpu *c)
{
    load_item(m, c);
    uint8_t type = rd8(m, c->es, (uint16_t)(c->di + ITEM_TYPE));
    cmp8(c, type, 0x3D);
    return type == 0x3D;
}

static bool roll_tail_byte(machine *m, cpu *c, uint8_t sides, uint16_t addend,
                           uint16_t return_ip)
{
    if (!roll_one_die(m, c, sides, return_ip))
        return false;
    /* The unadjusted d8 result is stored directly, without clearing AH. */
    if (addend != 0) {
        clear_ah(c);
        c->ax = add16(c, c->ax, addend);
    }
    frame_store8(m, c, ROLLED_TAIL_BYTE, get_al(c));
    return true;
}

static bool choose_tail_byte(machine *m, cpu *c)
{
    if (!roll_one_die(m, c, 3, 0x1616))
        return false;
    frame_store8(m, c, ROLL, get_al(c));

    /* Recheck the type after each roll, before reloading the selector. */
    bool type_3d = item_is_3d(m, c);
    set_al(c, frame_byte(m, c, ROLL));
    if (type_3d) {
        if (al_equals(c, 1))
            return roll_tail_byte(m, c, 13, 8, 0x1635);
        if (al_equals(c, 2))
            return roll_tail_byte(m, c, 7, 28, 0x164E);
        if (al_equals(c, 3))
            return roll_tail_byte(m, c, 11, 44, 0x1667);
    } else {
        if (al_equals(c, 1))
            return roll_tail_byte(m, c, 8, 0, 0x1683);
        if (al_equals(c, 2))
            return roll_tail_byte(m, c, 7, 21, 0x1697);
        if (al_equals(c, 3))
            return roll_tail_byte(m, c, 9, 35, 0x16B0);
    }
    return true;
}

/* DL goes into the trailing array at a one-based index. */
static void store_tail_byte(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INDEX));
    load_item(m, c);
    c->di = add16(c, c->di, c->ax);
    wr8(m, c->es, (uint16_t)(c->di + FIELD_3C - 1), get_dl(c));
}

static void add_roll_to_word(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROLL));
    c->dx = 300;
    mul16(c, c->dx);
    load_item(m, c);
    c->ax = add16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + FIELD_3A)));
    store_item_ax(m, c, FIELD_3A);
}

static void advance_index(machine *m, cpu *c)
{
    frame_store8(m, c, INDEX, inc8(c, frame_byte(m, c, INDEX)));
}

static bool fill_rolled_tail(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ROLLED_COUNT));
    frame_store8(m, c, LOOP_LIMIT, get_al(c));
    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, LOOP_LIMIT);
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return true;

    frame_store8(m, c, INDEX, get_al(c));
    for (;;) {
        if (!choose_tail_byte(m, c))
            return false;
        set_dl(c, frame_byte(m, c, ROLLED_TAIL_BYTE));
        store_tail_byte(m, c);
        add_roll_to_word(m, c);

        /* Both counter and limit live in the frame across the dice calls. */
        set_al(c, frame_byte(m, c, INDEX));
        limit = frame_byte(m, c, LOOP_LIMIT);
        cmp8(c, get_al(c), limit);
        if (get_al(c) == limit)
            return true;
        advance_index(m, c);
    }
}

static bool initialize_types_3d_3e(machine *m, cpu *c)
{
    if (!roll_one_die(m, c, 3, 0x159B))
        return false;
    frame_store8(m, c, ROLLED_COUNT, get_al(c));
    bool type_3d = item_is_3d(m, c);
    set_item_byte(m, c, FIELD_31, type_3d ? 0xD1 : 0xD0);
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ROLLED_COUNT));
    c->ax = add16(c, c->ax, 0xD1);
    store_item_al(m, c, FIELD_30);
    set_item_byte(m, c, FIELD_2F, 0);
    set_item_byte(m, c, FIELD_32, 1);
    set_item_word(m, c, FIELD_37, 25);
    set_item_byte(m, c, FIELD_39, 0);
    load_item(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + FIELD_3A), c->ax);
    return fill_rolled_tail(m, c);
}

static void save_and_reload_roll(machine *m, cpu *c)
{
    frame_store8(m, c, ROLL, get_al(c));
    set_al(c, frame_byte(m, c, ROLL));
}

static bool choose_index_for_45(machine *m, cpu *c)
{
    if (!roll_one_die(m, c, 10, 0x1714))
        return false;
    save_and_reload_roll(m, c);
    if (al_equals(c, 1))
        frame_store8(m, c, TABLE_INDEX, 0x29);
    else if (al_in_range(c, 2, 6))
        frame_store8(m, c, TABLE_INDEX, 0x79);
    else if (al_in_range(c, 7, 10))
        frame_store8(m, c, TABLE_INDEX, 0x81);
    return true;
}

static bool choose_index_for_4e(machine *m, cpu *c)
{
    if (!roll_one_die(m, c, 3, 0x1750))
        return false;
    clear_ah(c);
    c->ax = inc16(c, c->ax);
    save_and_reload_roll(m, c);
    if (al_equals(c, 1))
        frame_store8(m, c, TABLE_INDEX, 0x31);
    else if (al_equals(c, 2))
        frame_store8(m, c, TABLE_INDEX, 0x41);
    else if (al_equals(c, 3))
        frame_store8(m, c, TABLE_INDEX, 0x71);
    return true;
}

/* These two sites check machine status separately from the range test. */
static bool roll_outside_first_range(machine *m, cpu *c, uint8_t sides,
                                     uint16_t return_ip, uint8_t high)
{
    if (!roll_one_die(m, c, sides, return_ip))
        return false;
    save_and_reload_roll(m, c);
    return !al_in_range(c, 1, high);
}

static bool choose_index_for_47(machine *m, cpu *c)
{
    bool outside = roll_outside_first_range(m, c, 11, 0x17A6, 5);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!outside)
        frame_store8(m, c, TABLE_INDEX, 0x11);
    else if (al_in_range(c, 6, 8))
        frame_store8(m, c, TABLE_INDEX, 1);
    else if (al_equals(c, 9))
        frame_store8(m, c, TABLE_INDEX, 0x19);
    else if (al_equals(c, 10))
        frame_store8(m, c, TABLE_INDEX, 0x51);
    return true;
}

static bool choose_index_for_46(machine *m, cpu *c)
{
    bool outside = roll_outside_first_range(m, c, 10, 0x17EB, 7);
    if (m->status != PR_DOS16_OK)
        return false;
    if (!outside)
        frame_store8(m, c, TABLE_INDEX, 0x59);
    else if (al_in_range(c, 8, 10))
        frame_store8(m, c, TABLE_INDEX, 0x89);
    return true;
}

static bool choose_table_index(machine *m, cpu *c)
{
    if (al_equals(c, 0x3F))
        frame_store8(m, c, TABLE_INDEX, 0x49);
    else if (al_equals(c, 0x43))
        frame_store8(m, c, TABLE_INDEX, 0x91);
    else if (al_equals(c, 0x45))
        return choose_index_for_45(m, c);
    else if (al_equals(c, 0x4E))
        return choose_index_for_4e(m, c);
    else if (al_equals(c, 0x4F))
        frame_store8(m, c, TABLE_INDEX, 0x39);
    else if (al_equals(c, 0x54))
        frame_store8(m, c, TABLE_INDEX, 9);
    else if (al_equals(c, 0x5C))
        frame_store8(m, c, TABLE_INDEX, 0x61);
    else if (al_equals(c, 0x47))
        return choose_index_for_47(m, c);
    else if (al_equals(c, 0x46))
        return choose_index_for_46(m, c);
    return true;
}

static bool initialize_by_type(machine *m, cpu *c)
{
    read_item_al(m, c, ITEM_TYPE);
    if (al_in_range(c, 1, 0x3B) || al_equals(c, 0x49) ||
        al_equals(c, 0x4D) || al_equals(c, 0x5D))
        return initialize_from_roll(m, c);
    if (al_equals(c, 0x3D) || al_equals(c, 0x3E))
        return initialize_types_3d_3e(m, c);
    return choose_table_index(m, c);
}

/* The table is word-indexed, but the two loops read only each word's low byte. */
static void read_table_byte_into_dl(machine *m, cpu *c, uint16_t bias)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INDEX));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TABLE_INDEX));
    if (bias != 0)
        c->ax = add16(c, c->ax, bias);
    c->ax = add16(c, c->ax, c->dx);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + ITEM_TABLE)));
}

static bool index_equals(machine *m, cpu *c, uint8_t last)
{
    uint8_t index = frame_byte(m, c, INDEX);
    cmp8(c, index, last);
    return index == last;
}

static void copy_leading_bytes(machine *m, cpu *c)
{
    frame_store8(m, c, INDEX, 0);
    for (;;) {
        read_table_byte_into_dl(m, c, 0);
        dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, INDEX));
        c->ax = inc16(c, c->ax);
        load_item(m, c);
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + ITEM_TYPE), get_dl(c));
        if (index_equals(m, c, 2))
            return;
        advance_index(m, c);
    }
}

static void copy_table_word(machine *m, cpu *c, uint16_t bias, uint16_t field)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, TABLE_INDEX));
    c->ax = add16(c, c->ax, bias);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + ITEM_TABLE));
    store_item_ax(m, c, field);
}

static void copy_trailing_bytes(machine *m, cpu *c)
{
    frame_store8(m, c, INDEX, 1);
    for (;;) {
        read_table_byte_into_dl(m, c, 4);
        store_tail_byte(m, c);
        if (index_equals(m, c, 3))
            return;
        advance_index(m, c);
    }
}

static void apply_table_entry(machine *m, cpu *c)
{
    uint8_t table_index = frame_byte(m, c, TABLE_INDEX);
    cmp8(c, table_index, 0);
    if (table_index == 0)
        return;

    copy_leading_bytes(m, c);
    set_item_byte(m, c, FIELD_32, 1);
    set_item_byte(m, c, FIELD_33, 1);
    table_index = frame_byte(m, c, TABLE_INDEX);
    cmp8(c, table_index, 0x61);
    if (table_index == 0x61) {
        set_item_byte(m, c, FIELD_32, 2);
        set_item_byte(m, c, FIELD_33, 2);
    }

    copy_table_word(m, c, 3, FIELD_37);
    set_item_byte(m, c, FIELD_39, 0);
    copy_table_word(m, c, 4, FIELD_3A);
    copy_trailing_bytes(m, c);
}

static void ovl_007f_1010(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    if (!initialize_defaults(m, c) || !initialize_by_type(m, c))
        return;
    apply_table_entry(m, c);
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_initialize_item_record_from_type_roll_and_optional_table, 0x1010u, ovl_007f_1010)
