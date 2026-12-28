/* OVL_007D_02F2: propagate one carry per threshold reached in the word
 * array pointed to by the far argument at BP+6. At index 6, increment
 * party counters instead. Stop when the reread index byte is 6.
 * The array and counters are updated in place; no separate result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    ARG_WORDS_PTR = 6,
    LOC_INDEX = -1,
    LOC_MEMBER_OFF = -5,
    LOC_MEMBER_SEG = -3,
    DS_THRESHOLDS = 0x363A,
    DS_PARTY_HEAD_OFF = 0x5D96,
    DS_PARTY_HEAD_SEG = 0x5D98,
    MEMBER_NEXT_OFF = 0x104,
    MEMBER_NEXT_SEG = 0x106,
    PR_CHARACTER_AGE = 0x30, /* Resolved: PR_CHARACTER_AGE - Character Age word incremented on final time-array carry. */
    LAST_INDEX = 6
};

/* AL holds the byte index. Sign-extend it before scaling to a word offset. */
static void locate_array_word(machine *m, cpu *c)
{
    cbw(c);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ss, frame_address(c, ARG_WORDS_PTR));
    c->di = add16(c, c->di, c->ax);
}

/* Read the threshold into DX and the corresponding array word into AX. */
static void load_threshold_and_word(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, LOC_INDEX));
    cbw(c);
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->dx = rd16(m, c->ds, (uint16_t)(c->di + DS_THRESHOLDS));

    set_al(c, frame_byte(m, c, LOC_INDEX));
    locate_array_word(m, c);
    c->ax = rd16(m, c->es, c->di);
}

static void carry_to_next_word(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, LOC_INDEX));
    set_al(c, inc8(c, get_al(c)));
    locate_array_word(m, c);
    wr16(m, c->es, c->di, inc16(c, rd16(m, c->es, c->di)));

    /* The increment may alias the index, array pointer or threshold. */
    load_threshold_and_word(m, c);
    c->ax = sub16(c, c->ax, c->dx);
    c->dx = c->ax;
    set_al(c, frame_byte(m, c, LOC_INDEX));
    locate_array_word(m, c);
    wr16(m, c->es, c->di, c->dx);
}

static void increment_party_counters(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_PARTY_HEAD_OFF);
    c->dx = rd16(m, c->ds, DS_PARTY_HEAD_SEG);
    frame_store16(m, c, LOC_MEMBER_OFF, c->ax);
    frame_store16(m, c, LOC_MEMBER_SEG, c->dx);

    for (;;) {
        c->ax = frame_word(m, c, LOC_MEMBER_OFF);
        c->ax = or16(c, c->ax, frame_word(m, c, LOC_MEMBER_SEG));
        if (c->ax == 0)
            return;

        c->di = les(m, c, c->ss, frame_address(c, LOC_MEMBER_OFF));
        uint16_t counter = (uint16_t)(c->di + PR_CHARACTER_AGE);
        wr16(m, c->es, counter, inc16(c, rd16(m, c->es, counter)));

        /* A counter write can change the member pointer in the frame. */
        dos16_les_di_read_ax_dx(m, c, c->ss, frame_address(c, LOC_MEMBER_OFF),
                                MEMBER_NEXT_OFF, MEMBER_NEXT_SEG);
        frame_store16(m, c, LOC_MEMBER_OFF, c->ax);
        frame_store16(m, c, LOC_MEMBER_SEG, c->dx);
    }
}

static bool at_last_index(machine *m, cpu *c)
{
    uint8_t index = frame_byte(m, c, LOC_INDEX);
    cmp8(c, index, LAST_INDEX);
    return index == LAST_INDEX;
}

static void ovl_007d_02f2(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    frame_store8(m, c, LOC_INDEX, 0);
    for (;;) {
        load_threshold_and_word(m, c);
        cmp16(c, c->ax, c->dx);
        if (c->ax >= c->dx) {
            if (at_last_index(m, c))
                increment_party_counters(m, c);
            else
                carry_to_next_word(m, c);
        }

        if (at_last_index(m, c))
            break;
        frame_store8(m, c, LOC_INDEX, inc8(c, frame_byte(m, c, LOC_INDEX)));
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_propagate_threshold_carries_and_increment_party_counters, 0x02F2u, ovl_007d_02f2)
