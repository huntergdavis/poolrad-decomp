/* Test-only call frame. Build once per addressing contract. */
#ifndef MAP_PAIR_FRAME_H
#define MAP_PAIR_FRAME_H
#include "internal.h"

typedef struct {
    machine *m;
    cpu *c;
} Frame;

static inline uint16_t read_word(Frame *f, uint16_t seg, uint16_t off)
{
#ifdef PAIR_PHYSICAL
    size_t p = dos16_at(seg, off);
    return f->m->ram[p] | f->m->ram[(p + 1) & (PR_DOS16_RAM_SIZE - 1)] << 8;
#else
    return rd16(f->m, seg, off);
#endif
}

static inline void write_word(Frame *f, uint16_t seg, uint16_t off, uint16_t value)
{
#ifdef PAIR_PHYSICAL
    size_t p = dos16_at(seg, off);
    f->m->ram[p] = (uint8_t)value;
    f->m->ram[(p + 1) & (PR_DOS16_RAM_SIZE - 1)] = (uint8_t)(value >> 8);
#else
    wr16(f->m, seg, off, value);
#endif
}

static inline void push(Frame *f, uint16_t value)
{
    f->c->sp -= 2;
    write_word(f, f->c->ss, f->c->sp, value);
}

static inline uint16_t pop(Frame *f)
{
    uint16_t value = read_word(f, f->c->ss, f->c->sp);
    f->c->sp += 2;
    return value;
}

static inline void finish(Frame *f)
{
    f->c->bp = pop(f);
#ifdef PAIR_PHYSICAL
    /* The pinned runner reads one four-byte RETF frame. Even when the
     * IP word ends at FFFF, CS starts at the next physical byte. */
    size_t p = dos16_at(f->c->ss, f->c->sp);
    const size_t mask = PR_DOS16_RAM_SIZE - 1;
    const uint8_t *ram = f->m->ram;
    f->c->ip = ram[p] | ram[(p + 1) & mask] << 8;
    f->c->cs = ram[(p + 2) & mask] | ram[(p + 3) & mask] << 8;
    f->c->sp += 4;
#else
    f->c->ip = pop(f);
    f->c->cs = pop(f);
#endif
}

static inline void byte_arg(Frame *f, uint8_t value)
{
    set_al(f->c, value);
    push(f, f->c->ax);
}

static inline bool outside(Frame *f, uint16_t seg, uint16_t off, uint16_t resume)
{
    machine *m = f->m;
    cpu *c = f->c;
    uint16_t load = read_word(f, c->cs, resume - 2);
#ifdef PAIR_PHYSICAL
    uint16_t cs = c->cs, bp = c->bp;
    push(f, cs);
    push(f, resume);
    c->cs = load;
    c->ip = off;
    if (!m->call(m->context, seg, off, m->ram, c))
        m->status = PR_DOS16_CALL_ABORT;
    else if (c->cs != cs || c->ip != resume || c->bp != bp)
        m->status = PR_DOS16_TRANSFER;
    return m->status == PR_DOS16_OK;
#else
    return dos16_enter(m, c, seg, off, resume, load);
#endif
}
#endif
