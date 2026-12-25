/* OVL_03B9_0000, GAME.OVR unit 3B9h [0000h,0050h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0464, 0D71)
DOS16_CALL_FAR(0464, 1B52)
DOS16_CALL_FAR(0464, 1951)

/* Offsets in this routine's stack frame. */
enum {
    ARG_PTR  = 0x06,
    ARG_MODE = 0x0A,
    ARG_X    = 0x0C,
    ARG_Y    = 0x0E
};

/* Data segment globals. */
enum {
    DS_CTX_OFF = 0x4A20,
    DS_CTX_SEG = 0x4A22
};

/* Push a far pointer from the stack frame: segment first, then offset. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL,value; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Push decremented coordinates and draw/update via 0464:0D71 and 0464:1B52. */
static bool draw_shifted(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_Y));
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_X));
    c->ax = dec16(c, c->ax);
    push16(m, c, c->ax);

    push_al(m, c, 0);
    push_al(m, c, 1);
    push_frame_pointer(m, c, ARG_PTR);
    push16(m, c, rd16(m, c->ds, DS_CTX_SEG));
    push16(m, c, rd16(m, c->ds, DS_CTX_OFF));
    if (!call_0464_0D71(m, c, 0x0034))
        return false;
    return call_0464_1B52(m, c, 0x0039);
}

/* Pass original coordinates and pointer to 0464:1951. */
static bool draw_direct(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_Y)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_X)));
    push_frame_pointer(m, c, ARG_PTR);
    return call_0464_1951(m, c, 0x004C);
}

static bool body(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2)));
    if (c->ax == 0)
        return true;

    uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
    cmp8(c, mode, 0);
    if (mode != 0)
        return draw_shifted(m, c);
    return draw_direct(m, c);
}

static void ovl_03b9_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_03b9_0000, 0x0000u, ovl_03b9_0000)
