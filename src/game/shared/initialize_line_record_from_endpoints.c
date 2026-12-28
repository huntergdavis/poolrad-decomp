/* OVL_03C2_01A0: initialize a line for stepping between two word-coordinate pairs.
 * The far record pointer at BP+6 supplies the endpoints. In the same record set
 * the current point, step count, absolute differences, signs and decision terms.
 * No separate result; RETF 4. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)

enum {
    LINE_PTR_ARG = 6,
    LINE_PTR = -4,
    LINE_SEGMENT = -2,

    START_X = 0,       START_Y = 2,
    END_X = 4,         END_Y = 6,
    DECISION = 8,
    X_SPAN = 0x0A,     Y_SPAN = 0x0C,
    DIAGONAL_INCREMENT = 0x0E,
    STRAIGHT_INCREMENT = 0x10,
    X_STEP = 0x12,     Y_STEP = 0x13,
    CURRENT_X = 0x14,  CURRENT_Y = 0x16,
    STEP_COUNT = 0x18  /* +0422 reads this byte at BP-3 in its BP-1B record. */
};

/* A record write can change the saved pointer. Reload it even for adjacent fields. */
static uint16_t line_operand(machine *m, cpu *c, uint16_t field)
{
    c->di = les(m, c, c->ss, frame_address(c, LINE_PTR));
    return rd16(m, c->es, (uint16_t)(c->di + field));
}

static void load_difference(machine *m, cpu *c, uint16_t end, uint16_t start)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, LINE_PTR), end);
    c->ax = sub16(c, c->ax, line_operand(m, c, start));
}

static void store_span(machine *m, cpu *c, uint16_t end, uint16_t start, uint16_t span)
{
    load_difference(m, c, end, start);

    /* Take the absolute value after word wrap; 0x8000 stays 0x8000. */
    cwd(c);
    c->ax = xor16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, c->dx);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, LINE_PTR), span);
}

static bool store_step(machine *m, cpu *c, uint16_t end, uint16_t start,
                       uint16_t step, uint16_t return_ip)
{
    /* +0000 takes the signed difference word and returns its sign in AL. */
    load_difference(m, c, end, start);
    push16(m, c, c->ax);
    if (!call_near_0000(m, c, return_ip))
        return false;
    dos16_les_di_write_al(m, c, c->ss, frame_address(c, LINE_PTR), step);
    return true;
}

static void set_decision_terms(machine *m, cpu *c, uint16_t major, uint16_t minor)
{
    /* Initial decision: 2*minor - major. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, LINE_PTR), minor);
    c->ax = shl16(c, c->ax, 1);
    c->ax = sub16(c, c->ax, line_operand(m, c, major));
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, LINE_PTR), DECISION);

    /* A diagonal step adds 2*(minor - major); a straight step adds 2*minor. */
    load_difference(m, c, minor, major);
    c->ax = shl16(c, c->ax, 1);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, LINE_PTR), DIAGONAL_INCREMENT);
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, LINE_PTR), minor);
    c->ax = shl16(c, c->ax, 1);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, LINE_PTR), STRAIGHT_INCREMENT);
}

static void ovl_03c2_01a0(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    c->di = les(m, c, c->ss, frame_address(c, LINE_PTR_ARG));
    frame_store16(m, c, LINE_PTR, c->di);
    frame_store16(m, c, LINE_SEGMENT, c->es);
    c->di = les(m, c, c->ss, frame_address(c, LINE_PTR));
    wr8(m, c->es, (uint16_t)(c->di + STEP_COUNT), 0);

    store_span(m, c, END_X, START_X, X_SPAN);
    store_span(m, c, END_Y, START_Y, Y_SPAN);
    if (!store_step(m, c, END_X, START_X, X_STEP, 0x01FC))
        return;
    if (!store_step(m, c, END_Y, START_Y, Y_STEP, 0x0216))
        return;

    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, LINE_PTR), START_X);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, LINE_PTR), CURRENT_X);
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, LINE_PTR), START_Y);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, LINE_PTR), CURRENT_Y);

    /* Compare spans as signed words; ties select Y as the major axis. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, LINE_PTR), X_SPAN);
    uint16_t y_span = line_operand(m, c, Y_SPAN);
    cmp16(c, c->ax, y_span);
    if ((int16_t)c->ax > (int16_t)y_span)
        set_decision_terms(m, c, X_SPAN, Y_SPAN);
    else
        set_decision_terms(m, c, Y_SPAN, X_SPAN);
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_initialize_line_record_from_endpoints, 0x01A0u, ovl_03c2_01a0)
