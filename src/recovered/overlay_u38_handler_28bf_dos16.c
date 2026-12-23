/* OVL_0038_28BF, GAME.OVR unit 38h [28BFh,2901h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(03E0, 007F)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00B0, 0057)

/* Positive offsets in this routine's stack frame: two far pointers. */
enum {
    ARG_PTR_A = 0x08,
    ARG_PTR_B = 0x0C
};

/* Code-segment text address and local buffer size. */
enum {
    CS_TEXT_28A5 = 0x28A5,
    FRAME_SZ     = 0x1A
};

/* Push a far pointer stored at ss:off (segment word first, then offset word). */
static void push_frame_ptr(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + off)));
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* Call 03E0:007F with far pointer [bp+0xC] and byte args 3 and 0. */
static bool call_007f(machine *m, cpu *c)
{
    push_frame_ptr(m, c, ARG_PTR_B);
    push_al(m, c, 3);
    push_al(m, c, 0);
    return call_03E0_007F(m, c, 0x28DE);
}

/* Copy text at CS:28A5 into [bp-0x1A] via 0AF8:0B0B, then pass it with [bp+0xC] and 3 to 00B0:0057. */
static bool show_text(machine *m, cpu *c)
{
    push_frame_ptr(m, c, ARG_PTR_B);
    push_al(m, c, 3);
    c->di = (uint16_t)(c->bp - 0x1A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = CS_TEXT_28A5;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x28F6))
        return false;
    return call_00B0_0057(m, c, 0x28FB);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
    wr8(m, c->es, (uint16_t)(c->di + 4), 0);
    if (!call_007f(m, c))
        return false;
    return show_text(m, c);
}

static void ovl_0038_28bf(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_28bf, 0x28BFu, ovl_0038_28bf)
