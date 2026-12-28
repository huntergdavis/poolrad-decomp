/* RES_0802_0040: draw a run through BIOS video services. Byte arguments
 * give column, row, attribute, repeat count and character. Display state
 * selects attribute translation and a possible second page. No result. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0A32, 000B)

enum {
    ARG_CHARACTER = 6,
    ARG_COUNT = 8,
    ARG_ATTRIBUTE = 0xA,
    ARG_ROW = 0xC,
    ARG_COLUMN = 0xE,

    ATTRIBUTE_MAP = 0x25D5,
    DOS_REGISTERS = 0x4A02,
    VIDEO_AL = DOS_REGISTERS,
    VIDEO_AH = DOS_REGISTERS + 1,
    VIDEO_BL = DOS_REGISTERS + 2,
    VIDEO_BH = DOS_REGISTERS + 3,
    VIDEO_CX = DOS_REGISTERS + 4,
    VIDEO_DL = DOS_REGISTERS + 6,
    VIDEO_DH = DOS_REGISTERS + 7,
    SECOND_PAGE = 0x4A1A,
    FIRST_PAGE = 0x4A1B,
    DISPLAY_STATE = 0x4A1E,
};

static bool video_interrupt(machine *m, cpu *c, uint16_t return_ip)
{
    /* Dos.Intr takes interrupt 10h and the far address of the register record. */
    push_byte_arg(m, c, 0x10);
    c->di = DOS_REGISTERS;
    push_far_pointer(m, c, c->ds, c->di);
    return call_0A32_000B(m, c, return_ip);
}

static bool position_cursor(machine *m, cpu *c, uint16_t page_slot, uint16_t return_ip)
{
    wr8(m, c->ds, VIDEO_AH, 2);
    set_al(c, rd8(m, c->ds, page_slot));
    wr8(m, c->ds, VIDEO_BH, get_al(c));
    set_al(c, frame_byte(m, c, ARG_ROW));
    wr8(m, c->ds, VIDEO_DH, get_al(c));
    set_al(c, frame_byte(m, c, ARG_COLUMN));
    wr8(m, c->ds, VIDEO_DL, get_al(c));
    return video_interrupt(m, c, return_ip);
}

static void load_attribute(machine *m, cpu *c, uint16_t page_slot)
{
    /* Only the first write consults the translation map. */
    if (page_slot == FIRST_PAGE) {
        uint8_t state = rd8(m, c->ds, DISPLAY_STATE);
        cmp8(c, state, 0);
        if (state == 0) {
            dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_ATTRIBUTE));
            c->di = c->ax;
            set_al(c, rd8(m, c->ds, (uint16_t)(c->di + ATTRIBUTE_MAP)));
            return;
        }
    }
    set_al(c, frame_byte(m, c, ARG_ATTRIBUTE));
}

static bool write_run(machine *m, cpu *c, uint16_t page_slot, uint16_t return_ip)
{
    wr8(m, c->ds, VIDEO_AH, 9);
    set_al(c, frame_byte(m, c, ARG_CHARACTER));
    wr8(m, c->ds, VIDEO_AL, get_al(c));
    set_al(c, rd8(m, c->ds, page_slot));
    wr8(m, c->ds, VIDEO_BH, get_al(c));
    load_attribute(m, c, page_slot);
    wr8(m, c->ds, VIDEO_BL, get_al(c));
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, ARG_COUNT));
    wr16(m, c->ds, VIDEO_CX, c->ax);
    return video_interrupt(m, c, return_ip);
}

static void res_0802_0040(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!position_cursor(m, c, FIRST_PAGE, 0x0067))
        return;
    if (!write_run(m, c, FIRST_PAGE, 0x00AA))
        return;

    /* Decide whether to repeat from the state after the first write. */
    uint8_t state = rd8(m, c->ds, DISPLAY_STATE);
    cmp8(c, state, 1);
    if (state == 1) {
        if (!position_cursor(m, c, SECOND_PAGE, 0x00D5))
            return;
        if (!write_run(m, c, SECOND_PAGE, 0x0101))
            return;
    }
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_write_bios_character_run_on_selected_pages, 0x0040u, res_0802_0040)
