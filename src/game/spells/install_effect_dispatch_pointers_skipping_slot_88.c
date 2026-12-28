/* OVL_0038_31A2: install 138 far pointers in the effect dispatch table.
 * No arguments or explicit result. Slots 1..139 except 88 receive the
 * offset of a handler stub and its separately relocated segment. */
#include "dos16.h"

enum {
    EFFECT_TABLE = 0x6828,
    UNIT_86_SLOT = 88,
    FIRST_SEGMENT_FIXUP = 0x31A9,
    BYTES_PER_MOV_GROUP = 13,

    NOP_0647 = 0x006B,
    NOP_1355 = 0x00FC,
    NOP_135C = 0x0101,
    NOP_319B = 0x0264,
};

/* Indexed by effect number. The four no-op handlers have distinct stubs. */
static const uint16_t stub_offsets[] = {
    [  1] = 0x002A, 0x002F, 0x0034, 0x0039, NOP_319B, 0x003E, 0x0043, 0x0048,
    [  9] = 0x004D, 0x0052, 0x0057, 0x005C, NOP_319B, 0x0061, 0x0066, NOP_0647,
    [ 17] = 0x0070, 0x0075, NOP_319B, 0x007A, 0x007F, 0x0084, 0x0089, NOP_319B,
    [ 25] = 0x008E, 0x0093, NOP_319B, 0x0098, 0x009D, 0x00A2, 0x00F7, 0x00A7,
    [ 33] = 0x00AC, 0x00B1, 0x00B6, 0x00BB, 0x00C0, 0x005C, 0x00C5, 0x00CA,
    [ 41] = 0x00CF, 0x00D4, 0x00D9, 0x00DE, 0x0048, 0x004D, 0x00E3, 0x00E8,
    [ 49] = 0x00ED, 0x00F2, 0x00F7, 0x00F7, 0x00F7, NOP_1355, NOP_135C, 0x0106,
    [ 57] = 0x010B, 0x0110, 0x0115, NOP_319B, 0x011A, 0x011F, NOP_319B, 0x0124,
    [ 65] = 0x0129, 0x012E, 0x0133, 0x0138, 0x013D, 0x0142, 0x0147, 0x014C,
    /* Slots 73 and 74 use segment 0068h before relocation, not 0041h. */
    [ 73] = 0x008E, 0x0093, 0x0151, 0x0156, 0x015B, 0x0160, 0x0165, 0x016A,
    [ 81] = 0x016F, 0x0174, 0x0179, 0x017E, 0x0183, 0x0188, 0x018D,
    /* Slot 88 belongs to unit 86h and has no MOV group here. */
    [ 89] = 0x0192, 0x0197, 0x019C, NOP_319B, 0x01A1, 0x01A6, 0x01AB, 0x01B0,
    [ 97] = 0x01B5, 0x01BA, 0x01BF, 0x01C4, 0x01C9, 0x01CE, 0x01D3, 0x01D8,
    [105] = 0x01DD, 0x01E2, 0x01E7, 0x01EC, 0x01F1, 0x01F6, 0x01FB, 0x0200,
    [113] = 0x0205, 0x020A, 0x020F, 0x0214, 0x0219, 0x021E, 0x0223, 0x0228,
    [121] = 0x022D, 0x0232, 0x0237, 0x023C, 0x0241, 0x0246, NOP_319B, 0x024B,
    [129] = 0x024B, 0x024B, 0x0250, 0x0255, 0x024B, 0x024B, 0x025A, 0x024B,
    [137] = 0x025F, 0x024B, 0x024B,
};

static void install_effect(machine *m, cpu *c, uint16_t slot, uint16_t fixup)
{
    uint16_t entry = (uint16_t)(EFFECT_TABLE + 4 * slot);
    c->ax = stub_offsets[slot];
    c->dx = dos16_seg(m, c, fixup);
    wr16(m, c->ds, entry, c->ax);
    wr16(m, c->ds, (uint16_t)(entry + 2), c->dx);
}

static void ovl_0038_31a2(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Fixups advance per installed pointer, not per slot. */
    uint16_t fixup = FIRST_SEGMENT_FIXUP;
    for (uint16_t slot = 1; slot < sizeof stub_offsets / sizeof stub_offsets[0]; ++slot) {
        if (slot == UNIT_86_SLOT)
            continue;
        install_effect(m, c, slot, fixup);
        fixup = (uint16_t)(fixup + BYTES_PER_MOV_GROUP);
    }

    /* Table writes can alias the saved BP or the far return frame. */
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_install_effect_dispatch_pointers_skipping_slot_88, 0x31A2u, ovl_0038_31a2)
