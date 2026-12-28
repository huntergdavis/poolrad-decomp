/* RES_08AE_1477, START.EXE segment 8AEh [1477h,14ECh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR_RET(157A)

enum {
    DS_01D9 = 0x01D9u,
    DS_01FF = 0x01FFu,
    DS_0203 = 0x0203u,
    DS_0205 = 0x0205u,
    DS_020D = 0x020Du,
    DS_022D = 0x022Du,
    DS_03AD = 0x03ADu,
    DS_03C5 = 0x03C5u,
    ENTRY_STEP = 0x30u,
    PORT_42 = 0x42u,
    PORT_61 = 0x61u,
};

static uint8_t dec_ds_01d9(machine *m, cpu *c)
{
    uint8_t left = dec8(c, rd8(m, c->ds, DS_01D9));
    wr8(m, c->ds, DS_01D9, left);
    return left;
}

/* Store SI in DS:03C5 if DS:03C5 is 0 and both [si+0Ah] and [si] are nonzero. */
static void record_if_unset(machine *m, cpu *c)
{
    uint16_t slot = rd16(m, c->ds, DS_03C5);
    cmp16(c, slot, 0u);
    if (slot != 0u)
        return;

    uint16_t word_a = rd16(m, c->ds, (uint16_t)(c->si + 0x0Au));
    cmp16(c, word_a, 0u);
    if (word_a == 0u)
        return;

    /* Re-read [si] after call_near_157A. */
    uint16_t word_0 = rd16(m, c->ds, c->si);
    cmp16(c, word_0, 0u);
    if (word_0 != 0u)
        wr16(m, c->ds, DS_03C5, c->si);
}

/* Walk 4 entries at DS:022D (step 0x30), calling 157A when word [si] is nonzero. */
static bool run_entry_pass(machine *m, cpu *c)
{
    wr16(m, c->ds, DS_03C5, 0u);
    wr8(m, c->ds, DS_01D9, 4u);
    c->si = DS_03AD;
    wr16(m, c->ds, DS_0205, c->si);
    c->si = DS_022D;
    wr16(m, c->ds, DS_0203, c->si);

    do {
        uint16_t entry = rd16(m, c->ds, c->si);
        cmp16(c, entry, 0u);
        if (entry != 0u) {
            if (!call_near_157A(m, c, 0x14A1u))
                return false;
            record_if_unset(m, c);
        }
        c->si = add16(c, c->si, ENTRY_STEP);
    } while (dec_ds_01d9(m, c) != 0u);

    return true;
}

/* Write word [bx+8] (low byte then high byte) to port 0x42, load BX from [bx+0Ah], and mask BL with 3. */
static bool write_port_42(machine *m, cpu *c)
{
    c->si = c->bx;
    c->ax = rd16(m, c->ds, (uint16_t)(c->si + 8u));
    if (!dos16_out8(m, c, PORT_42, 0x14D7u, 0x14D9u))
        return false;
    set_al(c, get_ah(c));
    if (!dos16_out8(m, c, PORT_42, 0x14DBu, 0x14DDu))
        return false;
    c->bx = rd16(m, c->ds, (uint16_t)(c->si + 0x0Au));
    set_bl(c, and8(c, get_bl(c), 3u));
    return true;
}

static void res_08ae_1477(machine *m, cpu *c)
{
    c->bx = rd16(m, c->ds, DS_01FF);
    cmp16(c, c->bx, 0u);
    if (c->bx != 0u) {
        if (!run_entry_pass(m, c))
            return;
        set_bl(c, rd8(m, c->ds, DS_020D));
        cmp8(c, get_bl(c), 0u);
        if (get_bl(c) != 0u) {
            c->bx = rd16(m, c->ds, DS_03C5);
            cmp16(c, c->bx, 0u);
            if (c->bx != 0u) {
                if (!write_port_42(m, c))
                    return;
            }
        }
    }

    /* Replace low two bits of port 0x61 with BL and write back. */
    if (!dos16_in8(m, c, PORT_61, 0x14E3u, 0x14E5u))
        return;
    set_al(c, and8(c, get_al(c), 0xFCu));
    set_al(c, or8(c, get_al(c), get_bl(c)));
    if (!dos16_out8(m, c, PORT_61, 0x14E9u, 0x14EBu))
        return;
    retn(m, c, 0u);
}

DOS16_HANDLER(pr_update_speaker_channels_and_gate_bits, 0x1477u, res_08ae_1477)
