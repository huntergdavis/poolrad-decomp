/* OVL_002F_0131: Pick a party node by signed child byte, breaking ties
 * with the unsigned AL of a 1d100 roll (later equal rolls win).
 * The far argument points to the result far pointer. Clear both words
 * if the saved best byte is zero at the end of the walk. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)

enum {
    RESULT_POINTER = 6,
    BEST_BYTE = -1,
    BEST_ROLL = -2,
    CURRENT_ROLL = -3,
    NODE_OFF = -7,
    NODE_SEG = -5,
    PARTY_HEAD = 0x5D96,
    NEXT_OFF = 0x104,
    NEXT_SEG = 0x106,
    CHILD_POINTER = 0x108,
    PR_RUNTIME_PICK_RANK = 3, /* Resolved: PR_RUNTIME_PICK_RANK - Party member's linked runtime ranking byte for this pick. */
};

static void load_candidate_byte(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, frame_address(c, NODE_OFF));
    dos16_les_di_read_al(m, c, c->es, (uint16_t)(c->di + CHILD_POINTER), PR_RUNTIME_PICK_RANK);
}

/* AX is signed; DX holds the zero-extended best byte. */
static void compare_candidate(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BEST_BYTE));
    c->dx = c->ax;
    load_candidate_byte(m, c);
    cbw(c);
    cmp16(c, c->ax, c->dx);
}

static void save_roll(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CURRENT_ROLL));
    frame_store8(m, c, BEST_ROLL, get_al(c));
}

static void consider_node(machine *m, cpu *c)
{
    /* A strictly better byte resets the tie breaker before the second comparison. */
    compare_candidate(m, c);
    if ((int16_t)c->ax > (int16_t)c->dx)
        save_roll(m, c);

    compare_candidate(m, c);
    if ((int16_t)c->ax < (int16_t)c->dx)
        return;
    set_al(c, frame_byte(m, c, CURRENT_ROLL));
    uint8_t best_roll = frame_byte(m, c, BEST_ROLL);
    cmp8(c, get_al(c), best_roll);
    if (get_al(c) < best_roll)
        return;

    save_roll(m, c);
    load_candidate_byte(m, c);
    frame_store8(m, c, BEST_BYTE, get_al(c));
    c->ax = frame_word(m, c, NODE_OFF);
    c->dx = frame_word(m, c, NODE_SEG);
    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, RESULT_POINTER), 0);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
}

static void ovl_002f_0131(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 8);
    frame_store8(m, c, BEST_BYTE, 0);
    frame_store8(m, c, BEST_ROLL, 0);
    c->ax = rd16(m, c->ds, PARTY_HEAD);
    c->dx = rd16(m, c->ds, PARTY_HEAD + 2);
    frame_store16(m, c, NODE_OFF, c->ax);
    frame_store16(m, c, NODE_SEG, c->dx);

    for (;;) {
        c->ax = frame_word(m, c, NODE_OFF);
        c->ax = or16(c, c->ax, frame_word(m, c, NODE_SEG));
        if (c->ax == 0)
            break;

        /* Roll dice: count and sides replace only AL in the two pushed words. */
        PUSH_BYTE_ARGS(m, c, 1, 100);
        if (!call_00B0_0048(m, c, 0x0162))
            return;
        frame_store8(m, c, CURRENT_ROLL, get_al(c));
        consider_node(m, c);

        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, NODE_OFF), NEXT_OFF, NEXT_SEG);
        frame_store16(m, c, NODE_OFF, c->ax);
        frame_store16(m, c, NODE_SEG, c->dx);
    }

    uint8_t best_byte = frame_byte(m, c, BEST_BYTE);
    cmp8(c, best_byte, 0);
    if (best_byte == 0) {
        c->di = les(m, c, c->ss, frame_address(c, RESULT_POINTER));
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 2), c->ax);
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_pick_party_member_by_runtime_byte_and_roll, 0x0131u, ovl_002f_0131)
