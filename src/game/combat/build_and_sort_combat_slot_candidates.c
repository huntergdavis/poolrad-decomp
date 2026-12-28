/* OVL_03C2_0909: Build and sort candidates passing the direction and line checks.
 * Inputs: far map pointer, origin shape and direction mode bytes, radius word,
 * and origin Y and X bytes (byte arguments occupy words). RETF drops 14 bytes.
 * Output: DS:671A count and three-byte records from DS:671B containing the
 * source index, low byte of the best distance, and direction. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 0025)
DOS16_CALL_NEAR(057B)
DOS16_CALL_NEAR(0422)
DOS16_CALL_NEAR(002E)

enum {
    MAP_POINTER = 6,
    ORIGIN_SHAPE = 0xA,
    DIRECTION_MODE = 0xC,
    RADIUS = 0xE,
    ORIGIN_Y = 0x10,
    ORIGIN_X = 0x12,

    SOURCE_INDEX = -1,
    DIRECTION = -2,
    ORIGIN_POINT = -3,
    SOURCE_POINT = -4,
    BEST_ORIGIN_POINT = -5,
    BEST_SOURCE_POINT = -6,
    LINE_FOUND = -7,
    LINE_X = -8,
    LINE_Y = -9,
    OFFSET_X = -0xA,
    OFFSET_Y = -0xB,
    ORIGIN_XS = -0xF,
    ORIGIN_YS = -0x13,
    SOURCE_XS = -0x17,
    SOURCE_YS = -0x1B,
    LINE_DISTANCE = -0x1D,
    BEST_DISTANCE = -0x1F,
    LAST_SOURCE = -0x20,

    /* UNKNOWN: DS_5F27 - base for one-based four-byte source records; their game identity is not established. */
    DS_5F27 = 0x5F27,
    SOURCE_X = DS_5F27,
    SOURCE_Y = DS_5F27 + 1,
    SOURCE_SHAPE = DS_5F27 + 3,
    SOURCE_COUNT = 0x5F2A,

    /* DS field bases for one-based candidate indices, as in +002E. */
    CANDIDATE_SOURCE = 0x6718,
    CANDIDATE_DISTANCE = 0x6719,
    CANDIDATE_DIRECTION = 0x671A,
    CANDIDATE_COUNT = 0x671A
};

static uint8_t source_byte(machine *m, cpu *c, uint16_t field)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SOURCE_INDEX));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    return rd8(m, c->ds, (uint16_t)(c->di + field));
}

/* Each coordinate access reloads the byte index, even between argument pushes. */
static uint16_t point_address(machine *m, cpu *c, int index_slot, int array)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    c->di = c->ax;
    return frame_address(c, array + c->di);
}

static uint8_t point_byte(machine *m, cpu *c, int index_slot, int array)
{
    uint16_t address = point_address(m, c, index_slot, array);
    return rd8(m, c->ss, address);
}

static bool advance_point(machine *m, cpu *c, int index_slot)
{
    uint8_t point = frame_byte(m, c, index_slot);
    cmp8(c, point, 3);
    if (point == 3)
        return false;

    frame_store8(m, c, index_slot, inc8(c, frame_byte(m, c, index_slot)));
    return true;
}

/* Add two sign-extended bytes as words and store only the low byte. */
static void store_coordinate(machine *m, cpu *c, int index_slot, int array, int offset_slot)
{
    bool is_x = offset_slot == OFFSET_X;
    set_al(c, frame_byte(m, c, offset_slot));
    cbw(c);
    c->dx = c->ax;
    if (index_slot == ORIGIN_POINT)
        set_al(c, frame_byte(m, c, is_x ? ORIGIN_X : ORIGIN_Y));
    else
        set_al(c, source_byte(m, c, is_x ? SOURCE_X : SOURCE_Y));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    set_dl(c, get_al(c));
    uint16_t address = point_address(m, c, index_slot, array);
    wr8(m, c->ss, address, get_dl(c));
}

