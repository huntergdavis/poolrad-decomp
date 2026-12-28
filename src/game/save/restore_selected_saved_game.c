/* OVL_006F_1602, GAME.OVR unit 6Fh [1602h,1CC5h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(02AE)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0C3B)
DOS16_CALL_FAR(0802, 02EB)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0802, 025D)
DOS16_CALL_FAR(03C5, 002F)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 14FB)
DOS16_CALL_FAR(0AF8, 1491)
DOS16_CALL_FAR(0802, 0356)
DOS16_CALL_FAR(0802, 0425)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_NEAR(0AEC)
DOS16_CALL_NEAR(1446)
DOS16_CALL_FAR(0AF8, 13E2)
DOS16_CALL_FAR(0AF8, 161F)
DOS16_CALL_NEAR(0482)
DOS16_CALL_FAR(03D5, 0043)
DOS16_CALL_FAR(03E9, 0034)
DOS16_CALL_FAR(03D5, 003E)
DOS16_CALL_FAR(0082, 002A)
DOS16_CALL_FAR(0899, 0104)

/* Stack frame offsets below bp. */
enum {
    LOC_REC_ARR   = 0x148,
    LOC_NAME_ARR  = 0x171,
    LOC_FILE_BUF  = 0x1C8,
    LOC_IDX       = 0x1C9,
    LOC_PTR       = 0x1CD,
    LOC_TMP_1F6   = 0x1F6,
    LOC_FVAR_1F8  = 0x1F8,
    LOC_COUNT_1F9 = 0x1F9,
    LOC_SAVED_1FA = 0x1FA,
    LOC_LETTER    = 0x1FB,
    LOC_CANCEL    = 0x1FC,
    LOC_LIST_211  = 0x211,
    LOC_LIMIT_212 = 0x212,
    LOC_TMP_213   = 0x213,
    LOC_TMP_214   = 0x214,
    LOC_MSG_216   = 0x216,
    LOC_MENU_223  = 0x223,
    LOC_HDR_227   = 0x227,
    LOC_BUF_311   = 0x311,
    LOC_BUF_312   = 0x312,
    LOC_BUF_313   = 0x313,
    LOC_BUF_314   = 0x314,
    LOC_BUF_411   = 0x411,
    LOC_BUF_413   = 0x413,
    LOC_BUF_414   = 0x414,
    LOC_BUF_511   = 0x511,
    LOC_BUF_513   = 0x513,
    LOC_BUF_611   = 0x611,
    FRAME_SIZE    = 0x612
};

/* Global addresses in DS. */
enum {
    DS_49D2 = 0x49D2,
    DS_49D6 = 0x49D6,
    DS_49DA = 0x49DA,
    DS_49DE = 0x49DE,
    DS_49E2 = 0x49E2,
    DS_49F3 = 0x49F3,
    DS_49F5 = 0x49F5,
    DS_49F6 = 0x49F6,
    DS_49FA = 0x49FA,
    DS_5376 = 0x5376,
    DS_537A = 0x537A,
    DS_5D92 = 0x5D92,
    DS_5D94 = 0x5D94,
    DS_5D96 = 0x5D96,
    DS_5D98 = 0x5D98,
    DS_6AAD = 0x6AAD,
    DS_6AAE = 0x6AAE,
    DS_6AB0 = 0x6AB0
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool check_slot_exists(machine *m, cpu *c, uint16_t r1, uint16_t r2,
                              uint16_t r3, uint16_t r4, uint16_t r5)
{
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_311));
    push_ptr(m, c, c->ds, DS_537A);
    if (!call_0AF8_0B0B(m, c, r1)) return false;
    push_ptr(m, c, c->cs, 0x157F);
    if (!call_0AF8_0B98(m, c, r2)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_411));
    push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER)));
    if (!call_0AF8_0C3B(m, c, r3)) return false;
    if (!call_0AF8_0B98(m, c, r4)) return false;
    push_ptr(m, c, c->cs, 0x1586);
    if (!call_0AF8_0B98(m, c, r5)) return false;
    return true;
}

