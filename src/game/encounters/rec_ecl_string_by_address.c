/* OVL_0025_12FB: Load a Pascal string from the ECL address word at BP+6
 * into the buffer selected by the low byte at BP+8. Append low bytes until
 * a zero word (classes 0..2) or a zero script byte (class 3); the index wraps.
 * Address 6B00h copies the live member's Pascal string. Class 4 leaves an empty buffer. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(06FB)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)

enum {
    ECL_ADDRESS = 6,
    BUFFER_INDEX = 8,
    ADDRESS_CLASS = -1,
    SOURCE_INDEX = -2,
    BUFFER_COPY = -0x102,
    CHARACTER_STRING = -0x202,
    STRING_BUFFERS = 0x6FC8,
    MAX_LENGTH = 0xFF,
    MEMBER_STRING_ADDRESS = 0x6B00,

    WINDOW_0_PTR = 0x49D2,
    WINDOW_1_PTR = 0x49D6,
    WINDOW_2_PTR = 0x49DA,
    SCRIPT_PTR = 0x49DE,
    WINDOW_0_BIAS = 0x6E00,
    WINDOW_1_BIAS = 0x2A00,
    WINDOW_2_BIAS = -0x2E00,
    SCRIPT_BIAS = 0x6700
};

/* Each original loop uses its own return IPs for the same four SYSTEM calls. */
typedef struct {
    uint16_t pointer_slot;
    int bias;
    bool word_cells;
    uint16_t after_load, after_character, after_concat, after_store;
} string_source;

static const string_source window_0 = {
    WINDOW_0_PTR, WINDOW_0_BIAS, true, 0x135B, 0x137C, 0x1381, 0x139B
};
static const string_source window_1 = {
    WINDOW_1_PTR, WINDOW_1_BIAS, true, 0x1407, 0x1428, 0x142D, 0x1447
};
static const string_source window_2 = {
    WINDOW_2_PTR, WINDOW_2_BIAS, true, 0x1487, 0x14A8, 0x14AD, 0x14C7
};
static const string_source script = {
    SCRIPT_PTR, SCRIPT_BIAS, false, 0x1504, 0x1523, 0x1528, 0x1542
};

/* U25 +06FB takes the address word and returns its class in AL. */
static bool classify_address(machine *m, cpu *c, uint16_t return_ip)
{
    push_frame_word(m, c, ECL_ADDRESS);
    if (!call_near_06FB(m, c, return_ip))
        return false;
    frame_store8(m, c, ADDRESS_CLASS, get_al(c));
    return true;
}

static bool class_is(cpu *c, uint8_t address_class)
{
    cmp8(c, get_al(c), address_class);
    return get_al(c) == address_class;
}

/* Each buffer occupies 256 bytes, including its length byte. */
static void select_buffer(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BUFFER_INDEX));
    c->di = c->ax;
    set_cl(c, 8);
    c->di = shl16(c, c->di, get_cl(c));
}

static void push_buffer_pointer(machine *m, cpu *c)
{
    select_buffer(m, c);
    c->di = add16(c, c->di, STRING_BUFFERS);
    push_far_pointer(m, c, c->ds, c->di);
}

static bool store_buffer(machine *m, cpu *c, uint16_t return_ip)
{
    push_buffer_pointer(m, c);
    push_word_arg(m, c, MAX_LENGTH);
    return call_0AF8_0B25(m, c, return_ip);
}

/* Leave ES:DI at the indexed cell before displacement, as the caller pushes AX whole. */
static uint16_t source_offset(machine *m, cpu *c, const string_source *source)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, SOURCE_INDEX));
    c->ax = add16(c, c->ax, frame_word(m, c, ECL_ADDRESS));
    if (source->word_cells)
        c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ds, source->pointer_slot);
    c->di = add16(c, c->di, c->ax);
    return (uint16_t)(c->di + source->bias);
}

static bool at_terminator(machine *m, cpu *c, const string_source *source)
{
    uint16_t offset = source_offset(m, c, source);
    if (source->word_cells) {
        uint16_t word = rd16(m, c->es, offset);
        cmp16(c, word, 0);
        return word == 0;
    }
    uint8_t byte = rd8(m, c->es, offset);
    cmp8(c, byte, 0);
    return byte == 0;
}

static bool append_character(machine *m, cpu *c, const string_source *source)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, BUFFER_COPY));
    push_buffer_pointer(m, c);
    if (!call_0AF8_0B0B(m, c, source->after_load))
        return false;

    /* After StrLoad, recompute the source and read just its low byte, even if zero. */
    dos16_push_ss_di_offset(m, c, frame_address(c, CHARACTER_STRING));
    uint16_t offset = source_offset(m, c, source);
    push_byte_arg(m, c, rd8(m, c->es, offset));
    if (!call_0AF8_0C3B(m, c, source->after_character))
        return false;
    if (!call_0AF8_0B98(m, c, source->after_concat))
        return false;
    return store_buffer(m, c, source->after_store);
}

static bool read_string(machine *m, cpu *c, const string_source *source)
{
    /* A full destination does not stop the scan. The byte index can wrap. */
    while (!at_terminator(m, c, source)) {
        if (!append_character(m, c, source))
            return false;
        frame_store8(m, c, SOURCE_INDEX, inc8(c, frame_byte(m, c, SOURCE_INDEX)));
    }
    return true;
}

static bool load_string_by_class(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, ADDRESS_CLASS));
    if (class_is(c, 0))
        return read_string(m, c, &window_0);

    if (class_is(c, 1)) {
        uint16_t address = frame_word(m, c, ECL_ADDRESS);
        cmp16(c, address, MEMBER_STRING_ADDRESS);
        if (address != MEMBER_STRING_ADDRESS)
            return read_string(m, c, &window_1);

        dos16_les_di_push_pointer(m, c, c->ds, PR_LIVE_MEMBER_PTR);
        return store_buffer(m, c, 0x13D1);
    }

    if (class_is(c, 2))
        return read_string(m, c, &window_2);
    if (class_is(c, 3))
        return read_string(m, c, &script);
    return true;
}

static void ovl_0025_12fb(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x202);
    if (!classify_address(m, c, 0x1309))
        return;

    /* Clearing the length uses a displacement, not the flag-setting pointer addition. */
    select_buffer(m, c);
    wr8(m, c->ds, (uint16_t)(c->di + STRING_BUFFERS), 0);
    frame_store8(m, c, SOURCE_INDEX, 0);
    if (!load_string_by_class(m, c))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_rec_ecl_string_by_address_dos16, 0x12FBu, ovl_0025_12fb)
