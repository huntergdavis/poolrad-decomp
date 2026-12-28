/* OVL_03B9_0708: copy the 42h-byte record at the far pointer BP+6
 * and draw the sprite selected by the unsigned byte at BP+A. Slots
 * 1..3 are valid; a nil slot skips drawing and flushing. Other indices
 * report an error and invoke QUIT. No separate result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_FAR(0464, 00FF)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0464, 0D71)
DOS16_CALL_FAR(0464, 1B52)

enum {
    ARG_RECORD_PTR = 6,
    ARG_SLOT = 0xA,
    RECORD_BYTES = 0x42,
    LOC_RECORD = -RECORD_BYTES,
    LOC_SPRITE_OFF = -0x46,
    LOC_SPRITE_SEG = -0x44,
    SLOT_OFF_BASE = LOC_RECORD - 2,
    SLOT_SEG_BASE = LOC_RECORD,
    PR_SPRITE_X_PLACEMENT = 4, /* Resolved: PR_SPRITE_X_PLACEMENT - Sprite object's X placement word passed as adjusted first compositor coordinate. */
    PR_SPRITE_Y_PLACEMENT = 6, /* Resolved: PR_SPRITE_Y_PLACEMENT - Sprite object's second placement coordinate word adjusted for compositor. */
    PR_DST_RECORD_PTR = 0x4A20, /* Resolved: PR_DST_RECORD_PTR - far object pointer passed after the sprite pointer. */
    DS_OUTPUT = 0x8608,
    CS_RANGE_MESSAGE = 0x6E9
};

static bool copy_record_and_check_slot(machine *m, cpu *c)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_RECORD_PTR));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_RECORD));
    push_word_arg(m, c, RECORD_BYTES);
    if (!call_0AF8_0A3F(m, c, 0x0721))
        return false;

    uint8_t index = frame_byte(m, c, ARG_SLOT);
    cmp8(c, index, 1);
    if (index < 1)
        return false;
    index = frame_byte(m, c, ARG_SLOT);
    cmp8(c, index, 3);
    return index <= 3;
}

static bool report_invalid_slot_and_quit(machine *m, cpu *c)
{
    /* Restore video mode, then Write the message and Writeln to Output. */
    if (!call_0464_00FF(m, c, 0x0732))
        return false;
    c->di = DS_OUTPUT;
    push_far_pointer(m, c, c->ds, c->di);
    push_cs_pointer(m, c, CS_RANGE_MESSAGE);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    if (!call_0AF8_0919(m, c, 0x0744))
        return false;
    if (!call_0AF8_084A(m, c, 0x0749))
        return false;

    /* QUIT halts in the game; keep the fixture's return site intact. */
    return call_0899_0000(m, c, 0x074E);
}

static void load_slot_displacement(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_SLOT));
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
}

static void push_adjusted_sprite_word(machine *m, cpu *c, uint16_t field)
{
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, LOC_SPRITE_OFF), field);
    c->ax = add16(c, c->ax, 3);
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);
}

static bool draw_slot_if_present(machine *m, cpu *c)
{
    /* Slot i holds a far pointer at record + 8*i - 2. */
    load_slot_displacement(m, c);
    c->ax = frame_word(m, c, SLOT_OFF_BASE + c->di);
    c->ax = or16(c, c->ax, frame_word(m, c, SLOT_SEG_BASE + c->di));
    if (c->ax == 0)
        return true;

    load_slot_displacement(m, c);
    c->di = les(m, c, c->ss, frame_address(c, SLOT_OFF_BASE + c->di));
    frame_store16(m, c, LOC_SPRITE_OFF, c->di);
    frame_store16(m, c, LOC_SPRITE_SEG, c->es);
    push_adjusted_sprite_word(m, c, PR_SPRITE_X_PLACEMENT);
    push_adjusted_sprite_word(m, c, PR_SPRITE_Y_PLACEMENT);
    PUSH_BYTE_ARGS(m, c, 0, 1);

    /* The compositor takes the pointer reread from the slot, not the local. */
    load_slot_displacement(m, c);
    push_far_pointer_at_ss(m, c, frame_address(c, SLOT_OFF_BASE + c->di));
    push_far_pointer_at(m, c, c->ds, PR_DST_RECORD_PTR);
    if (!call_0464_0D71(m, c, 0x07B1))
        return false;
    return call_0464_1B52(m, c, 0x07BA); /* Flush dirty rows. */
}

static void ovl_03b9_0708(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x46);
    bool valid_slot = copy_record_and_check_slot(m, c);
    if (m->status != PR_DOS16_OK)
        return;
    if (!valid_slot && !report_invalid_slot_and_quit(m, c))
        return;
    if (!draw_slot_if_present(m, c))
        return;
    LEAVE_FRAME(m, c, 6);
}

DOS16_HANDLER(pr_check_sprite_slot_and_draw_record_bitmap, 0x0708u, ovl_03b9_0708)