/* Where the save-letter menu left, so body() can tell the jumps to the epilogue
 * at +1CC1h apart from the fall-through at +174Dh.  Byte [bp - 211h] is read only
 * at the compare at +16A8h: the menu loop passes its address to the outside call
 * 03C5:002Ah (call at +16DDh, return +16E2h), which may change it, so nothing
 * reads it after the loop.  Each of the two jumps keeps the FLAGS of its own
 * compare: +16A8h on byte [bp - 211h], and +1743h on byte [bp - 1FBh].
 */
enum menu_leave {
    MENU_REFUSED,	/* an outside call was refused */
    MENU_LEFT_16AF,	/* byte [bp - 211h] was 0 at the compare at +16A8h */
    MENU_LEFT_174A,	/* byte [bp - 1FBh] was 0 at the compare at +1743h */
    MENU_LOAD_174D	/* byte [bp - 1FBh] is not 0: the load at +174Dh follows */
};

static enum menu_leave select_save_letter(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LIST_211), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER), 0x41);
    for (;;) {
        if (!check_slot_exists(m, c, 0x162D, 0x1637, 0x1647, 0x164C, 0x1656))
            return MENU_REFUSED;
        if (!call_0802_02EB(m, c, 0x165B))
            return MENU_REFUSED;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_611));
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LIST_211));
            if (!call_0AF8_0B0B(m, c, 0x1670)) return MENU_REFUSED;
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_511));
            push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER)));
            if (!call_0AF8_0C3B(m, c, 0x1680)) return MENU_REFUSED;
            if (!call_0AF8_0B98(m, c, 0x1685)) return MENU_REFUSED;
            push_ptr(m, c, c->cs, 0x158B);
            if (!call_0AF8_0B98(m, c, 0x168F)) return MENU_REFUSED;
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LIST_211));
            c->ax = 0x14;
            push16(m, c, c->ax);
            if (!call_0AF8_0B25(m, c, 0x169E)) return MENU_REFUSED;
        }
        uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER));
        cmp8(c, ch, 0x4A);
        if (ch == 0x4A)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER), inc8(c, ch));
    }

    /* +16A8h: the one and only read of byte [bp - 211h]. */
    uint8_t list_len = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LIST_211));
    cmp8(c, list_len, 0);
    if (list_len == 0)
        return MENU_LEFT_16AF;

    /* the menu loop over the saved list at +16B2h */
    for (;;) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_223));
        push_ptr(m, c, c->cs, 0x158D);
        if (!call_0AF8_0B0B(m, c, 0x16C2)) return MENU_REFUSED;
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_LIST_211));
        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_CANCEL));
        if (!call_03C5_002A(m, c, 0x16E2)) return MENU_REFUSED;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER), get_al(c));

        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER)));
        push_ptr(m, c, c->cs, 0x159F);
        if (!call_0AF8_0DC0(m, c, 0x16F5)) return MENU_REFUSED;

        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
            if (!check_slot_exists(m, c, 0x1707, 0x1711, 0x1721, 0x1726, 0x1730))
                return MENU_REFUSED;
            if (!call_0802_02EB(m, c, 0x1735))
                return MENU_REFUSED;
            set_al(c, or8(c, get_al(c), get_al(c)));
            if (get_al(c) != 0)
                break;
        }
        uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER));
        cmp8(c, ch, 0);
        if (ch == 0)
            break;
    }

    /* +1743h: only the letter byte is read again here, never byte [bp - 211h],
     * which the outside call 03C5:002Ah above is allowed to have rewritten. */
    uint8_t letter = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LETTER));
    cmp8(c, letter, 0);
    if (letter == 0)
        return MENU_LEFT_174A;
    return MENU_LOAD_174D;
}

static bool read_block(machine *m, cpu *c, uint16_t seg, uint16_t off, uint16_t size, uint16_t ret_ip)
{
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FILE_BUF));
    push_ptr(m, c, seg, off);
    c->ax = size;
    push16(m, c, c->ax);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FVAR_1F8));
    return call_0AF8_14FB(m, c, ret_ip);
}

static bool read_les_block(machine *m, cpu *c, uint16_t ds_ptr, uint16_t size, uint16_t ret_ip)
{
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FILE_BUF));
    c->di = les(m, c, c->ds, ds_ptr);
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->ax = size;
    push16(m, c, c->ax);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FVAR_1F8));
    return call_0AF8_14FB(m, c, ret_ip);
}

