/* RES_08AE_14EC, START.EXE segment 8AEh [14ECh,157Ah).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR_RET(157A)

enum {
    DS_01D9 = 0x01D9u,
    DS_01FF = 0x01FFu,
    DS_0203 = 0x0203u,
    DS_0205 = 0x0205u,
    DS_020D = 0x020Du,
    DS_03C7 = 0x03C7u,
    DS_0547 = 0x0547u,
    ENTRY_STEP = 0x30u,
    PORT_C0 = 0xC0u,
};

static uint8_t dec_ds_01d9(machine *m, cpu *c)
{
    uint8_t left = dec8(c, rd8(m, c->ds, DS_01D9));
    wr8(m, c->ds, DS_01D9, left);
    return left;
}

static bool out_c0(machine *m, cpu *c, uint8_t value, uint16_t site, uint16_t next)
{
    set_al(c, value);
    return dos16_out8(m, c, PORT_C0, site, next);
}

/* Write 0x9F, 0xBF, 0xDF, 0xFF to port 0xC0. */
static bool out_c0_defaults(machine *m, cpu *c)
{
    return out_c0(m, c, 0x9Fu, 0x156Bu, 0x156Du) &&
           out_c0(m, c, 0xBFu, 0x156Fu, 0x1571u) &&
           out_c0(m, c, 0xDFu, 0x1573u, 0x1575u) &&
           out_c0(m, c, 0xFFu, 0x1577u, 0x1579u);
}

/* Walk 4 entries at DS:03C7 (step 0x30), calling 157A when word [si] is nonzero. */
static bool run_first_pass(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_01D9, 4u);
    c->si = DS_0547;
    wr16(m, c->ds, DS_0205, c->si);
    c->si = DS_03C7;
    wr16(m, c->ds, DS_0203, c->si);

    do {
        uint16_t entry = rd16(m, c->ds, c->si);
        cmp16(c, entry, 0u);
        if (entry != 0u) {
            if (!call_near_157A(m, c, 0x1510u))
                return false;
        }
        c->si = add16(c, c->si, ENTRY_STEP);
    } while (dec_ds_01d9(m, c) != 0u);

    return true;
}

/* Walk 4 entries at DS:03C7 (step 0x30), writing bytes from [si+8] and 0xFFFF-[si+0Ah] to port 0xC0. */
static bool run_second_pass(machine *m, cpu *c)
{
    wr8(m, c->ds, DS_01D9, 4u);
    c->si = DS_03C7;
    set_dl(c, 0x80u);

    do {
        c->ax = rd16(m, c->ds, (uint16_t)(c->si + 8u));
        c->ax = shr16(c, c->ax, 2u);
        set_al(c, shr8(c, get_al(c), 4u));
        set_al(c, xor8(c, get_al(c), get_dl(c)));
        if (!dos16_out8(m, c, PORT_C0, 0x153Bu, 0x153Du))
            return false;

        cmp8(c, get_dl(c), 0xE0u);
        if (get_dl(c) != 0xE0u) {
            if (!out_c0(m, c, get_ah(c), 0x1544u, 0x1546u))
                return false;
        }

        c->ax = sub16(c, 0xFFFFu, rd16(m, c->ds, (uint16_t)(c->si + 0x0Au)));
        set_ah(c, shr8(c, get_ah(c), 4u));
        set_al(c, get_ah(c));
        set_al(c, xor8(c, get_al(c), get_dl(c)));
        set_al(c, add8(c, get_al(c), 0x10u));
        if (!dos16_out8(m, c, PORT_C0, 0x155Au, 0x155Cu))
            return false;

        set_dl(c, add8(c, get_dl(c), 0x20u));
        c->si = add16(c, c->si, ENTRY_STEP);
    } while (dec_ds_01d9(m, c) != 0u);

    return true;
}

static void res_08ae_14ec(machine *m, cpu *c)
{
    c->bx = rd16(m, c->ds, DS_01FF);
    cmp16(c, c->bx, 0u);
    if (c->bx != 0u) {
        if (!run_first_pass(m, c))
            return;
        set_al(c, rd8(m, c->ds, DS_020D));
        cmp8(c, get_al(c), 0u);
        if (get_al(c) != 0u) {
            if (!run_second_pass(m, c))
                return;
            retn(m, c, 0u);
            return;
        }
    }

    if (!out_c0_defaults(m, c))
        return;
    retn(m, c, 0u);
}

DOS16_HANDLER(pr_update_driver_channels_and_write_port_c0, 0x14ECu, res_08ae_14ec)