static bool build_points(machine *m, cpu *c, int index_slot)
{
    bool origin = index_slot == ORIGIN_POINT;
    int xs = origin ? ORIGIN_XS : SOURCE_XS;
    int ys = origin ? ORIGIN_YS : SOURCE_YS;
    frame_store8(m, c, index_slot, 0);
    do {
        /* U3C6 +0000: shape and point number, then two far output addresses. */
        uint8_t shape = origin ? frame_byte(m, c, ORIGIN_SHAPE)
                               : source_byte(m, c, SOURCE_SHAPE);
        push_byte_arg(m, c, shape);
        push_byte_arg(m, c, frame_byte(m, c, index_slot));
        dos16_push_ss_di_offset(m, c, frame_address(c, OFFSET_X));
        dos16_push_ss_di_offset(m, c, frame_address(c, OFFSET_Y));
        if (!call_03E0_0025(m, c, origin ? 0x092F : 0x09DD))
            return false;

        if (test_al(m, c) != 0) {
            store_coordinate(m, c, index_slot, xs, OFFSET_X);
            store_coordinate(m, c, index_slot, ys, OFFSET_Y);
        } else {
            /* Mark only X invalid; leave Y untouched. */
            uint16_t address = point_address(m, c, index_slot, xs);
            wr8(m, c->ss, address, 0xFF);
        }
    } while (advance_point(m, c, index_slot));
    return true;
}

static bool nonnegative_x(machine *m, cpu *c, int index_slot, int xs)
{
    uint8_t x = point_byte(m, c, index_slot, xs);
    cmp8(c, x, 0);
    return (int8_t)x >= 0;
}

static void push_origin_point(machine *m, cpu *c, int index_slot)
{
    push_byte_arg(m, c, point_byte(m, c, index_slot, ORIGIN_XS));
    push_byte_arg(m, c, point_byte(m, c, index_slot, ORIGIN_YS));
}

/* +057B takes two X,Y pairs and a direction byte. Its predicate result is AL. */
static bool call_direction_predicate(machine *m, cpu *c, int origin_slot, int source_slot,
                                     int direction_slot, uint16_t return_ip)
{
    push_origin_point(m, c, origin_slot);
    push_byte_arg(m, c, point_byte(m, c, source_slot, SOURCE_XS));
    push_byte_arg(m, c, point_byte(m, c, source_slot, SOURCE_YS));
    push_byte_arg(m, c, frame_byte(m, c, direction_slot));
    return call_near_057B(m, c, return_ip);
}

/* +0422 takes origin coordinates by value, the endpoint and distance by
 * far address, then the map pointer. The caller tests AL on return. */
static bool call_line_check(machine *m, cpu *c)
{
    set_al(c, point_byte(m, c, SOURCE_POINT, SOURCE_XS));
    frame_store8(m, c, LINE_X, get_al(c));
    set_al(c, point_byte(m, c, SOURCE_POINT, SOURCE_YS));
    frame_store8(m, c, LINE_Y, get_al(c));
    c->ax = frame_word(m, c, RADIUS);
    frame_store16(m, c, LINE_DISTANCE, c->ax);

    push_origin_point(m, c, ORIGIN_POINT);
    dos16_push_ss_di_offset(m, c, frame_address(c, LINE_X));
    dos16_push_ss_di_offset(m, c, frame_address(c, LINE_Y));
    dos16_push_ss_di_offset(m, c, frame_address(c, LINE_DISTANCE));
    push_frame_far_pointer(m, c, MAP_POINTER);
    return call_near_0422(m, c, 0x0AF8);
}

/* The caller checks machine status before acting on this comparison. */
static bool keep_previous_pair(machine *m, cpu *c)
{
    if (!call_direction_predicate(m, c, ORIGIN_POINT, SOURCE_POINT, DIRECTION_MODE, 0x0AA5))
        return false;
    if (test_al(m, c) == 0)
        return true;
    if (!call_line_check(m, c))
        return false;
    if (test_al(m, c) == 0)
        return true;

    /* A successful line qualifies the source even without a new minimum. */
    frame_store8(m, c, LINE_FOUND, 1);
    c->ax = frame_word(m, c, LINE_DISTANCE);
    uint16_t best = frame_word(m, c, BEST_DISTANCE);
    cmp16(c, c->ax, best);
    return c->ax >= best;
}

static void save_best_pair(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, LINE_DISTANCE);
    frame_store16(m, c, BEST_DISTANCE, c->ax);
    set_al(c, frame_byte(m, c, ORIGIN_POINT));
    frame_store8(m, c, BEST_ORIGIN_POINT, get_al(c));
    set_al(c, frame_byte(m, c, SOURCE_POINT));
    frame_store8(m, c, BEST_SOURCE_POINT, get_al(c));
}

static bool check_origin_points(machine *m, cpu *c)
{
    frame_store8(m, c, ORIGIN_POINT, 0);
    do {
        if (!nonnegative_x(m, c, ORIGIN_POINT, ORIGIN_XS))
            continue;
        bool keep = keep_previous_pair(m, c);
        if (m->status != PR_DOS16_OK)
            return false;
        if (!keep)
            save_best_pair(m, c);
    } while (advance_point(m, c, ORIGIN_POINT));
    return true;
}

