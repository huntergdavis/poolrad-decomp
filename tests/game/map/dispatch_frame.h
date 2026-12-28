/* Shared test-only call construction for the two U68 dispatchers. */
#ifndef MAP_DISPATCH_FRAME_H
#define MAP_DISPATCH_FRAME_H
#include "pair_frame.h"
#include "dispatch.h"

static inline void observe_byte(void *ctx, uint8_t a, uint8_t b)
{
    Frame *f = ctx;
    cmp8(f->c, a, b);
}

static inline uint16_t window_address(Frame *f, uint16_t pointer, uint16_t displacement)
{
    cpu *c = f->c;
    c->di = les(f->m, c, c->ds, pointer);
    return (uint16_t)(c->di + displacement);
}

static inline void clear_counter(void *ctx)
{
    Frame *f = ctx;
    cpu *c = f->c;
    uint16_t at = window_address(f, 0x49d6, 0x592);
    c->ax = xor16(c, c->ax, c->ax);
    write_word(f, c->es, at, c->ax);
}

static inline void address_arg(Frame *f, uint16_t segment, uint16_t offset)
{
    f->c->di = offset;
    push(f, segment);
    push(f, offset);
}

static inline void local_arg(Frame *f, unsigned distance)
{
    address_arg(f, f->c->ss, f->c->bp - distance);
}

static inline void party_args(Frame *f)
{
    for (unsigned i = 0; i < 3; ++i)
        byte_arg(f, rd8(f->m, f->c->ds, PR_PARTY_MAP_X + i));
}

static inline void input_args(Frame *f, bool exploration)
{
    byte_arg(f, 13);
    byte_arg(f, 10);
    byte_arg(f, 15);
    byte_arg(f, exploration);
    byte_arg(f, 0);
    local_arg(f, exploration ? 4 : 2);
}

/* PUSH CS and a relative CALL. Report segment zero to the callback,
 * leaving the actual CS on entry. A refusal does not unwind the frame. */
static inline bool local_call(Frame *f, uint16_t target, uint16_t resume)
{
    machine *m = f->m;
    cpu *c = f->c;
    if (f->access == FRAME_DOS16) return dos16_enter(m, c, 0, target, resume, c->cs);
    uint16_t cs = c->cs, bp = c->bp;
    push(f, cs);
    push(f, resume);
    c->ip = target;
    if (!m->call(m->context, 0, target, m->ram, c))
        m->status = PR_DOS16_CALL_ABORT;
    else if (c->cs != cs || c->ip != resume || c->bp != bp)
        m->status = PR_DOS16_TRANSFER;
    return m->status == PR_DOS16_OK;
}
#endif
