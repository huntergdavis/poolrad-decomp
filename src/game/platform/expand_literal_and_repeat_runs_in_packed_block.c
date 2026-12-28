/* RES_0802_050F: expand a packed block through SYSTEM.Move and FillChar.
 * The four far addresses above the far return refer to the output size
 * (unused), packed size, output pointer and packed pointer, in that order.
 * Returns far dropping 16 bytes; no output bound check. Outside calls are
 * callbacks; no port I/O, device latches or timing are modeled. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1685)   /* SYSTEM.Move */
DOS16_CALL_FAR(0AF8, 16A8)   /* SYSTEM.FillChar */

enum {
    PACKED_SIZE = 10, OUTPUT_POINTER = 14, PACKED_POINTER = 18,
    INPUT_INDEX = -2, OUTPUT_INDEX = -4, CONTROL = -5
};

/* Each use dereferences the pointer variable again, then adds AX to
 * the offset only. A previous output write may have changed the pointer. */
static void buffer_address(machine *m, cpu *c, int slot)
{
    c->di = les(m, c, c->ss, frame_address(c, slot));
    c->di = les(m, c, c->es, c->di);
    c->di = add16(c, c->di, c->ax);
}

static void push_destination(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, OUTPUT_INDEX);
    buffer_address(m, c, OUTPUT_POINTER);
    push_far_pointer(m, c, c->es, c->di);
}

static void load_control(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CONTROL));
    cbw(c);
}

static void advance(machine *m, cpu *c, int index, uint16_t count)
{
    frame_store16(m, c, index, add16(c, frame_word(m, c, index), count));
}

/* 0..126: copy control + 1 bytes following the control. */
static bool copy_literals(machine *m, cpu *c)
{
    c->ax = inc16(c, frame_word(m, c, INPUT_INDEX));
    buffer_address(m, c, PACKED_POINTER);
    push_far_pointer(m, c, c->es, c->di);
    push_destination(m, c);
    load_control(m, c);
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    if (!call_0AF8_1685(m, c, 0x0561))
        return false;

    /* The two advances each use their own post-call control read. */
    load_control(m, c);
    c->ax = inc16(c, c->ax);
    c->ax = inc16(c, c->ax);
    advance(m, c, INPUT_INDEX, c->ax);
    load_control(m, c);
    c->ax = inc16(c, c->ax);
    advance(m, c, OUTPUT_INDEX, c->ax);
    return true;
}

/* -127..-1: replace the local control with its magnitude, then fill
 * that many bytes with the single byte following the control. */
static bool repeat_byte(machine *m, cpu *c)
{
    load_control(m, c);
    c->ax = sub16(c, 0, c->ax);
    frame_store8(m, c, CONTROL, get_al(c));
    push_destination(m, c);
    load_control(m, c);
    push16(m, c, c->ax);
    c->ax = inc16(c, frame_word(m, c, INPUT_INDEX));
    buffer_address(m, c, PACKED_POINTER);
    push_al(m, c, rd8(m, c->es, c->di));
    if (!call_0AF8_16A8(m, c, 0x05AC))
        return false;

    advance(m, c, INPUT_INDEX, 2);
    load_control(m, c);
    advance(m, c, OUTPUT_INDEX, c->ax);
    return true;
}

static bool decode_run(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, INPUT_INDEX);
    buffer_address(m, c, PACKED_POINTER);
    set_al(c, rd8(m, c->es, c->di));
    frame_store8(m, c, CONTROL, get_al(c));
    set_al(c, frame_byte(m, c, CONTROL));
    int8_t control = (int8_t)get_al(c);
    cmp8(c, get_al(c), 0);
    if (control >= 0) {
        cmp8(c, get_al(c), 0x7E);
        if (control <= 126)
            return copy_literals(m, c);
    }
    cmp8(c, get_al(c), 0x81);
    if (control >= -127) {
        cmp8(c, get_al(c), 0xFF);
        if (control <= -1)
            return repeat_byte(m, c);
    }
    /* 7F and 80 advance neither index. With unchanged input and a larger
     * packed size the original loops forever; there is no synthetic exit. */
    return true;
}

static void expand_block(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, INPUT_INDEX, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    frame_store16(m, c, OUTPUT_INDEX, c->ax);

    /* Even a zero packed length gets one control before the first test. */
    uint16_t size;
    do {
        if (!decode_run(m, c))
            return;
        c->ax = frame_word(m, c, INPUT_INDEX);
        c->di = les(m, c, c->ss, frame_address(c, PACKED_SIZE));
        size = rd16(m, c->es, c->di);
        cmp16(c, c->ax, size);
    } while (c->ax < size);
    LEAVE_FRAME(m, c, 16);
}

DOS16_HANDLER(pr_expand_literal_and_repeat_runs_in_packed_block, 0x050F, expand_block)