static bool choose_direction(machine *m, cpu *c)
{
    frame_store8(m, c, DIRECTION, 0);
    uint8_t mode = frame_byte(m, c, DIRECTION_MODE);
    cmp8(c, mode, 8);
    if (mode < 8) {
        set_al(c, frame_byte(m, c, DIRECTION_MODE));
        frame_store8(m, c, DIRECTION, get_al(c));
        return true;
    }

    /* No eight-direction limit here: keep incrementing the byte until AL is nonzero. */
    for (;;) {
        if (!call_direction_predicate(m, c, BEST_ORIGIN_POINT, BEST_SOURCE_POINT, DIRECTION, 0x0BA7))
            return false;
        if (test_al(m, c) != 0)
            return true;
        frame_store8(m, c, DIRECTION, inc8(c, frame_byte(m, c, DIRECTION)));
    }
}

/* AX holds a zero-extended index. Leave the three-byte stride product in DI. */
static void candidate_offset(cpu *c)
{
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
}

static void store_candidate_byte(machine *m, cpu *c, int slot, uint16_t field)
{
    set_dl(c, frame_byte(m, c, slot));
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, CANDIDATE_COUNT));
    candidate_offset(c);
    wr8(m, c->ds, (uint16_t)(c->di + field), get_dl(c));
}

static bool append_candidate(machine *m, cpu *c)
{
    wr8(m, c->ds, CANDIDATE_COUNT, inc8(c, rd8(m, c->ds, CANDIDATE_COUNT)));
    store_candidate_byte(m, c, SOURCE_INDEX, CANDIDATE_SOURCE);
    store_candidate_byte(m, c, BEST_DISTANCE, CANDIDATE_DISTANCE);
    if (!choose_direction(m, c))
        return false;
    store_candidate_byte(m, c, DIRECTION, CANDIDATE_DIRECTION);
    return true;
}

static bool check_source(machine *m, cpu *c)
{
    uint8_t shape = source_byte(m, c, SOURCE_SHAPE);
    cmp8(c, shape, 0);
    if (shape == 0)
        return true;

    /* BEST_DISTANCE starts at 255, but calls may change it. Only a distance
     * strictly below the current unsigned word at BP-1Fh replaces the pair. */
    frame_store8(m, c, LINE_FOUND, 0);
    frame_store16(m, c, BEST_DISTANCE, 0xFF);
    if (!build_points(m, c, SOURCE_POINT))
        return false;

    frame_store8(m, c, SOURCE_POINT, 0);
    do {
        if (nonnegative_x(m, c, SOURCE_POINT, SOURCE_XS) && !check_origin_points(m, c))
            return false;
    } while (advance_point(m, c, SOURCE_POINT));

    uint8_t found = frame_byte(m, c, LINE_FOUND);
    cmp8(c, found, 0);
    return found == 0 || append_candidate(m, c);
}

static bool collect_candidates(machine *m, cpu *c)
{
    wr8(m, c->ds, CANDIDATE_COUNT, 0);
    set_al(c, rd8(m, c->ds, SOURCE_COUNT));
    frame_store8(m, c, LAST_SOURCE, get_al(c));
    set_al(c, 1);
    uint8_t last = frame_byte(m, c, LAST_SOURCE);
    cmp8(c, get_al(c), last);
    if (get_al(c) > last)
        return true;

    frame_store8(m, c, SOURCE_INDEX, get_al(c));
    for (;;) {
        if (!check_source(m, c))
            return false;
        set_al(c, frame_byte(m, c, SOURCE_INDEX));
        last = frame_byte(m, c, LAST_SOURCE);
        cmp8(c, get_al(c), last);
        if (get_al(c) == last)
            return true;
        frame_store8(m, c, SOURCE_INDEX, inc8(c, frame_byte(m, c, SOURCE_INDEX)));
    }
}

static void ovl_03c2_0909(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x20);
    if (!build_points(m, c, ORIGIN_POINT))
        return;
    if (!collect_candidates(m, c))
        return;

    /* +002E sorts the DS list in place, even called with a zero count. */
    if (!call_near_002E(m, c, 0x0BD3))
        return;
    LEAVE_FRAME(m, c, 0xE);
}

DOS16_HANDLER(pr_build_and_sort_combat_slot_candidates, 0x0909u, ovl_03c2_0909)
