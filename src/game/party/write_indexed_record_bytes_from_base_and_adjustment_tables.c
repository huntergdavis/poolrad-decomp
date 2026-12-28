/* OVL_009B_0329: Combine signed and unsigned table bytes in the far record
 * at BP+6. Store zero on underflow; otherwise store the low byte of the sum
 * and adjust it for indices below six. Start at one, ending when the live
 * index byte equals eight. Output is relative to record +76. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:3D3B - signed byte added to the unsigned base or tested for underflow */

enum {
    ARG_RECORD = 6,
    OUTPUT_INDEX = -1,
    RECORD_SEG = -3,
    RECORD_OFF = -5,

    PR_CHARACTER_DEXTERITY = 0x13, /* Resolved: PR_CHARACTER_DEXTERITY - Character Dexterity byte selects the five-byte adjustment table row. */
    PR_CHARACTER_RACE = 0x2E, /* Resolved: PR_CHARACTER_RACE - Character race-selection code as signed row index. */
    PR_CHARACTER_LEVEL_DISPLAY_SLOT_6 = 0x9C, /* Resolved: PR_CHARACTER_LEVEL_DISPLAY_SLOT_6 - Character level-display slot 6 indexes the base row for U9B's derived array. */
    PR_CHARACTER_DERIVED_BYTES_BASE = 0x76, /* Resolved: PR_CHARACTER_DERIVED_BYTES_BASE - Character derived table outputs at C+76h+i for one-based i=1..8. */
    PR_INDEXED_RECORD_BASE_TABLE = 0x3CF3, /* Resolved: PR_INDEXED_RECORD_BASE_TABLE - unsigned base byte for each output index */
    PR_INDEXED_RECORD_ADJUSTMENT_TABLE = 0x3D4E  /* Resolved: PR_INDEXED_RECORD_ADJUSTMENT_TABLE - signed adjustment byte for indices below six */
};

/* DI = signed row byte * 8 + zero-extended index. Reload the cached pointer each time. */
static void index_eight_byte_row(machine *m, cpu *c, uint16_t row_field)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, OUTPUT_INDEX));
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_OFF), row_field);
    cbw(c);
    c->di = c->ax;
    set_cl(c, 3);
    c->di = shl16(c, c->di, get_cl(c));
    c->di = add16(c, c->di, c->dx);
}

static void read_unsigned_base(machine *m, cpu *c)
{
    index_eight_byte_row(m, c, PR_CHARACTER_LEVEL_DISPLAY_SLOT_6);
    dos16_zero_extend_byte_ax(c, rd8(m, c->ds, (uint16_t)(c->di + PR_INDEXED_RECORD_BASE_TABLE)));
}

static void read_signed_addend(machine *m, cpu *c)
{
    index_eight_byte_row(m, c, PR_CHARACTER_RACE);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + PR_THIEF_SKILL_RACE_MODIFIERS)));
    cbw(c);
}

static bool sum_underflows(machine *m, cpu *c)
{
    index_eight_byte_row(m, c, PR_CHARACTER_RACE);
    uint8_t addend = rd8(m, c->ds, (uint16_t)(c->di + PR_THIEF_SKILL_RACE_MODIFIERS));
    cmp8(c, addend, 0);
    if ((int8_t)addend >= 0)
        return false;

    /* Only a negative entry needs the magnitude check. Read the base first. */
    read_unsigned_base(m, c);
    c->bx = c->ax;
    read_signed_addend(m, c);
    cwd(c);
    c->ax = xor16(c, c->ax, c->dx);
    c->ax = sub16(c, c->ax, c->dx);
    cmp16(c, c->ax, c->bx);
    return (int16_t)c->ax > (int16_t)c->bx;
}

static void locate_output(machine *m, cpu *c)
{
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, OUTPUT_INDEX));
    c->di = les(m, c, c->ss, frame_address(c, RECORD_OFF));
    c->di = add16(c, c->di, c->ax);
}

static void store_low_byte(machine *m, cpu *c)
{
    set_dl(c, get_al(c));
    locate_output(m, c);
    wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_DERIVED_BYTES_BASE), get_dl(c));
}

static void adjust_output(machine *m, cpu *c)
{
    /* Unlike the eight-byte rows, the five-byte row number is unsigned. */
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, OUTPUT_INDEX));
    c->dx = c->ax;
    dos16_les_di_read_al(m, c, c->ss, frame_address(c, RECORD_OFF), PR_CHARACTER_DEXTERITY);
    clear_ah(c);
    c->di = c->ax;
    c->si = c->di;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    c->di = add16(c, c->di, c->si);
    c->di = add16(c, c->di, c->dx);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + PR_INDEXED_RECORD_ADJUSTMENT_TABLE)));
    cbw(c);
    c->dx = c->ax;

    locate_output(m, c);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_DERIVED_BYTES_BASE)));
    c->ax = add16(c, c->ax, c->dx);
    store_low_byte(m, c);
}

static void update_output(machine *m, cpu *c)
{
    if (sum_underflows(m, c)) {
        locate_output(m, c);
        wr8(m, c->es, (uint16_t)(c->di + PR_CHARACTER_DERIVED_BYTES_BASE), 0);
        return;
    }

    read_signed_addend(m, c);
    c->bx = c->ax;
    read_unsigned_base(m, c);
    c->ax = add16(c, c->ax, c->bx);
    store_low_byte(m, c);

    uint8_t index = frame_byte(m, c, OUTPUT_INDEX);
    cmp8(c, index, 6);
    if (index < 6)
        adjust_output(m, c);
}

static void ovl_009b_0329(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    c->di = les(m, c, c->ss, frame_address(c, ARG_RECORD));
    frame_store16(m, c, RECORD_OFF, c->di);
    frame_store16(m, c, RECORD_SEG, c->es);

    frame_store8(m, c, OUTPUT_INDEX, 1);
    for (;;) {
        update_output(m, c);
        uint8_t index = frame_byte(m, c, OUTPUT_INDEX);
        cmp8(c, index, 8);
        if (index == 8)
            break;
        frame_store8(m, c, OUTPUT_INDEX, inc8(c, frame_byte(m, c, OUTPUT_INDEX)));
    }
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_write_indexed_record_bytes_from_base_and_adjustment_tables, 0x0329u, ovl_009b_0329)
