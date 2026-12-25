/* OVL_009E_0CB7, GAME.OVR unit 9Eh [0CB7h,0D63h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(0FD2)
DOS16_CALL_NEAR(0DE3)
DOS16_CALL_NEAR(02FA)

/* Frame slots. Arguments sit above BP (the far record pointer at BP+0xC/BP+0xE,
   another at BP+0x8/BP+0xA, and a byte argument at BP+6); the two locals
   are the result flag at BP-1 and the byte read from the record at BP-2.
   The shared counter byte lives at DS:6822h. */
enum { REC_OFF = 0x0C, REC_SEG = 0x0E, OTHER_OFF = 0x08, OTHER_SEG = 0x0A, ARG6 = 0x06 };
enum { FLAG = -1, BYTE = -2 };
enum { COUNTER = 0x6822 };

/* 0D5A: MOV AL, BYTE [BP-1] before the epilogue. */
static void load_result(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, frame_address(c, FLAG)));
}

/* Body from prologue to epilogue; false means a callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* CALL 0FD2h with the record far pointer. */
    push_frame_far_pointer(m, c, REC_OFF);
    if (!call_near_0FD2(m, c, 0x0CCB))
        return false;

    /* CALL 0DE3h with the two byte bounds 01h and 14h. */
    push_al(m, c, 0x01);
    push_al(m, c, 0x14);
    if (!call_near_0DE3(m, c, 0x0CD5))
        return false;

    /* MOV BYTE DS:6822,AL ; CMP BYTE DS:6822,1 ; JLE -> tail */
    wr8(m, c->ds, COUNTER, get_al(c));
    uint8_t count = rd8(m, c->ds, COUNTER);
    sub8(c, count, 1);
    if ((int8_t)count <= 1) {
        load_result(m, c);
        return true;
    }

    /* CMP BYTE DS:6822,14h ; JNE -> skip the write of 64h */
    count = rd8(m, c->ds, COUNTER);
    sub8(c, count, 0x14);
    if (count == 0x14)
        wr8(m, c->ds, COUNTER, 0x64);

    /* CALL 02FAh with 0Ah and the record far pointer. */
    push_al(m, c, 0x0A);
    push_frame_far_pointer(m, c, REC_OFF);
    if (!call_near_02FA(m, c, 0x0CF8))
        return false;

    /* CALL 02FAh with 10h and the other far pointer. */
    push_al(m, c, 0x10);
    push_frame_far_pointer(m, c, OTHER_OFF);
    if (!call_near_02FA(m, c, 0x0D05))
        return false;

    /* CMP BYTE ES:[DI+10Eh],0 : JNE takes the 6E0h byte, else 6E2h. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    uint8_t marker = rd8(m, c->es, (uint16_t)(c->di + 0x10E));
    sub8(c, marker, 0);
    c->di = les(m, c, c->ds, 0x49D6);
    uint16_t byte_off = (marker != 0) ? 0x6E0 : 0x6E2;
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + byte_off)));
    wr8(m, c->ss, frame_address(c, BYTE), get_al(c));

    /* CMP BYTE DS:6822,0 ; JL -> tail */
    count = rd8(m, c->ds, COUNTER);
    sub8(c, count, 0);
    if ((int8_t)count < 0) {
        load_result(m, c);
        return true;
    }

    /* BX = byte argument, CX = the byte from the record, DX = byte ES:[DI+110h]. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG6)));
    clear_ah_after_xor(c);
    c->bx = c->ax;

    set_al(c, rd8(m, c->ss, frame_address(c, BYTE)));
    cbw(c);
    c->cx = c->ax;

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x110)));
    clear_ah_after_xor(c);
    c->dx = c->ax;

    /* AX = DS:6822 (sign extended) + DX + CX ; CMP AX,BX ; JL -> tail */
    set_al(c, rd8(m, c->ds, COUNTER));
    cbw(c);
    c->ax = add16(c, c->ax, c->dx);
    c->ax = add16(c, c->ax, c->cx);
    sub16(c, c->ax, c->bx);
    if ((int16_t)c->ax >= (int16_t)c->bx)
        wr8(m, c->ss, frame_address(c, FLAG), 1);

    load_result(m, c);
    return true;
}

static void ovl_009e_0cb7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);
    wr8(m, c->ss, frame_address(c, FLAG), 0);

    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_ovl_009e_0cb7, 0x0CB7u, ovl_009e_0cb7)
