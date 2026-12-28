/* OVL_006F_1D58, GAME.OVR unit 6Fh [1D58h,22B7h).
 * Written by Gemini Helium (a rewrite of Qwen3.8-Flash-Next Coder's C) from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_NEAR(02AE)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0AF8, 13E2)
DOS16_CALL_FAR(0AF8, 1419)
DOS16_CALL_FAR(0AF8, 04A2)
DOS16_CALL_FAR(0709, 0BF5)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 1502)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 1491)
DOS16_CALL_NEAR(069E)
DOS16_CALL_FAR(0802, 0356)
DOS16_CALL_FAR(0802, 0425)
DOS16_CALL_FAR(0802, 02EB)
DOS16_CALL_FAR(0AF8, 161F)

enum {
    LOC_BUF_148 = 0x148,
    LOC_NAMES = 0x171,
    LOC_FILE = 0x1C8,
    LOC_IDX = 0x1C9,
    LOC_NODE = 0x1CD,
    LOC_NUMSTR = 0x1CF,
    LOC_FNAME = 0x1F8,
    LOC_MENU_OUT = 0x1F9,
    LOC_SLOT = 0x1FA,
    LOC_IOERR = 0x1FC,
    LOC_TMP_1FE = 0x1FE,
    LOC_PROMPT = 0x20E,
    LOC_STATUS = 0x211,
    LOC_TITLE = 0x222,
    LOC_TMP_2FC = 0x2FC,
    LOC_TMP_2FE = 0x2FE,
    LOC_TMP_3FC = 0x3FC,
    LOC_TMP_3FE = 0x3FE,
    LOC_TMP_4FE = 0x4FE
};

static void push_ds_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->ds);
    push16(m, c, c->di);
}

static bool write_block(machine *m, cpu *c, uint16_t seg, uint16_t off, uint16_t len, uint16_t ret_ip)
{
    push_local_address(m, c, LOC_FILE);
    push16(m, c, seg);
    c->di = off;
    push16(m, c, c->di);
    c->ax = len;
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push16(m, c, c->ax);
    return call_0AF8_1502(m, c, ret_ip);
}

static bool write_block_ptr(machine *m, cpu *c, uint16_t ptr_off, uint16_t len, uint16_t ret_ip)
{
    push_local_address(m, c, LOC_FILE);
    c->di = les(m, c, c->ds, ptr_off);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = len;
    push16(m, c, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push16(m, c, c->ax);
    return call_0AF8_1502(m, c, ret_ip);
}

static bool choose_slot(machine *m, cpu *c, bool *cancelled)
{
    for (;;) {
        push_local_address(m, c, LOC_PROMPT);
        push_cs_pointer(m, c, 0x1CC5);
        if (!call_0AF8_0B0B(m, c, 0x1D6F))
            return false;

        push_local_address(m, c, LOC_TITLE);
        push_cs_pointer(m, c, 0x1CD7);
        if (!call_0AF8_0B0B(m, c, 0x1D7F))
            return false;

        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 0);
        uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
        cmp8(c, mode, 2);
        set_al(c, 0);
        if (mode == 2)
            c->ax = inc16(c, c->ax);
        push16(m, c, c->ax);
        push_local_address(m, c, LOC_MENU_OUT);
        if (!call_03C5_002A(m, c, 0x1DA1))
            return false;

        wr8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT), get_al(c));
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
        push_cs_pointer(m, c, 0x1CEB);
        if (!call_0AF8_0DC0(m, c, 0x1DB4))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            break;
    }

    uint8_t slot = rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT));
    cmp8(c, slot, 0);
    *cancelled = (slot == 0);
    return true;
}

static bool open_save_file(machine *m, cpu *c)
{
    if (!call_near_02AE(m, c, 0x1DC4))
        return false;

    for (;;) {
        push_local_address(m, c, LOC_FILE);
        push_local_address(m, c, LOC_TMP_2FC);
        push_ds_off(m, c, 0x537A);
        if (!call_0AF8_0B0B(m, c, 0x1DDA))
            return false;
        push_cs_pointer(m, c, 0x1D0B);
        if (!call_0AF8_0B98(m, c, 0x1DE4))
            return false;
        push_local_address(m, c, LOC_TMP_3FC);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
        if (!call_0AF8_0C3B(m, c, 0x1DF4))
            return false;
        if (!call_0AF8_0B98(m, c, 0x1DF9))
            return false;
        push_cs_pointer(m, c, 0x1D12);
        if (!call_0AF8_0B98(m, c, 0x1E03))
            return false;
        if (!call_0AF8_13E2(m, c, 0x1E08))
            return false;

        push_local_address(m, c, LOC_FILE);
        c->ax = 1;
        push16(m, c, c->ax);
        if (!call_0AF8_1419(m, c, 0x1E17))
            return false;
        if (!call_0AF8_04A2(m, c, 0x1E1C))
            return false;
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_IOERR), c->ax);

        uint16_t err = rd16(m, c->ss, (uint16_t)(c->bp - LOC_IOERR));
        cmp16(c, err, 0);
        if (err != 0) {
            push_byte_arg(m, c, 0x0E);
            push_local_address(m, c, LOC_TMP_3FC);
            push_cs_pointer(m, c, 0x1D17);
            if (!call_0AF8_0B0B(m, c, 0x1E3A))
                return false;
            push_local_address(m, c, LOC_TMP_2FC);
            push_byte_arg(m, c, rd8(m, c->ds, 0x537B));
            if (!call_0AF8_0C3B(m, c, 0x1E49))
                return false;
            if (!call_0AF8_0B98(m, c, 0x1E4E))
                return false;
            push_cs_pointer(m, c, 0x1D29);
            if (!call_0AF8_0B98(m, c, 0x1E58))
                return false;
            if (!call_0709_0BF5(m, c, 0x1E5D))
                return false;
        }
        err = rd16(m, c->ss, (uint16_t)(c->bp - LOC_IOERR));
        cmp16(c, err, 0);
        if (err == 0)
            return true;
    }
}

static bool save_header_and_blocks(machine *m, cpu *c)
{
    if (!call_03C5_002F(m, c, 0x1E6C))
        return false;
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0x18);
    push_byte_arg(m, c, 0x0A);
    push_local_address(m, c, LOC_STATUS);
    push_cs_pointer(m, c, 0x1D2B);
    if (!call_0AF8_0B0B(m, c, 0x1E85))
        return false;
    if (!call_0709_0626(m, c, 0x1E8A))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
    for (;;) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x6AAE));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 0x4AF9);
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ds, 0x49D2);
        c->di = add16(c, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x6E00), c->dx);

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->di = shl16(c, c->di, 1);
        c->di = shl16(c, c->di, 1);
        c->dx = rd16(m, c->ds, (uint16_t)(c->di + 0x6AB0));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->ax = add16(c, c->ax, 0x4AFC);
        c->ax = shl16(c, c->ax, 1);
        c->di = les(m, c, c->ds, 0x49D2);
        c->di = add16(c, c->di, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x6E00), c->dx);

        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        cmp8(c, idx, 3);
        if (idx == 3)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX))));
    }

    set_al(c, rd8(m, c->ds, 0x49E2));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, 0x49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x1F8), c->ax);

    set_al(c, rd8(m, c->ds, 0x49F5));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    set_al(c, rd8(m, c->ds, 0x49F6));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = shl16(c, c->ax, 1);
    c->ax = add16(c, c->ax, c->dx);
    c->di = les(m, c, c->ds, 0x49D2);
    wr16(m, c->es, (uint16_t)(c->di + 0x1FE), c->ax);

    set_al(c, rd8(m, c->ds, PR_RESOURCE_FILE_NUMBER));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = les(m, c, c->ds, 0x49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x624), c->ax);

    if (!write_block(m, c, c->ds, 0x5376, 1, 0x1F35)) return false;
    if (!write_block_ptr(m, c, 0x49D2, 0x0800, 0x1F4E)) return false;
    if (!write_block_ptr(m, c, 0x49D6, 0x0800, 0x1F67)) return false;
    if (!write_block_ptr(m, c, 0x49DA, 0x0400, 0x1F80)) return false;
    if (!write_block_ptr(m, c, 0x49DE, 0x1E00, 0x1F99)) return false;
    if (!write_block(m, c, c->ds, 0x6AAD, 5, 0x1FB1)) return false;
    if (!write_block(m, c, c->ds, 0x49FA, 1, 0x1FC9)) return false;
    if (!write_block(m, c, c->ds, 0x49F3, 1, 0x1FE1)) return false;
    return true;
}

static bool write_entry_names(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (LOC_NODE - 2)), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_NODE - 2))));
        if (c->ax == 0)
            break;

        uint8_t idx = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), idx);
        set_al(c, idx);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        push_local_address(m, c, LOC_NUMSTR);
        c->ax = 1;
        push16(m, c, c->ax);
        if (!call_0AF8_1366(m, c, 0x2022))
            return false;

        push_local_address(m, c, LOC_TMP_3FC);
        push_cs_pointer(m, c, 0x1D40);
        if (!call_0AF8_0B0B(m, c, 0x2032))
            return false;
        push_local_address(m, c, LOC_TMP_2FC);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
        if (!call_0AF8_0C3B(m, c, 0x2042))
            return false;
        if (!call_0AF8_0B98(m, c, 0x2047))
            return false;
        push_local_address(m, c, LOC_NUMSTR);
        if (!call_0AF8_0B98(m, c, 0x2052))
            return false;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = 0x29;
        mul16(c, c->dx);
        c->di = (uint16_t)(c->bp + c->ax - LOC_NAMES);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x206E))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_NODE - 2)), c->dx);
    }

    if (!write_block(m, c, c->ss, (uint16_t)(c->bp - LOC_IDX), 1, 0x20A0)) return false;
    if (!write_block(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_148), 0x148, 0x20B9)) return false;
    push_local_address(m, c, LOC_FILE);
    return call_0AF8_1491(m, c, 0x20C4);
}

static bool copy_if_exists(machine *m, cpu *c, uint16_t suffix_off,
                           uint16_t r1, uint16_t r2, uint16_t r3,
                           uint16_t r4, uint16_t r5, uint16_t r6, uint16_t r7)
{
    push_local_address(m, c, LOC_TMP_2FC);
    push_local_address(m, c, LOC_FNAME);
    if (!call_0AF8_0B0B(m, c, r1))
        return false;
    push_cs_pointer(m, c, suffix_off);
    if (!call_0AF8_0B98(m, c, r2))
        return false;
    if (!call_0802_02EB(m, c, r3))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_local_address(m, c, LOC_FILE);
    push_local_address(m, c, LOC_TMP_3FC);
    push_local_address(m, c, LOC_FNAME);
    if (!call_0AF8_0B0B(m, c, r4))
        return false;
    push_cs_pointer(m, c, suffix_off);
    if (!call_0AF8_0B98(m, c, r5))
        return false;
    if (!call_0AF8_13E2(m, c, r6))
        return false;
    push_local_address(m, c, LOC_FILE);
    return call_0AF8_161F(m, c, r7);
}

static bool write_entry_files(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - (LOC_NODE - 2)), c->dx);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 0);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_NODE - 2))));
        if (c->ax == 0)
            break;

        uint8_t idx = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), idx);
        set_al(c, idx);
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = xor16(c, c->dx, c->dx);
        push16(m, c, c->dx);
        push16(m, c, c->ax);
        c->ax = xor16(c, c->ax, c->ax);
        push16(m, c, c->ax);
        push_local_address(m, c, LOC_NUMSTR);
        c->ax = 1;
        push16(m, c, c->ax);
        if (!call_0AF8_1366(m, c, 0x2105))
            return false;

        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - (LOC_NODE - 2))));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_NODE)));
        push_local_address(m, c, LOC_TMP_3FC);
        push_cs_pointer(m, c, 0x1D40);
        if (!call_0AF8_0B0B(m, c, 0x211D))
            return false;
        push_local_address(m, c, LOC_TMP_2FC);
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_SLOT)));
        if (!call_0AF8_0C3B(m, c, 0x212D))
            return false;
        if (!call_0AF8_0B98(m, c, 0x2132))
            return false;
        push_local_address(m, c, LOC_NUMSTR);
        if (!call_0AF8_0B98(m, c, 0x213D))
            return false;
        if (!call_near_069E(m, c, 0x2141))
            return false;

        push_local_address(m, c, LOC_TMP_4FE);
        push_ds_off(m, c, 0x537A);
        if (!call_0AF8_0B0B(m, c, 0x2151))
            return false;
        push_local_address(m, c, LOC_TMP_3FE);
        push_local_address(m, c, LOC_TMP_2FE);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
        push16(m, c, c->es);
        push16(m, c, c->di);
        push_local_address(m, c, LOC_TMP_1FE);
        push_cs_pointer(m, c, 0x1D47);
        if (!call_0AF8_0B0B(m, c, 0x2173))
            return false;
        if (!call_0802_0356(m, c, 0x2178))
            return false;
        if (!call_0802_0425(m, c, 0x217D))
            return false;
        if (!call_0AF8_0B98(m, c, 0x2182))
            return false;
        push_local_address(m, c, LOC_FNAME);
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x2191))
            return false;

        if (!copy_if_exists(m, c, 0x1D49, 0x21A2, 0x21AC, 0x21B1, 0x21CC, 0x21D6, 0x21DB, 0x21E6))
            return false;
        if (!copy_if_exists(m, c, 0x1D4E, 0x21F7, 0x2201, 0x2206, 0x2221, 0x222B, 0x2230, 0x223B))
            return false;
        if (!copy_if_exists(m, c, 0x1D53, 0x224C, 0x2256, 0x225B, 0x2276, 0x2280, 0x2285, 0x2290))
            return false;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_NODE));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_NODE), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - (LOC_NODE - 2)), c->dx);
    }

    wr8(m, c->ds, 0x557D, 1);
    return call_03C5_002F(m, c, 0x22B3);
}

static void ovl_006f_1d58(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x04FE);

    bool cancelled = false;
    if (!choose_slot(m, c, &cancelled))
        return;
    if (!cancelled) {
        if (!open_save_file(m, c))
            return;
        if (!save_header_and_blocks(m, c))
            return;
        if (!write_entry_names(m, c))
            return;
        if (!write_entry_files(m, c))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_save_game_to_selected_slot, 0x1D58u, ovl_006f_1d58)
