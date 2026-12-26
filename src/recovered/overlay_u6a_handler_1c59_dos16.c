/* OVL_006A_1C59, GAME.OVR unit 6Ah [1C59h,1E23h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_NEAR(1780)
DOS16_CALL_NEAR(18E5)
DOS16_CALL_NEAR(1A97)
DOS16_CALL_FAR(0078, 002F)
DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B98)

/* Data-segment and code-segment addresses. */
enum {
    DS_STR_055A  = 0x055A,
    DS_BYTE_49F5 = 0x49F5,
    DS_BYTE_49F6 = 0x49F6,
    DS_PTR_5D92  = 0x5D92,
    CS_SET_1BF0  = 0x1BF0,
    CS_STR_1BF1  = 0x1BF1,
    CS_STR_1C10  = 0x1C10,
    CS_STR_1C18  = 0x1C18,
    CS_STR_1C26  = 0x1C26,
    CS_STR_1C35  = 0x1C35,
    CS_STR_1C44  = 0x1C44,
    CS_STR_1C54  = 0x1C54,
    FRAME_SZ     = 0x12C,
    MENU_STRLEN  = 0x28
};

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

/* Call 0AF8:0DC0 with byte ch and CS:1BF0; returns true when ZF is set. */
static bool matches_cs_1bf0(machine *m, cpu *c, uint8_t ch, uint16_t ret_ip, bool *ok)
{
    push_al(m, c, ch);
    push_cs_addr(m, c, CS_SET_1BF0);
    if (!call_0AF8_0DC0(m, c, ret_ip)) {
        *ok = false;
        return false;
    }
    *ok = true;
    return /* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ flag_z(c);
}

/* Copy cs:cs_off into local buffer ss:(bp - 0x2C) with max length 0x28. */
static bool copy_cs_to_2c(machine *m, cpu *c, uint16_t cs_off, uint16_t ret_ip)
{
    push_cs_addr(m, c, cs_off);
    push_local_addr(m, c, 0x2C);
    c->ax = MENU_STRLEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_ip);
}

/* Append cs:cs_off to local buffer ss:(bp - 0x2C) via temp buffer ss:(bp - 0x12C). */
static bool append_cs_to_2c(machine *m, cpu *c, uint16_t cs_off,
                            uint16_t ret_copy, uint16_t ret_cat, uint16_t ret_store)
{
    push_local_addr(m, c, 0x12C);
    push_local_addr(m, c, 0x2C);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;
    push_cs_addr(m, c, cs_off);
    if (!call_0AF8_0B98(m, c, ret_cat))
        return false;
    push_local_addr(m, c, 0x2C);
    c->ax = MENU_STRLEN;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, ret_store);
}

/* Toggle byte at DS:addr between 0 and 1. */
static void toggle_ds_byte(machine *m, cpu *c, uint16_t addr)
{
    uint8_t old = rd8(m, c->ds, addr);
    cmp8(c, old, 0);
    set_al(c, 0);
    if (old == 0)
        c->ax = inc16(c, c->ax);
    wr8(m, c->ds, addr, get_al(c));
}

/* Submenu for choice 'P': build menu string from DS:49F6/49F5, prompt, and toggle on 'M'/'P'. */
static bool run_submenu_p(machine *m, cpu *c)
{
    bool ok = true;
    for (;;) {
        uint8_t b49f6 = rd8(m, c->ds, DS_BYTE_49F6);
        cmp8(c, b49f6, 0);
        if (b49f6 != 0) {
            if (!copy_cs_to_2c(m, c, CS_STR_1C18, 0x1D1C))
                return false;
        } else {
            if (!copy_cs_to_2c(m, c, CS_STR_1C26, 0x1D31))
                return false;
        }

        uint8_t b49f5 = rd8(m, c->ds, DS_BYTE_49F5);
        cmp8(c, b49f5, 0);
        if (b49f5 != 0) {
            if (!append_cs_to_2c(m, c, CS_STR_1C35, 0x1D48, 0x1D52, 0x1D60))
                return false;
        } else {
            if (!append_cs_to_2c(m, c, CS_STR_1C44, 0x1D72, 0x1D7C, 0x1D8A))
                return false;
        }

        if (!append_cs_to_2c(m, c, CS_STR_1C54, 0x1D9A, 0x1DA4, 0x1DB2))
            return false;

        push_local_addr(m, c, 0x2D);
        push_cs_addr(m, c, CS_STR_1BF1);
        if (!call_0AF8_0B0B(m, c, 0x1DC1))
            return false;

        push_local_addr(m, c, 0x2C);
        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 0);
        push_al(m, c, 1);
        push_local_addr(m, c, 3);
        if (!call_03C5_002A(m, c, 0x1DDF))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 2), get_al(c));

        uint8_t sub_ch = rd8(m, c->ss, (uint16_t)(c->bp - 2));
        set_al(c, sub_ch);
        cmp8(c, sub_ch, 0x4D);
        if (sub_ch == 0x4D) {
            toggle_ds_byte(m, c, DS_BYTE_49F6);
        } else {
            cmp8(c, sub_ch, 0x50);
            if (sub_ch == 0x50)
                toggle_ds_byte(m, c, DS_BYTE_49F5);
        }

        if (!matches_cs_1bf0(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 2)), 0x1E17, &ok))
            return ok;
    }
}

/* Dispatch one choice byte stored in [bp - 1]. */
static bool dispatch_main_choice(machine *m, cpu *c, uint8_t ch)
{
    cmp8(c, ch, 0x4F);
    if (ch == 0x4F)
        return call_near_1780(m, c, 0x1CD1);
    cmp8(c, ch, 0x44);
    if (ch == 0x44)
        return call_near_18E5(m, c, 0x1CDC);
    cmp8(c, ch, 0x53);
    if (ch == 0x53)
        return call_near_1A97(m, c, 0x1CE7);
    cmp8(c, ch, 0x49);
    if (ch == 0x49) {
        if (!call_0078_002F(m, c, 0x1CF3))
            return false;
        return call_00BA_27D9(m, c, 0x1CF8);
    }
    cmp8(c, ch, 0x50);
    if (ch == 0x50)
        return run_submenu_p(m, c);
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 1), 0x20);

    bool ok = true;
    while (matches_cs_1bf0(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)), 0x1C72, &ok)) {
        push_local_addr(m, c, 0x34);
        push_cs_addr(m, c, CS_STR_1C10);
        if (!call_0AF8_0B0B(m, c, 0x1C86))
            return false;

        c->di = DS_STR_055A;
        push16(m, c, c->ds);
        push16(m, c, c->di);
        push_al(m, c, 0x0D);
        push_al(m, c, 0x0A);
        push_al(m, c, 0x0F);
        push_al(m, c, 1);
        push_al(m, c, 1);
        push_local_addr(m, c, 3);
        if (!call_03C5_002A(m, c, 0x1CA4))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));

        uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp - 3));
        cmp8(c, flag, 0);
        if (flag != 0) {
            push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            if (!call_0085_0052(m, c, 0x1CB6))
                return false;
            push16(m, c, rd16(m, c->ds, (uint16_t)(DS_PTR_5D92 + 2)));
            push16(m, c, rd16(m, c->ds, DS_PTR_5D92));
            if (!call_00BA_0767(m, c, 0x1CC3))
                return false;
        } else {
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 1)));
            if (!dispatch_main_choice(m, c, get_al(c)))
                return false;
        }
    }
    return ok;
}

static void ovl_006a_1c59(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_006a_1c59, 0x1C59u, ovl_006a_1c59)
