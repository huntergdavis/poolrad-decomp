/* OVL_006A_1601: Move the active party member one place toward the tail.
 * If already last, move it to the head. A singleton stays in place.
 * No stack arguments or separate result; updates the party head and next links.
 * A missing active member or a cycle can prevent the walk from returning. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    CURRENT_OFF = -4, CURRENT_SEG = -2,
    SUCCESSOR_OFF = -8, SUCCESSOR_SEG = -6,
    PARTY_HEAD = 0x5D96,
    NEXT_OFF = 0x104, NEXT_SEG = 0x106,
};

/* A far pointer in DX:AX is loaded offset first, but compared segment first. */
static void read_global_pointer(machine *m, cpu *c, uint16_t slot)
{
    c->ax = rd16(m, c->ds, slot);
    c->dx = rd16(m, c->ds, (uint16_t)(slot + 2));
}

static void read_local_pointer(machine *m, cpu *c, int slot)
{
    c->ax = frame_word(m, c, slot);
    c->dx = frame_word(m, c, slot + 2);
}

static bool matches_global(machine *m, cpu *c, uint16_t slot)
{
    uint16_t segment = rd16(m, c->ds, (uint16_t)(slot + 2));
    cmp16(c, c->dx, segment);
    if (c->dx != segment)
        return false;

    uint16_t offset = rd16(m, c->ds, slot);
    cmp16(c, c->ax, offset);
    return c->ax == offset;
}

static void set_party_head(machine *m, cpu *c)
{
    wr16(m, c->ds, PARTY_HEAD, c->ax);
    wr16(m, c->ds, PARTY_HEAD + 2, c->dx);
}

/* Store DX:AX in the next link of the member addressed by the far pointer at seg:slot. */
static void set_next(machine *m, cpu *c, uint16_t seg, uint16_t slot)
{
    dos16_les_di_write_ax(m, c, seg, slot, NEXT_OFF);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_SEG), c->dx);
}

static void save_current(machine *m, cpu *c)
{
    frame_store16(m, c, CURRENT_OFF, c->ax);
    frame_store16(m, c, CURRENT_SEG, c->dx);
}

static bool current_precedes_active(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, CURRENT_OFF), NEXT_OFF, NEXT_SEG);
    return matches_global(m, c, PR_LIVE_MEMBER_PTR);
}

static void advance_current(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, CURRENT_OFF), NEXT_OFF, NEXT_SEG);
    save_current(m, c);
}

static void save_successor(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ds, PR_LIVE_MEMBER_PTR, NEXT_OFF, NEXT_SEG);
    frame_store16(m, c, SUCCESSOR_OFF, c->ax);
    frame_store16(m, c, SUCCESSOR_SEG, c->dx);
}

static bool has_successor(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, SUCCESSOR_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, SUCCESSOR_SEG));
    return c->ax != 0;
}

static void find_predecessor_or_head(machine *m, cpu *c)
{
    read_global_pointer(m, c, PARTY_HEAD);
    save_current(m, c);

    /* When active is first, current stays on active itself. */
    read_local_pointer(m, c, CURRENT_OFF);
    if (matches_global(m, c, PR_LIVE_MEMBER_PTR))
        return;
    while (!current_precedes_active(m, c))
        advance_current(m, c);
}

static void move_tail_to_head(machine *m, cpu *c)
{
    read_global_pointer(m, c, PARTY_HEAD);
    set_next(m, c, c->ds, PR_LIVE_MEMBER_PTR);
    read_global_pointer(m, c, PR_LIVE_MEMBER_PTR);
    set_party_head(m, c);

    /* Reread the saved null link: the preceding writes may overlap the frame. */
    read_local_pointer(m, c, SUCCESSOR_OFF);
    set_next(m, c, c->ss, frame_address(c, CURRENT_OFF));
}

static void move_after_successor(machine *m, cpu *c)
{
    /* Active takes its successor's old next link. */
    dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, SUCCESSOR_OFF), NEXT_OFF, NEXT_SEG);
    set_next(m, c, c->ds, PR_LIVE_MEMBER_PTR);

    /* Check head and current independently, with a fresh active pointer each time. */
    read_global_pointer(m, c, PARTY_HEAD);
    if (matches_global(m, c, PR_LIVE_MEMBER_PTR)) {
        read_local_pointer(m, c, SUCCESSOR_OFF);
        set_party_head(m, c);
    }

    read_local_pointer(m, c, CURRENT_OFF);
    if (!matches_global(m, c, PR_LIVE_MEMBER_PTR)) {
        read_local_pointer(m, c, SUCCESSOR_OFF);
        set_next(m, c, c->ss, frame_address(c, CURRENT_OFF));
    }

    read_global_pointer(m, c, PR_LIVE_MEMBER_PTR);
    set_next(m, c, c->ss, frame_address(c, SUCCESSOR_OFF));
}

static void ovl_006a_1601(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    find_predecessor_or_head(m, c);
    save_successor(m, c);
    if (has_successor(m, c))
        move_after_successor(m, c);
    else
        move_tail_to_head(m, c);
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_move_active_party_member_toward_tail_with_wrap, 0x1601u, ovl_006a_1601)
