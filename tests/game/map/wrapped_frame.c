#include "pair_frame.h"

typedef struct {
    Frame frame;
    pr_u68_step_report report;
} CommitFrame;

static bool resident(void *ctx)
{
    Frame *f = ctx;
    push(f, read_word(f, f->c->ds, 0x2628));
    return outside(f, 0x08ae, 0x00dc, 0x0747);
}

static uint8_t *axis(void *ctx, bool y)
{
    Frame *f = ctx;
    return &f->m->ram[dos16_at(f->c->ds, y ? PR_PARTY_MAP_Y : PR_PARTY_MAP_X)];
}

static bool direction(void *ctx, bool y, uint8_t *delta)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->di = rd8(f->m, c->ds, PR_PARTY_FACING);
    *delta = rd8(f->m, c->ds, c->di + (y ? 0x273f : 0x2736));
    c->ax = *delta;
    return true;
}

static void position(Frame *f)
{
    byte_arg(f, *axis(f, false));
    byte_arg(f, *axis(f, true));
}

static bool wall(void *ctx, pr_u3bd_nibble_report *unused)
{
    (void)unused;
    Frame *f = ctx;
    /* Final CMP Y,15 precedes the first (possibly aliasing) push. */
    const pr_u68_step_report *r = &((CommitFrame *)ctx)->report;
    cmp8(f->c, r->wrapped_y_high ? r->y_sum : r->y_out, 15);
    position(f);
    byte_arg(f, rd8(f->m, f->c->ds, PR_PARTY_FACING));
    if (!outside(f, 0x03d5, 0x002a, 0x07a6)) return false;
    wr8(f->m, f->c->ds, PR_FACING_MAP_NIBBLE, get_al(f->c));
    return true;
}

static bool fill(void *ctx)
{
    Frame *f = ctx;
    f->c->di = 0x6dde;
    push(f, f->c->ds);
    push(f, f->c->di);
    f->c->ax = 3;
    push(f, 3);
    byte_arg(f, 1);
    return outside(f, 0x0af8, 0x16a8, 0x07ba);
}

static bool cell(void *ctx, pr_u3bd_cell_report *unused)
{
    (void)unused;
    Frame *f = ctx;
    position(f);
    if (!outside(f, 0x03d5, 0x0034, 0x07c7)) return false;
    wr8(f->m, f->c->ds, PR_PARTY_MAP_CELL_BYTE, get_al(f->c));
    return true;
}

static bool window_bit(void *ctx, unsigned *bit)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->di = les(f->m, c, c->ds, 0x49d6);
    uint16_t value = read_word(f, c->es, (uint16_t)(c->di + 0x594));
    c->ax = and16(c, value, 1);
    *bit = or16(c, c->ax, c->ax);
    return true;
}

static bool clock_call(void *ctx, uint16_t first, uint16_t second)
{
    Frame *f = ctx;
    f->c->ax = first;
    push(f, first);
    byte_arg(f, second);
    return outside(f, 0x008c, 0x0025, second == 2 ? 0x07e5 : 0x07f2);
}

static void run(machine *m, cpu *c)
{
    CommitFrame state = {.frame = pair_frame(m, c)};
    Frame *f = &state.frame;
    const MapCommitOps ops = {f, resident, axis, direction, wall, fill, cell, window_bit, clock_call};
    push(f, c->bp);
    c->bp = c->sp;
    if (map_commit_sequence(&ops, &state.report) == PR_U68_STEP_OK) finish(f);
}

DOS16_HANDLER(typed_wrapped, 0x073b, run)
