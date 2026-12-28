/* OVL_007F_044C: transfer EXTRA (word) from Q to P at a signed byte index.
 * PP and QQ are far pointers to the destination and source far pointers.
 * If the low word of (P's +102h word + EXTRA) exceeds P's class value
 * unsigned, display a message instead. No explicit result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0000)
DOS16_CALL_NEAR(0020)
DOS16_CALL_NEAR(003A)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)

enum {
    ARG_INDEX = 6,
    ARG_EXTRA = 8,
    ARG_PP = 0xA,
    ARG_QQ = 0xE,
    MESSAGE_BUFFER = -0xB,
    PR_CHARACTER_RESOURCE_WORDS = 0x88,   /* Resolved: PR_CHARACTER_RESOURCE_WORDS - Indexed character resource word debited in Q and credited in P. */
    PR_CHARACTER_ENCUMBRANCE = 0x102, /* Resolved: PR_CHARACTER_ENCUMBRANCE - Destination character encumbrance word in indexed-resource transfer gate. */
};

static void push_record_pointer(machine *m, cpu *c, int pointer_slot)
{
    c->di = les(m, c, c->ss, frame_address(c, pointer_slot));
    push_far_pointer_at(m, c, c->es, c->di);
}

static void push_source_and_extra(machine *m, cpu *c)
{
    push_record_pointer(m, c, ARG_QQ);
    push_frame_word(m, c, ARG_EXTRA);
}

/* Re-read both the index and the pointer chain for each load and store. */
static uint16_t indexed_word_offset(machine *m, cpu *c, int pointer_slot)
{
    set_al(c, frame_byte(m, c, ARG_INDEX));
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, frame_address(c, pointer_slot));
    c->di = les(m, c, c->es, c->di);
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + PR_CHARACTER_RESOURCE_WORDS);
}

static bool transfer_indexed_word(machine *m, cpu *c)
{
    uint16_t offset = indexed_word_offset(m, c, ARG_QQ);
    c->ax = rd16(m, c->es, offset);
    c->ax = sub16(c, c->ax, frame_word(m, c, ARG_EXTRA));
    c->dx = c->ax;
    offset = indexed_word_offset(m, c, ARG_QQ);
    wr16(m, c->es, offset, c->dx);

    /* +0020: record subtraction on (*QQ, EXTRA); no result consumed. */
    push_source_and_extra(m, c);
    if (!call_near_0020(m, c, 0x04B0))
        return false;

    offset = indexed_word_offset(m, c, ARG_PP);
    c->ax = rd16(m, c->es, offset);
    c->ax = add16(c, c->ax, frame_word(m, c, ARG_EXTRA));
    c->dx = c->ax;
    offset = indexed_word_offset(m, c, ARG_PP);
    wr16(m, c->es, offset, c->dx);

    /* The second call also receives Q, despite the store to P. */
    push_source_and_extra(m, c);
    /* Resolved: add_to_character_encumbrance - takes (*QQ, EXTRA); no result consumed.
     * Earlier guess: adds a record word; because callees.txt cites U7F_RECORD_WORD_ADD_003A.md. */
    return call_near_003A(m, c, 0x04EC);
}

static void ovl_007f_044c(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0xC);

    /* +0000 returns P's class value in AX (OVL_007F_044C evidence). */
    push_record_pointer(m, c, ARG_PP);
    if (!call_near_0000(m, c, 0x0460))
        return;
    c->dx = c->ax;
    c->di = les(m, c, c->ss, frame_address(c, ARG_PP));
    dos16_les_di_read_ax(m, c, c->es, c->di, PR_CHARACTER_ENCUMBRANCE);
    c->ax = add16(c, c->ax, frame_word(m, c, ARG_EXTRA));
    cmp16(c, c->ax, c->dx);
    if (c->ax > c->dx) {
        /* StrLoad copies CS:0441 to the frame for the resident display call. */
        if (!dos16_call_copy_cs_literal_then_call(m, c, frame_address(c, MESSAGE_BUFFER),
                                                 0x0441, 0x04FD, call_0AF8_0B0B,
                                                 0x0502, call_00BA_1693))
            return;
    } else if (!transfer_indexed_word(m, c)) {
        return;
    }
    LEAVE_FRAME(m, c, 0xC);
}

DOS16_HANDLER(pr_transfer_indexed_resource_if_load_allows, 0x044Cu, ovl_007f_044c)
