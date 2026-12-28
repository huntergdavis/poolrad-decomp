/* OVL_009B_0255: Set indexed bytes in the far record at BP+6 to 20, then
 * lower them by unsigned table comparisons for positive signed classes.
 * Both indices start at zero; the live class slot ends at seven and the
 * output index at four. The result is stored relative to record +6D. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_RECORD = 6,
    OUTPUT_INDEX = -1,
    CLASS_SLOT = -2,

    PR_CHARACTER_SAVING_THROW_THRESHOLDS_BASE = 0x6D, /* Resolved: PR_CHARACTER_SAVING_THROW_THRESHOLDS_BASE - Indexed character saving-throw threshold bytes for five categories. */
    PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE = 0x96, /* Resolved: PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE - Indexed character class-level slots selecting saving-throw target candidates. */
    DS_426E = 0x426E /* UNKNOWN: DS_426E - byte table at slot * 45 + class * 5 + output index */
};

static void locate_record_index(machine *m, cpu *c, int index_slot)
{
    set_al(c, frame_byte(m, c, index_slot));
    cbw(c);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    c->di = add16(c, c->di, c->ax);
}

/* Fetch the candidate into DL and address the corresponding output at ES:DI +6D. */
static void lookup_candidate(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, OUTPUT_INDEX));
    cbw(c);
    c->bx = c->ax;

    locate_record_index(m, c, CLASS_SLOT);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE)));
    cbw(c);
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->cx = c->ax;

    set_al(c, frame_byte(m, c, CLASS_SLOT));
    cbw(c);
    c->dx = 45;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    c->di = add16(c, c->di, c->bx);
    set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + DS_426E)));
    locate_record_index(m, c, OUTPUT_INDEX);
}

static void lower_for_positive_class(machine *m, cpu *c)
{
    locate_record_index(m, c, CLASS_SLOT);
    uint8_t class_byte = rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE));
    cmp8(c, class_byte, 0);
    if ((int8_t)class_byte <= 0)
        return;

    lookup_candidate(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_SAVING_THROW_THRESHOLDS_BASE)));
    cmp8(c, get_al(c), get_dl(c));
    if (get_al(c) <= get_dl(c))
        return;

    /* The store repeats the table and record reads rather than reusing either value. */
    lookup_candidate(m, c);
    wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_SAVING_THROW_THRESHOLDS_BASE), get_dl(c));
}

static void set_output_minimum(machine *m, cpu *c)
{
    locate_record_index(m, c, OUTPUT_INDEX);
    wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_SAVING_THROW_THRESHOLDS_BASE), 20);

    frame_store8(m, c, CLASS_SLOT, 0);
    for (;;) {
        lower_for_positive_class(m, c);
        uint8_t slot = frame_byte(m, c, CLASS_SLOT);
        cmp8(c, slot, 7);
        if (slot == 7)
            return;
        frame_store8(m, c, CLASS_SLOT, inc8(c, frame_byte(m, c, CLASS_SLOT)));
    }
}

static void ovl_009b_0255(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    frame_store8(m, c, OUTPUT_INDEX, 0);
    for (;;) {
        set_output_minimum(m, c);
        uint8_t index = frame_byte(m, c, OUTPUT_INDEX);
        cmp8(c, index, 4);
        if (index == 4)
            break;
        frame_store8(m, c, OUTPUT_INDEX, inc8(c, frame_byte(m, c, OUTPUT_INDEX)));
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_seed_and_lower_five_record_bytes_from_class_tables, 0x0255u, ovl_009b_0255)