static bool load_main_file(machine *m, cpu *c)
{
    if (!check_slot_exists(m, c, 0x175D, 0x1767, 0x1777, 0x177C, 0x1786))
        return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_511));
    push_ptr(m, c, c->cs, 0x15BF);
    if (!call_0AF8_0B0B(m, c, 0x1796)) return false;
    push_ptr(m, c, c->ds, DS_537A);
    if (!call_0AF8_0B98(m, c, 0x17A0)) return false;
    push_byte_arg(m, c, 1);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FILE_BUF));
    if (!call_0802_025D(m, c, 0x17AE)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_SAVED_1FA), get_al(c));
    if (!call_03C5_002F(m, c, 0x17B7)) return false;

    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0x18);
    push_byte_arg(m, c, 0x0A);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_227));
    push_ptr(m, c, c->cs, 0x15D1);
    if (!call_0AF8_0B0B(m, c, 0x17D0)) return false;
    if (!call_0709_0626(m, c, 0x17D5)) return false;

    if (!read_block(m, c, c->ds, DS_5376, 1, 0x17EF)) return false;
    if (!read_les_block(m, c, DS_49D2, 0x800, 0x180A)) return false;
    if (!read_les_block(m, c, DS_49D6, 0x800, 0x1825)) return false;
    if (!read_les_block(m, c, DS_49DA, 0x400, 0x1840)) return false;
    if (!read_les_block(m, c, DS_49DE, 0x1E00, 0x185B)) return false;
    if (!read_block(m, c, c->ds, DS_6AAD, 5, 0x1875)) return false;
    if (!read_block(m, c, c->ds, DS_49FA, 1, 0x188F)) return false;
    if (!read_block(m, c, c->ds, DS_49F3, 1, 0x18A9)) return false;
    if (!read_block(m, c, c->ss, (uint16_t)(c->bp - LOC_COUNT_1F9), 1, 0x18C4)) return false;
    if (!read_block(m, c, c->ss, (uint16_t)(c->bp - LOC_REC_ARR), 0x148, 0x18DF)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FILE_BUF));
    if (!call_0AF8_1491(m, c, 0x18EA)) return false;

    c->di = les(m, c, c->ds, DS_49D2);
    c->ax = shr16(c, rd16(m, c->es, (uint16_t)(c->di + 0x1FE)), 1);
    wr8(m, c->ds, DS_49F6, get_al(c));
    c->di = les(m, c, c->ds, DS_49D2);
    c->ax = and16(c, rd16(m, c->es, (uint16_t)(c->di + 0x1FE)), 1);
    wr8(m, c->ds, DS_49F5, get_al(c));
    c->di = les(m, c, c->ds, DS_49D2);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x1F8)));
    wr8(m, c->ds, DS_49E2, get_al(c));
    c->di = les(m, c, c->ds, DS_49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x67C), c->ax);
    return true;
}

static bool load_party_entries(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_COUNT_1F9)));
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT_212), get_al(c));
    uint8_t lim = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT_212));
    cmp8(c, 1, lim);
    if (1 > lim)
        return true;

    wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
    for (;;) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_414));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_314));
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->dx = 0x29;
        mul16(c, c->dx);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp + c->ax - LOC_NAME_ARR));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_214));
        push_ptr(m, c, c->cs, 0x15E7);
        if (!call_0AF8_0B0B(m, c, 0x196A)) return false;
        if (!call_0802_0356(m, c, 0x196F)) return false;
        if (!call_0802_0425(m, c, 0x1974)) return false;
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_1F6));
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x1983)) return false;

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_312));
        push_ptr(m, c, c->ds, DS_537A);
        if (!call_0AF8_0B0B(m, c, 0x1993)) return false;
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_1F6));
        if (!call_0AF8_0B98(m, c, 0x199E)) return false;
        push_ptr(m, c, c->cs, 0x15E9);
        if (!call_0AF8_0B98(m, c, 0x19A8)) return false;
        if (!call_0802_02EB(m, c, 0x19AD)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            c->ax = 0x11D;
            push16(m, c, c->ax);
            if (!call_0AF8_023F(m, c, 0x19BA)) return false;
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR), c->ax);
            wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2), c->dx);
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_1F6));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR)));
            push_byte_arg(m, c, 1);
            push_byte_arg(m, c, 1);
            if (!call_near_0AEC(m, c, 0x19DA)) return false;
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2)));
            push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR)));
            if (!call_near_1446(m, c, 0x19E6)) return false;
            if (!call_near_02AE(m, c, 0x19EA)) return false;
        }
        uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
        lim = rd8(m, c->ss, (uint16_t)(c->bp - LOC_LIMIT_212));
        cmp8(c, idx, lim);
        if (idx == lim)
            break;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, idx));
    }
    return true;
}

