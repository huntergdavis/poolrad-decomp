/* OVL_009B_0000: Update a far record (BP+6) from its class bytes and DS tables.
 * Start at slot zero and stop when the live slot byte equals seven. Apply
 * +0255, then +0329 only for a positive signed byte at +9C. Results in memory. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:3C7C - byte table at slot * 11 + class */

DOS16_CALL_NEAR(01AF)
DOS16_CALL_NEAR(0255)
DOS16_CALL_NEAR(0329)

enum {
    ARG_RECORD = 6,
    CLASS_SLOT = -1,
    COLUMN = -2,
    CACHED_CLASS = -3,
    SCAN_INDEX = -4,
    ENTRY_SEG = -6,
    ENTRY_OFF = -8,

    PR_CHARACTER_BASE_ATTACK_RATING = 0x2D, /* Resolved: PR_CHARACTER_BASE_ATTACK_RATING - Character base attack rating rebuilt by unsigned class/level table maximum. */
    PR_CHARACTER_KNOWN_SPELL_MARK_BASE = 0x32, /* Resolved: PR_CHARACTER_KNOWN_SPELL_MARK_BASE - Indexed character spell-known mark: C+0x32+i (base displacement only). */
    PR_CHARACTER_MAX_CLASS_LEVEL = 0x73, /* Resolved: PR_CHARACTER_MAX_CLASS_LEVEL - Character running signed maximum of class-level slots, retaining prior seed. */
    PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE = 0x96, /* Resolved: PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE - Indexed character class-level slots, cached for signed and table-driven updates. */
    PR_CHARACTER_LEVEL_DISPLAY_SLOT_6 = 0x9C, /* Resolved: PR_CHARACTER_LEVEL_DISPLAY_SLOT_6 - Character level-display slot 6 tested before U9B indexed refresh. */
    PR_CHARACTER_BASE_HALF_ATTACKS_PER_TURN = 0xA1, /* Resolved: PR_CHARACTER_BASE_HALF_ATTACKS_PER_TURN - Character base half-attacks-per-turn byte set from Fighter level. */
    PR_CHARACTER_SPELL_CAPACITY_BASE = 0xB1, /* Resolved: PR_CHARACTER_SPELL_CAPACITY_BASE - Slot-zero spell-capacity row writes and descriptor-indexed capacity gate. */
    PR_CHARACTER_MAGIC_USER_SPELL_CAPACITY_BASE = 0xB4, /* Resolved: PR_CHARACTER_MAGIC_USER_SPELL_CAPACITY_BASE - Indexed Magic-User spell-capacity row filled from signed level table lookup. */

    PR_CLASS_SLOT_ZERO_CAPACITY_TABLE = 0x40BC, /* Resolved: PR_CLASS_SLOT_ZERO_CAPACITY_TABLE - slot-zero byte table at class * 3 + column */
    DS_41D4 = 0x41D4, /* UNKNOWN: DS_41D4 - slot-five byte table at class * 3 + column */
    PR_SPELL_DESCRIPTOR_TABLE = 0x31FA, /* Resolved: PR_SPELL_DESCRIPTOR_TABLE - scan table with 16-byte stride */
    PR_SPELL_DESCRIPTOR_ROW = 0,     /* Resolved: PR_SPELL_DESCRIPTOR_ROW - Spell descriptor row-selector byte, tested for row zero in the slot-zero mark scan. */
    PR_SPELL_DESCRIPTOR_COLUMN = 1      /* Resolved: PR_SPELL_DESCRIPTOR_COLUMN - Spell descriptor column-selector byte, sign-extended for the row-zero capacity gate. */
};

static void read_slot_table_byte(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CACHED_CLASS));
    cbw(c);
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, CLASS_SLOT));
    cbw(c);
    c->dx = 11;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + PR_CLASS_LEVEL_ATTACK_RATINGS)));
}

static void update_slot_maxima(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CLASS_SLOT));
    cbw(c);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE)));
    frame_store8(m, c, CACHED_CLASS, get_al(c));

    /* The unsigned table comparison and the signed class comparison both reread on a store. */
    read_slot_table_byte(m, c);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t previous = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_BASE_ATTACK_RATING));
    cmp8(c, get_al(c), previous);
    if (get_al(c) > previous) {
        read_slot_table_byte(m, c);
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_BASE_ATTACK_RATING);
    }

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_MAX_CLASS_LEVEL);
    uint8_t class_byte = frame_byte(m, c, CACHED_CLASS);
    cmp8(c, get_al(c), class_byte);
    if ((int8_t)get_al(c) < (int8_t)class_byte) {
        set_al(c, frame_byte(m, c, CACHED_CLASS));
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_RECORD), PR_CHARACTER_MAX_CLASS_LEVEL);
    }
}

