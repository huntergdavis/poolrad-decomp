/* The small helpers that the readable routines share. Each was written again and again in
 * the recovered files (docs/readable/HELPERS.md has the census); here there is ONE version
 * of each. They are static inline, so the machine code of a routine stays the same as with
 * its own copy: that is proven per routine with tools/readable/same_code.py.
 *
 * Include "dos16.h" first or let this header do it (the include path needs src/recovered).
 * Every helper that pushes does exactly the pushes of the instruction group it is named
 * after, in that order, and touches exactly the registers that group touches. */
#ifndef POOLRAD_READABLE_DOS_HELPERS_H
#define POOLRAD_READABLE_DOS_HELPERS_H

#include "dos16.h"

/* MOV AL,value ; PUSH AX. AX is pushed whole, so AH keeps what it held. */
static inline void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* PUSH the far pointer stored at seg:off: the segment word (off+2) first, then the offset
 * word. The Pascal convention for a far pointer argument. A macro: as an inline function
 * the compiler orders the two loads differently (found with same_code.py). */
#define push_far_pointer(m, c, seg, off)                                  \
    do {                                                                  \
        push16((m), (c), rd16((m), (seg), (uint16_t)((off) + 2u)));       \
        push16((m), (c), rd16((m), (seg), (off)));                        \
    } while (0)

/* LEA DI,[BP+frame_offset] ; PUSH SS ; PUSH DI: the far address of a local or argument
 * slot in this routine's stack frame. DI keeps the offset. */
static inline void push_frame_pointer(machine *m, cpu *c, int16_t frame_offset)
{
    c->di = (uint16_t)(c->bp + frame_offset);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV DI,code_offset ; PUSH CS ; PUSH DI: the far address of a literal that sits in the
 * routine's own code segment (a Pascal string). DI keeps the offset. */
static inline void push_cs_pointer(machine *m, cpu *c, uint16_t code_offset)
{
    c->di = code_offset;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* PUSH 0:0 as two words, built the way the compiler does it: XOR AX,AX ; XOR DX,DX ;
 * PUSH DX ; PUSH AX. AX and DX end as 0 and FLAGS come from the XOR.
 * A macro on purpose: as an inline function GCC schedules the routine differently (found
 * with same_code.py on OVL_001E_0249), as a macro the text is exactly the original's. */
#define push_nil_pointer(m, c)                      \
    do {                                            \
        (c)->ax = xor16((c), (c)->ax, (c)->ax);     \
        (c)->dx = xor16((c), (c)->dx, (c)->dx);     \
        push16((m), (c), (c)->dx);                  \
        push16((m), (c), (c)->ax);                  \
    } while (0)

/* OR AL,AL: AL stays, FLAGS describe it. Returns AL. */
static inline uint8_t test_al(machine *m, cpu *c)
{
    (void)m;
    set_al(c, or8(c, get_al(c), get_al(c)));
    return get_al(c);
}

/* The prologue and epilogue of a Turbo Pascal far routine with `locals` bytes of locals.
 * Macros, like push_nil_pointer: as inline functions the compiler schedules some routines
 * differently (OVL_005E_0123), as macros the text is exactly the original's. */
#define enter_frame(m, c, locals)                    \
    do {                                             \
        push16((m), (c), (c)->bp);                   \
        (c)->bp = (c)->sp;                           \
        (c)->sp = sub16((c), (c)->sp, (locals));     \
    } while (0) /* SUB SP,locals: FLAGS reach the first call */
#define leave_frame(m, c, argument_bytes)            \
    do {                                             \
        (c)->sp = (c)->bp;                           \
        (c)->bp = pop16((m), (c));                   \
        retf((m), (c), (argument_bytes));            \
    } while (0)

#endif
