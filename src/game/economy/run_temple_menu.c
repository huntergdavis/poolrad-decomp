/* OVL_001E_0D09, GAME.OVR unit 1Eh [0D09h,0F32h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00BA, 27D9)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(0AF8, 16A8)
DOS16_CALL_FAR(008F, 004D)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_NEAR(09D7)
DOS16_CALL_FAR(0085, 0039)
DOS16_CALL_FAR(008F, 0034)
DOS16_CALL_FAR(008F, 002A)
DOS16_CALL_FAR(008F, 002F)
DOS16_CALL_FAR(008F, 0066)
DOS16_CALL_FAR(0709, 0768)
DOS16_CALL_FAR(002B, 0061)
DOS16_CALL_FAR(0709, 0DD3)
DOS16_CALL_FAR(0085, 0052)

/* Stack frame offsets below bp. */
enum {
    LOC_KEY       = 0x001,
    LOC_DONE      = 0x002,
    LOC_FLAG_03   = 0x003,
    LOC_MENU_BUF  = 0x02C,
    LOC_HAS_A     = 0x02D,
    LOC_BYTE_2E   = 0x02E,
    LOC_CHOICE    = 0x02F,
    LOC_FLAG_30   = 0x030,
    LOC_HDR_BUF   = 0x031,
    LOC_MSG_60    = 0x060,
    LOC_MSG_7B    = 0x07B,
    FRAME_SIZE    = 0x07C
};

/* Global addresses in DS. */
enum {
    DS_5D92 = 0x5D92,
    DS_5D94 = 0x5D94,
    DS_67F4 = 0x67F4,
    DS_6DC0 = 0x6DC0
};

static void push_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = off;
    push16(m, c, seg);
    push16(m, c, c->di);
}

static bool show_box_text(machine *m, cpu *c, uint16_t local_off, uint16_t cs_off,
                          uint16_t r1, uint16_t r2)
{
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - local_off));
    push_ptr(m, c, c->cs, cs_off);
    if (!call_0AF8_0B0B(m, c, r1))
        return false;
    return call_0709_0768(m, c, r2);
}

static bool handle_exit_key(machine *m, cpu *c)
{
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HAS_A));
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BYTE_2E));
    if (!call_008F_004D(m, c, 0x0E23))
        return false;

    uint8_t has_a = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_A));
    cmp8(c, has_a, 0);
    if (has_a == 0) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        return true;
    }

    push_ptr(m, c, c->cs, 0x0C85);
    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0E3F)) return false;

    if (!show_box_text(m, c, LOC_MSG_7B, 0x0C8E, 0x0E60, 0x0E65)) return false;
    if (!show_box_text(m, c, LOC_MSG_60, 0x0CD9, 0x0E86, 0x0E8B)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_BUF));
    push_ptr(m, c, c->cs, 0x0C84);
    if (!call_0AF8_0B0B(m, c, 0x0E9A)) return false;

    push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    if (!call_002B_0061(m, c, 0x0EB3)) return false;
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE), get_al(c));

    uint8_t ch = rd8(m, c->ss, (uint16_t)(c->bp - LOC_CHOICE));
    cmp8(c, ch, 1);
    if (ch == 1) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 1);
        return true;
    }

    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0x11);
    push_byte_arg(m, c, 0x26);
    push_byte_arg(m, c, 0x16);
    return call_0709_0DD3(m, c, 0x0ED3);
}