/* Both tables use signed class and column bytes; column one follows the given base. */
static void copy_class_columns(machine *m, cpu *c, uint16_t table, uint16_t field)
{
    frame_store8(m, c, COLUMN, 1);
    for (;;) {
        set_al(c, frame_byte(m, c, COLUMN));
        cbw(c);
        c->dx = c->ax;
        set_al(c, frame_byte(m, c, CACHED_CLASS));
        cbw(c);
        c->di = c->ax;
        c->si = c->di;
        c->di = shl16(c, c->di, 1);
        c->di = add16(c, c->di, c->si);
        c->di = add16(c, c->di, c->dx);
        set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + table)));

        set_al(c, frame_byte(m, c, COLUMN));
        cbw(c);
        c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
        c->di = add16(c, c->di, c->ax);
        wr8(m, c->es, (uint16_t)(c->di + field), get_dl(c));

        uint8_t column = frame_byte(m, c, COLUMN);
        cmp8(c, column, 3);
        if (column == 3)
            return;
        frame_store8(m, c, COLUMN, inc8(c, frame_byte(m, c, COLUMN)));
    }
}

static bool scan_entry_matches(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SCAN_INDEX));
    c->di = c->ax;
    set_cl(c, 4);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, PR_SPELL_DESCRIPTOR_TABLE);
    frame_store16(m, c, ENTRY_OFF, c->di);
    frame_store16(m, c, ENTRY_SEG, c->ds);

    c->di = les(m, c, c->ss, frame_address(c, ENTRY_OFF));
    uint8_t first_byte = rd8(m, c->es, (uint16_t)(c->di + PR_SPELL_DESCRIPTOR_ROW));
    cmp8(c, first_byte, 0);
    if (first_byte != 0)
        return false;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ENTRY_OFF), PR_SPELL_DESCRIPTOR_COLUMN);
    cbw(c);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = add16(c, c->di, c->ax);
    uint8_t selected_byte = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_SPELL_CAPACITY_BASE));
    cmp8(c, selected_byte, 0);
    return selected_byte != 0;
}

static void mark_matching_entries(machine *m, cpu *c)
{
    frame_store8(m, c, SCAN_INDEX, 1);
    for (;;) {
        if (scan_entry_matches(m, c)) {
            dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SCAN_INDEX));
            c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
            c->di = add16(c, c->di, c->ax);
            wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_KNOWN_SPELL_MARK_BASE), 1);
        }
        uint8_t index = frame_byte(m, c, SCAN_INDEX);
        cmp8(c, index, 0x38);
        if (index == 0x38)
            return;
        frame_store8(m, c, SCAN_INDEX, inc8(c, frame_byte(m, c, SCAN_INDEX)));
    }
}

static bool update_special_slot(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CLASS_SLOT));
    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2) {
        uint8_t class_byte = frame_byte(m, c, CACHED_CLASS);
        cmp8(c, class_byte, 6);
        c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
        wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_BASE_HALF_ATTACKS_PER_TURN), (int8_t)class_byte > 6 ? 3 : 2);
        return true;
    }

    cmp8(c, get_al(c), 0);
    if (get_al(c) != 0) {
        cmp8(c, get_al(c), 5);
        if (get_al(c) != 5)
            return true;
        uint8_t class_byte = frame_byte(m, c, CACHED_CLASS);
        cmp8(c, class_byte, 1);
        if ((int8_t)class_byte > 1)
            copy_class_columns(m, c, DS_41D4, PR_CHARACTER_MAGIC_USER_SPELL_CAPACITY_BASE);
        return true;
    }

    uint8_t class_byte = frame_byte(m, c, CACHED_CLASS);
    cmp8(c, class_byte, 1);
    if ((int8_t)class_byte <= 1)
        return true;
    copy_class_columns(m, c, PR_CLASS_SLOT_ZERO_CAPACITY_TABLE, PR_CHARACTER_SPELL_CAPACITY_BASE);
    push_frame_far_pointer(m, c, ARG_RECORD);
    /* Resolved: increment_nonzero_record_counters_above_thresholds - takes the far record before the scan; no result tested */
    if (!call_near_01AF(m, c, 0x00EF))
        return false;
    mark_matching_entries(m, c);
    return true;
}

static void ovl_009b_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_BASE_ATTACK_RATING), 0);
    frame_store8(m, c, CLASS_SLOT, 0);
    for (;;) {
        update_slot_maxima(m, c);
        if (!update_special_slot(m, c))
            return;
        uint8_t slot = frame_byte(m, c, CLASS_SLOT);
        cmp8(c, slot, 7);
        if (slot == 7)
            break;
        frame_store8(m, c, CLASS_SLOT, inc8(c, frame_byte(m, c, CLASS_SLOT)));
    }

    /* +0255 lowers the default bytes; +0329 combines the indexed tables. */
    push_frame_far_pointer(m, c, ARG_RECORD);
    if (!call_near_0255(m, c, 0x0194))
        return;
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t gate = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_LEVEL_DISPLAY_SLOT_6));
    cmp8(c, gate, 0);
    if ((int8_t)gate > 0) {
        push_frame_far_pointer(m, c, ARG_RECORD);
        if (!call_near_0329(m, c, 0x01A9))
            return;
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_update_character_fields_from_class_tables, 0x0000u, ovl_009b_0000)
