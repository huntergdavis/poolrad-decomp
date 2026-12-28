/* OVL_0086_3413: Install 69 relocated U86 far procedure pointers and
 * initialize the associated state. No arguments; no procedure is called.
 * Returns the last installed address in DX:AX (offset 0x015B). */
#include "dos16.h"
#include "ds_names.h"

/* DS:6DB5 - word cleared after the two flags. */
/* DS:6DB7 - word cleared immediately after DS:6DB5. */
/* DS:6821 - byte set to one before filling the table. */

enum {
    U86_PROC_0034 = 0x6B84,
    PROCEDURE_TABLE = 0x6B88,
    U86_PROC_015B = 0x6988,
    FIRST_TABLE_FIXUP = 0x343E,
    FIXUP_STRIDE = 13,

    REMOVAL_FLAG = 0x681F,
    CLASS_VALUE_OVERRIDE = 0x6DBF, /* OVL_0086_0729 uses six when this byte is nonzero. */
};

/* U86 public entry offsets in slot order. Several slots use the same entry. */
static const uint16_t entry_offsets[] = {
    0x0057, 0x005C, 0x0061, 0x0066, 0x006B, 0x0070, 0x0070, 0x0075,
    0x007A, 0x007F, 0x006B, 0x0084, 0x0089, 0x008E, 0x0093, 0x0070,
    0x0070, 0x006B, 0x0098, 0x009D, 0x00A2, 0x006B, 0x00A7, 0x00AC,
    0x00B1, 0x00B6, 0x00BB, 0x00C0, 0x006B, 0x00C5, 0x00CA, 0x00CF,
    0x00D4, 0x00D9, 0x00DE, 0x00E3, 0x00E8, 0x00ED, 0x00F2, 0x00F7,
    0x00FC, 0x0101, 0x004D, 0x0106, 0x010B, 0x00FC, 0x0110, 0x0115,
    0x00A7, 0x00C5, 0x011A, 0x0070, 0x0070, 0x0070, 0x011F, 0x0124,
    0x0129, 0x012E, 0x0133, 0x0138, 0x013D, 0x0142, 0x0147, 0x0110,
    0x014C, 0x0151, 0x0156,
};

static void install_procedure(machine *m, cpu *c, uint16_t slot,
                              uint16_t entry, uint16_t segment_fixup)
{
    /* Read each relocated segment at its original site, even for repeated entries. */
    c->ax = entry;
    c->dx = dos16_seg(m, c, segment_fixup);
    wr16(m, c->ds, slot, c->ax);
    wr16(m, c->ds, (uint16_t)(slot + 2), c->dx);
}

static void ovl_0086_3413(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    install_procedure(m, c, U86_PROC_0034, 0x0034, 0x341A);

    wr8(m, c->ds, REMOVAL_FLAG, 0);
    wr8(m, c->ds, CLASS_VALUE_OVERRIDE, 0);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ds, PR_SPELL_TARGET_OFF, c->ax);
    wr16(m, c->ds, PR_SPELL_TARGET_SEG, c->ax);
    wr8(m, c->ds, PR_IS_CHARACTER_VIEW_REDRAW_PENDING, 1);

    /* Four bytes per DS slot, thirteen bytes between segment operands in CS. */
    for (unsigned i = 0; i < sizeof entry_offsets / sizeof entry_offsets[0]; ++i) {
        uint16_t slot = (uint16_t)(PROCEDURE_TABLE + 4 * i);
        uint16_t fixup = (uint16_t)(FIRST_TABLE_FIXUP + FIXUP_STRIDE * i);
        install_procedure(m, c, slot, entry_offsets[i], fixup);
    }
    install_procedure(m, c, U86_PROC_015B, 0x015B, 0x37A5);
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_install_spell_procedure_pointers_and_initialize_shared_state, 0x3413u, ovl_0086_3413)
