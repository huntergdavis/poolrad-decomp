/* OVL_007D_0B0A, GAME.OVR unit 7Dh [0B0Ah,0BB2h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(09E7)
DOS16_CALL_NEAR(0925)

/* Stack frame slots, as signed offsets from BP. The locals block is 8 bytes:
   COUNTER (BP-1) is the loop byte, RESULT (BP-2) the callee's return byte,
   the far pointer to the record sits at BP-6 (offset) and BP-4 (segment),
   and EMPTY (BP-7) is a one-byte empty string handed to the helpers.
   A record's counter byte lives at DS:(counter + 6DCFh). */
enum { COUNTER = -1, RESULT = -2, PTR_OFF = -6, PTR_SEG = -4, EMPTY = -7 };
enum { CELL_BIAS = 0x6DCF };

static uint16_t slot(cpu *c, int frame_offset)
{
    return (uint16_t)(c->bp + frame_offset);
}

/* XOR AH,AH: clears AH and sets FLAGS like the instruction does. */
static void clear_ah(cpu *c)
{
    xor8(c, get_ah(c), get_ah(c));
    set_ah(c, 0);
}

/* MOV AL,BYTE [BP-1] ; XOR AH,AH ; MOV DI,AX -- DI now indexes the counter cell. */
static void counter_into_di(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, slot(c, COUNTER)));
    clear_ah(c);
    c->di = c->ax;
}

/* DEC BYTE [DI + 6DCF] : read, decrement, write back. */
static void dec_counter_cell(machine *m, cpu *c)
{
    uint16_t off = (uint16_t)(c->di + CELL_BIAS);
    wr8(m, c->ds, off, dec8(c, rd8(m, c->ds, off)));
}

/* CMP BYTE [DI + 6DCF], 0 : non-zero means jump past the calls. */
static bool counter_cell_nonzero(machine *m, cpu *c)
{
    uint16_t off = (uint16_t)(c->di + CELL_BIAS);
    return sub8(c, rd8(m, c->ds, off), 0) != 0;
}

/* PUSH WORD [BP-4] ; PUSH WORD [BP-6] ; LEA DI,[BP-7] ; PUSH SS ; PUSH DI */
static void push_record_and_empty(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, slot(c, PTR_SEG)));
    push16(m, c, rd16(m, c->ss, slot(c, PTR_OFF)));
    c->di = slot(c, EMPTY);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* The loop from 0B21 up to the JMP back to it. False = a callee never returned. */
static bool loop(machine *m, cpu *c)
{
    for (;;) {
        /* MOV AX,WORD [BP-6] ; OR AX,WORD [BP-4] ; JNE, else JMP to the epilogue */
        c->ax = rd16(m, c->ss, slot(c, PTR_OFF));
        c->ax = or16(c, c->ax, rd16(m, c->ss, slot(c, PTR_SEG)));
        if (c->ax == 0)
            return true;

        counter_into_di(m, c);
        dec_counter_cell(m, c);
        counter_into_di(m, c);

        bool try_record = !counter_cell_nonzero(m, c);          /* CMP ... JNE 0B95 */
        if (try_record) {
            c->di = les(m, c, c->ss, slot(c, PTR_OFF));
            try_record = sub8(c, rd8(m, c->es, (uint16_t)(c->di + 0x2C)), 0) == 0;
            if (try_record) {
                /* MOV BYTE [BP-7],0, then the helper call with the empty string. */
                wr8(m, c->ss, slot(c, EMPTY), 0);
                push_record_and_empty(m, c);
                if (!call_near_09E7(m, c, 0x0B62))
                    return false;
                wr8(m, c->ss, slot(c, RESULT), get_al(c));

                /* CMP BYTE [BP-2],0 ; JNE 0B7D : only a zero result retries. */
                if (sub8(c, rd8(m, c->ss, slot(c, RESULT)), 0) == 0) {
                    push_record_and_empty(m, c);
                    if (!call_near_0925(m, c, 0x0B7A))
                        return false;
                    wr8(m, c->ss, slot(c, RESULT), get_al(c));
                }

                /* 0B7D: AX = 3 * BYTE[BP-2], kept in DL for the write-back. */
                set_al(c, rd8(m, c->ss, slot(c, RESULT)));
                clear_ah(c);
                c->si = c->ax;
                c->ax = shl16(c, c->ax, 1);
                c->ax = add16(c, c->ax, c->si);
                set_dl(c, get_al(c));

                /* 0B8A: MOV AL,BYTE[BP-1] ; XOR AH,AH ; MOV DI,AX ; MOV BYTE[DI+6DCF],DL */
                set_al(c, rd8(m, c->ss, slot(c, COUNTER)));
                clear_ah(c);
                c->di = c->ax;
                wr8(m, c->ds, (uint16_t)(c->di + CELL_BIAS), get_dl(c));
            }
        }

        /* 0B95 tail: refresh the record pointer, then INC BYTE [BP-1] and loop. */
        c->di = les(m, c, c->ss, slot(c, PTR_OFF));
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        wr16(m, c->ss, slot(c, PTR_OFF), c->ax);
        wr16(m, c->ss, slot(c, PTR_SEG), c->dx);
        wr8(m, c->ss, slot(c, COUNTER), inc8(c, rd8(m, c->ss, slot(c, COUNTER))));
    }
}

static void ovl_007d_0b0a(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);

    wr8(m, c->ss, slot(c, COUNTER), 1);
    c->ax = rd16(m, c->ds, 0x5D96);
    c->dx = rd16(m, c->ds, 0x5D98);
    wr16(m, c->ss, slot(c, PTR_OFF), c->ax);
    wr16(m, c->ss, slot(c, PTR_SEG), c->dx);

    if (!loop(m, c))
        return; /* a callee did not come back: change nothing more */

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_tick_party_scribe_and_memorize_delays, 0x0B0Au, ovl_007d_0b0a)
