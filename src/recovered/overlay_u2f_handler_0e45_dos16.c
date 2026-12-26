/* OVL_002F_0E45, GAME.OVR unit 2Fh [0E45h,0FF3h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 2E03)
DOS16_CALL_FAR(00BA, 2E46)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0FFF)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(00BA, 2686)
DOS16_CALL_FAR(00BA, 2637)
DOS16_CALL_NEAR(10F6)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_OUT = 0x06,
    ARG_PTR = 0x0A
};

/* Data-segment and code-segment addresses. */
enum {
    DS_BYTE_6E31 = 0x6E31,
    CS_STR_0DFE  = 0x0DFE,
    CS_STR_0E05  = 0x0E05,
    CS_STR_0E11  = 0x0E11,
    CS_STR_0E1A  = 0x0E1A,
    CS_SET_0E25  = 0x0E25,
    CS_STR_0E26  = 0x0E26,
    FRAME_SZ     = 0x12A,
    MENU_STRLEN  = 0x28
};

/* Push a far pointer stored at ss:(bp + off) (segment word first, then offset word). */
static void push_frame_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off)));
}

/* Push the address of local buffer ss:(bp - disp). */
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

/* Append cs:cs_off to local string ss:(bp - 0x29) via temp buffer ss:(bp - 0x12A). */
static bool append_cs_str(machine *m, cpu *c, uint16_t cs_off,
                          uint16_t ret_copy, uint16_t ret_cat, uint16_t ret_store)
{
    push_local_addr(m, c, 0x12A);
    push_local_addr(m, c, 0x29);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;
    push_cs_addr(m, c, cs_off);
    if (!call_0AF8_0B98(m, c, ret_cat))
        return false;
    push_local_addr(m, c, 0x29);
    c->ax = MENU_STRLEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_store);
}

/* Build the menu string in ss:(bp - 0x29). */
static bool build_menu(machine *m, cpu *c)
{
    push_frame_ptr(m, c, ARG_PTR);
    if (!call_00BA_2E03(m, c, 0x0E62))
        return false;

    bool include_dfe = true;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        push_frame_ptr(m, c, ARG_PTR);
        if (!call_00BA_2E46(m, c, 0x0E71))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        include_dfe = (get_al(c) != 0);
    }

    if (include_dfe) {
        if (!append_cs_str(m, c, CS_STR_0DFE, 0x0E85, 0x0E8F, 0x0E9D))
            return false;
    }

    if (!append_cs_str(m, c, CS_STR_0E05, 0x0EAD, 0x0EB7, 0x0EC5))
        return false;

    push_al(m, c, 0);
    if (!call_near_0FFF(m, c, 0x0ECC))
        return false;
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) != 0) {
        if (!append_cs_str(m, c, CS_STR_0E11, 0x0EE0, 0x0EEA, 0x0EF8))
            return false;
    }

    return append_cs_str(m, c, CS_STR_0E1A, 0x0F08, 0x0F12, 0x0F20);
}

/* Dispatch one choice byte from [bp - 0x2A]: 'G', 'D', 'Q', 'B', or 'S'. */
static bool dispatch_choice(machine *m, cpu *c, uint8_t ch)
{
    cmp8(c, ch, 0x47);
    if (ch == 0x47) {
        push_frame_ptr(m, c, ARG_PTR);
        if (!call_00BA_2686(m, c, 0x0F85))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
        wr8(m, c->es, c->di, get_al(c));
        return true;
    }
    cmp8(c, ch, 0x44);
    if (ch == 0x44) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        wr8(m, c->es, (uint16_t)(c->di + 3), 1);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
        wr8(m, c->es, c->di, 1);
        return true;
    }
    cmp8(c, ch, 0x51);
    if (ch == 0x51) {
        push_frame_ptr(m, c, ARG_PTR);
        if (!call_00BA_2637(m, c, 0x0FB6))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
        wr8(m, c->es, c->di, get_al(c));
        return true;
    }
    cmp8(c, ch, 0x42);
    if (ch == 0x42) {
        push_al(m, c, 1);
        if (!call_near_0FFF(m, c, 0x0FC9))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
        wr8(m, c->es, c->di, get_al(c));
        push_frame_ptr(m, c, ARG_PTR);
        if (!call_00BA_2637(m, c, 0x0FDA))
            return false;
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
        wr8(m, c->es, c->di, get_al(c));
        return true;
    }
    cmp8(c, ch, 0x53);
    if (ch == 0x53)
        return call_near_10F6(m, c, 0x0FEA);
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
    wr8(m, c->es, c->di, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x29), 0);

    if (!build_menu(m, c))
        return false;

    wr8(m, c->ss, (uint16_t)(c->bp - 0x2A), 0x20);
    for (;;) {
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
        push_cs_addr(m, c, CS_SET_0E25);
        if (!call_0AF8_0DC0(m, c, 0x0F32))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            return true;

        c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_OUT));
        uint8_t out_val = rd8(m, c->es, c->di);
        cmp8(c, out_val, 0);
        if (out_val != 0)
            return true;

        push_local_addr(m, c, 0x2B);
        push_cs_addr(m, c, CS_STR_0E26);
        if (!call_0AF8_0B0B(m, c, 0x0F52))
            return false;

        push_local_addr(m, c, 0x29);
        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 0);
        push_al(m, c, 0);
        c->di = DS_BYTE_6E31;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        if (!call_03C5_002A(m, c, 0x0F70))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x2A), get_al(c));

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x2A)));
        if (!dispatch_choice(m, c, get_al(c)))
            return false;
    }
}

static void ovl_002f_0e45(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_002f_0e45, 0x0E45u, ovl_002f_0e45)
