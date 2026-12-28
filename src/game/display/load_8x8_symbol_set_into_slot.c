/* OVL_040C_003B: Load an 8x8 symbol set for the slot byte at BP+6,
 * using the disk byte at BP+8. Slots outside the CS set are ignored.
 * The loaded far pointer goes in the slot; a nil pointer leads to QUIT. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:5376 - byte formatted with width 1 for the file name */

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0464, 0111)
DOS16_CALL_FAR(0464, 00FF)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0899, 0104)

enum {
    SLOT = 6,
    DISK = 8,
    NUMBER_TEXT = -2,
    DISK_TEXT = -6,
    KEY = -8,
    STRING_BUFFER = -0x108,

    SLOT_SET = 0,
    NAME_PREFIX = 0x20,
    LOAD_ERROR = 0x25,
    DISK_PREFIX = 0x39,
    TILE_SETS = 0x5E3A,
    OUTPUT = 0x8608
};

#define set_membership call_0AF8_0DC0
#define format_number call_0AF8_1366
#define str_load call_0AF8_0B0B
#define load_bitmap_block call_0464_0111
#define restore_video_mode call_0464_00FF
#define write_string call_0AF8_0919
#define write_line call_0AF8_084A
#define read_key call_0899_0059
#define quit_game call_0899_0000

static void index_tile_set(machine *m, cpu *c, int slot)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, slot));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
}

static bool tile_set_is_nil(machine *m, cpu *c, int slot)
{
    index_tile_set(m, c, slot);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + TILE_SETS));
    c->ax = or16(c, c->ax, rd16(m, c->ds, (uint16_t)(c->di + TILE_SETS + 2)));
    return c->ax == 0;
}

static void push_output(machine *m, cpu *c)
{
    c->di = OUTPUT;
    push_far_pointer(m, c, c->ds, c->di);
}

/* Finish Write(Output, string, 0), then Writeln and save ReadKey's AL. */
static bool finish_error_line(machine *m, cpu *c, uint16_t write_ip,
                              uint16_t writeln_ip, uint16_t read_ip)
{
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    if (!write_string(m, c, write_ip))
        return false;
    if (!write_line(m, c, writeln_ip))
        return false;
    if (!read_key(m, c, read_ip))
        return false;
    frame_store8(m, c, KEY, get_al(c));
    return true;
}

/* Str receives the zero-extended number in two words, then zero, the
 * destination address and the width. AX already holds the unsigned byte. */
static bool format_ax(machine *m, cpu *c, int destination, uint16_t width, uint16_t return_ip)
{
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    dos16_push_ss_di_offset(m, c, frame_address(c, destination));
    push_word_arg(m, c, width);
    return format_number(m, c, return_ip);
}

static bool prepare_name(machine *m, cpu *c)
{
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    if (!format_ax(m, c, NUMBER_TEXT, 1, 0x006F))
        return false;
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, DISK));
    if (!format_ax(m, c, DISK_TEXT, 3, 0x0089))
        return false;

    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, STRING_BUFFER),
                                              NAME_PREFIX, 0x0099, str_load))
        return false;
    dos16_push_ss_di_offset(m, c, frame_address(c, NUMBER_TEXT));
    /* Resolved: SYSTEM.StrCat - takes a far string address; no scalar result tested.
     * Earlier guess: appends to the loaded string; because successive calls supply the
     * parts of the error line before a single Write. */
    return call_0AF8_0B98(m, c, 0x00A3);
}

static bool load_slot(machine *m, cpu *c)
{
    /* Disk, kind and size code retain AH. Pass the slot's address, not its contents. */
    push_byte_arg(m, c, frame_byte(m, c, DISK));
    PUSH_BYTE_ARGS(m, c, 1, 0x0D);
    index_tile_set(m, c, SLOT);
    c->di = add16(c, c->di, TILE_SETS);
    push_far_pointer(m, c, c->ds, c->di);
    return load_bitmap_block(m, c, 0x00C3);
}

static bool report_load_error(machine *m, cpu *c)
{
    if (!restore_video_mode(m, c, 0x00DD))
        return false;

    push_output(m, c);
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_address(c, STRING_BUFFER),
                                              LOAD_ERROR, 0x00F2, str_load))
        return false;
    dos16_push_ss_di_offset(m, c, frame_address(c, NUMBER_TEXT));
    if (!call_0AF8_0B98(m, c, 0x00FC))
        return false;
    push_cs_pointer(m, c, DISK_PREFIX);
    if (!call_0AF8_0B98(m, c, 0x0106))
        return false;
    dos16_push_ss_di_offset(m, c, frame_address(c, DISK_TEXT));
    if (!call_0AF8_0B98(m, c, 0x0110))
        return false;

    if (!finish_error_line(m, c, 0x0118, 0x011D, 0x0122))
        return false;
    if (!restore_video_mode(m, c, 0x012A))
        return false;
    return quit_game(m, c, 0x012F);
}

static bool load_symbol_set(machine *m, cpu *c)
{
    push_byte_arg(m, c, frame_byte(m, c, SLOT));
    push_cs_pointer(m, c, SLOT_SET);
    if (!set_membership(m, c, 0x0050))
        return false;
    /* FLAGS: SYSTEM IN returns membership through ZF, not a value in AL. */
    if (flag_z(c))
        return true;

    if (!prepare_name(m, c) || !load_slot(m, c))
        return false;
    if (tile_set_is_nil(m, c, SLOT) && !report_load_error(m, c))
        return false;

    /* Resolved: return_without_key_poll - no stack arguments or result test; follows a successful load */
    return call_0899_0104(m, c, 0x0134);
}

static void ovl_040c_003b(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x108);
    if (!load_symbol_set(m, c))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_load_8x8_symbol_set_into_slot, 0x003Bu, ovl_040c_003b)
