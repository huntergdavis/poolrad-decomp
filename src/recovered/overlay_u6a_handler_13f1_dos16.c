/* OVL_006A_13F1, GAME.OVR unit 6Ah [13F1h,14A9h).
 * Written by Gemini Helium from the disassembly, made more readable by the coordinator;
 * checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_NEAR(04A1)
DOS16_CALL_NEAR(090A)
DOS16_CALL_NEAR(0B5B)
DOS16_CALL_NEAR(0FBC)
DOS16_CALL_NEAR(077A)

/* Frame bytes: the last key, and the byte that 03C5:002A sets beside it.
 * DONE is the pointer argument: the loop ends when the byte it points to is not 0. */
enum { KEY = 1, OTHER = 2, TEXT = 3, DONE = 6 };

static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* The address of a frame byte. */
static void push_frame_address(machine *m, cpu *c, uint16_t below_bp)
{
    c->di = (uint16_t)(c->bp - below_bp);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* The address of a constant in the code segment. */
static void push_code_address(machine *m, cpu *c, uint16_t offset)
{
    c->di = offset;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* Sets the byte OTHER and the byte KEY, which is what 03C5:002A returns. */
static bool read_key(machine *m, cpu *c)
{
    push_frame_address(m, c, TEXT);
    push_code_address(m, c, 0x13D2);
    if (!call_0AF8_0B0B(m, c, 0x1429))
        return false;

    c->di = 0x0531;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    push_al(m, c, 0x0D);
    push_al(m, c, 0x0A);
    push_al(m, c, 0x0F);
    push_al(m, c, 1);
    push_al(m, c, 1);
    push_frame_address(m, c, OTHER);
    if (!call_03C5_002A(m, c, 0x1447))
        return false;
    wr8(m, c->ss, (uint16_t)(c->bp - KEY), get_al(c));
    return true;
}

/* OTHER is not 0: the key goes to 0085:0052, the pointer at DS:5D92 to 00BA:0767. */
static bool pass_key_on(machine *m, cpu *c)
{
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - KEY)));
    if (!call_0085_0052(m, c, 0x1459))
        return false;
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    return call_00BA_0767(m, c, 0x1466);
}

/* CMP AL,key. The callee sees these FLAGS. */
static bool key_is(cpu *c, uint8_t key)
{
    cmp8(c, get_al(c), key);
    return get_al(c) == key;
}

/* OTHER is 0: each of five keys has its routine, any other key does nothing. */
static bool run_command(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - KEY)));
    if (key_is(c, 0x43)) /* C */
        return call_near_04A1(m, c, 0x1473);
    if (key_is(c, 0x4D)) /* M */
        return call_near_090A(m, c, 0x147D);
    if (key_is(c, 0x53)) /* S */
        return call_near_0B5B(m, c, 0x1487);
    if (key_is(c, 0x44)) /* D */
        return call_near_0FBC(m, c, 0x1491);
    if (key_is(c, 0x52)) { /* R: this one takes the pointer DONE */
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + DONE));
        push16(m, c, c->es);
        push16(m, c, c->di);
        return call_near_077A(m, c, 0x14A0);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - KEY), 0x20); /* a space, before the first key */

    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + DONE));
        const uint8_t done = rd8(m, c->es, c->di);
        cmp8(c, done, 0);
        if (done != 0)
            return true;

        /* 0AF8:0DC0 gets the key and the address 13D1h and answers in ZF: 0 ends the loop. */
        push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - KEY)));
        push_code_address(m, c, 0x13D1);
        if (!call_0AF8_0DC0(m, c, 0x1415))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            return true;

        if (!read_key(m, c))
            return false;
        const uint8_t other = rd8(m, c->ss, (uint16_t)(c->bp - OTHER));
        cmp8(c, other, 0);
        if (!(other != 0 ? pass_key_on(m, c) : run_command(m, c)))
            return false;
    }
}

static void ovl_006a_13f1(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4);
}

DOS16_HANDLER(pr_ovl_006a_13f1, 0x13F1u, ovl_006a_13f1)
