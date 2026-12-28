/* RES_0802_05CD: open the ECL archive named by far base and extension
 * strings in two far FileRecs. Request a two-byte read through the
 * second into the caller's far header word, without checking the count
 * read. Add 2 to that word and position the first FileRec there.
 * Return AL = 0 if +025D returns zero, 1 after the final I/O check. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_NEAR(025D)
DOS16_CALL_FAR(0AF8, 13E2)
DOS16_CALL_FAR(0AF8, 1410)
DOS16_CALL_FAR(0AF8, 04A9)
DOS16_CALL_FAR(0AF8, 14FB)
DOS16_CALL_FAR(0AF8, 1563)

enum {
    ARG_SECOND_FILE = 6,
    ARG_FIRST_FILE = 0xA,
    ARG_HEADER_WORD = 0xE,
    ARG_EXTENSION = 0x12,
    ARG_BASE = 0x16,

    LOC_RESULT = -1,
    LOC_BASE = -0x2A,
    LOC_EXTENSION = -0x53,
    LOCAL_55 = -0x55, /* UNKNOWN: LOCAL_55 - address passed last to the header read, never read here. GUESS: count read; because it follows the buffer and requested count. */
    LOC_FIRST_PATH = -0x155,
    LOC_DRIVE_TEXT = -0x255,
    LOC_PROMPT = -0x355,
    LOC_SECOND_PATH = -0x455,

    STRING_CAPACITY = 40,
    PROMPT_TABLE = 0x2614,
    PROMPT_STRIDE = 0x1E,
    DRIVE_CHARACTER = 0x547D,
    DISK_PROMPT_MODE = 0x557C,
    COLON_LITERAL = 0x05CB,
};

/* String operations: OVL_007F_0294. Assign/Reset: RES_0802_025D.
 * IOCheck: RES_0802_06E7. Header read and positioning: RES_0802_05CD. */
#define call_tp_str_load  call_0AF8_0B0B
#define call_tp_char_str  call_0AF8_0C3B
#define call_tp_str_cat   call_0AF8_0B98
#define call_tp_assign    call_0AF8_13E2
#define call_tp_reset     call_0AF8_1410
#define call_tp_io_check  call_0AF8_04A9
#define call_read_header  call_0AF8_14FB
#define call_position_file call_0AF8_1563

/* StrStore copies a far string argument into a Pascal string in this frame. */
static bool copy_string_argument(machine *m, cpu *c, int argument, int local,
                                 uint16_t capacity, uint16_t return_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, argument));
    dos16_push_ss_di_offset(m, c, frame_address(c, local));
    push_word_arg(m, c, capacity);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool build_archive_path(machine *m, cpu *c, int path,
                               uint16_t load_ip, uint16_t concat_ip)
{
    dos16_push_ss_di_offset(m, c, frame_address(c, path));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_BASE));
    if (!call_tp_str_load(m, c, load_ip))
        return false;
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_EXTENSION));
    return call_tp_str_cat(m, c, concat_ip);
}

static bool build_disk_prompt(machine *m, cpu *c)
{
    /* RES_0802_0105 documents the prompt as table[selector] + drive + ':'. */
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_PROMPT));
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    c->dx = PROMPT_STRIDE;
    mul16(c, c->dx);
    c->di = c->ax;
    c->di = add16(c, c->di, PROMPT_TABLE);
    push_far_pointer(m, c, c->ds, c->di);
    if (!call_tp_str_load(m, c, 0x0631))
        return false;

    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_DRIVE_TEXT));
    push_byte_arg(m, c, rd8(m, c->ds, DRIVE_CHARACTER));
    if (!call_tp_char_str(m, c, 0x0640))
        return false;
    if (!call_tp_str_cat(m, c, 0x0645))
        return false;
    push_cs_pointer(m, c, COLON_LITERAL);
    return call_tp_str_cat(m, c, 0x064F);
}

static bool open_first_file(machine *m, cpu *c)
{
    if (!build_archive_path(m, c, LOC_FIRST_PATH, 0x060A, 0x0614))
        return false;
    if (!build_disk_prompt(m, c))
        return false;

    push_byte_arg(m, c, rd8(m, c->ds, DISK_PROMPT_MODE));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_FIRST_FILE));
    return call_near_025D(m, c, 0x065C);
}

static bool open_second_file(machine *m, cpu *c)
{
    /* Rebuild the path after +025D, with the second FileRec already pushed. */
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_SECOND_FILE));
    if (!build_archive_path(m, c, LOC_SECOND_PATH, 0x0675, 0x067F))
        return false;
    if (!call_tp_assign(m, c, 0x0684))
        return false;
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_SECOND_FILE));
    push_word_arg(m, c, 1);
    if (!call_tp_reset(m, c, 0x0692))
        return false;
    return call_tp_io_check(m, c, 0x0697);
}

static bool read_archive_header(machine *m, cpu *c)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_SECOND_FILE));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_HEADER_WORD));
    push_word_arg(m, c, 2);
    dos16_push_ss_di_offset(m, c, frame_address(c, LOCAL_55));
    if (!call_read_header(m, c, 0x06AF))
        return false;
    return call_tp_io_check(m, c, 0x06B4);
}

static bool position_first_file(machine *m, cpu *c)
{
    /* Add in 16 bits, then reload and zero-extend the adjusted word for Seek. */
    c->di = les(m, c, c->ss, frame_address(c, ARG_HEADER_WORD));
    wr16(m, c->es, c->di, add16(c, rd16(m, c->es, c->di), 2));
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_FIRST_FILE));
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, ARG_HEADER_WORD), 0);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    if (!call_position_file(m, c, 0x06CF))
        return false;
    return call_tp_io_check(m, c, 0x06D4);
}

static void res_0802_05cd(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x456);
    if (!copy_string_argument(m, c, ARG_BASE, LOC_BASE, STRING_CAPACITY, 0x05E7))
        return;
    if (!copy_string_argument(m, c, ARG_EXTENSION, LOC_EXTENSION, STRING_CAPACITY, 0x05FA))
        return;
    if (!open_first_file(m, c))
        return;

    if (test_al(m, c) == 0) {
        frame_store8(m, c, LOC_RESULT, 0);
    } else {
        if (!open_second_file(m, c))
            return;
        if (!read_archive_header(m, c))
            return;
        if (!position_first_file(m, c))
            return;
        frame_store8(m, c, LOC_RESULT, 1);
    }
    set_al(c, frame_byte(m, c, LOC_RESULT));
    LEAVE_FRAME(m, c, 0x14);
}

DOS16_HANDLER(pr_open_ecl_archive_pair_and_seek_past_header_index, 0x05CDu, res_0802_05cd)
