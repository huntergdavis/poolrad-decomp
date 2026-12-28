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

    FIELD_2D = 0x2D, /* UNKNOWN: FIELD_2D - byte cleared then raised by unsigned DS_3C7C comparisons */
    FIELD_32 = 0x32, /* UNKNOWN: FIELD_32 - base for bytes set to one by the one-based scan */
    FIELD_73 = 0x73, /* UNKNOWN: FIELD_73 - byte raised when the signed class is greater */
    FIELD_96 = 0x96, /* UNKNOWN: FIELD_96 - signed class bytes indexed by slot */
    FIELD_9C = 0x9C, /* UNKNOWN: FIELD_9C - signed byte gating the +0329 update */
    FIELD_A1 = 0xA1, /* UNKNOWN: FIELD_A1 - byte set to two or three for slot two */
    FIELD_B1 = 0xB1, /* UNKNOWN: FIELD_B1 - base for slot-zero stores and signed scan offsets */
    FIELD_B4 = 0xB4, /* UNKNOWN: FIELD_B4 - base for one-based slot-five stores */

    DS_40BC = 0x40BC, /* UNKNOWN: DS_40BC - slot-zero byte table at class * 3 + column */
    DS_41D4 = 0x41D4, /* UNKNOWN: DS_41D4 - slot-five byte table at class * 3 + column */
    DS_31FA = 0x31FA, /* UNKNOWN: DS_31FA - scan table with 16-byte stride */
    FIELD_0 = 0,     /* UNKNOWN: FIELD_0 - nonzero first byte skips a scan entry */
    FIELD_1 = 1      /* UNKNOWN: FIELD_1 - signed byte selecting a record byte relative to +B1 */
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
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + FIELD_96)));
    frame_store8(m, c, CACHED_CLASS, get_al(c));

    /* The unsigned table comparison and the signed class comparison both reread on a store. */
    read_slot_table_byte(m, c);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    uint8_t previous = rd8(m, c->es, (uint16_t)(c->di + FIELD_2D));
    cmp8(c, get_al(c), previous);
    if (get_al(c) > previous) {
        read_slot_table_byte(m, c);
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_RECORD), FIELD_2D);
    }

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ARG_RECORD), FIELD_73);
    uint8_t class_byte = frame_byte(m, c, CACHED_CLASS);
    cmp8(c, get_al(c), class_byte);
    if ((int8_t)get_al(c) < (int8_t)class_byte) {
        set_al(c, frame_byte(m, c, CACHED_CLASS));
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, ARG_RECORD), FIELD_73);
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
    c->di = add16(c, c->di, DS_31FA);
    frame_store16(m, c, ENTRY_OFF, c->di);
    frame_store16(m, c, ENTRY_SEG, c->ds);

    c->di = les(m, c, c->ss, frame_address(c, ENTRY_OFF));
    uint8_t first_byte = rd8(m, c->es, (uint16_t)(c->di + FIELD_0));
    cmp8(c, first_byte, 0);
    if (first_byte != 0)
        return false;

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, ENTRY_OFF), FIELD_1);
    cbw(c);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = add16(c, c->di, c->ax);
    uint8_t selected_byte = rd8(m, c->es, (uint16_t)(c->di + FIELD_B1));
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
            wr8(m, c->es, (uint16_t)(c->di + FIELD_32), 1);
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
        wr8(m, c->es, (uint16_t)(c->di + FIELD_A1), (int8_t)class_byte > 6 ? 3 : 2);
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
            copy_class_columns(m, c, DS_41D4, FIELD_B4);
        return true;
    }

    uint8_t class_byte = frame_byte(m, c, CACHED_CLASS);
    cmp8(c, class_byte, 1);
    if ((int8_t)class_byte <= 1)
        return true;
    copy_class_columns(m, c, DS_40BC, FIELD_B1);
    push_frame_far_pointer(m, c, ARG_RECORD);
    /* UNKNOWN: call_near_01AF - takes the far record before the scan; no result tested */
    if (!call_near_01AF(m, c, 0x00EF))
        return false;
    mark_matching_entries(m, c);
    return true;
}

static void ovl_009b_0000(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    wr8(m, c->es, (uint16_t)(c->di + FIELD_2D), 0);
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
    uint8_t gate = rd8(m, c->es, (uint16_t)(c->di + FIELD_9C));
    cmp8(c, gate, 0);
    if ((int8_t)gate > 0) {
        push_frame_far_pointer(m, c, ARG_RECORD);
        if (!call_near_0329(m, c, 0x01A9))
            return;
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_update_character_fields_from_class_tables, 0x0000u, ovl_009b_0000)
