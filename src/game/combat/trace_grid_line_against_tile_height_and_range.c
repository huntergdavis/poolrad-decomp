/* OVL_03C2_0422: check a grid line against tile heights and a range limit.
 * Inputs: start X/Y in the low bytes of word slots; far pointers to destination
 * X/Y bytes, a range word and the map. Replace the range with the step count.
 * AL = 1 on completion; on failure write the current X/Y bytes back and return
 * AL = 0. RETF 20. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(01A0)
DOS16_CALL_NEAR(02CC)

enum {
    MAP_PTR = 6,
    RANGE_AND_COUNT_PTR = 0x0A,
    DEST_Y_PTR = 0x0E,
    DEST_X_PTR = 0x12,
    ORIGIN_Y = 0x16,
    ORIGIN_X = 0x18,

    RESULT = -1,
    GRID_LINE = -0x1B,
    HEIGHT_LINE = -0x35,
    GRID_FINISHED = -0x36,
    HEIGHT_STEP_RESULT = -0x37,
    RANGE_LIMIT = -0x39,

    /* Offsets in both +01A0 line records. Height uses X for distance and Y for height. */
    START_X = 0,       START_Y = 2,
    END_X = 4,         END_Y = 6,
    X_SPAN = 0x0A,     Y_SPAN = 0x0C,
    CURRENT_X = 0x14,  CURRENT_Y = 0x16,
    STEP_COUNT = 0x18,

    MAP_SKIP_HEIGHT_TEST = 6,
    MAP_TILES = 7,
    MAP_WIDTH = 50,
    TILE_ORIGIN_HEIGHT = 0x2745,
    TILE_TEST_HEIGHT = 0x2746
};

static bool initialize_line(machine *m, cpu *c, int record, uint16_t return_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, record));
    return call_near_01A0(m, c, return_ip);
}

static bool step_line(machine *m, cpu *c, int record, uint16_t return_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, record));
    return call_near_02CC(m, c, return_ip);
}

static bool initialize_grid_line(machine *m, cpu *c)
{
    /* All four coordinate bytes become signed words in the record. */
    set_al(c, frame_byte(m, c, ORIGIN_X));
    cbw(c);
    frame_store16(m, c, GRID_LINE + START_X, c->ax);
    set_al(c, frame_byte(m, c, ORIGIN_Y));
    cbw(c);
    frame_store16(m, c, GRID_LINE + START_Y, c->ax);

    dos16_les_di_read_al(m, c, c->ss, frame_address(c, DEST_X_PTR), 0);
    cbw(c);
    frame_store16(m, c, GRID_LINE + END_X, c->ax);
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, DEST_Y_PTR), 0);
    cbw(c);
    frame_store16(m, c, GRID_LINE + END_Y, c->ax);
    return initialize_line(m, c, GRID_LINE, 0x045F);
}

/* AX holds the low word of 50*y and CX holds x. Each tile has four attribute bytes. */
static void load_tile_attribute(machine *m, cpu *c, uint16_t attribute)
{
    c->di = les(m, c, c->ss, frame_address(c, MAP_PTR));
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, c->cx);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, (uint16_t)(c->di + MAP_TILES)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + attribute)));
}

static void load_origin_height(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ORIGIN_X));
    cbw(c);
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, ORIGIN_Y));
    cbw(c);
    c->dx = MAP_WIDTH;
    mul16(c, c->dx);
    load_tile_attribute(m, c, TILE_ORIGIN_HEIGHT);
}

