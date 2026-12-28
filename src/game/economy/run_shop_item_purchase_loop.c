/* OVL_0023_0361, GAME.OVR unit 23h [0361h,0474h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0030)
DOS16_CALL_FAR(0085, 0057)
DOS16_CALL_NEAR(0239)
DOS16_CALL_FAR(008F, 0052)
DOS16_CALL_FAR(008F, 005C)
DOS16_CALL_FAR(008F, 0057)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 1693)

static bool ask_239(machine *m, cpu *c, uint16_t ret_ip, bool *ends_round);
static bool round_tail(machine *m, cpu *c);
static bool after_5c(machine *m, cpu *c);
static bool subtract_and_call(machine *m, cpu *c);
static bool small_difference(machine *m, cpu *c);
static bool big_difference(machine *m, cpu *c);
static bool after_ask_57(machine *m, cpu *c);
static bool read_count_and_ask(machine *m, cpu *c);

/* The byte at bp-6h: 1 means the sweep may stop after this round. */
static void set_done(machine *m, cpu *c, uint8_t value)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 6), value);
}

static void push_frame_word(machine *m, cpu *c, uint16_t addr)
{
    push16(m, c, rd16(m, c->ss, addr));
}

/* The two words kept at 5D94h and 5D92h go on the stack as one far pointer. */
static void push_saved_pointer(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x5d94));
    push16(m, c, rd16(m, c->ds, 0x5d92));
}

/*
 * The 239h helper is given the two words at bp-2h and bp-4h plus the address
 * bp-0Fh, and it fills the byte there. Two different things are reported apart:
 * the return value says only whether the call came back, and the byte that was
 * filled comes out through `ends_round`, true when it is not zero. A call that
 * never came back must stop the whole routine, not just this round.
 */
static bool ask_239(machine *m, cpu *c, uint16_t ret_ip, bool *ends_round)
{
    push_frame_word(m, c, (uint16_t)(c->bp - 2));
    push_frame_word(m, c, (uint16_t)(c->bp - 4));
    c->di = (uint16_t)(c->bp - 0xf);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_0239(m, c, ret_ip))
        return false;                       /* the callee did not come back */

    uint8_t filled = rd8(m, c->ss, (uint16_t)(c->bp - 0xf));
    cmp8(c, filled, 0);
    *ends_round = filled != 0;              /* JNE ends the round */
    return true;
}

/* The tail every round ends with: the two calls at 453h. */
static bool round_tail(machine *m, cpu *c)
{
    c->di = (uint16_t)(c->bp - 0x27);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x34f;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0462))
        return false;
    return call_00BA_1693(m, c, 0x0467);
}

/* The pair the 5Ch helper returned is kept at bp-0Eh, then compared with bp-8h. */
static bool after_5c(machine *m, cpu *c)
{
    wr16(m, c->ss, (uint16_t)(c->bp - 0xe), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0xc), c->dx);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 8));
    c->dx = xor16(c, c->dx, c->dx);

    uint16_t low = rd16(m, c->ss, (uint16_t)(c->bp - 0xc));
    cmp16(c, c->dx, low);
    if ((int16_t)c->dx < (int16_t)low)      /* JL */
        return subtract_and_call(m, c);
    if ((int16_t)c->dx > (int16_t)low)      /* JG */
        return round_tail(m, c);

    uint16_t high = rd16(m, c->ss, (uint16_t)(c->bp - 0xe));
    cmp16(c, c->ax, high);
    if (c->ax > high)                       /* JA */
        return round_tail(m, c);
    return subtract_and_call(m, c);
}

/* bp-8h is taken off bp-0Eh and bp-0Ch, and the difference is kept there again. */
static bool subtract_and_call(machine *m, cpu *c)
{
    bool ends_round = false;

    if (!ask_239(m, c, 0x042a, &ends_round))
        return false;                       /* the callee did not come back: stop at once */
    if (ends_round)
        return true;                        /* the byte is not empty: the round ends */

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 8));
    c->dx = xor16(c, c->dx, c->dx);
    c->cx = c->ax;
    c->bx = c->dx;
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0xe));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 0xc));
    c->ax = sub16(c, c->ax, c->cx);
    c->dx = sbb16(c, c->dx, c->bx);
    wr16(m, c->ss, (uint16_t)(c->bp - 0xe), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0xc), c->dx);

    push_frame_word(m, c, (uint16_t)(c->bp - 0xe));
    return call_008F_0057(m, c, 0x0451);
}

/* The 52h helper is asked for the word kept at bp-0Ah. */
static bool small_difference(machine *m, cpu *c)
{
    bool ends_round = false;

    if (!ask_239(m, c, 0x03e1, &ends_round))
        return false;                       /* the callee did not come back: stop at once */
    if (ends_round)
        return true;                        /* the byte is not empty: the round ends */

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 0xa));
    c->ax = sub16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 8)));
    wr16(m, c->ss, (uint16_t)(c->bp - 0xa), c->ax);

    push_frame_word(m, c, (uint16_t)(c->bp - 0xa));
    return call_008F_0052(m, c, 0x03f8);
}

/* The 5Ch helper is asked with the word 67F4h, and its pair is kept at bp-0Eh. */
static bool big_difference(machine *m, cpu *c)
{
    c->di = 0x67f4;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_008F_005C(m, c, 0x0404))
        return false;
    return after_5c(m, c);
}

/* The 57h helper fills bp-0Ah; the pair there is compared with the word at bp-8h. */
static bool after_ask_57(machine *m, cpu *c)
{
    wr16(m, c->ss, (uint16_t)(c->bp - 0xa), c->ax);

    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 8));
    uint16_t filled = rd16(m, c->ss, (uint16_t)(c->bp - 0xa));
    cmp16(c, c->ax, filled);
    if (c->ax > filled)                     /* JA */
        return big_difference(m, c);
    return small_difference(m, c);
}

/* The byte at bp-5h is read twice after the 30h helper, once against 42h and once against 0Dh. */
static bool one_round(machine *m, cpu *c)
{
    c->di = (uint16_t)(c->bp - 5);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x13);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x15);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_0030(m, c, 0x0399))
        return false;

    uint8_t first = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    cmp8(c, first, 0x42);
    if (first == 0x42) {                  /* JE */
        set_done(m, c, 0);
        return read_count_and_ask(m, c);
    }

    uint8_t second = rd8(m, c->ss, (uint16_t)(c->bp - 5));
    cmp8(c, second, 0xd);
    if (second == 0xd) {                  /* JE */
        set_done(m, c, 0);
        return read_count_and_ask(m, c);
    }

    set_done(m, c, 1);
    return true;
}

/* The word at bp-4h is followed to the count at es:[di+3Ah], kept at bp-8h. */
static bool read_count_and_ask(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x3a));
    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);

    push_saved_pointer(m, c);
    if (!call_0085_0057(m, c, 0x03c7))
        return false;
    return after_ask_57(m, c);
}

static void ovl_0023_0361(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x28);

    /* The two words at bp-4h and bp-2h start empty; the pair at 6810h/6812h is kept at bp-13h. */
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->ax);
    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x13), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x11), c->dx);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x15), 1);

    for (;;) {
        if (!one_round(m, c))
            return;                       /* a callee did not come back: change nothing more */

        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - 6));
        cmp8(c, done, 0);
        if (done != 0)                    /* JNE */
            break;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_run_shop_item_purchase_loop, 0x0361u, ovl_0023_0361)
