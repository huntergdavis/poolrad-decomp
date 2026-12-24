/* OVL_0038_2866, GAME.OVR unit 38h [2866h,28A5h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 008E)
DOS16_CALL_NEAR(001F)

/* Positive offsets in this routine's stack frame: two far pointers. */
enum {
    ARG_PTR_A = 0x08,
    ARG_PTR_B = 0x0C,
    FRAME_SZ  = 2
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

/* Call 00B0:008E with far pointer [bp+0xC] and byte at offset 0x32 of it; returns true if AL is 0. */
static bool returns_0_008e(machine *m, cpu *c, bool *ok)
{
    push_frame_ptr(m, c, ARG_PTR_B);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_B));
    push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 0x32)));
    if (!call_00B0_008E(m, c, 0x287F)) {
        *ok = false;
        return false;
    }
    *ok = true;
    set_al(c, or8(c, get_al(c), get_al(c)));
    return get_al(c) == 0;
}

/* Call near 001F with [bp+0xC], byte 0x66, byte at offset 3 of [bp+8], and word 1. */
static bool call_001f(machine *m, cpu *c)
{
    push_frame_ptr(m, c, ARG_PTR_B);
    push_al(m, c, 0x66);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR_A));
    push_al(m, c, rd8(m, c->es, (uint16_t)(c->di + 3)));
    c->ax = 1;
    push16(m, c, c->ax);
    if (!call_near_001F(m, c, 0x289C))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - 1), get_al(c));
    return true;
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    bool ok = true;
    if (!returns_0_008e(m, c, &ok))
        return ok;
    return call_001f(m, c);
}

static void ovl_0038_2866(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_2866, 0x2866u, ovl_0038_2866)
