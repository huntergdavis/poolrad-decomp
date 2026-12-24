/* OVL_0038_0FAC, GAME.OVR unit 38h [0FACh,101Dh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00BA, 255B)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)

/* Positive offsets in this routine's stack frame. */
enum {
    ARG_LIMIT = 0x06,
    ARG_PTR   = 0x08
};

/* Data-segment and code-segment addresses used by this routine. */
enum {
    DS_PTR_5D92 = 0x5D92,
    DS_BYTE_6818 = 0x6818,
    DS_BYTE_6822 = 0x6822,
    DS_BYTE_6823 = 0x6823,
    CS_TEXT_0FA2 = 0x0FA2,
    FRAME_SZ = 0x0A
};

/* Push a far pointer stored at seg:off (segment word first, then offset word). */
static void push_far_ptr(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* Set AL to value and push AX (keeping whatever AH holds). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* True if the words at +CCh and +CEh behind the pointer DS:5D92 are not both 0. */
static bool has_link_word(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, DS_PTR_5D92);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCC));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCE)));
    return c->ax != 0;
}

/* Call 00BA:255B with far pointers DS:5D92 and [bp+8]; returns true if AL > 1. */
static bool check_255b(machine *m, cpu *c, bool *ok)
{
    push_far_ptr(m, c, c->ds, DS_PTR_5D92);
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    if (!call_00BA_255B(m, c, 0x0FD5)) {
        *ok = false;
        return false;
    }
    *ok = true;
    cmp8(c, get_al(c), 1);
    return get_al(c) > 1;
}

/* Call 00B0:0048 with byte args 1 and 0x64; returns true if AL <= [bp+6]. */
static bool check_0048(machine *m, cpu *c, bool *ok)
{
    push_al(m, c, 1);
    push_al(m, c, 0x64);
    if (!call_00B0_0048(m, c, 0x0FE4)) {
        *ok = false;
        return false;
    }
    *ok = true;
    uint8_t limit = rd8(m, c->ss, (uint16_t)(c->bp + ARG_LIMIT));
    cmp8(c, get_al(c), limit);
    return get_al(c) <= limit;
}

/* Show text from CS:0FA2 via 0AF8:0B0B into [bp-0x0A] and pass to 00BA:16EC. */
static bool show_text(machine *m, cpu *c)
{
    push_far_ptr(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
    c->di = (uint16_t)(c->bp - 0x0A);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = CS_TEXT_0FA2;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0FFE))
        return false;

    push_al(m, c, 0x0A);
    push_al(m, c, 1);
    return call_00BA_16EC(m, c, 0x1009);
}

static bool body(machine *m, cpu *c)
{
    c->sp = sub16(c, c->sp, FRAME_SZ);
    if (!has_link_word(m, c))
        return true;

    bool ok = true;
    if (!check_255b(m, c, &ok))
        return ok;
    if (!check_0048(m, c, &ok))
        return ok;
    if (!show_text(m, c))
        return false;

    wr8(m, c->ds, DS_BYTE_6818, 0);
    wr8(m, c->ds, DS_BYTE_6822, 0xFF);
    /* Lower the byte at DS:6823 by 1. */
    wr8(m, c->ds, DS_BYTE_6823, dec8(c, rd8(m, c->ds, DS_BYTE_6823)));
    return true;
}

static void ovl_0038_0fac(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_ovl_0038_0fac, 0x0FACu, ovl_0038_0fac)
