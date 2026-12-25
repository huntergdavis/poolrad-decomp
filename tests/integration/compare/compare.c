/* Engine of the model comparison; see compare.h and docs/integration/CONVERT.md.
 *
 *   compare_models [--pair ID] [--cases N] [--plant K]   run the pairs; exit 0 only when no difference was found
 *   compare_models --selftest                            pairs must agree, and each planted error must be found
 *
 * --plant K changes the NEW side after it ran: 1 AX +1, 2 one RAM byte (a changed one if there is one), 3 a flag, 4 SP +2,
 * 5 one extra outside call in the trace, 6 the first outside call's target changed (for pairs that make calls).
 * The planted errors are the control: a tool that does not find them proves nothing. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "compare.h"

#define RAM PR_DOS16_RAM_SIZE

uint32_t cmp_rand(uint32_t *s)
{
    uint32_t x = *s ? *s : 0x2545F491u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return *s = x;
}

void cmp_fill_random(uint8_t *ram, uint32_t seed)
{
    uint32_t s = seed * 2654435761u + 0x9E3779B9u;
    size_t i;
    for (i = 0; i < RAM; ++i)
        ram[i] = (uint8_t)(cmp_rand(&s) >> 11);
}

static size_t at(uint16_t seg, uint16_t off) { return (((size_t)seg << 4) + off) & (RAM - 1u); }
void cmp_put16(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t v)
{
    ram[at(seg, off)] = (uint8_t)v;
    ram[at(seg, (uint16_t)(off + 1u))] = (uint8_t)(v >> 8);
}
uint16_t cmp_get16(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    return (uint16_t)(ram[at(seg, off)] | ram[at(seg, (uint16_t)(off + 1u))] << 8);
}

int cmp_fake_call(cmp_trace *t, const cmp_pair *p, uint16_t seg, uint16_t off, uint8_t *ram, pr_dos16_cpu *cpu)
{
    size_t i;
    uint32_t h;
    uint16_t args = 0;
    int known = 0, ptr_out = 0;
    if (t->count < CMP_MAX_CALLS) {
        cmp_call *c = &t->calls[t->count];
        c->seg = seg; c->off = off; c->ax = cpu->ax; c->bx = cpu->bx; c->cx = cpu->cx; c->dx = cpu->dx; c->si = cpu->si;
        c->di = cpu->di; c->bp = cpu->bp; c->sp = cpu->sp; c->ds = cpu->ds; c->es = cpu->es; c->ss = cpu->ss; c->flags = cpu->flags;
    }
    for (i = 0; i < p->callee_count; ++i)
        if (p->callees[i].seg == seg && p->callees[i].off == off) {
            args = p->callees[i].args;
            ptr_out = p->callees[i].ptr_out;
            known = 1;
        }
    t->count++;
    if (!known)
        return 0;
    h = t->seed * 2246822519u + (uint32_t)t->count * 3266489917u;
    if (ptr_out)
        ram[at(cmp_get16(ram, cpu->ss, (uint16_t)(cpu->sp + 6u)), cmp_get16(ram, cpu->ss, (uint16_t)(cpu->sp + 4u)))] = (uint8_t)(cmp_rand(&h) >> 7);
    cpu->ip = cmp_get16(ram, cpu->ss, cpu->sp);                    /* the callee's RETF */
    cpu->cs = cmp_get16(ram, cpu->ss, (uint16_t)(cpu->sp + 2u));
    cpu->sp = (uint16_t)(cpu->sp + 4u + args);
    cpu->ax = (uint16_t)cmp_rand(&h); cpu->bx = (uint16_t)cmp_rand(&h); cpu->cx = (uint16_t)cmp_rand(&h);
    cpu->dx = (uint16_t)cmp_rand(&h); cpu->si = (uint16_t)cmp_rand(&h); cpu->di = (uint16_t)cmp_rand(&h);
    cpu->es = (uint16_t)cmp_rand(&h);
    cpu->flags = (uint16_t)((cmp_rand(&h) & 0x08D5u) | 0x0202u);
    return 1;
}

static const char *const reg_names[] = {"ax", "bx", "cx", "dx", "si", "di", "bp", "sp", "cs", "ip", "ds", "es", "ss", "flags"};

typedef struct {
    size_t cases, skipped_old, skipped_new, diffs, calls;
    int reported;
} tally;

static void mutate(int plant, uint8_t *ram, const uint8_t *entry_ram, pr_dos16_cpu *c, cmp_trace *t)
{
    uint16_t *r = &c->ax;
    size_t i;
    switch (plant) {
    case 1: c->ax = (uint16_t)(c->ax + 1u); break;
    case 2:
        for (i = 0; i < RAM && ram[i] == entry_ram[i]; ++i)
            ;
        ram[i == RAM ? at(c->ss, c->sp) : i] ^= 0x10u;
        break;
    case 3: c->flags ^= 0x0040u; break;
    case 4: c->sp = (uint16_t)(c->sp + 2u); break;
    case 5: if (t->count < CMP_MAX_CALLS) t->calls[t->count].off = 0xBEEF; t->count++; break;
    case 6: if (t->count) t->calls[0].off ^= 1u; break;
    default: break;
    }
    (void)r;
}