static bool copy_ext_if_exists(machine *m, cpu *c, uint16_t cs_off,
                               uint16_t r1, uint16_t r2, uint16_t r3,
                               uint16_t r4, uint16_t r5, uint16_t r6, uint16_t r7)
{
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_411));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_1F6));
    if (!call_0AF8_0B0B(m, c, r1)) return false;
    push_ptr(m, c, c->cs, cs_off);
    if (!call_0AF8_0B98(m, c, r2)) return false;
    if (!call_0802_02EB(m, c, r3)) return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FILE_BUF));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_511));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_1F6));
    if (!call_0AF8_0B0B(m, c, r4)) return false;
    push_ptr(m, c, c->cs, cs_off);
    if (!call_0AF8_0B98(m, c, r5)) return false;
    if (!call_0AF8_13E2(m, c, r6)) return false;
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FILE_BUF));
    return call_0AF8_161F(m, c, r7);
}

static bool copy_node_files(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_5D96);
    c->dx = rd16(m, c->ds, DS_5D98);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2)));
        if (c->ax == 0)
            return true;

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_513));
        push_ptr(m, c, c->ds, DS_537A);
        if (!call_0AF8_0B0B(m, c, 0x1A23)) return false;
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_413));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_313));
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        push16(m, c, c->es);
        push16(m, c, c->di);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_213));
        push_ptr(m, c, c->cs, 0x15E7);
        if (!call_0AF8_0B0B(m, c, 0x1A45)) return false;
        if (!call_0802_0356(m, c, 0x1A4A)) return false;
        if (!call_0802_0425(m, c, 0x1A4F)) return false;
        if (!call_0AF8_0B98(m, c, 0x1A54)) return false;
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_1F6));
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, 0x1A63)) return false;

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_311));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_1F6));
        if (!call_0AF8_0B0B(m, c, 0x1A74)) return false;
        push_ptr(m, c, c->cs, 0x15EE);
        if (!call_0AF8_0B98(m, c, 0x1A7E)) return false;
        if (!call_0802_02EB(m, c, 0x1A83)) return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FILE_BUF));
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BUF_411));
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_TMP_1F6));
            if (!call_0AF8_0B0B(m, c, 0x1AA1)) return false;
            push_ptr(m, c, c->cs, 0x15EE);
            if (!call_0AF8_0B98(m, c, 0x1AAB)) return false;
            if (!call_0AF8_13E2(m, c, 0x1AB0)) return false;
            push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FILE_BUF));
            if (!call_0AF8_161F(m, c, 0x1ABB)) return false;

            if (!copy_ext_if_exists(m, c, 0x15F3, 0x1ACC, 0x1AD6, 0x1ADB,
                                    0x1AF6, 0x1B00, 0x1B05, 0x1B10))
                return false;
            if (!copy_ext_if_exists(m, c, 0x15F8, 0x1B21, 0x1B2B, 0x1B30,
                                    0x1B4B, 0x1B55, 0x1B5A, 0x1B65))
                return false;
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_PTR));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - LOC_PTR + 2), c->dx);
    }
}

