/* OVL_009E_1656, GAME.OVR unit 9Eh [1656h,173Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(02FA)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_NEAR(0026)
DOS16_CALL_NEAR(0E52)
DOS16_CALL_FAR(00BA, 1FEB)
DOS16_CALL_FAR(00BA, 17E3)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_STR_PTR = 0x06,
    ARG_BYTE_A  = 0x0A,
    ARG_BYTE_C  = 0x0C,
    ARG_BYTE_E  = 0x0E,
    ARG_BYTE_10 = 0x10,
    ARG_WORD_12 = 0x12,
    ARG_KEY     = 0x14,
    ARG_PTR_16  = 0x16
};

/* Code-segment text address, data-segment byte, and local buffer sizes. */
enum {
    CS_TEXT_1648 = 0x1648,
    DS_KEY_6817  = 0x6817,
    FRAME_SZ     = 0x3C,
    COPY_LEN     = 0x28
};

/* Push a far pointer stored at ss:off (segment word first, then offset word). */
static void push_frame_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off)));
}

/* Push the address of the local at [bp - disp]. */
static void push_local_address(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Decide whether to show the text at CS:1648 instead of modifying the list. */
static bool should_show_only(machine *m, cpu *c)
{
    uint8_t cur_key = rd8(m, c->ds, DS_KEY_6817);
    cmp8(c, cur_key, 0);
    if (cur_key == 0)
        return true;

    uint8_t byte_a = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_A));
    cmp8(c, byte_a, 0);
    if (byte_a == 0)
        return false;

    uint8_t byte_c = rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_C));
    cmp8(c, byte_c, 1);
    return byte_c == 1;
}

/* Show the text at CS:1648 using local buffer [bp - 0x3C]. */
static bool show_text(machine *m, cpu *c)
{
    push_frame_ptr(m, c, ARG_PTR_16);
    push_local_address(m, c, 0x3C);
    c->di = CS_TEXT_1648;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x16AA))
        return false;

    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    return call_00BA_16EC(m, c, 0x16B5);
}

/* Decide whether the existing entry found at [bp - 0x2D] should be removed. */
static bool should_remove_found(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x2D));
    uint16_t found_val = rd16(m, c->es, (uint16_t)(c->di + 1));
    cmp16(c, found_val, 0);
    if (found_val > 0) {
        uint16_t arg_val = rd16(m, c->ss, (uint16_t)(c->bp + ARG_WORD_12));
        c->ax = arg_val;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 0x2D));
        uint16_t cur_val = rd16(m, c->es, (uint16_t)(c->di + 1));
        cmp16(c, arg_val, cur_val);
        if (arg_val > cur_val)
            return true;
    }

    uint16_t arg_val = rd16(m, c->ss, (uint16_t)(c->bp + ARG_WORD_12));
    cmp16(c, arg_val, 0);
    return arg_val == 0;
}

/* Search by key, optionally remove the found entry, pass the key to 0E52, and call 00BA:1FEB and 00BA:17E3 if the text copied to [bp - 0x29] is not empty. */
static bool update_entry(machine *m, cpu *c)
{
    push_frame_ptr(m, c, ARG_PTR_16);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));
    push_local_address(m, c, 0x2D);
    if (!call_00BA_2199(m, c, 0x16CC))
        return false;

    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0 && should_remove_found(m, c)) {
        push_frame_ptr(m, c, ARG_PTR_16);
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x2B)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 0x2D)));
        if (!call_near_0026(m, c, 0x1700))
            return false;
    }

    push_frame_ptr(m, c, ARG_PTR_16);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_WORD_12)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_10)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_BYTE_E)));
    if (!call_near_0E52(m, c, 0x1719))
        return false;

    uint8_t msg_len = rd8(m, c->ss, (uint16_t)(c->bp - 0x29));
    cmp8(c, msg_len, 0);
    if (msg_len == 0)
        return true;

    push_frame_ptr(m, c, ARG_PTR_16);
    push_al(m, c, 1);
    push_local_address(m, c, 0x29);
    if (!call_00BA_1FEB(m, c, 0x1732))
        return false;
    return call_00BA_17E3(m, c, 0x1737);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);

    /* Have 0AF8:0B25 copy the text behind [bp+6], at most 0x28 characters, to [bp - 0x29]. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_STR_PTR));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_local_address(m, c, 0x29);
    c->ax = COPY_LEN;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x166F))
        return false;

    /* Store the key byte at DS:6817 and call near 02FA. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_KEY)));
    wr8(m, c->ds, DS_KEY_6817, get_al(c));
    push_al(m, c, 9);
    push_frame_ptr(m, c, ARG_PTR_16);
    if (!call_near_02FA(m, c, 0x1682))
        return false;

    if (should_show_only(m, c))
        return show_text(m, c);
    return update_entry(m, c);
}

static void ovl_009e_1656(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x14);
}

DOS16_HANDLER(pr_ovl_009e_1656, 0x1656u, ovl_009e_1656)
