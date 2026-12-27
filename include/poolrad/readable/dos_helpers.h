/* The small helpers that the readable routines share. The recovered routines wrote them
 * again and again (docs/readable/HELPERS.md has the census: 642 local helpers, 373 different
 * bodies, 138 copies of push_al alone); here there is ONE version of each repeated one.
 *
 * Two kinds, and the difference matters for the machine code (found with same_code.py):
 *   - FUNCTIONS, lower case, plain `static` (not `inline`): for routines whose original has
 *     a local helper function. The body is the original's text, so GCC makes the same
 *     choice about outlining or inlining it. A static function that is not used costs nothing.
 *   - MACROS, UPPER CASE: for routines whose original repeats the push group inline. A macro
 *     expands to exactly the original's text; an inline function would let GCC schedule the
 *     routine differently (OVL_001E_0249, OVL_005E_0123).
 * Rule of thumb: if the original has a helper, use the function; if it repeats the group, use
 * the macro. same_code.py has the last word.
 *
 * Needs "dos16.h" (the include path needs src/recovered) and names.h. Every helper that
 * pushes does exactly the pushes of the instruction group it is named after, in that order. */
#ifndef POOLRAD_READABLE_DOS_HELPERS_H
#define POOLRAD_READABLE_DOS_HELPERS_H

#include "dos16.h"
#include "poolrad/recovered/names.h"

#if defined(__GNUC__)
#define PR_HELPER static __attribute__((unused))
#else
#define PR_HELPER static
#endif

/* ------------------------------------------------------------------ functions */

/* MOV AL,value ; PUSH AX. AX is pushed whole, so AH keeps what it held. */
PR_HELPER void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* MOV AX,value ; PUSH AX. */
PR_HELPER void push_ax(machine *m, cpu *c, uint16_t value)
{
    c->ax = value;
    push16(m, c, c->ax);
}

/* MOV DI,code_offset ; PUSH CS ; PUSH DI: the far address of a literal in the routine's own
 * code segment (a Pascal string). DI keeps the offset. */
PR_HELPER void push_cs_pointer(machine *m, cpu *c, uint16_t code_offset)
{
    c->di = code_offset;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* PUSH segment ; PUSH offset: a far pointer whose two words are already in hand. */
PR_HELPER void push_far_pointer(machine *m, cpu *c, uint16_t segment, uint16_t offset)
{
    push16(m, c, segment);
    push16(m, c, offset);
}

/* PUSH the far pointer stored at seg:off (segment word at off+2 first, then offset word). */
PR_HELPER void push_far_pointer_at(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    push16(m, c, rd16(m, seg, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, seg, off));
}

/* The same for a far pointer stored in the stack segment at ss:off. */
PR_HELPER void push_far_pointer_at_ss(machine *m, cpu *c, uint16_t off)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2)));
    push16(m, c, rd16(m, c->ss, off));
}

/* PUSH the far pointer kept in a slot of this routine's frame (segment word at slot+2). */
PR_HELPER void push_frame_far_pointer(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* PUSH the word kept in a slot of this routine's frame. */
PR_HELPER void push_frame_word(machine *m, cpu *c, uint16_t slot)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + slot)));
}

/* LEA DI,[BP+offset] ; PUSH SS ; PUSH DI: the far address of a frame slot. DI keeps the
 * offset. Two spellings of the parameter type exist in the originals. */
PR_HELPER void push_frame_address(machine *m, cpu *c, int offset)
{
    c->di = (uint16_t)(c->bp + offset);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}
