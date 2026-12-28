/* RES_00BA_272A, START.EXE segment BAh [272Ah,27D4h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)

/* Stack frame offsets (relative to BP). */
enum {
    ARG_B6 = 0x06,
    LOC_M1 = 0x01,
};

static bool call_pair(machine *m, cpu *c,
                      uint8_t a1, uint8_t a2, uint8_t a3,
                      uint8_t a4, uint8_t a5, uint8_t a6,
                      uint16_t ret_b0b, uint16_t ret_2e8)
{
    push_byte_arg(m, c, a1);
    push_byte_arg(m, c, a2);
    push_byte_arg(m, c, a3);
    push_byte_arg(m, c, a4);
    push_byte_arg(m, c, a5);
    push_byte_arg(m, c, a6);
    c->di = (uint16_t)(c->bp - LOC_M1);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x2729;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_b0b))
        return false;
    return call_03F1_02E8(m, c, ret_2e8);
}

static bool body(machine *m, cpu *c)
{
    if (!call_pair(m, c, 0x01, 0x01, 0x26, 0x16, 0x00, 0x0F, 0x2751, 0x2756))
        return false;
    if (!call_pair(m, c, 0x01, 0x11, 0x26, 0x16, 0x00, 0x0F, 0x2777, 0x277C))
        return false;
    if (!call_pair(m, c, 0x01, 0x01, 0x0F, 0x0F, 0x00, 0x0F, 0x279D, 0x27A2))
        return false;

    uint8_t arg = rd8(m, c->ss, (uint16_t)(c->bp + ARG_B6));
    cmp8(c, arg, 0);
    if (arg != 0)
        return call_pair(m, c, 0x03, 0x03, 0x0D, 0x0D, 0x00, 0x0F, 0x27C9, 0x27CE);

    return true;
}

static void res_00ba_272a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 2);
}

DOS16_HANDLER(pr_draw_three_fixed_ui_boxes_and_optional_fourth, 0x272Au, res_00ba_272a)
