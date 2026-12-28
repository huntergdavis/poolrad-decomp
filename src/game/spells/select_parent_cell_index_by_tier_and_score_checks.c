/* OVL_0038_2002: Select an index by signed cell byte and 32-bit score.
 * BP+6 is the inherited frame's SS offset. With disjoint frames the index
 * runs from 0 through 7; the loop exits when the live byte reread at BP-2 is 7.
 * AL returns the selected-index byte at BP-1. Without a selection, BP-1 has
 * no explicit initialization, but score writes to the inherited frame can
 * alias both BP-1 and BP-2. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    PARENT_FRAME = 6,
    SELECTED_INDEX = -1,
    INDEX = -2,
    SELECTED_CELL = -3,
    CELL = -4,

    /* Offsets from the inherited frame, not this routine's BP. */
    CELL_RECORD_PTR = 8,
    SELECTED_LOW = -0x31, SELECTED_HIGH = -0x2F,
    CANDIDATE_LOW = -0x2D, CANDIDATE_HIGH = -0x2B,

    PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE = 0x96,  /* Resolved: PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE - Indexed character level-slot bytes used as signed selection tiers. */
    SCORE_TABLE = 0x409B,
    ROW_BYTES = 0x38
};

static void read_cell(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, INDEX));
    cbw(c);
    c->di = frame_word(m, c, PARENT_FRAME);
    c->di = les(m, c, c->ss, (uint16_t)(c->di + CELL_RECORD_PTR));
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_CLASS_LEVEL_SLOTS_BASE)));
    frame_store8(m, c, CELL, get_al(c));
}

static void score_cell(machine *m, cpu *c)
{
    uint8_t cell = frame_byte(m, c, CELL);
    cmp8(c, cell, 1);
    if ((int8_t)cell <= 1) {
        c->di = frame_word(m, c, PARENT_FRAME);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, (uint16_t)(c->di + CANDIDATE_LOW), c->ax);
        wr16(m, c->ss, (uint16_t)(c->di + CANDIDATE_HIGH), c->ax);
        return;
    }

    /* A row per index, four bytes per cell value. Both bytes are sign-extended. */
    set_al(c, frame_byte(m, c, CELL));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->ax = shl16(c, c->ax, 1);
    c->cx = c->ax;
    set_al(c, frame_byte(m, c, INDEX));
    cbw(c);
    c->dx = ROW_BYTES;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, c->cx);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + SCORE_TABLE));
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + SCORE_TABLE + 2));
    c->di = frame_word(m, c, PARENT_FRAME);
    wr16(m, c->ss, (uint16_t)(c->di + CANDIDATE_LOW), c->ax);
    wr16(m, c->ss, (uint16_t)(c->di + CANDIDATE_HIGH), c->dx);
}

static void load_candidate_score(machine *m, cpu *c)
{
    c->di = frame_word(m, c, PARENT_FRAME);
    c->ax = rd16(m, c->ss, (uint16_t)(c->di + CANDIDATE_LOW));
    c->dx = rd16(m, c->ss, (uint16_t)(c->di + CANDIDATE_HIGH));
}

static bool candidate_qualifies(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CELL));
    uint8_t selected_cell = frame_byte(m, c, SELECTED_CELL);
    cmp8(c, get_al(c), selected_cell);
    if ((int8_t)get_al(c) < (int8_t)selected_cell)
        return false;

    /* Compare high words as signed, then low words as unsigned. Ties qualify. */
    load_candidate_score(m, c);
    c->di = frame_word(m, c, PARENT_FRAME);
    uint16_t selected_high = rd16(m, c->ss, (uint16_t)(c->di + SELECTED_HIGH));
    cmp16(c, c->dx, selected_high);
    if ((int16_t)c->dx > (int16_t)selected_high)
        return true;
    if (c->dx == selected_high) {
        uint16_t selected_low = rd16(m, c->ss, (uint16_t)(c->di + SELECTED_LOW));
        cmp16(c, c->ax, selected_low);
        if (c->ax >= selected_low)
            return true;
    }

    /* A lower score still qualifies if both candidate words are all ones. */
    c->di = frame_word(m, c, PARENT_FRAME);
    uint16_t high = rd16(m, c->ss, (uint16_t)(c->di + CANDIDATE_HIGH));
    cmp16(c, high, 0xFFFF);
    if (high != 0xFFFF)
        return false;
    uint16_t low = rd16(m, c->ss, (uint16_t)(c->di + CANDIDATE_LOW));
    cmp16(c, low, 0xFFFF);
    return low == 0xFFFF;
}

static void select_cell(machine *m, cpu *c)
{
    load_candidate_score(m, c);
    c->di = frame_word(m, c, PARENT_FRAME);
    wr16(m, c->ss, (uint16_t)(c->di + SELECTED_LOW), c->ax);
    wr16(m, c->ss, (uint16_t)(c->di + SELECTED_HIGH), c->dx);
    set_al(c, frame_byte(m, c, INDEX));
    frame_store8(m, c, SELECTED_INDEX, get_al(c));
    set_al(c, frame_byte(m, c, CELL));
    frame_store8(m, c, SELECTED_CELL, get_al(c));
}

static void ovl_0038_2002(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    c->di = frame_word(m, c, PARENT_FRAME);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->di + SELECTED_LOW), c->ax);
    wr16(m, c->ss, (uint16_t)(c->di + SELECTED_HIGH), c->ax);
    frame_store8(m, c, SELECTED_CELL, 0);
    frame_store8(m, c, INDEX, 0);

    /* Aliased score writes can change the index; test and increment the live byte. */
    for (;;) {
        read_cell(m, c);
        score_cell(m, c);
        if (candidate_qualifies(m, c))
            select_cell(m, c);

        uint8_t index = frame_byte(m, c, INDEX);
        cmp8(c, index, 7);
        if (index == 7)
            break;
        frame_store8(m, c, INDEX, inc8(c, frame_byte(m, c, INDEX)));
    }
    set_al(c, frame_byte(m, c, SELECTED_INDEX));
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_select_parent_cell_index_by_tier_and_score_checks, 0x2002u, ovl_0038_2002)