PR_HELPER void push_frame_address16(machine *m, cpu *c, int16_t offset)
{
    c->di = (uint16_t)(c->bp + offset);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* LEA DI,[BP-distance] ; PUSH SS ; PUSH DI: the far address of a local below BP. */
PR_HELPER void push_local_address(machine *m, cpu *c, uint16_t distance)
{
    c->di = (uint16_t)(c->bp - distance);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* The address BP+offset (BP-distance) as a 16-bit offset in the stack segment. */
PR_HELPER uint16_t frame_address(cpu *c, int offset) { return (uint16_t)(c->bp + offset); }
PR_HELPER uint16_t frame_below(cpu *c, uint16_t distance) { return (uint16_t)(c->bp - distance); }

/* Same as push_local_address, spelled through frame_below. */
PR_HELPER void push_local_address_below(machine *m, cpu *c, uint16_t distance)
{
    c->di = frame_below(c, distance);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* A byte or word of the frame, and stores into it. */
PR_HELPER uint8_t frame_byte(machine *m, cpu *c, int offset) { return rd8(m, c->ss, frame_address(c, offset)); }
PR_HELPER uint16_t frame_word(machine *m, cpu *c, int offset) { return rd16(m, c->ss, (uint16_t)(c->bp + offset)); }
PR_HELPER void frame_store8(machine *m, cpu *c, int offset, uint8_t value) { wr8(m, c->ss, frame_address(c, offset), value); }
PR_HELPER void frame_store16(machine *m, cpu *c, int offset, uint16_t value) { wr16(m, c->ss, (uint16_t)(c->bp + offset), value); }

/* XOR AH,AH. The usual way to clear AH; FLAGS come from the XOR. */
PR_HELPER void clear_ah(cpu *c) { set_ah(c, xor8(c, get_ah(c), get_ah(c))); }
/* The XOR's FLAGS first, then AH written as 0 (the other spelling in the originals). */
PR_HELPER void clear_ah_after_xor(cpu *c)
{
    xor8(c, get_ah(c), get_ah(c));
    set_ah(c, 0);
}

/* The two far pointers that nearly every routine pushes (docs/readable/NAMES.md). */
PR_HELPER void push_live_member(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, PR_LIVE_MEMBER_PTR + 2));
    push16(m, c, rd16(m, c->ds, PR_LIVE_MEMBER_PTR));
}
PR_HELPER void push_target(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, PR_TARGET_PTR + 2));
    push16(m, c, rd16(m, c->ds, PR_TARGET_PTR));
}
PR_HELPER void load_live_member(machine *m, cpu *c) { c->di = les(m, c, c->ds, PR_LIVE_MEMBER_PTR); }
/* The far pointer at DS:6826 (no meaning is documented). */
PR_HELPER void push_ds_pointer_6826(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ds, 0x6828));
    push16(m, c, rd16(m, c->ds, 0x6826));
}

/* OR AL,AL: AL stays, FLAGS describe it. Returns AL. (Inline in the originals, so the
 * function is `static inline`: proven SAME on the pilot.) */
static inline uint8_t test_al(machine *m, cpu *c)
{
    (void)m;
    set_al(c, or8(c, get_al(c), get_al(c)));
    return get_al(c);
}

/* ------------------------------------------------------------------ macros */

/* PUSH the far pointer stored at seg:off, written inline. */
#define PUSH_FAR_POINTER_AT(m, c, seg, off)                               \
    do {                                                                  \
        push16((m), (c), rd16((m), (seg), (uint16_t)((off) + 2u)));       \
        push16((m), (c), rd16((m), (seg), (off)));                        \
    } while (0)

/* XOR AX,AX ; XOR DX,DX ; PUSH DX ; PUSH AX: a nil far pointer. AX and DX end as 0. */
#define PUSH_NIL_POINTER(m, c)                      \
    do {                                            \
        (c)->ax = xor16((c), (c)->ax, (c)->ax);     \
        (c)->dx = xor16((c), (c)->dx, (c)->dx);     \
        push16((m), (c), (c)->dx);                  \
        push16((m), (c), (c)->ax);                  \
    } while (0)

/* The prologue and epilogue of a Turbo Pascal far routine with `locals` bytes of locals.
 * SUB SP,locals: its FLAGS reach the first call. */
#define ENTER_FRAME(m, c, locals)                    \
    do {                                             \
        push16((m), (c), (c)->bp);                   \
        (c)->bp = (c)->sp;                           \
        (c)->sp = sub16((c), (c)->sp, (locals));     \
    } while (0)
#define LEAVE_FRAME(m, c, argument_bytes)            \
    do {                                             \
        (c)->sp = (c)->bp;                           \
        (c)->bp = pop16((m), (c));                   \
        retf((m), (c), (argument_bytes));            \
    } while (0)

/* Push AX after each immediate AL assignment, retaining AH for every argument. */
static inline void dos16_push_al_args(machine *m, cpu *c, const uint8_t *values, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
        push_al(m, c, values[i]);
}

/* Push AX after each immediate AX assignment in instruction order. */
static inline void dos16_push_ax_args(machine *m, cpu *c, const uint16_t *values, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
        push_ax(m, c, values[i]);
}

/* Push the supplied stack offset through DI and retain DI. */
static inline void dos16_push_ss_di_offset(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push_far_pointer(m, c, c->ss, c->di);
}

/* Copy the CS literal into the supplied SS frame slot, preserving the call's return IP and refusal. */
static inline bool dos16_call_copy_cs_literal_to_frame(
    machine *m, cpu *c, uint16_t frame_offset, uint16_t code_offset, uint16_t ret_ip,
    bool (*copy)(machine *, cpu *, uint16_t))
{
    dos16_push_ss_di_offset(m, c, frame_offset);
    push_cs_pointer(m, c, code_offset);
    return copy(m, c, ret_ip);
}

/* Copy the CS literal, then make the next call only if the first accepted. */
static inline bool dos16_call_copy_cs_literal_then_call(
    machine *m, cpu *c, uint16_t frame_offset, uint16_t code_offset, uint16_t ret_ip,
    bool (*copy)(machine *, cpu *, uint16_t), uint16_t next_ip,
    bool (*next)(machine *, cpu *, uint16_t))
{
    if (!dos16_call_copy_cs_literal_to_frame(m, c, frame_offset, code_offset, ret_ip, copy))
        return false;
    return next(m, c, next_ip);
}

