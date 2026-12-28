/* OVL_006A_14A9: Move the active party member one place toward the head.
 * If already first, move it to the tail. A singleton stays in place.
 * No stack arguments or separate result; updates the party head and next links.
 * A missing active member or a cycle can prevent the walk from returning. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    PREVIOUS_OFF = -4, PREVIOUS_SEG = -2,
    CURRENT_OFF = -8, CURRENT_SEG = -6,
    SUCCESSOR_OFF = -0xC, SUCCESSOR_SEG = -0xA,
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

static void find_tail(machine *m, cpu *c)
{
    for (;;) {
        dos16_les_di_read_ax(m, c, c->ss, frame_address(c, CURRENT_OFF), NEXT_OFF);
        c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + NEXT_SEG)));
        if (c->ax == 0)
            return;
        advance_current(m, c);
    }
}

static void find_predecessor_or_tail(machine *m, cpu *c)
{
    read_global_pointer(m, c, PARTY_HEAD);
    save_current(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, PREVIOUS_OFF, c->ax);
    frame_store16(m, c, PREVIOUS_SEG, c->ax);

    read_local_pointer(m, c, CURRENT_OFF);
    if (matches_global(m, c, PR_LIVE_MEMBER_PTR)) {
        find_tail(m, c);
        return;
    }

    /* Keep the member before current so its link can be redirected too. */
    while (!current_precedes_active(m, c)) {
        read_local_pointer(m, c, CURRENT_OFF);
        frame_store16(m, c, PREVIOUS_OFF, c->ax);
        frame_store16(m, c, PREVIOUS_SEG, c->dx);
        advance_current(m, c);
    }
}

static void move_head_to_tail(machine *m, cpu *c)
{
    if (has_successor(m, c)) {
        read_local_pointer(m, c, SUCCESSOR_OFF);
        set_party_head(m, c);
    }

    read_global_pointer(m, c, PR_LIVE_MEMBER_PTR);
    set_next(m, c, c->ss, frame_address(c, CURRENT_OFF));

    /* This also removes the temporary self-link in a one-member party. */
    load_live_member(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_OFF), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + NEXT_SEG), c->ax);
}

static bool previous_is_null(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, PREVIOUS_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, PREVIOUS_SEG));
    return c->ax == 0;
}

static void move_before_current(machine *m, cpu *c)
{
    /* Change current -> active -> successor into active -> current -> successor. */
    read_local_pointer(m, c, SUCCESSOR_OFF);
    set_next(m, c, c->ss, frame_address(c, CURRENT_OFF));
    read_local_pointer(m, c, CURRENT_OFF);
    set_next(m, c, c->ds, PR_LIVE_MEMBER_PTR);

    /* The original skips the previous-pointer test when current equals head. */
    read_local_pointer(m, c, CURRENT_OFF);
    bool replace_head = matches_global(m, c, PARTY_HEAD) || previous_is_null(m, c);
    read_global_pointer(m, c, PR_LIVE_MEMBER_PTR);
    if (replace_head)
        set_party_head(m, c);
    else
        set_next(m, c, c->ss, frame_address(c, PREVIOUS_OFF));
}

static void ovl_006a_14a9(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);
    find_predecessor_or_tail(m, c);
    save_successor(m, c);

    /* Saving the successor can change either global through a frame alias. */
    read_global_pointer(m, c, PARTY_HEAD);
    if (matches_global(m, c, PR_LIVE_MEMBER_PTR))
        move_head_to_tail(m, c);
    else
        move_before_current(m, c);
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_move_active_party_member_toward_head_with_wrap, 0x14A9u, ovl_006a_14a9)
