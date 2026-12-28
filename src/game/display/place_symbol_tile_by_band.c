/* OVL_040C_015D: Select a tile set by the unsigned word at BP+0A and
 * place an item directly (BP+8 byte nonzero, flag at BP+6) or via Move
 * and blit. Both paths pass the bytes at BP+0E and BP+0C sign-extended.
 * A nil tile set skips placement. No separate return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0464, 00FF)
DOS16_CALL_FAR(0AF8, 0919)
DOS16_CALL_FAR(0AF8, 084A)
DOS16_CALL_FAR(0899, 0059)
DOS16_CALL_FAR(0899, 0000)
DOS16_CALL_FAR(0464, 08D4)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(0464, 1951)

enum {
    PR_MASK_FLAGS = 6,      /* Resolved: PR_MASK_FLAGS - flag passed only on the direct path, in the low byte of a pushed AX word */
    USE_DIRECT = 8,
    TILE_NUMBER = 0x0A,
    ITEM = TILE_NUMBER,  /* The band subtraction updates the argument in place. */
    PR_START_ROW_GROUP = 0x0C,   /* Resolved: PR_START_ROW_GROUP - byte sign-extended and pushed after ARG_E for both placements */
    PR_LEFT_INSET = 0x0E,   /* Resolved: PR_LEFT_INSET - byte sign-extended for the first word pushed for placement */
    BAND = -1,
    KEY = -2,
    TILE_SET_SEG = -4,
    TILE_SET_OFF = -6,

    ROW_SIZE = 0x11,
    BITMAP_DATA = 0x17,
    INVALID_TILE_MESSAGE = 0x013A,
    BAND_BASES = 0x2722,
    PR_DST_RECORD_PTR = 0x4A20,  /* Resolved: PR_DST_RECORD_PTR - far object pointer pushed after the tile set on the direct path */
    TILE_SETS = 0x5E3A,
    BLIT_OBJECT = 0x5E4E,
    OUTPUT = 0x8608
};

#define move_bytes call_0AF8_1685
#define blit_bitmap call_0464_1951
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

static bool report_invalid_tile(machine *m, cpu *c)
{
    if (!restore_video_mode(m, c, 0x01CA))
        return false;
    push_output(m, c);
    push_cs_pointer(m, c, INVALID_TILE_MESSAGE);
    if (!finish_error_line(m, c, 0x01DC, 0x01E1, 0x01E6))
        return false;
    return quit_game(m, c, 0x01EE);
}

static bool in_tile_range(cpu *c, uint16_t first, uint16_t last)
{
    cmp16(c, c->ax, first);
    if (c->ax < first)
        return false;
    cmp16(c, c->ax, last);
    return c->ax <= last;
}

static bool select_band(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, TILE_NUMBER);
    if (in_tile_range(c, 1, 0x2D))
        frame_store8(m, c, BAND, 0);
    else if (in_tile_range(c, 0x2E, 0x73))
        frame_store8(m, c, BAND, 1);
    else if (in_tile_range(c, 0x74, 0xB9))
        frame_store8(m, c, BAND, 2);
    else if (in_tile_range(c, 0xBA, 0xFF))
        frame_store8(m, c, BAND, 3);
    else if (in_tile_range(c, 0x100, 0x11E))
        frame_store8(m, c, BAND, 4);
    else {
        cmp16(c, c->ax, 0);
        if (c->ax == 0 || in_tile_range(c, 0x11F, 0x7FFF))
            return report_invalid_tile(m, c);
        /* 0x8000..0xFFFF leave the previous stack byte in BAND. */
    }
    return true;
}

static void push_placement_words(machine *m, cpu *c)
{
    set_al(c, frame_byte(m, c, PR_LEFT_INSET));
    cbw(c);
    push16(m, c, c->ax);
    set_al(c, frame_byte(m, c, PR_START_ROW_GROUP));
    cbw(c);
    push16(m, c, c->ax);
}

static bool place_directly(machine *m, cpu *c)
{
    push_placement_words(m, c);
    /* The low item byte and the flag both keep AH from sign-extending ARG_C. */
    push_byte_arg(m, c, frame_byte(m, c, ITEM));
    push_byte_arg(m, c, frame_byte(m, c, PR_MASK_FLAGS));
    index_tile_set(m, c, BAND);
    push_far_pointer_at(m, c, c->ds, (uint16_t)(c->di + TILE_SETS));
    push_far_pointer_at(m, c, c->ds, PR_DST_RECORD_PTR);
    /* Resolved: compose_indexed_bitmap_tile_and_mark_dirty_rows - takes both objects, flag, item and placement words; no result tested */
    return call_0464_08D4(m, c, 0x024E);
}

static bool copy_and_blit(machine *m, cpu *c)
{
    index_tile_set(m, c, BAND);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + TILE_SETS));
    frame_store16(m, c, TILE_SET_OFF, c->di);
    frame_store16(m, c, TILE_SET_SEG, c->es);

    /* Only the low word of the unsigned item * row size advances the source. */
    c->ax = frame_word(m, c, ITEM);
    c->di = les(m, c, c->ss, frame_address(c, TILE_SET_OFF));
    mul16(c, rd16(m, c->es, (uint16_t)(c->di + ROW_SIZE)));
    c->di = les(m, c, c->ss, frame_address(c, TILE_SET_OFF));
    c->di = add16(c, c->di, c->ax);
    c->di = add16(c, c->di, BITMAP_DATA);
    push_far_pointer(m, c, c->es, c->di);

    /* Copy one row to the blit object, rereading its length after the pushes. */
    c->di = les(m, c, c->ds, BLIT_OBJECT);
    c->di = add16(c, c->di, BITMAP_DATA);
    push_far_pointer(m, c, c->es, c->di);
    c->di = les(m, c, c->ss, frame_address(c, TILE_SET_OFF));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + ROW_SIZE)));
    if (!move_bytes(m, c, 0x0290))
        return false;

    push_placement_words(m, c);
    push_far_pointer_at(m, c, c->ds, BLIT_OBJECT);
    return blit_bitmap(m, c, 0x02A7);
}

static bool place_tile(machine *m, cpu *c)
{
    if (tile_set_is_nil(m, c, BAND))
        return true;

    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BAND));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->ax = rd16(m, c->ds, (uint16_t)(c->di + BAND_BASES));
    frame_store16(m, c, ITEM, sub16(c, frame_word(m, c, TILE_NUMBER), c->ax));

    uint8_t direct = frame_byte(m, c, USE_DIRECT);
    cmp8(c, direct, 0);
    if (direct != 0)
        return place_directly(m, c);
    return copy_and_blit(m, c);
}

static void ovl_040c_015d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (!select_band(m, c) || !place_tile(m, c))
        return;
    LEAVE_FRAME(m, c, 0x0A);
}

DOS16_HANDLER(pr_place_symbol_tile_by_band, 0x015Du, ovl_040c_015d)
