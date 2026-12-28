/* OVL_0038_16BB: Follow the character's +108h link and then the +Ah link.
 * BP+Ch holds the character far pointer; the first three words are unused.
 * Unless the linked byte at +2Eh is 2, call +15EB. No result is tested. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(15EB)

enum {
    CHARACTER_PTR = 0xC,
    CHARACTER_LINK = 0x108,
    SECOND_LINK = 0xA,
    FIELD_2E = 0x2E  /* UNKNOWN: FIELD_2E - byte of the second object; 2 skips the call. */
};

static void ovl_0038_16bb(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->di = les(m, c, c->ss, frame_address(c, CHARACTER_PTR));
    c->di = les(m, c, c->es, (uint16_t)(c->di + CHARACTER_LINK));
    c->di = les(m, c, c->es, (uint16_t)(c->di + SECOND_LINK));
    uint8_t linked_byte = rd8(m, c->es, (uint16_t)(c->di + FIELD_2E));
    cmp8(c, linked_byte, 2);
    if (linked_byte != 2) {
        push_frame_far_pointer(m, c, CHARACTER_PTR);
        push_word_arg(m, c, 0x3F);
        push_byte_arg(m, c, 0);
        /* Resolved: announce_paralysis_and_request_effect_34h - receives the character far pointer, word 003Fh and zero in AL. */
        if (!call_near_15EB(m, c, 0x16E2))
            return;
    }
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_linked_category_gated_paralysis_worker, 0x16BBu, ovl_0038_16bb)
