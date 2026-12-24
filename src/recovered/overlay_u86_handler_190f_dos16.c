/* OVL_0086_190F, GAME.OVR unit 86h [190Fh,19C2h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(08C3)

/* Frame slots. */
enum {
    S_PTR1 = -4,   /* word slot: offset of the record pointer */
    S_PTR2 = -2,   /* word slot: segment of the record pointer */
    S_ARG = -0xf   /* word slot used as a call argument */
};

/* Data-segment addresses this routine reads and writes. */
enum {
    D_LEAF = 0x4844,      /* byte */
    D_TALLY = 0x6c94,     /* byte */
    D_CHOICE = 0x681b,    /* byte */
    D_TABSEG = 0x6c91,    /* word slots written in pairs */
    D_TABOFF = 0x6c93,
    D_PSEGTAB = 0x5d96,   /* word */
    D_OFFTAB = 0x5d98,    /* word */
    D_FARPOINTER = 0x5d92 /* far pointer: offset here, segment above it */
};

/* MOV AL,v; PUSH AX. The high byte pushed is whatever AH holds. */
static void push_al(machine *m, cpu *c, uint8_t v)
{
    set_al(c, v);
    push16(m, c, c->ax);
}

/* The two words kept for the record in the data-segment tables, and the
 * byte copied out of the leaf table. */
static void start_scan(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, D_FARPOINTER);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    wr8(m, c->ds, D_LEAF, get_al(c));
    wr8(m, c->ds, D_TALLY, 0);

    c->ax = rd16(m, c->ds, D_PSEGTAB);
    c->dx = rd16(m, c->ds, D_OFFTAB);
    wr16(m, c->ss, (uint16_t)(c->bp + S_PTR1), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + S_PTR2), c->dx);
}

/* The count in [04844h] minus the one in the record, and the pair of words
 * appended to the table at 6C91h, done only for a record that matches. */
static void add_match(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + S_PTR1));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;

    set_al(c, rd8(m, c->ds, D_LEAF));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = sub16(c, c->ax, c->dx);
    wr8(m, c->ds, D_LEAF, get_al(c));

    wr8(m, c->ds, D_TALLY, inc8(c, rd8(m, c->ds, D_TALLY)));

    c->cx = rd16(m, c->ss, (uint16_t)(c->bp + S_PTR1));
    c->bx = rd16(m, c->ss, (uint16_t)(c->bp + S_PTR2));
    set_al(c, rd8(m, c->ds, D_TALLY));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
    wr16(m, c->ds, (uint16_t)(c->di + D_TABSEG), c->cx);
    wr16(m, c->ds, (uint16_t)(c->di + D_TABOFF), c->bx);
}

/* One record: both tests must pass before the match is recorded. */
static void consider_record(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + S_PTR1));
    cmp8(c, rd8(m, c->es, (uint16_t)(c->di + 0x9F)), 0x0E);
    if (rd8(m, c->es, (uint16_t)(c->di + 0x9F)) != 0x0E)
        return;

    set_al(c, rd8(m, c->ds, D_LEAF));
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + S_PTR1));
    cmp8(c, get_al(c), rd8(m, c->es, (uint16_t)(c->di + 0x11B)));
    /* JB: the count in [04844h] is below the one in the record. JB is an
     * UNSIGNED test, so compare the bytes without widening them to int8_t. */
    if (get_al(c) < rd8(m, c->es, (uint16_t)(c->di + 0x11B)))
        return;

    add_match(m, c);
}

/* The next record: the pair stored at 104h and 106h into the record pointer. */
static void next_record(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + S_PTR1));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
    wr16(m, c->ss, (uint16_t)(c->bp + S_PTR1), c->ax);
    wr16(m, c->ss, (uint16_t)(c->bp + S_PTR2), c->dx);
}

/* Walks the records until the two pointer words are both zero. */
static void scan_records(machine *m, cpu *c)
{
    for (;;) {
        /* MOV AX,[bp-4]; OR AX,[bp-2]; JE ends the walk. */
        c->ax = rd16(m, c->ss, (uint16_t)(c->bp + S_PTR1));
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(c->bp + S_PTR2)));
        if (c->ax == 0)
            return;

        consider_record(m, c);
        next_record(m, c);
    }
}

/* The two calls that finish the routine. Returns false if a callee did not
 * come back. */
static bool finish(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ds, D_CHOICE));
    push16(m, c, c->ax);
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, 0);
    push_al(m, c, 0);

    c->di = (uint16_t)(c->bp + S_ARG);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* The far pointer CS:1904h, pushed as the last argument. */
    push16(m, c, c->cs);
    c->di = 0x1904;
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x19BA))
        return false;

    return call_near_08C3(m, c, 0x19BE);
}

static void ovl_0086_190f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x10);   /* SUB SP,10h sets FLAGS seen by the first call */

    start_scan(m, c);
    scan_records(m, c);

    if (!finish(m, c))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0086_190f, 0x190Fu, ovl_0086_190f)
