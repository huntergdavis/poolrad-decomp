#include "pair_frame.h"

static uint8_t *local(Frame *f, unsigned below)
{
    return &f->m->ram[dos16_at(f->c->ss, (uint16_t)(f->c->bp - below))];
}

static uint8_t direction(void *ctx, bool y)
{
    Frame *f = ctx;
    uint8_t facing = rd8(f->m, f->c->ds, PR_PARTY_FACING);
    uint8_t delta = rd8(f->m, f->c->ds, (y ? 0x273f : 0x2736) + facing);
    f->c->bx = delta & 0x80 ? 0xffff : 0; /* CWD; MOV BX,DX */
    return delta;
}

static uint16_t target(Frame *f, uint16_t offset)
{
    cpu *c = f->c;
    c->di = les(f->m, c, c->ds, 0x49d2);
    return (uint16_t)(c->di + offset);
}

static uint16_t window(void *ctx, uint16_t offset)
{
    Frame *f = ctx;
    uint16_t address = target(f, offset);
    uint16_t value = read_word(f, f->c->es, address);
    if (offset == PR_U68_0818_FLAG_WORD) cmp16(f->c, value, 0);
    return value;
}

static bool column_base(void *ctx, uint8_t *base)
{
    Frame *f = ctx;
    uint8_t selector = rd8(f->m, f->c->ds, 0x49fa);
    *base = rd8(f->m, f->c->ds, 0x3c76 + selector);
    return true;
}

static bool tile(void *ctx, uint16_t address, uint8_t *value)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->cx = (uint16_t)(int8_t)*local(f, 1);
    c->ax = *local(f, 3) * 44;
    c->dx = 0;
    c->di = (uint16_t)(address - 0x3648);
    *value = rd8(f->m, c->ds, address);
    set_al(c, *value);
    /* Nonblocked special tiles overwrite FLAGS at the flag-word test. */
    uint8_t limit = map_blocked_tile_limit(*value);
    cmp8(c, *value, limit ? limit : 0x72);
    return true;
}

static pr_u68_0818_status message(void *ctx, uint8_t color)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->di = c->bp - 0x27;
    push(f, c->ss);
    push(f, c->di);
    c->di = 0x07f4;
    push(f, c->cs);
    push(f, c->di);
    if (!outside(f, 0x0af8, 0x0b0b, 0x0920)) return PR_U68_0818_HOOK;
    byte_arg(f, color);
    return outside(f, 0x0709, 0x0d68, 0x0928) ? PR_U68_0818_OK : PR_U68_0818_HOOK;
}

static bool can_move(void *ctx)
{
    (void)ctx;
    return true;
}

static void store(void *ctx, uint16_t offset, uint16_t value)
{
    Frame *f = ctx;
    f->c->ax = value;
    uint16_t address = target(f, offset);
    write_word(f, f->c->es, address, value);
}

static bool clock_call(void *ctx, uint8_t n, uint8_t index, bool special)
{
    Frame *f = ctx;
    byte_arg(f, n);
    byte_arg(f, index);
    return outside(f, 0x008c, 0x0025, special ? 0x094f : 0x0976);
}

static void run(machine *m, cpu *c)
{
    Frame f = pair_frame(m, c);
    push(&f, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x28);
    const MapTileOps ops = {&f, local(&f, 2), local(&f, 3), local(&f, 1),
                            direction, window, column_base, tile, message, can_move, store, clock_call};
    if (map_tile_sequence(&ops, NULL) != PR_U68_0818_OK) return;
    c->sp = c->bp;
    finish(&f);
}

DOS16_HANDLER(typed_tile, 0x0818, run)
