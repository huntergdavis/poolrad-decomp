/* OVL_0020_0916, GAME.OVR unit 20h [0916h,0B02h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_FAR(0AF8, 1366)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(03C5, 002A)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_VAL_LO = 0x06,
    ARG_VAL_HI = 0x08
};

/* Data-segment and code-segment addresses. */
enum {
    DS_BYTE_443A = 0x443A,
    DS_BYTE_443B = 0x443B,
    DS_BYTE_84D4 = 0x84D4,
    DS_BYTE_84DA = 0x84DA,
    CS_STR_083C  = 0x083C,
    CS_STR_083D  = 0x083D,
    CS_STR_0855  = 0x0855,
    CS_STR_086C  = 0x086C,
    CS_STR_087F  = 0x087F,
    CS_STR_0893  = 0x0893,
    CS_STR_08B1  = 0x08B1,
    CS_STR_08C7  = 0x08C7,
    CS_STR_08E0  = 0x08E0,
    CS_STR_08F3  = 0x08F3,
    FRAME_SZ     = 0x210,
    MAX_STRLEN   = 0xFF
};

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

/* Copy CS:cs_off into ss:(bp - disp) and display at (x, y) with attribute 0x0A via 0709:0626. */
static bool show_cs_line(machine *m, cpu *c, uint8_t x, uint8_t y, uint16_t disp,
                         uint16_t cs_off, uint16_t ret_copy, uint16_t ret_show)
{
    push_al(m, c, x);
    push_al(m, c, y);
    push_al(m, c, 0x0A);
    push_local_addr(m, c, disp);
    push_cs_addr(m, c, cs_off);
    if (!call_0AF8_0B0B(m, c, ret_copy))
        return false;
    return call_0709_0626(m, c, ret_show);
}

/* Choose and display the status line at (1, 3) based on DS:443A, 84D4, 84DA, and 443B. */
static bool show_status_line(machine *m, cpu *c)
{
    uint8_t b443a = rd8(m, c->ds, DS_BYTE_443A);
    cmp8(c, b443a, 0);
    bool take_first = (b443a != 0);
    if (!take_first) {
        uint8_t b84d4 = rd8(m, c->ds, DS_BYTE_84D4);
        cmp8(c, b84d4, 0);
        take_first = (b84d4 != 0);
    }

    if (take_first) {
        uint8_t b84d4 = rd8(m, c->ds, DS_BYTE_84D4);
        cmp8(c, b84d4, 0);
        if (b84d4 != 0) {
            uint8_t b84da = rd8(m, c->ds, DS_BYTE_84DA);
            cmp8(c, b84da, 0);
            if (b84da == 0) {
                if (!show_cs_line(m, c, 1, 3, 0x127, CS_STR_083D, 0x0981, 0x0986))
                    return false;
                c->ax = xor16(c, c->ax, c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp + ARG_VAL_LO), c->ax);
                wr16(m, c->ss, (uint16_t)(c->bp + ARG_VAL_HI), c->ax);
                return true;
            }
            cmp8(c, b84d4, 0);
            return show_cs_line(m, c, 1, 3, 0x126, CS_STR_0855, 0x09B0, 0x09B5);
        }
        return show_cs_line(m, c, 1, 3, 0x122, CS_STR_086C, 0x09D0, 0x09D5);
    }

    uint8_t b443b = rd8(m, c->ds, DS_BYTE_443B);
    cmp8(c, b443b, 0);
    if (b443b != 0) {
        if (!show_cs_line(m, c, 1, 3, 0x123, CS_STR_087F, 0x09F7, 0x09FC))
            return false;
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + ARG_VAL_LO), c->ax);
        wr16(m, c->ss, (uint16_t)(c->bp + ARG_VAL_HI), c->ax);
        return true;
    }
    return show_cs_line(m, c, 1, 3, 0x12D, CS_STR_0893, 0x0A1F, 0x0A24);
}

/* Format the 32-bit value [bp+8]:[bp+6] into [bp-0xB], prepend CS:08B1/08C7, and display at (1, 5). */
static bool show_value_line(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_VAL_HI)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_VAL_LO)));
    c->ax = xor16(c, c->ax, c->ax);
    push16(m, c, c->ax);
    push_local_addr(m, c, 0x0B);
    c->ax = 0x000A;
    push16(m, c, c->ax);
    if (!call_0AF8_1366(m, c, 0x0A3B))
        return false;

    uint8_t b84d4 = rd8(m, c->ds, DS_BYTE_84D4);
    cmp8(c, b84d4, 0);
    bool nonzero = (b84d4 != 0);
    push_local_addr(m, c, 0x20F);
    push_cs_addr(m, c, nonzero ? CS_STR_08B1 : CS_STR_08C7);
    if (!call_0AF8_0B0B(m, c, nonzero ? 0x0A52 : 0x0A7D))
        return false;
    push_local_addr(m, c, 0x0B);
    if (!call_0AF8_0B98(m, c, nonzero ? 0x0A5C : 0x0A87))
        return false;
    push_local_addr(m, c, 0x10B);
    c->ax = MAX_STRLEN;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, nonzero ? 0x0A6B : 0x0A96))
        return false;

    push_al(m, c, 1);
    push_al(m, c, 5);
    push_al(m, c, 0x0A);
    push_local_addr(m, c, 0x10B);
    return call_0709_0626(m, c, 0x0AAA);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x10E), 0);

    push_al(m, c, 0x01);
    push_al(m, c, 0x01);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, 0x00);
    push_al(m, c, 0x0F);
    push_local_addr(m, c, 0x110);
    push_cs_addr(m, c, CS_STR_083C);
    if (!call_0AF8_0B0B(m, c, 0x0944))
        return false;
    if (!call_03F1_02E8(m, c, 0x0949))
        return false;

    if (!show_status_line(m, c))
        return false;
    if (!show_value_line(m, c))
        return false;
    if (!show_cs_line(m, c, 1, 7, 0x122, CS_STR_08E0, 0x0AC3, 0x0AC8))
        return false;

    push_local_addr(m, c, 0x10E);
    push_local_addr(m, c, 0x132);
    push_cs_addr(m, c, CS_STR_08F3);
    if (!call_0AF8_0B0B(m, c, 0x0ADE))
        return false;
    push_al(m, c, 0x0F);
    push_al(m, c, 0x0F);
    push_al(m, c, 0x0F);
    push_al(m, c, 1);
    push_al(m, c, 0);
    push_local_addr(m, c, 0x10F);
    if (!call_03C5_002A(m, c, 0x0AF8))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 0x10C), get_al(c));
    return true;
}

static void ovl_0020_0916(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_0020_0916, 0x0916u, ovl_0020_0916)
