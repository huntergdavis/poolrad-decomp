/* OVL_03C2_002E: Sort the three-byte candidates built by +0909 in place.
 * No stack arguments or scalar result. DS:671A holds the count; records
 * start at DS:671B. Compare unsigned distances, breaking ties by direction
 * only when the smaller direction's remainder modulo two is no greater. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0A3F)

enum {
    LEFT_INDEX = -1,
    RIGHT_INDEX = -2,
    RIGHT_DIRECTION = -3,
    LEFT_DIRECTION = -4,
    SWAP_RECORD = -7,
    LAST_LEFT = -8,
    LAST_RIGHT = -9,

    /* DS field bases for one-based candidate indices. */
    CANDIDATE_SOURCE = 0x6718,
    CANDIDATE_DISTANCE = 0x6719,
    CANDIDATE_DIRECTION = 0x671A,
    CANDIDATE_COUNT = 0x671A
};

/* AX holds a zero-extended index. Leave the three-byte stride product in DI. */
static void candidate_offset(cpu *c)
{
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
}

static void select_candidate(machine *m, cpu *c, int index_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, index_slot));
    candidate_offset(c);
}

static void save_direction(machine *m, cpu *c, int index_slot, int direction_slot)
{
    select_candidate(m, c, index_slot);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + CANDIDATE_DIRECTION)));
    frame_store8(m, c, direction_slot, get_al(c));
}

static void compare_distances(machine *m, cpu *c)
{
    select_candidate(m, c, LEFT_INDEX);
    set_dl(c, rd8(m, c->ds, (uint16_t)(c->di + CANDIDATE_DISTANCE)));
    select_candidate(m, c, RIGHT_INDEX);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + CANDIDATE_DISTANCE)));
    cmp8(c, get_al(c), get_dl(c));
}

/* Signed division of a zero-extended byte by two; keep the remainder in AX. */
static void direction_remainder(machine *m, cpu *c, int direction_slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, direction_slot));
    cwd(c);
    c->cx = 2;
    idiv16(c, c->cx);
    uint16_t quotient = c->ax;
    c->ax = c->dx;
    c->dx = quotient;
}

static bool should_swap(machine *m, cpu *c)
{
    save_direction(m, c, LEFT_INDEX, LEFT_DIRECTION);
    save_direction(m, c, RIGHT_INDEX, RIGHT_DIRECTION);

    compare_distances(m, c);
    if (get_al(c) < get_dl(c))
        return true;

    /* The tie test reloads both distances, but uses the saved directions. */
    compare_distances(m, c);
    if (get_al(c) != get_dl(c))
        return false;

    set_al(c, frame_byte(m, c, RIGHT_DIRECTION));
    uint8_t left_direction = frame_byte(m, c, LEFT_DIRECTION);
    cmp8(c, get_al(c), left_direction);
    if (get_al(c) >= left_direction)
        return false;

    direction_remainder(m, c, LEFT_DIRECTION);
    c->bx = c->ax;
    direction_remainder(m, c, RIGHT_DIRECTION);
    cmp16(c, c->ax, c->bx);
    return (int16_t)c->ax <= (int16_t)c->bx;
}

static void push_candidate_address(machine *m, cpu *c, int index_slot)
{
    select_candidate(m, c, index_slot);
    c->di = add16(c, c->di, CANDIDATE_SOURCE);
    push_far_pointer(m, c, c->ds, c->di);
}

/* SYSTEM Move (0AF8:0A3F): source and destination far addresses, then byte count. */
static bool move_candidate(machine *m, cpu *c, uint16_t return_ip)
{
    push_word_arg(m, c, 3);
    return call_0AF8_0A3F(m, c, return_ip);
}

static bool swap_candidates(machine *m, cpu *c)
{
    push_candidate_address(m, c, LEFT_INDEX);
    dos16_push_ss_di_offset(m, c, frame_address(c, SWAP_RECORD));
    if (!move_candidate(m, c, 0x0136))
        return false;

    push_candidate_address(m, c, RIGHT_INDEX);
    push_candidate_address(m, c, LEFT_INDEX);
    if (!move_candidate(m, c, 0x0165))
        return false;

    dos16_push_ss_di_offset(m, c, frame_address(c, SWAP_RECORD));
    push_candidate_address(m, c, RIGHT_INDEX);
    return move_candidate(m, c, 0x0186);
}

/* Moves can alias the frame. Stop on equality with the live limit byte. */
static bool advance_index(machine *m, cpu *c, int index_slot, int limit_slot)
{
    set_al(c, frame_byte(m, c, index_slot));
    uint8_t limit = frame_byte(m, c, limit_slot);
    cmp8(c, get_al(c), limit);
    if (get_al(c) == limit)
        return false;
    frame_store8(m, c, index_slot, inc8(c, frame_byte(m, c, index_slot)));
    return true;
}

static bool compare_later_candidates(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, CANDIDATE_COUNT));
    frame_store8(m, c, LAST_RIGHT, get_al(c));
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, LEFT_INDEX));
    c->ax = inc16(c, c->ax);
    uint8_t last_right = frame_byte(m, c, LAST_RIGHT);
    cmp8(c, get_al(c), last_right);
    if (get_al(c) > last_right)
        return true;

    frame_store8(m, c, RIGHT_INDEX, get_al(c));
    do {
        if (should_swap(m, c) && !swap_candidates(m, c))
            return false;
    } while (advance_index(m, c, RIGHT_INDEX, LAST_RIGHT));
    return true;
}

static bool sort_candidates(machine *m, cpu *c)
{
    uint8_t count = rd8(m, c->ds, CANDIDATE_COUNT);
    cmp8(c, count, 1);
    if (count <= 1)
        return true;

    /* Only the outer limit comes from the count before the first pass. */
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, CANDIDATE_COUNT));
    c->ax = dec16(c, c->ax);
    frame_store8(m, c, LAST_LEFT, get_al(c));
    set_al(c, 1);
    uint8_t last_left = frame_byte(m, c, LAST_LEFT);
    cmp8(c, get_al(c), last_left);
    if (get_al(c) > last_left)
        return true;

    frame_store8(m, c, LEFT_INDEX, get_al(c));
    do {
        if (!compare_later_candidates(m, c))
            return false;
    } while (advance_index(m, c, LEFT_INDEX, LAST_LEFT));
    return true;
}

static void ovl_03c2_002e(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xA);
    if (!sort_candidates(m, c))
        return;
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_sort_three_byte_candidates_by_distance_and_direction_tie_tests, 0x002Eu, ovl_03c2_002e)
