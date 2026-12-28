/* OVL_001E_0928, GAME.OVR unit 1Eh [0928h,09B5h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_NEAR(0013)
DOS16_CALL_NEAR(00BF)

/* OVL_001E_0928 - Turbo Pascal routine, 0 arguments, 114h bytes of locals.
 * Record at the far pointer 5D92h/5D94h has a byte field 10Ch tested against
 * 7; local bytes bp-104h/bp-105h hold 0 and an answer that starts as 59h. */

/* LES the far pointer stored at DS:5D92h into DI (helper sets ES). */
static void load_rec_pointer(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x5D92);
}

/* LEA DI,[bp-114h]; PUSH SS; PUSH DI - far pointer to the local buffer. */
static void push_buffer_pointer(machine *m, cpu *c)
{
    c->di = (uint16_t)(c->bp - 0x114);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* Everything between prologue and epilogue. False = callee never returned. */
static bool body(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - 0x104), 0);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x105), 0x59);

    /* field 10Ch different from 7: initialise via 0AF8:0B0B(CS:090Ah),
     * then the local routine 0013h; keep its result byte in bp-105h */
    load_rec_pointer(m, c);
    uint8_t field = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, field, 7);
    if (field != 7) {
        push_buffer_pointer(m, c);
        c->di = 0x090A;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0955))
            return false;
        if (!call_near_0013(m, c, 0x0959))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x105), get_al(c));
    }

    /* CMP byte[bp-105h],59h; JNE skips to the end - block runs when still 59h */
    uint8_t sentinel = rd8(m, c->ss, (uint16_t)(c->bp - 0x105));
    cmp8(c, sentinel, 0x59);
    if (sentinel == 0x59) {
        /* 0AF8:0B0B(CS:0919h), then near 00BFh with AX=7D0h */
        push_buffer_pointer(m, c);
        c->di = 0x0919;
        push16(m, c, c->cs);
        push16(m, c, c->di);
        if (!call_0AF8_0B0B(m, c, 0x0974))
            return false;
        c->ax = 0x07D0;
        push16(m, c, c->ax);
        if (!call_near_00BF(m, c, 0x097C))
            return false;
        wr8(m, c->ss, (uint16_t)(c->bp - 0x105), get_al(c));

        /* CMP again, and the record field once more; JNE ends it */
        sentinel = rd8(m, c->ss, (uint16_t)(c->bp - 0x105));
        cmp8(c, sentinel, 0x59);
        if (sentinel == 0x59) {
            load_rec_pointer(m, c);
            field = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
            cmp8(c, field, 7);
            if (field == 7) {
                /* field 10Ch = 0, field 10Dh = 1, field 11Bh = 1 */
                load_rec_pointer(m, c);
                wr8(m, c->es, (uint16_t)(c->di + 0x10C), 0);
                load_rec_pointer(m, c);
                wr8(m, c->es, (uint16_t)(c->di + 0x10D), 1);
                load_rec_pointer(m, c);
                wr8(m, c->es, (uint16_t)(c->di + 0x11B), 1);
            }
        }
    }
    return true;
}

static void ovl_001e_0928(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x114);   /* SUB SP,114h: the CMP that follows replaces the FLAGS */
    if (!body(m, c))
        return;                        /* a callee did not come back */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_temple_stone_to_flesh, 0x0928u, ovl_001e_0928)
