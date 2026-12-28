/* OVL_0033_1244, GAME.OVR unit 33h [1244h,12E1h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03E9, 0025)
DOS16_CALL_FAR(0AF8, 023F)
DOS16_CALL_NEAR(0810)
DOS16_CALL_NEAR(11B4)

/* OVL_0033:1244 -- builds a text string in the local buffer at BP-8 by chaining
 * the 0AF8:0B0B literal helper into the 03E9:0025 writer, then stores the
 * pointer the 0AF8:023F helper hands back and stamps three flag bytes inside the
 * record it points at. The stack pushes at BP-8 level are arguments for the
 * 03E9:0025 call, so they stay below the 0B0B call's own arguments. */

enum {
    LOCAL      = 8,       /* LEA DI, [BP-8]: the local buffer slot */
    MODE_BYTE  = 0x49FA,  /* the byte tested twice */
    LIT_FIRST  = 0x122C,  /* far offsets of the three literals in this unit */
    LIT_SECOND = 0x1234,
    LIT_THIRD  = 0x123C,
    PTR_OFF    = 0x6716,  /* where the returned pointer is stored */
    PTR_SEG    = 0x6718
};

/* One "literal into the buffer" pair of calls. The buffer address (SS, BP-8) is
 * pushed first and is only removed by the 03E9:0025 call, which removes 4 words. */
static bool emit_text(machine *m, cpu *c, uint16_t literal, uint8_t low_arg, uint8_t high_arg,
                      uint16_t ret_ip_0b0b, uint16_t ret_ip_025)
{
    c->di = (uint16_t)(c->bp - LOCAL);  /* LEA DI, [BP-8]: an address, no memory read */
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = literal;
    push16(m, c, c->cs);                /* the literal's far pointer: 0B0B's arguments */
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, ret_ip_0b0b))
        return false;

    set_al(c, low_arg);
    push16(m, c, c->ax);
    set_al(c, high_arg);
    push16(m, c, c->ax);
    return call_03E9_0025(m, c, ret_ip_025);
}

/* Everything between the prologue and the shared tail. Returns false when a
 * callee did not come back. */
static bool body(machine *m, cpu *c)
{
    uint8_t mode = rd8(m, c->ds, MODE_BYTE);
    sub8(c, mode, 1);                       /* 124A CMP byte ptr [49FA], 1 */
    if (mode == 1) {                        /* 124F JNE 126D */
        if (!emit_text(m, c, LIT_FIRST, 0x00, 0x18, 0x1260, 0x126B))
            return false;
    } else {
        if (!emit_text(m, c, LIT_SECOND, 0x00, 0x21, 0x127C, 0x1287))
            return false;
    }
    if (!emit_text(m, c, LIT_THIRD, 0x22, 0x05, 0x1296, 0x12A1))
        return false;

    /* 12A1..12A5: one argument word for the 0AF8:023F helper. */
    c->ax = 0x04E9;
    push16(m, c, c->ax);
    if (!call_0AF8_023F(m, c, 0x12AA))
        return false;

    /* 12AA..12AD: keep the pointer it returns. */
    wr16(m, c->ds, PTR_OFF, c->ax);
    wr16(m, c->ds, PTR_SEG, c->dx);

    /* 12B1..12C7: three flag bytes inside the record, with a fresh LES each time. */
    const uint8_t marks[3] = { 0, 1, 0 };
    for (unsigned n = 0; n < 3; ++n) {
        c->di = les(m, c, c->ds, PTR_OFF);
        wr8(m, c->es, (uint16_t)(c->di + 4 + n), marks[n]);
    }

    mode = rd8(m, c->ds, MODE_BYTE);        /* 12CC: the mode byte is read again */
    sub8(c, mode, 1);
    if (mode == 1)                          /* 12D1 JNE 12D9 */
        return call_near_0810(m, c, 0x12D7);
    return call_near_11B4(m, c, 0x12DD);    /* 12D9 push cs + call 11B4h */
}

static void ovl_0033_1244(machine *m, cpu *c)
{
    push16(m, c, c->bp);            /* 1244 PUSH BP */
    c->bp = c->sp;                  /* 1245 MOV BP, SP */
    c->sp = sub16(c, c->sp, 8);      /* 1247 SUB SP, 8 (its FLAGS survive to the call) */

    if (!body(m, c))
        return;                       /* a callee did not come back: change nothing more */

    c->sp = c->bp;                  /* 12DD MOV SP, BP */
    c->bp = pop16(m, c);            /* 12DF POP BP */
    retf(m, c, 0);                  /* 12E0 RETF */
}

DOS16_HANDLER(pr_allocate_battle_grid_and_dispatch_builder, 0x1244u, ovl_0033_1244)