/* Push the immediate AL arguments before the literal copy and following call. */
static inline bool dos16_call_al_args_and_copy_cs_literal_then_call(
    machine *m, cpu *c, const uint8_t *values, unsigned count,
    uint16_t frame_offset, uint16_t code_offset, uint16_t ret_ip,
    bool (*copy)(machine *, cpu *, uint16_t), uint16_t next_ip,
    bool (*next)(machine *, cpu *, uint16_t))
{
    dos16_push_al_args(m, c, values, count);
    return dos16_call_copy_cs_literal_then_call(m, c, frame_offset, code_offset, ret_ip, copy, next_ip, next);
}

/* Load ES:DI from memory and push that far pointer, segment first. */
static inline void dos16_les_di_push_pointer(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    c->di = les(m, c, seg, off);
    push_far_pointer(m, c, c->es, c->di);
}

/* Load ES:DI from memory and read its word field into AX. */
static inline void dos16_les_di_read_ax(machine *m, cpu *c, uint16_t seg, uint16_t off, uint16_t field)
{
    c->di = les(m, c, seg, off);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + field));
}

/* Load ES:DI from memory and read its byte field into AL, retaining AH. */
static inline void dos16_les_di_read_al(machine *m, cpu *c, uint16_t seg, uint16_t off, uint16_t field)
{
    c->di = les(m, c, seg, off);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + field)));
}

/* Load ES:DI from memory and read two word fields into AX then DX. */
static inline void dos16_les_di_read_ax_dx(machine *m, cpu *c, uint16_t seg, uint16_t off,
                                          uint16_t field_ax, uint16_t field_dx)
{
    dos16_les_di_read_ax(m, c, seg, off, field_ax);
    c->dx = rd16(m, c->es, (uint16_t)(c->di + field_dx));
}

/* Load ES:DI from memory and store AX to its word field. */
static inline void dos16_les_di_write_ax(machine *m, cpu *c, uint16_t seg, uint16_t off, uint16_t field)
{
    c->di = les(m, c, seg, off);
    wr16(m, c->es, (uint16_t)(c->di + field), c->ax);
}

/* Load ES:DI from memory and store AL to its byte field. */
static inline void dos16_les_di_write_al(machine *m, cpu *c, uint16_t seg, uint16_t off, uint16_t field)
{
    c->di = les(m, c, seg, off);
    wr8(m, c->es, (uint16_t)(c->di + field), get_al(c));
}

/* Load AL and clear AH through XOR, preserving the XOR's FLAGS. */
static inline void dos16_zero_extend_byte_ax(cpu *c, uint8_t value)
{
    set_al(c, value);
    clear_ah(c);
}

/* Read one SS frame byte and zero-extend it through AL then XOR AH. */
static inline void dos16_zero_extend_ss_byte_ax(machine *m, cpu *c, uint16_t offset)
{
    dos16_zero_extend_byte_ax(c, rd8(m, c->ss, offset));
}

/* Load AL from one value and push AX without changing AH or FLAGS. */
static inline void push_byte_arg(machine *m, cpu *c, uint8_t value)
{
    push_al(m, c, value);
}

/* Load AX from one value and push AX without changing FLAGS. */
static inline void push_word_arg(machine *m, cpu *c, uint16_t value)
{
    push_ax(m, c, value);
}

/* Load AL, clear AH through XOR (setting FLAGS), then push AX. */
static inline void push_zero_extended_byte(machine *m, cpu *c, uint8_t value)
{
    dos16_zero_extend_byte_ax(c, value);
    push16(m, c, c->ax);
}

/* Push two or more immediate byte arguments in source order. */
#define PUSH_BYTE_ARGS(m, c, ...) \
    dos16_push_al_args((m), (c), (const uint8_t[]){__VA_ARGS__}, sizeof((const uint8_t[]){__VA_ARGS__}))

/* Push two or more immediate word arguments in source order. */
#define PUSH_WORD_ARGS(m, c, ...) \
    dos16_push_ax_args((m), (c), (const uint16_t[]){__VA_ARGS__}, sizeof((const uint16_t[]){__VA_ARGS__}) / sizeof(uint16_t))

/* Push immediate AL arguments, copy the CS literal, and call again only if the copy accepted. */
#define DOS16_CALL_LITERAL_WITH_BYTE_ARGS(m, c, slot, literal, copy_ip, copy, next_ip, next, ...) \
    dos16_call_al_args_and_copy_cs_literal_then_call((m), (c), (const uint8_t[]){__VA_ARGS__}, \
        sizeof((const uint8_t[]){__VA_ARGS__}), (slot), (literal), (copy_ip), (copy), (next_ip), (next))

#endif
