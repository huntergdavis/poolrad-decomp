/* OVL_0038_2D38: follow the live member's +CCh pointer. A non-null
 * object with byte +2Eh = 56h replaces DS:6818 with the 3d8 result.
 * Independently, bits 0 or 3 of DS:6819 add the latched count to that byte.
 * Return discards five unused argument words. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 004D)

enum {
    LOC_OBJECT_OFF = -4,
    LOC_OBJECT_SEG = -2,
    FIELD_CC = 0xCC, /* UNKNOWN: FIELD_CC - offset word of the live member's object pointer. */
    FIELD_CE = 0xCE, /* UNKNOWN: FIELD_CE - segment word of the same pointer. */
    FIELD_2E = 0x2E, /* UNKNOWN: FIELD_2E - object byte compared with 56h before rolling. */
    DS_6818 = 0x6818, /* UNKNOWN: DS_6818 - unsigned amount byte; gameplay meaning not established. */
    DS_6819 = 0x6819, /* UNKNOWN: DS_6819 - byte tested with mask 09h before the addition. */
    ROLL_COUNT_LATCH = 0x681C
};

static bool object_allows_roll(machine *m, cpu *c)
{
    dos16_les_di_read_ax_dx(m, c, c->ds, PR_LIVE_MEMBER_PTR, FIELD_CC, FIELD_CE);
    frame_store16(m, c, LOC_OBJECT_OFF, c->ax);
    frame_store16(m, c, LOC_OBJECT_SEG, c->dx);
    c->ax = frame_word(m, c, LOC_OBJECT_OFF);
    c->ax = or16(c, c->ax, frame_word(m, c, LOC_OBJECT_SEG));
    if (c->ax == 0)
        return false;

    c->di = les(m, c, c->ss, frame_address(c, LOC_OBJECT_OFF));
    uint8_t byte_2e = rd8(m, c->es, (uint16_t)(c->di + FIELD_2E));
    cmp8(c, byte_2e, 0x56);
    return byte_2e == 0x56;
}

static void add_latched_count_if_enabled(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, DS_6819));
    set_al(c, and8(c, get_al(c), 0x09));
    if (test_al(m, c) == 0)
        return;

    set_al(c, rd8(m, c->ds, ROLL_COUNT_LATCH));
    wr8(m, c->ds, DS_6818, add8(c, rd8(m, c->ds, DS_6818), get_al(c)));
}

static void ovl_0038_2d38(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 4);
    if (object_allows_roll(m, c)) {
        PUSH_BYTE_ARGS(m, c, 3, 8);
        /* 00B0:004D (entry 9) latches count 3 at DS:681C and calls entry 8
         * to roll 3d8. The result comes back in AL (U38_RECORD_ROLL_2D38.md). */
        if (!call_00B0_004D(m, c, 0x2D6F))
            return;
        wr8(m, c->ds, DS_6818, get_al(c));
    }

    /* Without a new roll the existing amount and count still participate. */
    add_latched_count_if_enabled(m, c);
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_ovl_0038_2d38, 0x2D38u, ovl_0038_2d38)
