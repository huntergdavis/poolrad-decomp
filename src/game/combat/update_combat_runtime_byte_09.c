/* OVL_03C6_0AF8, GAME.OVR unit 3C6h [0AF8h,0BE7h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0C5F)
DOS16_CALL_NEAR(071A)
DOS16_CALL_NEAR(0BE7)
DOS16_CALL_NEAR(0C0F)
DOS16_CALL_NEAR(0996)
DOS16_CALL_NEAR(052B)
DOS16_CALL_FAR(03E9, 0039)
DOS16_CALL_FAR(0464, 1B52)

/* Frame slots. The caller's arguments are the record far pointer at BP+0xC /
   BP+0xE, a byte at BP+0xA, a word at BP+0x8, a byte at BP+0x6; BP-1 is the
   local byte copied from the first helper's result. */
enum { REC_OFF = 0x0C, REC_SEG = 0x0E, ARG_A = 0x0A, ARG_8 = 0x08, ARG_6 = 0x06 };
enum { LOCAL = -1 };

static uint16_t slot(cpu *c, int frame_offset)
{
    return (uint16_t)(c->bp + frame_offset);
}

/* Push the far pointer stored in the frame: segment word first, then offset. */
static void push_frame_pointer(machine *m, cpu *c, uint16_t slot_off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot_off + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot_off)));
}

/* MOV AL,value; PUSH AX. AH keeps whatever it holds. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* XOR AH,AH: clears AH and sets FLAGS like the instruction does. */
static void clear_ah(cpu *c)
{
    xor8(c, get_ah(c), get_ah(c));
    set_ah(c, 0);
}

/* Follow both pointer loads: the record, then the object at ES:[DI+108h]. */
static void follow_object(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    c->di = les(m, c, c->es, (uint16_t)(c->di + 0x108));
}

/* The argument byte and the object byte are each shifted down by two bits.
   A mismatch, or a non-zero word at BP+8, means "notify"; a zero byte at BP+6
   means "do not notify". */
static bool must_notify(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_A)));
    clear_ah(c);
    c->ax = shr16(c, c->ax, 1);
    c->ax = shr16(c, c->ax, 1);
    c->dx = c->ax;

    follow_object(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 9)));
    clear_ah(c);
    c->ax = shr16(c, c->ax, 1);
    c->ax = shr16(c, c->ax, 1);
    sub16(c, c->ax, c->dx);                       /* CMP AX,DX ; JNE 0B69 */
    if (c->ax != c->dx)
        return true;

    uint8_t wide = rd8(m, c->ss, (uint16_t)(c->bp + ARG_8));
    sub8(c, wide, 0);                             /* CMP BYTE [BP+8],0 ; JNE */
    if (wide != 0)
        return true;

    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_6));
    sub8(c, flag, 0);                             /* CMP BYTE [BP+6],0 ; JE 0B77 */
    return flag != 0;
}

/* Body from prologue to epilogue; false means a callee never returned. */
static bool body(machine *m, cpu *c)
{
    /* CALL 0C5Fh with the record pointer; keep its byte in the local slot. */
    push_frame_pointer(m, c, REC_OFF);
    if (!call_near_0C5F(m, c, 0x0B08))
        return false;
    wr8(m, c->ss, slot(c, LOCAL), get_al(c));

    /* CALL 071Ah with the record pointer and 1. */
    push_frame_pointer(m, c, REC_OFF);
    push_al(m, c, 1);
    if (!call_near_071A(m, c, 0x0B18))
        return false;

    or8(c, get_al(c), get_al(c));               /* OR AL,AL : only FLAGS change */
    if (get_al(c) == 0) {
        /* CALL 0BE7h with the record pointer. */
        push_frame_pointer(m, c, REC_OFF);
        if (!call_near_0BE7(m, c, 0x0B26))
            return false;
        push16(m, c, c->ax);                   /* its result becomes an argument */

        /* CALL 0C0Fh with the record pointer; then 0996h with both results. */
        push_frame_pointer(m, c, REC_OFF);
        if (!call_near_0C0F(m, c, 0x0B31))
            return false;
        push16(m, c, c->ax);
        push_al(m, c, 3);
        push_al(m, c, 8);
        if (!call_near_0996(m, c, 0x0B3C))
            return false;
    }

    /* 0B3C: compare the quartered argument byte with the quartered object byte. */
    if (must_notify(m, c)) {
        push_al(m, c, 0);
        push_al(m, c, 0);
        push_al(m, c, rd8(m, c->ss, slot(c, LOCAL)));
        if (!call_near_052B(m, c, 0x0B77))
            return false;
    }

    /* 0B77: refresh the object byte, writing it back when it differs. */
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_A)));
    follow_object(m, c);
    uint8_t stored = rd8(m, c->es, (uint16_t)(c->di + 9));
    sub8(c, get_al(c), stored);                 /* CMP AL,BYTE ES:[DI+9] ; JE 0B97 */
    if (get_al(c) != stored) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_A)));
        follow_object(m, c);
        wr8(m, c->es, (uint16_t)(c->di + 9), get_al(c));
    }

    /* 0B97: CMP BYTE [BP+6],0 ; JNE -> epilogue */
    uint8_t flag = rd8(m, c->ss, (uint16_t)(c->bp + ARG_6));
    sub8(c, flag, 0);
    if (flag != 0)
        return true;

    /* CALL 071Ah again; a zero result ends the routine. */
    push_frame_pointer(m, c, REC_OFF);
    push_al(m, c, 1);
    if (!call_near_071A(m, c, 0x0BAA))
        return false;
    or8(c, get_al(c), get_al(c));
    if (get_al(c) == 0)
        return true;

    /* 0BAE: the two counter bytes indexed by the local, then three more bytes. */
    set_al(c, rd8(m, c->ss, slot(c, LOCAL)));
    clear_ah(c);
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x604A)));
    push16(m, c, c->ax);

    set_al(c, rd8(m, c->ss, slot(c, LOCAL)));
    clear_ah(c);
    c->di = c->ax;
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6092)));
    push16(m, c, c->ax);

    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_A)));
    push_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_8)));

    c->di = les(m, c, c->ss, (uint16_t)(c->bp + REC_OFF));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0xBF)));
    push16(m, c, c->ax);

    if (!call_03E9_0039(m, c, 0x0BDC))
        return false;
    return call_0464_1B52(m, c, 0x0BE1);
}

static void ovl_03c6_0af8(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2);

    if (!body(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_update_combat_runtime_byte_09, 0x0AF8u, ovl_03c6_0af8)
