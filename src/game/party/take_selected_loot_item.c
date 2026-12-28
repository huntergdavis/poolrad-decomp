/* OVL_0020_0C06, GAME.OVR unit 20h [0C06h,0D20h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0B14)
DOS16_CALL_FAR(0028, 002A)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(00BA, 27D9)

/* The byte at bp-0Ah: 1 means the sweep is allowed to stop after this round. */
static void set_done(machine *m, cpu *c, uint8_t value)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 0xa), value);
}

/* Reads the pair at es:[di+2Ah] and es:[di+2Ch] into AX and DX. */
static void read_pair(machine *m, cpu *c, uint16_t di)
{
    c->ax = rd16(m, c->es, (uint16_t)(di + 0x2a));
    c->dx = rd16(m, c->es, (uint16_t)(di + 0x2c));
}

/* Copies the pair now in AX and DX back into the pointer kept at bp-8h. */
static void keep_pair(machine *m, cpu *c)
{
    wr16(m, c->ss, (uint16_t)(c->bp - 8), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 6), c->dx);
}

/*
 * Follows the pointer kept at bp-8h. It stops when the pair it points at is
 * the same pair as the one kept at bp-4h, and then writes that pair over the
 * pointer at bp-8h.
 */
static void follow_links(machine *m, cpu *c)
{
    for (;;) {
        c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
        read_pair(m, c, c->di);

        uint16_t end_dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
        cmp16(c, c->dx, end_dx);
        if (c->dx == end_dx) {
            uint16_t end_ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
            cmp16(c, c->ax, end_ax);
            if (c->ax == end_ax)
                break;
        }
        keep_pair(m, c);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    read_pair(m, c, c->di);
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    wr16(m, c->es, (uint16_t)(c->di + 0x2a), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2c), c->dx);
}

/* Writes the empty pair over the pair at the pointer kept at bp-4h. */
static void clear_pair(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2a), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x2c), c->ax);
}

/* The word pair kept at 6810h and 6812h is tested at the end of every round. */
static bool test_global_pair(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x6810);
    c->ax = or16(c, c->ax, rd16(m, c->ds, 0x6812));
    if (c->ax != 0)
        return true;                        /* JNE: straight to the end of the round */
    set_done(m, c, 1);
    return true;
}

/* The two words at bp-4h and bp-2h, pushed as the arguments of the 254h helper. */
static bool ask_about_pair(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    c->ax = 0x3f;
    push16(m, c, c->ax);
    if (!call_0AF8_0254(m, c, 0x0d01))
        return false;
    return test_global_pair(m, c);
}

static bool finish_sweep(machine *m, cpu *c);

/* AX and DX are taken from 6810h/6812h, kept at bp-8h, and matched against bp-4h/bp-2h. */
static bool sweep_once(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    keep_pair(m, c);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 8));
    c->dx = rd16(m, c->ss, (uint16_t)(c->bp - 6));

    uint16_t end_dx = rd16(m, c->ss, (uint16_t)(c->bp - 2));
    cmp16(c, c->dx, end_dx);
    if (c->dx != end_dx) {
        follow_links(m, c);
        return finish_sweep(m, c);
    }

    uint16_t end_ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
    cmp16(c, c->ax, end_ax);
    if (c->ax != end_ax) {
        follow_links(m, c);
        return finish_sweep(m, c);
    }

    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 4));
    read_pair(m, c, c->di);
    wr16(m, c->ds, 0x6810, c->ax);
    wr16(m, c->ds, 0x6812, c->dx);
    return finish_sweep(m, c);
}

/* The pair at bp-4h is emptied, then the round ends. */
static bool finish_sweep(machine *m, cpu *c)
{
    clear_pair(m, c);
    c->ax = rd16(m, c->ss, (uint16_t)(c->bp - 4));
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    if (c->ax != 0)                       /* JE: the 254h helper is skipped */
        return ask_about_pair(m, c);
    return test_global_pair(m, c);
}

/* The 2Ah helper fills the byte at bp-11h, which decides whether the sweep runs. */
static bool after_ask_to_14(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp - 4)));
    c->di = (uint16_t)(c->bp - 0x11);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0028_002A(m, c, 0x0c65))
        return false;

    uint8_t filled = rd8(m, c->ss, (uint16_t)(c->bp - 0x11));
    cmp8(c, filled, 0);
    if (filled != 0)                      /* JNE: the round ends here */
        return true;
    return sweep_once(m, c);
}

/* One round: the B14h helper is asked about four addresses, then the answer byte is read. */
static bool one_round(machine *m, cpu *c)
{
    c->di = (uint16_t)(c->bp - 9);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 4);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0xe);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x10);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_near_0B14(m, c, 0x0c3e))
        return false;

    uint8_t first = rd8(m, c->ss, (uint16_t)(c->bp - 9));
    cmp8(c, first, 0x54);
    if (first == 0x54) {                  /* JE */
        set_done(m, c, 0);
        return after_ask_to_14(m, c);
    }

    uint8_t second = rd8(m, c->ss, (uint16_t)(c->bp - 9));
    cmp8(c, second, 0xd);
    if (second == 0xd) {                  /* JE */
        set_done(m, c, 0);
        return after_ask_to_14(m, c);
    }

    set_done(m, c, 1);
    return true;
}

static void ovl_0020_0c06(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x12);

    /* The two words at bp-4h and bp-2h start empty; the pair at 6810h/6812h is kept at bp-0Eh. */
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 4), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 2), c->ax);
    c->ax = rd16(m, c->ds, 0x6810);
    c->dx = rd16(m, c->ds, 0x6812);
    wr16(m, c->ss, (uint16_t)(c->bp - 0xe), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0xc), c->dx);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp - 0x10), c->ax);

    for (;;) {
        if (!one_round(m, c))
            return;                       /* a callee did not come back: change nothing more */

        uint8_t done = rd8(m, c->ss, (uint16_t)(c->bp - 0xa));
        cmp8(c, done, 0);
        if (done != 0)                    /* JNE */
            break;
    }

    if (!call_00BA_27D9(m, c, 0x0d1c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_take_selected_loot_item, 0x0C06u, ovl_0020_0c06)