static int compare_one(const cmp_pair *p, uint8_t *ra, uint8_t *rb, uint8_t *entry_ram, uint32_t seed, unsigned variant, int plant, tally *tl)
{
    pr_dos16_cpu ca, cb, c0;
    cmp_trace ta, tb;
    int sa, sb, n = 0;
    size_t i;
    memset(&ta, 0, sizeof ta); memset(&tb, 0, sizeof tb);
    ta.seed = tb.seed = seed;
    p->entry(ra, &c0, seed, variant);
    memcpy(rb, ra, RAM); memcpy(entry_ram, ra, RAM);
    ca = cb = c0;
    sa = p->run_old(ra, &ca, &ta, p);
    sb = p->run_new(rb, &cb, &tb, p);
    tl->cases++;
    tl->calls += ta.count;
    if (sa == 1 || sb == 1) {
        if (sa == 1) tl->skipped_old++;
        if (sb == 1) tl->skipped_new++;
        if (sa != sb) {                 /* one side refused what the other accepted: an interface difference worth seeing */
            tl->diffs++;
            if (tl->reported++ < 5)
                printf("  DIFF %s seed %u variant %u: old %s, new %s\n", p->id, seed, variant, sa ? "refused" : "ran", sb ? "refused" : "ran");
            return 1;
        }
        return 0;
    }
    if (sa < 0 || sb < 0) {
        tl->diffs++;
        if (tl->reported++ < 5)
            printf("  DIFF %s seed %u variant %u: %s side failed to run (old %d, new %d)\n", p->id, seed, variant, sa < 0 ? "old" : "new", sa, sb);
        return 1;
    }
    if (plant)
        mutate(plant, rb, entry_ram, &cb, &tb);
    {
        const uint16_t *x = &ca.ax, *y = &cb.ax;
        for (i = 0; i < 14; ++i)
            if (x[i] != y[i]) {
                n++;
                if (tl->reported < 5) printf("  DIFF %s seed %u variant %u: %s old %04X new %04X\n", p->id, seed, variant, reg_names[i], x[i], y[i]);
            }
    }
    if (memcmp(ra, rb, RAM)) {
        size_t shown = 0;
        n++;
        for (i = 0; i < RAM && shown < 3; ++i)
            if (ra[i] != rb[i]) {
                if (tl->reported < 5) printf("  DIFF %s seed %u variant %u: RAM[%05zX] old %02X new %02X\n", p->id, seed, variant, i, ra[i], rb[i]);
                ++shown;
            }
    }
    if (ta.count != tb.count) {
        n++;
        if (tl->reported < 5) printf("  DIFF %s seed %u variant %u: outside calls old %zu, new %zu\n", p->id, seed, variant, ta.count, tb.count);
    } else {
        size_t k, lim = ta.count < CMP_MAX_CALLS ? ta.count : CMP_MAX_CALLS;
        for (k = 0; k < lim; ++k)
            if (memcmp(&ta.calls[k], &tb.calls[k], sizeof(cmp_call))) {
                n++;
                if (tl->reported < 5) printf("  DIFF %s seed %u variant %u: outside call %zu differs: old %04X:%04X SP %04X AX %04X, new %04X:%04X SP %04X AX %04X\n", p->id, seed, variant, k,
                                             ta.calls[k].seg, ta.calls[k].off, ta.calls[k].sp, ta.calls[k].ax, tb.calls[k].seg, tb.calls[k].off, tb.calls[k].sp, tb.calls[k].ax);
                break;
            }
    }
    if (n) {
        tl->diffs++;
        tl->reported++;
    }
    return n != 0;
}

static tally run_pair(const cmp_pair *p, unsigned cases, int plant, uint8_t *ra, uint8_t *rb, uint8_t *e)
{
    tally tl;
    unsigned s, v;
    memset(&tl, 0, sizeof tl);
    for (s = 0; s < cases; ++s)
        for (v = 0; v < p->variants; ++v)
            compare_one(p, ra, rb, e, s + 1u, v, plant, &tl);
    return tl;
}

int main(int argc, char **argv)
{
    unsigned cases = 200;
    int plant = 0, selftest = 0, i, bad = 0;
    const char *only = NULL;
    uint8_t *ra = malloc(RAM), *rb = malloc(RAM), *e = malloc(RAM);
    const cmp_pair *const *pp;
    if (!ra || !rb || !e)
        return 2;
    for (i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--selftest")) selftest = 1;
        else if (!strcmp(argv[i], "--plant") && i + 1 < argc) plant = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--cases") && i + 1 < argc) cases = (unsigned)atoi(argv[++i]);
        else if (!strcmp(argv[i], "--pair") && i + 1 < argc) only = argv[++i];
        else { fprintf(stderr, "usage: %s [--pair ID] [--cases N] [--plant K] | --selftest\n", argv[0]); return 2; }
    }
    for (pp = cmp_all_pairs; *pp; ++pp) {
        const cmp_pair *p = *pp;
        tally t;
        if (only && strcmp(only, p->id))
            continue;
        if (selftest) {
            int k;
            t = run_pair(p, 20, 0, ra, rb, e);
            printf("%s: %zu cases, %zu outside calls compared, %zu differences (old refused %zu, new refused %zu)\n", p->id, t.cases, t.calls, t.diffs, t.skipped_old, t.skipped_new);
            if (t.diffs) bad = 1;
            for (k = 1; k <= 6; ++k) {
                int needs_calls = k == 6;
                if (needs_calls && p->callee_count == 0u)
                    continue;               /* plant 6 changes a call that does not exist */
                t = run_pair(p, 20, k, ra, rb, e);
                printf("  control: planted error %d %s\n", k, t.diffs ? "found" : "NOT FOUND");
                if (!t.diffs) bad = 1;
            }
            continue;
        }
        t = run_pair(p, cases, plant, ra, rb, e);
        printf("%s: %zu cases, %zu outside calls compared, %zu differences (old refused %zu, new refused %zu)%s\n", p->id, t.cases, t.calls, t.diffs, t.skipped_old, t.skipped_new, plant ? " [planted error]" : "");
        if (t.diffs) bad = 1;
    }
    free(ra); free(rb); free(e);
    return bad;
}
