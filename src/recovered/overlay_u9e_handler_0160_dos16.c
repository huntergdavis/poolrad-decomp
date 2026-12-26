/* OVL_009E_0160, GAME.OVR unit 9Eh [0160h,02FAh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_FAR(03E0, 005C)
DOS16_CALL_FAR(03E0, 0061)
DOS16_CALL_FAR(03E0, 0066)
DOS16_CALL_FAR(03DB, 003E)
DOS16_CALL_FAR(03E0, 006B)
DOS16_CALL_NEAR(0000)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_KEY = 0x06,
    ARG_PTR = 0x08
};

/* Data-segment and code-segment addresses. */
enum {
    DS_BYTE_49F3 = 0x49F3,
    DS_PTR_5D96  = 0x5D96,
    DS_PTR_6716  = 0x6716,
    DS_TBL_6718  = 0x6718,
    DS_BYTE_671A = 0x671A,
    DS_BUF_671B  = 0x671B,
    CS_SET_0140  = 0x0140,
    FRAME_SZ     = 0xE4,
    BUF_LEN      = 0xD8
};

/* Push a far pointer stored at ss:off (segment word first, then offset word). */
static void push_ss_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Copy BUF_LEN bytes between DS:671B and local buffer ss:(bp - 0xD8). */
static bool copy_buf_671b(machine *m, cpu *c, bool save, uint16_t ret_ip)
{
    if (save) {
        c->di = DS_BUF_671B;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        c->di = (uint16_t)(c->bp - 0xD8);
        push16(m, c, c->ss);
        push16(m, c, c->di);
    } else {
        c->di = (uint16_t)(c->bp - 0xD8);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = DS_BUF_671B;
        push16(m, c, c->ds);
        push16(m, c, c->di);
    }
    c->ax = BUF_LEN;
    push16(m, c, c->ax);
    return call_0AF8_1685(m, c, ret_ip);
}

/* Call 03DB:003E for [bp - 0xDC] and check whether 03E0:006B([bp+8]) appears in DS:6718[i*3]. */
static bool check_mode_5_match(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY));
    cmp8(c, key, 0x31);
    wr8(m, c->ss, (uint16_t)(c->bp - 0xE3), (key == 0x31) ? 6 : 1);

    push_ss_ptr(m, c, (uint16_t)(c->bp - 0xDC));
    if (!call_03E0_005C(m, c, 0x0221))
        return false;
    push16(m, c, c->ax);

    push_ss_ptr(m, c, (uint16_t)(c->bp - 0xDC));
    if (!call_03E0_0061(m, c, 0x022F))
        return false;
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0xE3)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    push16(m, c, c->ax);
    push_al(m, c, 0xFF);
    push_ss_ptr(m, c, (uint16_t)(c->bp - 0xDC));
    if (!call_03E0_0066(m, c, 0x0247))
        return false;
    push16(m, c, c->ax);
    push16(m, c, rd16(m, c->ds, (uint16_t)(DS_PTR_6716 + 2)));
    push16(m, c, rd16(m, c->ds, DS_PTR_6716));
    if (!call_03DB_003E(m, c, 0x0255))
        return false;

    set_al(c, rd8(m, c->ds, DS_BYTE_671A));
    wr8(m, c->ss, (uint16_t)(c->bp - 0xE4), get_al(c));
    uint8_t limit = get_al(c);
    set_al(c, 1);
    cmp8(c, 1, limit);
    if (1 > limit)
        return true;

    for (uint8_t i = 1; ; i = inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - 0xE2)))) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0xE2), i);
        push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR));
        if (!call_03E0_006B(m, c, 0x0279))
            return false;
        set_dl(c, get_al(c));

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0xE2)));
        set_ah(c, xor8(c, get_ah(c), get_ah(c)));
        c->di = c->ax;
        c->si = c->di;
        c->di = shl16(c, c->di, 1);
        c->di = add16(c, c->di, c->si);
        set_al(c, rd8(m, c->ds, (uint16_t)(c->di + DS_TBL_6718)));
        cmp8(c, get_al(c), get_dl(c));
        if (get_al(c) == get_dl(c))
            wr8(m, c->ss, (uint16_t)(c->bp - 0xE1), 1);

        uint8_t cur = rd8(m, c->ss, (uint16_t)(c->bp - 0xE2));
        uint8_t max_i = rd8(m, c->ss, (uint16_t)(c->bp - 0xE4));
        set_al(c, cur);
        cmp8(c, cur, max_i);
        if (cur == max_i)
            break;
    }
    return true;
}

/* Search the DS:5D96 list via offset 0x104, preserving DS:671B across the scan. */
static bool search_list(machine *m, cpu *c)
{
    if (!copy_buf_671b(m, c, true, 0x01C3))
        return false;

    for (;;) {
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0xDC));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 0xDA)));
        if (c->ax == 0)
            break;

        uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 0xE1));
        cmp8(c, found, 0);
        if (found != 0)
            break;

        push_ss_ptr(m, c, (uint16_t)(c->bp - 0xDC));
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));
        c->di = (uint16_t)(c->bp - 0xE0);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_2199(m, c, 0x01F1))
            return false;

        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            uint8_t mode = rd8(m, c->ds, DS_BYTE_49F3);
            cmp8(c, mode, 5);
            if (mode == 5) {
                if (!check_mode_5_match(m, c))
                    return false;
            } else {
                wr8(m, c->ss, (uint16_t)(c->bp - 0xE1), 1);
            }
        }

        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0xDC));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, (uint16_t)(c->bp - 0xDC), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp - 0xDA), c->dx);
    }

    return copy_buf_671b(m, c, false, 0x02D4);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 0xE1), 0);

    c->ax = rd16(m, c->ds, DS_PTR_5D96);
    c->dx = rd16(m, c->ds, (uint16_t)(DS_PTR_5D96 + 2));
    wr16(m, c->ss, (uint16_t)(c->bp - 0xDC), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0xDA), c->dx);

    push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));
    c->di = (uint16_t)(c->bp - 0xE0);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x0190))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - 0xE1), 1);
    } else {
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));
        c->di = CS_SET_0140;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0DC0(m, c, 0x01AA))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c)) {
            if (!search_list(m, c))
                return false;
        }
    }

    uint8_t found = rd8(m, c->ss, (uint16_t)(c->bp - 0xE1));
    cmp8(c, found, 0);
    if (found != 0) {
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));
        push_ss_ptr(m, c, (uint16_t)(c->bp + ARG_PTR));
        push_ss_ptr(m, c, (uint16_t)(c->bp - 0xE0));
        push_al(m, c, 0);
        return call_near_0000(m, c, 0x02F4);
    }
    return true;
}

static void ovl_009e_0160(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_009e_0160, 0x0160u, ovl_009e_0160)
