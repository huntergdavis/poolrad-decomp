/* OVL_005E_32E6: build candidates from a far slot pointer and write
 * the count and three-byte records into the supplied SS parent frame.
 * The parent offset is reloaded for each destination. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0066)
DOS16_CALL_FAR(03DB, 003E)
DOS16_CALL_FAR(0AF8, 0A3F)

enum {
    ARG_PARENT_FRAME = 6,
    ARG_SLOT = 8,
    CANDIDATE_INDEX = -1,
    CANDIDATE_LIMIT = -2,

    MAP_POINTER = 0x6716,
    CANDIDATE_COUNT = 0x671A,
    CANDIDATE_BASE = 0x6718,
    CANDIDATE_SIZE = 3,
    PARENT_COUNT = -0xDA,
    PARENT_BASE = 0xFF25,  /* -DBh relative to the parent, before adding 3 * index. */
};

static bool build_slot_candidates(machine *m, cpu *c)
{
    /* U3C6 supplies origin X, origin Y and shape. Push the full AX from each getter. */
    push_frame_far_pointer(m, c, ARG_SLOT);
    if (!call_03E0_005C(m, c, 0x32F7))
        return false;
    push16(m, c, c->ax);
    push_frame_far_pointer(m, c, ARG_SLOT);
    if (!call_03E0_0061(m, c, 0x3303))
        return false;
    push16(m, c, c->ax);

    push_word_arg(m, c, 0x7F);  /* Radius */
    push_byte_arg(m, c, 0xFF);  /* Direction mode */
    push_frame_far_pointer(m, c, ARG_SLOT);
    if (!call_03E0_0066(m, c, 0x3316))
        return false;
    push16(m, c, c->ax);
    push_far_pointer_at(m, c, c->ds, MAP_POINTER);
    return call_03DB_003E(m, c, 0x3324);
}

static bool copy_candidate(machine *m, cpu *c)
{
    /* Source: DS:6718h + 3 * index, with index starting at one. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CANDIDATE_INDEX));
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, CANDIDATE_BASE);
    push_far_pointer(m, c, c->ds, c->di);

    /* Recompute the displacement after pushing the source. The first copy
     * leaves the byte between the parent's count and records untouched. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CANDIDATE_INDEX));
    c->si = c->ax;
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->si);
    c->di = frame_word(m, c, ARG_PARENT_FRAME);
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, PARENT_BASE);
    push_far_pointer(m, c, c->ss, c->di);
    push_word_arg(m, c, CANDIDATE_SIZE);
    return call_0AF8_0A3F(m, c, 0x337B);  /* SYSTEM Move */
}

static bool copy_to_parent(machine *m, cpu *c)
{
    /* The loop limit comes from the parent's copy, not directly from DS. */
    set_al(c, rd8(m, c->ds, CANDIDATE_COUNT));
    c->di = frame_word(m, c, ARG_PARENT_FRAME);
    wr8(m, c->ss, (uint16_t)(c->di + PARENT_COUNT), get_al(c));
    c->di = frame_word(m, c, ARG_PARENT_FRAME);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->di + PARENT_COUNT)));
    frame_store8(m, c, CANDIDATE_LIMIT, get_al(c));

    set_al(c, 1);
    uint8_t limit = frame_byte(m, c, CANDIDATE_LIMIT);
    cmp8(c, get_al(c), limit);
    if (get_al(c) > limit)
        return true;
    frame_store8(m, c, CANDIDATE_INDEX, get_al(c));
    for (;;) {
        if (!copy_candidate(m, c))
            return false;
        set_al(c, frame_byte(m, c, CANDIDATE_INDEX));
        limit = frame_byte(m, c, CANDIDATE_LIMIT);
        cmp8(c, get_al(c), limit);
        if (get_al(c) == limit)
            return true;
        frame_store8(m, c, CANDIDATE_INDEX, inc8(c, frame_byte(m, c, CANDIDATE_INDEX)));
    }
}

static void ovl_005e_32e6(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (!build_slot_candidates(m, c) || !copy_to_parent(m, c))
        return;
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_build_and_copy_aim_candidates_to_parent_frame, 0x32E6u, ovl_005e_32e6)
