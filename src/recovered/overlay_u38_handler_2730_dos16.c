/* OVL_0038_2730, GAME.OVR unit 38h [2730h,27D9h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(00B0, 008E)
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00B0, 0052)
DOS16_CALL_FAR(00B0, 002A)

/* Stack frame slots of ovl_0038_2730, all read through SS relative to BP. */
enum { OBJ = 0x08, OBJSEG = 0x0A, REC = 0x0C };

/* PUSH word [bp+N+2] ; PUSH word [bp+N] -- far pointer, segment word first. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* MOV AL,value ; PUSH AX (AH keeps whatever it held). */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* les di, ptr [bp + 0xc] -- DI = record offset, ES = its segment. */
static void load_record(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC));
}

/* Everything between the prologue and the epilogue. False = a callee never returned. */
static bool body(machine *m, cpu *c)
{
    uint16_t local = (uint16_t)(c->bp - 1);   /* byte reserved by "sub sp, 2" */
    wr8(m, c->ss, local, 0);

    /* record byte +10Ch = 5 and byte +0Eh behind the pointer at +108h below 6: local = 6 - that byte */
    load_record(m, c);
    uint8_t state = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, state, 5);
    if (state == 5) {
        load_record(m, c);
        c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
        uint8_t byte0e = rd8(m, c->es, (uint16_t)(c->di + 0x0E));
        cmp8(c, byte0e, 6);
        if (byte0e < 6) {
            load_record(m, c);
            c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x0E)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));   /* XOR AH,AH */
            c->dx = c->ax;
            c->ax = 6;
            c->ax = sub16(c, c->ax, c->dx);
            wr8(m, c->ss, local, get_al(c));
        }
    }

    /* 276C: record byte +10Ch = 4: local = 6 */
    load_record(m, c);
    uint8_t state_again = rd8(m, c->es, (uint16_t)(c->di + 0x10C));
    cmp8(c, state_again, 4);
    if (state_again == 4)
        wr8(m, c->ss, local, 6);

    /* 277B: CMP local,0 ; JBE to the epilogue */
    uint8_t count = rd8(m, c->ss, local);
    cmp8(c, count, 0);
    if (count == 0)
        return true;

    /* call 00B0:008E with the record pointer and local (as AL) */
    push_frame_pointer(m, c, REC);
    set_al(c, rd8(m, c->ss, local));
    push16(m, c, c->ax);
    if (!call_00B0_008E(m, c, 0x2790))
        return false;

    /* OR AL,AL : JE -> epilogue */
    set_al(c, or8(c, get_al(c), get_al(c)));
    if (get_al(c) == 0)
        return true;

    /* push the record pointer and 5Fh, which stay for 00B0:0052, then 1 and 4 for 00B0:0048 */
    push_frame_pointer(m, c, REC);
    push_al(m, c, 0x5F);
    push_al(m, c, 0x01);
    push_al(m, c, 0x04);
    if (!call_00B0_0048(m, c, 0x27A8))
        return false;

    /* XOR AH,AH ; INC AX ; PUSH AX ; then 0FFh and 1 for 00B0:0052 */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    push_al(m, c, 0xFF);
    push_al(m, c, 0x01);
    if (!call_00B0_0052(m, c, 0x27B7))
        return false;

    /* 27B7: clear byte +4 behind the pointer at bp+8 */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + OBJ));
    wr8(m, c->es, (uint16_t)(c->di + 4), 0);

    /* call 00B0:002A with the record pointer, 63h and the pointer at bp+8 */
    push_frame_pointer(m, c, REC);
    push_al(m, c, 0x63);
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + OBJSEG)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + OBJ)));
    return call_00B0_002A(m, c, 0x27D3);
}

static void ovl_0038_2730(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);   /* SUB SP,2 sets FLAGS that survive to the first call */
    if (!body(m, c))
        return;
    c->sp = c->bp;               /* 27D3: MOV SP,BP */
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_0038_2730, 0x2730u, ovl_0038_2730)
