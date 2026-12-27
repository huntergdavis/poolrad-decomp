#include "pair_frame.h"

static void pointer(Frame *f, uint16_t segment, uint16_t offset)
{
    f->c->di = offset;
    push(f, segment);
    push(f, offset);
}

static uint16_t local(Frame *f, unsigned distance)
{
    return read_word(f, f->c->ss, (uint16_t)(f->c->bp - distance));
}

static uint8_t block_id(Frame *f)
{
    return rd8(f->m, f->c->ss, (uint16_t)(f->c->bp + 6));
}

static bool request(void *ctx, uint16_t *size)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->ax = rd8(f->m, c->ds, PR_RESOURCE_FILE_NUMBER);
    c->dx = 0;
    push(f, c->dx);
    push(f, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    push(f, c->ax);
    pointer(f, c->ss, c->bp - 10);
    c->ax = 1;
    push(f, c->ax);
    if (!outside(f, 0x0af8, 0x1366, 0x10e8)) return false;
    pointer(f, c->ss, c->bp - 0x10b);
    pointer(f, c->cs, 0x109d);
    if (!outside(f, 0x0af8, 0x0b0b, 0x10f8)) return false;
    pointer(f, c->ss, c->bp - 10);
    if (!outside(f, 0x0af8, 0x0b98, 0x1102)) return false;
    pointer(f, c->ss, c->bp - 0x110);
    pointer(f, c->cs, 0x10a1);
    if (!outside(f, 0x0af8, 0x0b0b, 0x1112)) return false;
    byte_arg(f, block_id(f));
    pointer(f, c->ss, c->bp - 2);
    pointer(f, c->ss, c->bp - 6);
    if (!outside(f, 0x0802, 0x0716, 0x1125)) return false;
    *size = local(f, 2);
    cmp16(c, *size, 0);
    if (*size) {
        *size = local(f, 2);
        cmp16(c, *size, 0x402);
    }
    return true;
}

static pr_u3bd_wallset_status notice(void *ctx, pr_u3bd_wallset_report *report)
{
    Frame *f = ctx;
    cpu *c = f->c;
    if (!outside(f, 0x0464, 0xff, 0x1137)) return PR_U3BD_WALLSET_CALLOUT;
    pointer(f, c->ds, 0x8608);
    pointer(f, c->cs, 0x10a6);
    c->ax = xor16(c, c->ax, c->ax);
    push(f, c->ax);
    if (!outside(f, 0x0af8, 0x0919, 0x1149) ||
        !outside(f, 0x0af8, 0x084a, 0x114e) ||
        !outside(f, 0x0899, 0x0059, 0x1153)) return PR_U3BD_WALLSET_CALLOUT;
    wr8(f->m, c->ss, c->bp - 11, get_al(c));
    if (!outside(f, 0x0464, 0xff, 0x115b)) return PR_U3BD_WALLSET_CALLOUT;
    report->notice = 1;
    return outside(f, 0x0899, 0, 0x1160) ? PR_U3BD_WALLSET_OK : PR_U3BD_WALLSET_CALLOUT;
}

static uint16_t position(void *ctx)
{
    return local(ctx, 8);
}

static pr_u3bd_wallset_status move_page(void *ctx, uint16_t src, uint16_t dst, uint16_t count)
{
    static const uint16_t resume[] = {0x117e, 0x11a0, 0x11c2, 0x11e4};
    Frame *f = ctx;
    cpu *c = f->c;
    write_word(f, c->ss, c->bp - 8, src);
    c->ax = position(f);
    uint16_t offset = local(f, 6);
#ifdef PAIR_PHYSICAL
    /* 1168: LES reads one contiguous far pointer, unlike release's MOVs. */
    size_t p = dos16_at(c->ss, (uint16_t)(c->bp - 6));
    const size_t mask = PR_DOS16_RAM_SIZE - 1;
    c->es = f->m->ram[(p + 2) & mask] | f->m->ram[(p + 3) & mask] << 8;
#else
    c->es = local(f, 4);
#endif
    pointer(f, c->es, add16(c, offset, c->ax));
    c->di = les(f->m, c, c->ds, 0x6a5c);
    if (dst) c->di = add16(c, c->di, dst);
    push(f, c->es);
    push(f, c->di);
    c->ax = count;
    push(f, c->ax);
    return outside(f, 0x0af8, 0x1685, resume[dst / 256])
        ? PR_U3BD_WALLSET_OK : PR_U3BD_WALLSET_CALLOUT;
}

static bool release(void *ctx)
{
    Frame *f = ctx;
    push(f, local(f, 4));
    push(f, local(f, 6));
    push(f, local(f, 2));
    return outside(f, 0x0af8, 0x0254, 0x11f2);
}

static uint8_t store_id(void *ctx)
{
    Frame *f = ctx;
    cpu *c = f->c;
    c->ax = block_id(f);
    set_ah(c, xor8(c, 0, 0));
    c->di = les(f->m, c, c->ds, 0x49d2);
    write_word(f, c->es, c->di + 0x18a, c->ax);
    return get_al(c);
}

static void run(machine *m, cpu *c)
{
    Frame f = {m, c};
    const MapLoaderOps ops = {&f, request, notice, position, move_page, release, store_id};
    push(&f, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x110);
    if (map_geometry_sequence(&ops, NULL) != PR_U3BD_WALLSET_OK) return;
    c->sp = c->bp;
    finish(&f);
    c->sp += 2;
}

DOS16_HANDLER(typed_loader, 0x10c7, run)
