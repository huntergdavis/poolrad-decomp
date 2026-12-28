/* OVL_03C2_02CC: Advance the line-step record addressed by the far pointer
 * at BP+6 unless the selected axis has reached its stop word. Always store
 * the direction byte at record +19h. AL returns the live move-flag byte
 * after that store, even when the record overlaps the frame. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    RECORD_ARGUMENT = 6,
    MOVED = -1,
    FIRST_STEP = -2,
    SECOND_STEP = -3,
    RECORD_SEGMENT = -5,
    RECORD_OFFSET = -7,

    FIRST_STOP = 4,
    SECOND_STOP = 6,
    STEP_DECISION = 8,
    PR_LINE_X_SPAN = 0xA,   /* Resolved: PR_LINE_X_SPAN - First-axis line span word used for primary-axis choice. */
    PR_LINE_Y_SPAN = 0xC,   /* Resolved: PR_LINE_Y_SPAN - Line record's Y span selected against X span for primary-axis step. */
    BOTH_AXES_ADJUSTMENT = 0xE,
    ONE_AXIS_ADJUSTMENT = 0x10,
    FIRST_DELTA = 0x12,
    SECOND_DELTA = 0x13,
    FIRST_POSITION = 0x14,
    SECOND_POSITION = 0x16,
    PR_LINE_WEIGHTED_STEP_COUNT = 0x18, /* Resolved: PR_LINE_WEIGHTED_STEP_COUNT - Line-record weighted step counter. */
    DIRECTION = 0x19,

    DIRECTION_TABLE = 0x25C0
};

struct step_axis {
    uint16_t position;
    uint16_t stop;
    uint16_t delta;
    int saved_step;
};

static const struct step_axis first_axis = {
    FIRST_POSITION, FIRST_STOP, FIRST_DELTA, FIRST_STEP
};
static const struct step_axis second_axis = {
    SECOND_POSITION, SECOND_STOP, SECOND_DELTA, SECOND_STEP
};

/* A record store can overwrite the saved far pointer. Reload it for each access. */
static uint16_t record_field(machine *m, cpu *c, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, RECORD_OFFSET));
    return (uint16_t)(c->di + field);
}

static void add_ax_to_record(machine *m, cpu *c, uint16_t field)
{
    uint16_t offset = record_field(m, c, field);
    uint16_t previous = rd16(m, c->es, offset);
    wr16(m, c->es, offset, add16(c, previous, c->ax));
}

static void save_step(machine *m, cpu *c, const struct step_axis *axis)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_OFFSET), axis->delta);
    frame_store8(m, c, axis->saved_step, get_al(c));
}

/* The position uses a fresh sign-extended delta, not the saved direction index. */
static void advance_axis(machine *m, cpu *c, const struct step_axis *axis)
{
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_OFFSET), axis->delta);
    cbw(c);
    add_ax_to_record(m, c, axis->position);
}

static void update_step_record(machine *m, cpu *c, uint16_t adjustment, uint8_t increment)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, RECORD_OFFSET), adjustment);
    add_ax_to_record(m, c, STEP_DECISION);
    uint16_t offset = record_field(m, c, PR_LINE_WEIGHTED_STEP_COUNT);
    wr8(m, c->es, offset, add8(c, rd8(m, c->es, offset), increment));
}

static void step_line(machine *m, cpu *c, const struct step_axis *primary,
                      const struct step_axis *secondary)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, RECORD_OFFSET), primary->position);
    uint16_t stop_offset = record_field(m, c, primary->stop);
    uint16_t stop = rd16(m, c->es, stop_offset);
    cmp16(c, c->ax, stop);
    if (c->ax == stop)
        return;

    /* A nonnegative decision steps the other axis before the primary one. */
    save_step(m, c, primary);
    uint16_t decision_offset = record_field(m, c, STEP_DECISION);
    uint16_t decision = rd16(m, c->es, decision_offset);
    cmp16(c, decision, 0);
    if ((int16_t)decision >= 0) {
        save_step(m, c, secondary);
        advance_axis(m, c, secondary);
        update_step_record(m, c, BOTH_AXES_ADJUSTMENT, 3);
    } else {
        update_step_record(m, c, ONE_AXIS_ADJUSTMENT, 2);
    }
    advance_axis(m, c, primary);
    frame_store8(m, c, MOVED, 1);
}

/* Table index = 3 * (second step + 1) + (first step + 1), both bytes signed. */
static void store_direction(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, FIRST_STEP));
    cbw(c);
    c->ax = inc16(c, c->ax);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, SECOND_STEP));
    cbw(c);
    c->ax = inc16(c, c->ax);
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DIRECTION_TABLE)));
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, RECORD_OFFSET), DIRECTION);
}

static void ovl_03c2_02cc(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    frame_store8(m, c, FIRST_STEP, 0);
    frame_store8(m, c, SECOND_STEP, 0);
    frame_store8(m, c, MOVED, 0);
    c->di = les(m, c, c->ss, frame_address(c, RECORD_ARGUMENT));
    frame_store16(m, c, RECORD_OFFSET, c->di);
    frame_store16(m, c, RECORD_SEGMENT, c->es);

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, RECORD_OFFSET), PR_LINE_X_SPAN);
    uint16_t field_c_offset = record_field(m, c, PR_LINE_Y_SPAN);
    uint16_t field_c = rd16(m, c->es, field_c_offset);
    cmp16(c, c->ax, field_c);
    if ((int16_t)c->ax > (int16_t)field_c)
        step_line(m, c, &first_axis, &second_axis);
    else
        step_line(m, c, &second_axis, &first_axis);

    store_direction(m, c);
    set_al(c, frame_byte(m, c, MOVED));
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_advance_line_record_and_store_step_direction, 0x02CCu, ovl_03c2_02cc)
