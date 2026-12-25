/* OVL_005E_2AA0, GAME.OVR unit 5Eh [2AA0h,2C3Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 255B)
DOS16_CALL_NEAR(263D)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1037)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 2E03)
DOS16_CALL_FAR(00BA, 2E8B)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_FAR(00BA, 2E46)
DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(00BA, 09E3)
DOS16_CALL_FAR(03C5, 002A)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_FLAG  = 0x08,
    ARG_LIMIT = 0x0A,
    ARG_PTR_B = 0x0C,
    ARG_PTR_A = 0x10
};

/* Code-segment string addresses and local buffer constants. */
enum {
    CS_STR_2A69 = 0x2A69,
    CS_STR_2A72 = 0x2A72,
    CS_STR_2A75 = 0x2A75,
    CS_STR_2A7D = 0x2A7D,
    CS_STR_2A8F = 0x2A8F,
    CS_STR_2A9B = 0x2A9B,
    FRAME_SZ    = 0x232,
    STR_MAX_LEN = 0x28
};

/* Push a far pointer stored at ss:off (segment word first, then offset word). */
static void push_frame_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off)));
}

/* Push the address of local variable ss:(bp - disp). */
static void push_local_addr(machine *m, cpu *c, uint16_t disp)
{
    c->di = (uint16_t)(c->bp - disp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Push the address of cs:off. */
static void push_cs_addr(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Copy CS:2A75 into local buffer [bp - 0x2A] with max length 0x28. */
static bool copy_2a75(machine *m, cpu *c, uint16_t ret_ip)
{
    push_cs_addr(m, c, CS_STR_2A75);
    push_local_addr(m, c, 0x2A);
    c->ax = STR_MAX_LEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

/* Format CS:2A69, the byte at [bp - 0x30], and CS:2A72, then display via 0709:0626. */
static bool show_header(machine *m, cpu *c)
{
    push_al(m, c, 0x00);
    push_al(m, c, 0x17);
    push_al(m, c, 0x0A);
    push_local_addr(m, c, 0x231);
    push_cs_addr(m, c, CS_STR_2A69);
    if (!call_0AF8_0B0B(m, c, 0x2AF1))
        return false;

    push_local_addr(m, c, 0x131);
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x30)));
    if (!call_00BA_1037(m, c, 0x2B00))
        return false;
    if (!call_0AF8_0B98(m, c, 0x2B05))
        return false;

    push_cs_addr(m, c, CS_STR_2A72);
    if (!call_0AF8_0B98(m, c, 0x2B0F))
        return false;
    return call_0709_0626(m, c, 0x2B14);
}

/* Populate [bp - 0x2A] with CS:2A75 when [bp - 0x30] <= ARG_LIMIT and the checks pass. */
static bool maybe_set_option(machine *m, cpu *c)
{
    uint8_t val = rd8(m, c->ss, (uint16_t)(c->bp - 0x30));
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp + ARG_LIMIT));
    set_al(c, val);
    cmp8(c, val, limit);
    if (val > limit)
        return true;

    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    if (flag == 0)
        return copy_2a75(m, c, 0x2B38);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_A + 2));
    uint16_t b_seg = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_B + 2));
    cmp16(c, c->dx, b_seg);
    if (c->dx == b_seg) {
        uint16_t b_off = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR_B));
        cmp16(c, c->ax, b_off);
        if (c->ax == b_off)
            return true;
    }

    push_frame_ptr(m, c, ARG_PTR_A);
    if (!call_00BA_2E03(m, c, 0x2B55))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return copy_2a75(m, c, 0x2B6C);

    push_frame_ptr(m, c, ARG_PTR_A);
    push_local_addr(m, c, 0x2F);
    if (!call_00BA_2E8B(m, c, 0x2B7E))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    push_frame_ptr(m, c, ARG_PTR_A);
    push_al(m, c, 1);
    if (!call_00BA_2433(m, c, 0x2B90))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_frame_ptr(m, c, ARG_PTR_A);
        if (!call_00BA_2E46(m, c, 0x2B9F))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) == 0)
            return true;
    }
    return copy_2a75(m, c, 0x2BB6);
}

/* Wrap [bp - 0x2A] with CS:2A7D and CS:2A8F, update via 03E0:007F/00BA:09E3, and call 03C5:002A. */
static bool finish_menu(machine *m, cpu *c)
{
    push_local_addr(m, c, 0x131);
    push_cs_addr(m, c, CS_STR_2A7D);
    if (!call_0AF8_0B0B(m, c, 0x2BC6))
        return false;
    push_local_addr(m, c, 0x2A);
    if (!call_0AF8_0B98(m, c, 0x2BD0))
        return false;
    push_cs_addr(m, c, CS_STR_2A8F);
    if (!call_0AF8_0B98(m, c, 0x2BDA))
        return false;
    push_local_addr(m, c, 0x2A);
    c->ax = STR_MAX_LEN;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x2BE8))
        return false;

    push_frame_ptr(m, c, ARG_PTR_B);
    push_al(m, c, 3);
    push_al(m, c, 1);
    if (!call_03E0_007F(m, c, 0x2BF9))
        return false;
    push_frame_ptr(m, c, ARG_PTR_B);
    if (!call_00BA_09E3(m, c, 0x2C04))
        return false;

    push_local_addr(m, c, 0x36);
    push_cs_addr(m, c, CS_STR_2A9B);
    if (!call_0AF8_0B0B(m, c, 0x2C13))
        return false;
    push_local_addr(m, c, 0x2A);
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_local_addr(m, c, 0x2B);
    if (!call_03C5_002A(m, c, 0x2C31))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x2A), 0);

    push_frame_ptr(m, c, ARG_PTR_A);
    push_frame_ptr(m, c, ARG_PTR_B);
    if (!call_00BA_255B(m, c, 0x2ABC))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x30), get_al(c));

    push_frame_ptr(m, c, ARG_PTR_A);
    push_frame_ptr(m, c, ARG_PTR_B);
    if (!call_near_263D(m, c, 0x2ACF))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x31), get_al(c));

    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, flag, 0);
    if (flag != 0) {
        if (!show_header(m, c))
            return false;
    }

    if (!maybe_set_option(m, c))
        return false;
    if (!finish_menu(m, c))
        return false;

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
    return true;
}

static void ovl_005e_2aa0(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0x0E);
}

DOS16_HANDLER(pr_ovl_005e_2aa0, 0x2AA0u, ovl_005e_2aa0)
