/* OVL_0033_08A4: classify the grid byte at DS:465A; no stack arguments.
 * The first match supplies the flags, otherwise the old byte at BP-2 does.
 * If bit 7 is set and window 0's word at +0366 is 00FF, replace bit 7
 * with bit 0. Return the resulting byte in AL, preserving AH. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

enum {
    RESULT = -1,
    CLASS_FLAGS = -2,
    GRID_CLASS = 0x465A,
    WINDOW_0_PTR = 0x49D2,
    FIELD_366 = 0x366, /* UNKNOWN: FIELD_366 - window 0 word tested for 0x00FF when bit 7 is set */
};

static bool class_is(cpu *c, uint8_t value)
{
    cmp8(c, get_al(c), value);
    return get_al(c) == value;
}

/* Both bounds are unsigned and inclusive. Below the lower bound the
 * original skips the upper comparison, including its flag changes. */
static bool class_in(cpu *c, uint8_t first, uint8_t last)
{
    cmp8(c, get_al(c), first);
    if (get_al(c) < first)
        return false;
    cmp8(c, get_al(c), last);
    return get_al(c) <= last;
}

static void select_class_flags(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, GRID_CLASS));

    /* The ranges overlap: 7C gets 08 before 09, and F5 gets 20 before 80. */
    if (class_in(c, 0x01, 0x02) || class_in(c, 0x28, 0x29) ||
        class_in(c, 0x4F, 0x56) || class_in(c, 0x5B, 0x5C) ||
        class_is(c, 0x2B) || class_is(c, 0xF1))
        frame_store8(m, c, CLASS_FLAGS, 0x01);
    else if (class_in(c, 0xA8, 0xB1))
        frame_store8(m, c, CLASS_FLAGS, 0x21);
    else if (class_is(c, 0xB9) || class_in(c, 0xBC, 0xC0))
        frame_store8(m, c, CLASS_FLAGS, 0x11);
    else if (class_in(c, 0x03, 0x04) || class_in(c, 0x06, 0x07) ||
             class_in(c, 0x08, 0x09) || class_in(c, 0x13, 0x15) ||
             class_in(c, 0x17, 0x19))
        frame_store8(m, c, CLASS_FLAGS, 0x03);
    else if (class_in(c, 0x03, 0x04) || class_is(c, 0x07) ||
             class_in(c, 0x0A, 0x12) || class_is(c, 0x16) ||
             class_in(c, 0x1A, 0x24) || class_in(c, 0xC9, 0xD0))
        frame_store8(m, c, CLASS_FLAGS, 0x02);
    else if (class_in(c, 0xD1, 0xD5))
        frame_store8(m, c, CLASS_FLAGS, 0x12);
    else if (class_is(c, 0x25) || class_is(c, 0x39) || class_is(c, 0x40) ||
             class_in(c, 0x9A, 0x9E) || class_in(c, 0xA4, 0xA5) ||
             class_is(c, 0xB4) || class_is(c, 0xF3) || class_in(c, 0xEF, 0xF0) ||
             class_is(c, 0xFA) || class_is(c, 0xFC))
        frame_store8(m, c, CLASS_FLAGS, 0x04);
    else if (class_in(c, 0x27, 0x2C) || class_is(c, 0x99) || class_is(c, 0x9F))
        frame_store8(m, c, CLASS_FLAGS, 0x05);
    else if (class_in(c, 0x2D, 0x2E) || class_in(c, 0x33, 0x38) ||
             class_in(c, 0x43, 0x4D) || class_in(c, 0x5D, 0x61))
        frame_store8(m, c, CLASS_FLAGS, 0x44);
    else if (class_in(c, 0xB5, 0xB8) || class_is(c, 0xBA) || class_in(c, 0xC1, 0xC8))
        frame_store8(m, c, CLASS_FLAGS, 0x14);
    else if (class_in(c, 0x2F, 0x32) || class_in(c, 0x62, 0x65) || class_is(c, 0xF2))
        frame_store8(m, c, CLASS_FLAGS, 0x40);
    else if (class_is(c, 0x26))
        frame_store8(m, c, CLASS_FLAGS, 0x41);
    else if (class_in(c, 0xB2, 0xB3))
        frame_store8(m, c, CLASS_FLAGS, 0x60);
    else if (class_in(c, 0x3A, 0x3C) || class_in(c, 0x41, 0x42))
        frame_store8(m, c, CLASS_FLAGS, 0x48);
    else if (class_in(c, 0x3D, 0x3F) || class_in(c, 0x79, 0x7C) ||
             class_in(c, 0x87, 0x89) || class_is(c, 0x8B) || class_is(c, 0x8D) ||
             class_in(c, 0x90, 0x93) || class_is(c, 0x95) || class_in(c, 0x97, 0x98) ||
             class_in(c, 0xA0, 0xA2) || class_in(c, 0xA6, 0xA7) ||
             class_in(c, 0xD6, 0xD8) || class_is(c, 0xEE))
        frame_store8(m, c, CLASS_FLAGS, 0x08);
    else if (class_in(c, 0x57, 0x5A) || class_is(c, 0xA3) || class_is(c, 0xE0))
        frame_store8(m, c, CLASS_FLAGS, 0x88);
    else if (class_is(c, 0x7D) || class_is(c, 0x7C) || class_is(c, 0x8A) ||
             class_is(c, 0x8C) || class_is(c, 0x8E) || class_is(c, 0x8F) ||
             class_is(c, 0x94) || class_is(c, 0x96))
        frame_store8(m, c, CLASS_FLAGS, 0x09);
    else if (class_in(c, 0x7E, 0x85) || class_in(c, 0xE5, 0xE7))
        frame_store8(m, c, CLASS_FLAGS, 0x28);
    else if (class_in(c, 0xD9, 0xDF))
        frame_store8(m, c, CLASS_FLAGS, 0x18);
    else if (class_is(c, 0x4E) || class_is(c, 0xF5) || class_in(c, 0xE8, 0xE9))
        frame_store8(m, c, CLASS_FLAGS, 0x20);
    else if (class_is(c, 0x6D) || class_in(c, 0xF4, 0xF6))
        frame_store8(m, c, CLASS_FLAGS, 0x80);
    else if (class_in(c, 0x6E, 0x71) || class_in(c, 0x73, 0x78))
        frame_store8(m, c, CLASS_FLAGS, 0x81);
    else if (class_in(c, 0x66, 0x6C) || class_is(c, 0x72))
        frame_store8(m, c, CLASS_FLAGS, 0x90);
    else if (class_in(c, 0xE1, 0xE4) || class_in(c, 0xEA, 0xED))
        frame_store8(m, c, CLASS_FLAGS, 0xA0);
    /* No default write: an unmatched class leaves the stack byte live. */
}

static void adjust_high_bit(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CLASS_FLAGS));
    set_al(c, and8(c, get_al(c), 0x80));
    if (test_al(m, c) == 0)
        return;

    c->di = les(m, c, c->ds, WINDOW_0_PTR);
    uint16_t window_word = rd16(m, c->es, (uint16_t)(c->di + FIELD_366));
    cmp16(c, window_word, 0x00FF);
    if (window_word != 0x00FF)
        return;

    /* The subtraction and the OR each write the frame byte. */
    frame_store8(m, c, CLASS_FLAGS, sub8(c, frame_byte(m, c, CLASS_FLAGS), 0x80));
    set_al(c, frame_byte(m, c, CLASS_FLAGS));
    set_al(c, or8(c, get_al(c), 1));
    frame_store8(m, c, CLASS_FLAGS, get_al(c));
}

static void ovl_0033_08a4(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    select_class_flags(m, c);
    adjust_high_bit(m, c);
    set_al(c, frame_byte(m, c, CLASS_FLAGS));
    frame_store8(m, c, RESULT, get_al(c));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_classify_grid_class_byte_into_generation_flags, 0x08A4u, ovl_0033_08a4)
