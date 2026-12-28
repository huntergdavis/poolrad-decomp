/* OVL_0025_1153: Unpack six-bit ECL text into a Pascal string, advancing the
 * script PC. The low bytes of the arguments select the buffer and packed byte
 * count. Skip zero codes; a complete three-byte group yields a fourth code
 * without another input byte. The destination holds at most 255 characters. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(06D3)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)

enum {
    ARG_BUFFER_INDEX = 6,
    ARG_PACKED_COUNT = 8,
    BYTES_CONSUMED = -1,
    CURRENT_BYTE = -3,
    PREVIOUS_BYTE = -4,
    CODE = -5,
    PHASE = -6,
    CHARACTER = -7,
    TEXT_TEMP = -0x107,
    CHAR_TEMP = -0x207,

    SCRIPT_PTR = 0x49DE,
    SCRIPT_PC = 0x49ED,
    SCRIPT_DATA = 0x6700,
    STRING_BUFFERS = 0x6FC8,
    MAX_LENGTH = 0xFF
};

static void select_buffer(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_BUFFER_INDEX));
    c->di = c->ax;
    set_cl(c, 8);
    c->di = shl16(c, c->di, get_cl(c));
}

static void push_buffer_address(machine *m, cpu *c)
{
    select_buffer(m, c);
    c->di = add16(c, c->di, STRING_BUFFERS);
    push_far_pointer(m, c, c->ds, c->di);
}

static void read_packed_byte(machine *m, cpu *c)
{
    wr16(m, c->ds, SCRIPT_PC, inc16(c, rd16(m, c->ds, SCRIPT_PC)));
    set_al(c, frame_byte(m, c, CURRENT_BYTE));
    frame_store8(m, c, PREVIOUS_BYTE, get_al(c));

    c->ax = rd16(m, c->ds, SCRIPT_PC);
    c->di = les(m, c, c->ds, SCRIPT_PTR);
    c->di = add16(c, c->di, c->ax);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + SCRIPT_DATA)));
    frame_store8(m, c, CURRENT_BYTE, get_al(c));
    frame_store8(m, c, BYTES_CONSUMED, inc8(c, frame_byte(m, c, BYTES_CONSUMED)));
}

static void take_high_six(machine *m, cpu *c, int source)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, source));
    c->cx = 2;
    c->ax = shr16(c, c->ax, get_cl(c));
    frame_store8(m, c, CODE, get_al(c));
}

static void take_low_six(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, CURRENT_BYTE));
    set_al(c, and8(c, get_al(c), 0x3F));
    frame_store8(m, c, CODE, get_al(c));
}

/* The middle codes straddle bytes. Store the joined low byte before
 * extracting its top six bits, so the intermediate truncation is visible. */
static void take_split_code(machine *m, cpu *c, uint16_t right, uint16_t left)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, CURRENT_BYTE));
    c->cx = right;
    c->ax = shr16(c, c->ax, get_cl(c));
    c->dx = c->ax;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, PREVIOUS_BYTE));
    c->cx = left;
    c->ax = shl16(c, c->ax, get_cl(c));
    c->ax = add16(c, c->ax, c->dx);
    frame_store8(m, c, CODE, get_al(c));
    take_high_six(m, c, CODE);
}

static bool phase_is(cpu *c, uint8_t phase)
{
    cmp8(c, get_al(c), phase);
    return get_al(c) == phase;
}

static void unpack_code(machine *m, cpu *c)
{
    uint8_t phase = frame_byte(m, c, PHASE);
    cmp8(c, phase, 4);
    if (phase < 4)
        read_packed_byte(m, c);

    set_al(c, frame_byte(m, c, PHASE));
    if (phase_is(c, 1))
        take_high_six(m, c, CURRENT_BYTE);
    else if (phase_is(c, 2))
        take_split_code(m, c, 2, 6);
    else if (phase_is(c, 3))
        take_split_code(m, c, 4, 4);
    else if (phase_is(c, 4))
        take_low_six(m, c);

    phase = frame_byte(m, c, PHASE);
    cmp8(c, phase, 4);
    if (phase < 4)
        frame_store8(m, c, PHASE, inc8(c, frame_byte(m, c, PHASE)));
    else
        frame_store8(m, c, PHASE, 1);
}

/* The loop and the final code use the same calls but different return IPs. */
struct append_returns {
    uint16_t remap, str_load, char_string, concatenate, str_store;
};

static const struct append_returns loop_returns = {0x123C, 0x125B, 0x126A, 0x126F, 0x1289};
static const struct append_returns tail_returns = {0x12A8, 0x12C7, 0x12D6, 0x12DB, 0x12F5};

static bool append_code(machine *m, cpu *c, const struct append_returns *ip)
{
    uint8_t code = frame_byte(m, c, CODE);
    cmp8(c, code, 0);
    if (code == 0)
        return true;

    /* U25_STRING_CORES: remap the code in the pushed low byte, retaining the returned AL. */
    push_byte_arg(m, c, frame_byte(m, c, CODE));
    if (!call_near_06D3(m, c, ip->remap))
        return false;
    frame_store8(m, c, CHARACTER, get_al(c));

    /* Load the current text and form a one-character string in separate temporaries. */
    dos16_push_ss_di_offset(m, c, frame_address(c, TEXT_TEMP));
    push_buffer_address(m, c);
    if (!call_0AF8_0B0B(m, c, ip->str_load))
        return false;
    dos16_push_ss_di_offset(m, c, frame_address(c, CHAR_TEMP));
    push_byte_arg(m, c, frame_byte(m, c, CHARACTER));
    if (!call_0AF8_0C3B(m, c, ip->char_string))
        return false;

    /* Concatenation and the capped store still run when the buffer is full. */
    if (!call_0AF8_0B98(m, c, ip->concatenate))
        return false;
    push_buffer_address(m, c);
    push_word_arg(m, c, MAX_LENGTH);
    return call_0AF8_0B25(m, c, ip->str_store);
}

static void ovl_0025_1153(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x208);
    select_buffer(m, c);
    wr8(m, c->ds, (uint16_t)(c->di + STRING_BUFFERS), 0);
    frame_store8(m, c, BYTES_CONSUMED, 0);
    frame_store8(m, c, PHASE, 1);

    for (;;) {
        set_al(c, frame_byte(m, c, BYTES_CONSUMED));
        uint8_t count = frame_byte(m, c, ARG_PACKED_COUNT);
        cmp8(c, get_al(c), count);
        if (get_al(c) >= count)
            break;

        unpack_code(m, c);
        if (!append_code(m, c, &loop_returns))
            return;
    }

    /* Only phase four has a complete code left after the last input byte. */
    uint8_t phase = frame_byte(m, c, PHASE);
    cmp8(c, phase, 4);
    if (phase == 4) {
        take_low_six(m, c);
        if (!append_code(m, c, &tail_returns))
            return;
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_rec_ecl_unpack_text_dos16, 0x1153u, ovl_0025_1153)
