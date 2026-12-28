/* Test-only frames. Scripted calls can run under either addressing contract. */
#ifndef MAP_PAIR_FRAME_H
#define MAP_PAIR_FRAME_H
#include "internal.h"

typedef enum { FRAME_DOS16, FRAME_PHYSICAL } FrameAccess;

typedef struct {
    machine *m;
    cpu *c;
    FrameAccess access;
} Frame;

static inline Frame pair_frame(machine *m, cpu *c)
{
#ifdef PAIR_PHYSICAL
    return (Frame){m, c, FRAME_PHYSICAL};
#else
    return (Frame){m, c, FRAME_DOS16};
#endif
}

/* Only the start of a physical operand is a 16-bit effective offset.
 * Subsequent bytes advance on the 20-bit bus, including across FFFF. */
static inline uint16_t physical_word(const Frame *f, size_t at)
{
    const size_t mask = PR_DOS16_RAM_SIZE - 1;
    return f->m->ram[at & mask] | f->m->ram[(at + 1) & mask] << 8;
}

static inline uint16_t read_word(Frame *f, uint16_t seg, uint16_t off)
{
    if (f->access == FRAME_DOS16) return rd16(f->m, seg, off);
    return physical_word(f, dos16_at(seg, off));
}

static inline void write_word(Frame *f, uint16_t seg, uint16_t off, uint16_t value)
{
    if (f->access == FRAME_DOS16) {
        wr16(f->m, seg, off, value);
        return;
    }
    size_t p = dos16_at(seg, off);
    f->m->ram[p] = (uint8_t)value;
    f->m->ram[(p + 1) & (PR_DOS16_RAM_SIZE - 1)] = (uint8_t)(value >> 8);
}

/* LES is one four-byte operand. Do not use for two independent MOVs. */
static inline void stack_les(Frame *f, uint16_t off)
{
    cpu *c = f->c;
    if (f->access == FRAME_DOS16) {
        c->di = les(f->m, c, c->ss, off);
        return;
    }
    size_t at = dos16_at(c->ss, off);
    c->di = physical_word(f, at);
    c->es = physical_word(f, at + 2);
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
    if (f->access == FRAME_DOS16) {
        f->c->ip = pop(f);
        f->c->cs = pop(f);
        return;
    }
    /* RETF starts a new four-byte operand after the separate BP pop. */
    size_t at = dos16_at(f->c->ss, f->c->sp);
    f->c->ip = physical_word(f, at);
    f->c->cs = physical_word(f, at + 2);
    f->c->sp += 4;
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
    if (f->access == FRAME_DOS16) return dos16_enter(m, c, seg, off, resume, load);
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
}
#endif