static bool initialize_height_line(machine *m, cpu *c)
{
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, HEIGHT_LINE + START_X, c->ax);
    load_origin_height(m, c);
    frame_store16(m, c, HEIGHT_LINE + START_Y, c->ax);

    /* The distance is the signed maximum of the two grid spans. Reread the winner. */
    c->ax = frame_word(m, c, GRID_LINE + X_SPAN);
    uint16_t y_span = frame_word(m, c, GRID_LINE + Y_SPAN);
    cmp16(c, c->ax, y_span);
    if ((int16_t)c->ax > (int16_t)y_span)
        c->ax = frame_word(m, c, GRID_LINE + X_SPAN);
    else
        c->ax = frame_word(m, c, GRID_LINE + Y_SPAN);
    frame_store16(m, c, HEIGHT_LINE + END_X, c->ax);

    /* The ending height also comes from the origin, not the destination. */
    load_origin_height(m, c);
    frame_store16(m, c, HEIGHT_LINE + END_Y, c->ax);
    return initialize_line(m, c, HEIGHT_LINE, 0x04D9);
}

static bool tile_above_line(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, MAP_PTR));
    uint8_t skip_height = rd8(m, c->es, (uint16_t)(c->di + MAP_SKIP_HEIGHT_TEST));
    cmp8(c, skip_height, 0);
    if (skip_height != 0)
        return false;

    c->cx = frame_word(m, c, GRID_LINE + CURRENT_X);
    c->ax = MAP_WIDTH;
    mul16(c, frame_word(m, c, GRID_LINE + CURRENT_Y));
    load_tile_attribute(m, c, TILE_TEST_HEIGHT);
    uint16_t line_height = frame_word(m, c, HEIGHT_LINE + CURRENT_Y);
    cmp16(c, c->ax, line_height);
    return (int16_t)c->ax > (int16_t)line_height;
}

static bool beyond_range(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, GRID_LINE + STEP_COUNT));
    uint16_t limit = frame_word(m, c, RANGE_LIMIT);
    cmp16(c, c->ax, limit);
    return c->ax > limit;
}

static void write_result(machine *m, cpu *c, bool completed)
{
    /* The outputs may alias later inputs, so read and store X, then Y, then count. */
    if (!completed) {
        set_al(c, frame_byte(m, c, GRID_LINE + CURRENT_X));
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, DEST_X_PTR), 0);
        set_al(c, frame_byte(m, c, GRID_LINE + CURRENT_Y));
        dos16_les_di_write_al(m, c, c->ss, frame_address(c, DEST_Y_PTR), 0);
    }
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, GRID_LINE + STEP_COUNT));
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, RANGE_AND_COUNT_PTR), 0);
    frame_store8(m, c, RESULT, completed);
    set_al(c, frame_byte(m, c, RESULT));
}

static void ovl_03c2_0422(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x3A);

    /* The unsigned step limit is 2*range + 1, wrapped to a word. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, RANGE_AND_COUNT_PTR), 0);
    c->ax = shl16(c, c->ax, 1);
    c->ax = inc16(c, c->ax);
    frame_store16(m, c, RANGE_LIMIT, c->ax);
    if (!initialize_grid_line(m, c) || !initialize_height_line(m, c))
        return;

    frame_store8(m, c, GRID_FINISHED, 0);
    for (;;) {
        if (tile_above_line(m, c) || beyond_range(m, c)) {
            write_result(m, c, false);
            break;
        }

        /* Step height first. Only the grid step's AL controls completion. */
        if (!step_line(m, c, HEIGHT_LINE, 0x0544))
            return;
        frame_store8(m, c, HEIGHT_STEP_RESULT, get_al(c));
        if (!step_line(m, c, GRID_LINE, 0x0550))
            return;

        uint8_t grid_step_result = test_al(m, c);
        set_al(c, 0);
        if (grid_step_result == 0)
            c->ax = inc16(c, c->ax);
        frame_store8(m, c, GRID_FINISHED, get_al(c));
        uint8_t finished = frame_byte(m, c, GRID_FINISHED);
        cmp8(c, finished, 0);
        if (finished != 0) {
            write_result(m, c, true);
            break;
        }
    }
    LEAVE_FRAME(m, c, 0x14);
}

DOS16_HANDLER(pr_trace_grid_line_against_tile_height_and_range, 0x0422u, ovl_03c2_0422)
