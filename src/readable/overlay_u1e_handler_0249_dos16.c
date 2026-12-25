/* OVL_001E_0249 (GAME.OVR unit 1Eh [0249h,02CFh)): the temple's Cure Blindness service.
 * Readable form of src/recovered/overlay_u1e_handler_0249_dos16.c; same machine code
 * (tools/readable/same_code.py). Names: docs/readable/NAMES.md. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"
#include "poolrad/recovered/names.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)
DOS16_CALL_FAR(00B0, 002A)

/* Pascal routine, no arguments, 114h bytes of locals. */
enum {
    LOCALS = 0x114,
    LOCAL_NODE = -0x004,   /* far pointer written by the effect list search */
    LOCAL_ZERO = -0x104,   /* a byte that is cleared and not used again */
    LOCAL_ANSWER = -0x105, /* PR_ANSWER_YES until a step says otherwise */
    LOCAL_TEXT_A = -0x113, /* string buffer for PR_LITERAL_022Ch */
    LOCAL_TEXT_B = -0x114  /* string buffer for PR_LITERAL_023Ah */
};

/* PUSH the live member, the far pointer kept at DS:5D92 (segment word first). */
static void push_live_member(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, PR_LIVE_MEMBER_PTR + 2));
    push16(m, c, rd16(m, c->ds, PR_LIVE_MEMBER_PTR));
}

/* LEA DI,[bp+offset]; PUSH SS; PUSH DI: the far address of a local slot. */
static void push_local_pointer(machine *m, cpu *c, int16_t frame_offset)
{
    c->di = (uint16_t)(c->bp + frame_offset);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Everything between prologue and epilogue. False = a callee never returned. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_ZERO), 0);
    wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_ANSWER), PR_ANSWER_YES);

    /* Look for the effect on the live member; the node goes to LOCAL_NODE. */
    push_live_member(m, c);
    push_al(m, c, PR_EFFECT_21H);
    push_local_pointer(m, c, LOCAL_NODE);
    if (!call_effect_list_find(m, c, 0x026F))
        return false;

    /* No such effect: the confirmation notice (cure_confirm) gives the answer. */
    if (test_al(m, c) == 0) {
        push_local_pointer(m, c, LOCAL_TEXT_A);
        push_cs_pointer(m, c, PR_LITERAL_022Ch);
        if (!call_str_load(m, c, 0x0283))
            return false;
        if (!call_near_cure_confirm(m, c, 0x0287))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_ANSWER), get_al(c));
    }

    /* Only a 'Y' goes on. CMP sets the FLAGS the next call sees. */
    uint8_t answer = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_ANSWER));
    cmp8(c, answer, PR_ANSWER_YES);
    if (answer == PR_ANSWER_YES) {
        /* Quote and take the price. */
        push_local_pointer(m, c, LOCAL_TEXT_B);
        push_cs_pointer(m, c, PR_LITERAL_023Ah);
        if (!call_str_load(m, c, 0x02A2))
            return false;
        c->ax = PR_CURE_PRICE;
        push16(m, c, c->ax);
        if (!call_near_cure_payment(m, c, 0x02AA))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp + LOCAL_ANSWER), get_al(c));

        answer = rd8(m, c->ss, (uint16_t)(c->bp + LOCAL_ANSWER));
        cmp8(c, answer, PR_ANSWER_YES);
        if (answer == PR_ANSWER_YES) {
            /* Paid: remove the effect from the live member (null node: the list is searched). */
            push_live_member(m, c);
            push_al(m, c, PR_EFFECT_21H);
            push_nil_pointer(m, c);
            if (!call_effect_list_remove(m, c, 0x02CB))
                return false;
        }
    }
    return true;
}

static void temple_cure_blindness(machine *m, cpu *c)
{
    enter_frame(m, c, LOCALS);
    if (!body(m, c))
        return; /* a callee did not come back */
    leave_frame(m, c, 0);
}

DOS16_HANDLER(pr_ovl_001e_0249, 0x0249u, temple_cure_blindness)
