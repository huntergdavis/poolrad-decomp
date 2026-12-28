/* OVL_0038_09C0, GAME.OVR unit 38h [09C0h,0A3Dh).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(00BA, 16EC)
DOS16_CALL_FAR(00B0, 002A)

/* Stack frame of ovl_0038_09c0. Arguments were pushed left to right, so the
   highest slots are the earliest arguments. [BP+8] holds a far pointer
   (offset first, segment above it); [BP+0C] holds another far pointer whose
   segment word sits at [BP+0E]. The routine then reserves 0Eh bytes of scratch. */
enum {
    ITEM = 0x08,     /* far pointer: offset at bp+8, segment at bp+0A */
    RECORD = 0x0C,   /* far pointer: offset at bp+0C, segment at bp+0E */
    SCRATCH = 0x0E   /* size of the local scratch area, so it starts at bp-0E */
};

/* PUSH WORD [BP+0E]; PUSH WORD [BP+0C] -- push the far pointer at RECORD,
   segment word first, then its offset word. Both words are read at the moment
   each push runs, so a callee that moved them is picked up. */
static void push_record(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + RECORD + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + RECORD)));
}

/* MOV AL,value; PUSH AX (the high byte pushed is whatever AH already holds). */
/* The address of the length byte of the item pointer: ES:[DI+3] after LES. */
static uint16_t item_key(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ITEM));
    return (uint16_t)(c->di + 3);
}

/* Everything between the prologue and the shared epilogue at 0A37.
   Returns false only when a callee never came back. */
static bool body(machine *m, cpu *c)
{
    /* 09C6: MOV AL,1 / PUSH AX */
    push_byte_arg(m, c, 1);

    /* 09C9: LES DI,PTR[BP+8] / MOV AL,BYTE ES:[DI+3] */
    uint16_t key = item_key(m, c);
    set_al(c, rd8(m, c->es, key));

    /* 09D0: XOR AH,AH / INC AX / PUSH AX */
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);

    if (!call_00B0_0048(m, c, 0x09D9))
        return false;

    /* 09D9: CMP AL,1 / JBE */
    uint8_t length = get_al(c);
    sub8(c, length, 1);
    if (length <= 1)
        return true;

    /* 09DD: CMP BYTE [681B],0 / JBE */
    uint8_t first = rd8(m, c->ds, PR_CURRENT_SPELL_ID);
    sub8(c, first, 0);
    if (first == 0)
        return true;

    /* 09E4: CMP BYTE [6820],0 / JNE */
    uint8_t second = rd8(m, c->ds, 0x6820);
    sub8(c, second, 0);
    if (second != 0)
        return true;

    /* 09EB: MOV AL,0 / PUSH AX, then PUSH CS / CALL 0 */
    push_byte_arg(m, c, 0);
    if (!call_near_0000(m, c, 0x09F2))
        return false;

    /* 09F2: push the record pointer, then the scratch area as SS:DI */
    push_record(m, c);
    c->di = (uint16_t)(c->bp - SCRATCH);
    push16(m, c, c->ss);
    push16(m, c, c->di);

    /* 09FD: MOV DI,9B2h, then PUSH CS / PUSH DI */
    c->di = 0x09B2;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0A07))
        return false;

    /* 0A07: MOV AL,0Ah / PUSH AX / MOV AL,1 / PUSH AX */
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 1);
    if (!call_00BA_16EC(m, c, 0x0A12))
        return false;

    /* 0A12: LES DI,PTR[BP+8] / DEC BYTE ES:[DI+3] */
    key = item_key(m, c);
    uint8_t counted = rd8(m, c->es, key);
    uint8_t decremented = dec8(c, counted);
    wr8(m, c->es, key, decremented);

    /* 0A19: LES DI,PTR[BP+8] / CMP BYTE ES:[DI+3],0 / JNE */
    key = item_key(m, c);
    uint8_t remaining = rd8(m, c->es, key);
    sub8(c, remaining, 0);
    if (remaining != 0)
        return true;

    /* 0A23: push the record pointer, 0001Ch, then DX and AX cleared to zero */
    push_record(m, c);
    push_byte_arg(m, c, 0x1C);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    return call_00B0_002A(m, c, 0x0A37);
}

static void ovl_0038_09c0(machine *m, cpu *c)
{
    /* 09C0 prologue: save BP, take the frame, reserve the scratch area. */
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, SCRATCH);

    if (!body(m, c))
        return;                     /* a callee did not come back: change nothing more */

    /* 0A37 epilogue: drop the scratch, restore BP, drop the five argument words. */
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_mirror_image_counter_callback, 0x09C0u, ovl_0038_09c0)