static bool handle_menu_key(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
    cmp8(c, get_al(c), 0x48);
    if (get_al(c) == 0x48) {
        uint8_t f03 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_03));
        cmp8(c, f03, 0);
        if (f03 == 0)
            return call_near_09D7(m, c, 0x0DBE);
        return true;
    }

    cmp8(c, get_al(c), 0x56);
    if (get_al(c) == 0x56) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FLAG_03));
        return call_0085_0039(m, c, 0x0DCF);
    }

    cmp8(c, get_al(c), 0x54);
    if (get_al(c) == 0x54)
        return call_008F_0034(m, c, 0x0DDB);

    cmp8(c, get_al(c), 0x50);
    if (get_al(c) == 0x50) {
        uint8_t f03 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_03));
        cmp8(c, f03, 0);
        if (f03 == 0)
            return call_008F_002A(m, c, 0x0DED);
        return true;
    }

    cmp8(c, get_al(c), 0x53);
    if (get_al(c) == 0x53)
        return call_008F_002F(m, c, 0x0DF9);

    cmp8(c, get_al(c), 0x41);
    if (get_al(c) == 0x41) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FLAG_30));
        return call_008F_0066(m, c, 0x0E0A);
    }

    cmp8(c, get_al(c), 0x45);
    if (get_al(c) == 0x45)
        return handle_exit_key(m, c);

    cmp8(c, get_al(c), 0x47);
    if (get_al(c) == 0x47) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        return call_0085_0052(m, c, 0x0EE8);
    }

    cmp8(c, get_al(c), 0x4F);
    if (get_al(c) == 0x4F) {
        push_byte_arg(m, c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        return call_0085_0052(m, c, 0x0EF7);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ds, PR_GAME_MODE, 1);
    if (!call_00BA_27D9(m, c, 0x0D19)) return false;
    push16(m, c, rd16(m, c->ds, DS_5D94));
    push16(m, c, rd16(m, c->ds, DS_5D92));
    if (!call_00BA_0767(m, c, 0x0D26)) return false;

    push_ptr(m, c, c->ds, DS_67F4);
    c->ax = 0x1C;
    push16(m, c, c->ax);
    push_byte_arg(m, c, 0);
    if (!call_0AF8_16A8(m, c, 0x0D37)) return false;

    wr8(m, c->ds, DS_6DC0, 0);
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_DONE), 0);

    for (;;) {
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HAS_A));
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_BYTE_2E));
        if (!call_008F_004D(m, c, 0x0D4F)) return false;

        uint8_t has_a = rd8(m, c->ss, (uint16_t)(c->bp - LOC_HAS_A));
        cmp8(c, has_a, 0);
        push_ptr(m, c, c->cs, has_a != 0 ? 0x0C3F : 0x0C67);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
        c->ax = 0x28;
        push16(m, c, c->ax);
        if (!call_0AF8_0B25(m, c, has_a != 0 ? 0x0D68 : 0x0D7D)) return false;

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_HDR_BUF));
        push_ptr(m, c, c->cs, 0x0C84);
        if (!call_0AF8_0B0B(m, c, 0x0D8C)) return false;

        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_MENU_BUF));
        push_byte_arg(m, c, 0x0D);
        push_byte_arg(m, c, 0x0A);
        push_byte_arg(m, c, 0x0F);
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0);
        push_ptr(m, c, c->ss, (uint16_t)(c->bp - LOC_FLAG_03));
        if (!call_03C5_002A(m, c, 0x0DAA)) return false;
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_KEY), get_al(c));

        if (!handle_menu_key(m, c))
            return false;

        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOC_KEY)));
        cmp8(c, get_al(c), 0x42);
        if (get_al(c) != 0x42)
            cmp8(c, get_al(c), 0x54);
        if (get_al(c) == 0x42 || get_al(c) == 0x54) {
            if (!call_00BA_27D9(m, c, 0x0F07)) return false;
        } else {
            cmp8(c, get_al(c), 0x41);
            if (get_al(c) == 0x41) {
                uint8_t f30 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_FLAG_30));
                cmp8(c, f30, 0);
                if (f30 != 0) {
                    if (!call_00BA_27D9(m, c, 0x0F18)) return false;
                }
            }
        }

        push16(m, c, rd16(m, c->ds, DS_5D94));
        push16(m, c, rd16(m, c->ds, DS_5D92));
        if (!call_00BA_0767(m, c, 0x0F25)) return false;

        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }
    return true;
}

static void ovl_001e_0d09(machine *m, cpu *c)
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

DOS16_HANDLER(pr_run_temple_menu, 0x0D09u, ovl_001e_0d09)