static bool finalize_load(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_5D96);
    c->dx = rd16(m, c->ds, DS_5D98);
    wr16(m, c->ds, DS_5D92, c->ax);
    wr16(m, c->ds, DS_5D94, c->dx);

    for (;;) {
        c->ax = rd16(m, c->ds, DS_5D92);
        c->ax = or16(c, c->ax, rd16(m, c->ds, DS_5D94));
        if (c->ax == 0)
            break;
        push_byte_arg(m, c, 1);
        if (!call_near_0482(m, c, 0x1B9C)) return false;
        c->di = les(m, c, c->ds, DS_5D92);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ds, DS_5D92, c->ax);
        wr16(m, c->ds, DS_5D94, c->dx);
    }

    c->ax = rd16(m, c->ds, DS_5D96);
    c->dx = rd16(m, c->ds, DS_5D98);
    wr16(m, c->ds, DS_5D92, c->ax);
    wr16(m, c->ds, DS_5D94, c->dx);

    c->di = les(m, c, c->ds, DS_49D6);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x624)));
    wr8(m, c->ds, PR_RESOURCE_FILE_NUMBER, get_al(c));

    uint8_t n = rd8(m, c->ds, DS_49FA);
    cmp8(c, n, 2);
    if (n < 2) {
        c->di = les(m, c, c->ds, DS_49D2);
        push_byte_arg(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x18A)));
        if (!call_03D5_0043(m, c, 0x1BE3)) return false;
    }

    n = rd8(m, c->ds, DS_49FA);
    cmp8(c, n, 1);
    if (n > 1) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MSG_216));
        push_ptr(m, c, c->cs, 0x15FD);
        if (!call_0AF8_0B0B(m, c, 0x1BFA)) return false;
        push_byte_arg(m, c, 0);
        push_byte_arg(m, c, 0x0B);
        if (!call_03E9_0034(m, c, 0x1C05)) return false;
    } else {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), 1);
        for (;;) {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 0x4AF9);
            c->ax = shl16(c, c->ax, 1);
            c->di = les(m, c, c->ds, DS_49D2);
            c->di = add16(c, c->di, c->ax);
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x6E00));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            wr16(m, c->ds, (uint16_t)(c->di + DS_6AAE), c->dx);

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, 0x4AFC);
            c->ax = shl16(c, c->ax, 1);
            c->di = les(m, c, c->ds, DS_49D2);
            c->di = add16(c, c->di, c->ax);
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x6E00));
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            wr16(m, c->ds, (uint16_t)(c->di + DS_6AB0), c->dx);

            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = shl16(c, c->ax, 1);
            c->di = shl16(c, c->di, 1);
            int16_t v = (int16_t)rd16(m, c->ds, (uint16_t)(c->di + DS_6AAE));
            cmp16(c, (uint16_t)v, 0);
            if (v >= 0) {
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = shl16(c, c->ax, 1);
                c->di = shl16(c, c->di, 1);
                push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_6AAE)));
                set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->di = shl16(c, c->ax, 1);
                c->di = shl16(c, c->di, 1);
                push_byte_arg(m, c, rd8(m, c->ds, (uint16_t)(c->di + DS_6AB0)));
                if (!call_03D5_003E(m, c, 0x1C99)) return false;
            }
            uint8_t idx = rd8(m, c->ss, (uint16_t)(c->bp - LOC_IDX));
            cmp8(c, idx, 3);
            if (idx == 3)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_IDX), inc8(c, idx));
        }
    }

    c->di = les(m, c, c->ds, DS_49D2);
    uint16_t w344 = rd16(m, c->es, (uint16_t)(c->di + 0x344));
    cmp16(c, w344, 0);
    if (w344 != 0) {
        push_byte_arg(m, c, 0);
        if (!call_0082_002A(m, c, 0x1CB7)) return false;
    }
    if (!call_0899_0104(m, c, 0x1CBC)) return false;
    return call_03C5_002F(m, c, 0x1CC1);
}

static bool body(machine *m, cpu *c)
{
    if (!call_near_02AE(m, c, 0x160D))
        return false;

    /* body() must not read byte [bp - 211h] after the menu: the outside call
     * 03C5:002Ah inside the menu loop is given that byte's address, so only
     * select_save_letter's own reads at +16A8h and +1743h decide the way out.
     * MENU_LEFT_16AF and MENU_LEFT_174A are the original's jmp +1CC1h, which
     * reaches the epilogue without loading the main file. */
    enum menu_leave leave = select_save_letter(m, c);
    if (leave == MENU_REFUSED)
        return false;
    if (leave != MENU_LOAD_174D)
        return true;
    if (!load_main_file(m, c))
        return false;
    if (!load_party_entries(m, c))
        return false;
    if (!copy_node_files(m, c))
        return false;
    return finalize_load(m, c);
}

static void ovl_006f_1602(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_restore_selected_saved_game, 0x1602u, ovl_006f_1602)
