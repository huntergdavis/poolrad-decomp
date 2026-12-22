/* Focused test for GAME.OVR U2F +0000 (122 bytes, RETF 0).
 * Runs the readable model and the VM lift on identical state with identical
 * callee stubs and compares all registers, FLAGS, SP, full 1 MiB RAM, and the
 * call sequence with arguments.
 *
 * Callee cleanup evidence (stubs use the same cleanup as the real bodies):
 * - 0AF8:0254 (FAR call, 3 arg words = 6 bytes):
 *   Arg layout at callee entry (after far call pushed CS:IP):
 *     [sp+4] = word arg (0x0013 at loop call, 0x04E9 at exit call)
 *     [sp+6] = far-ptr offset
 *     [sp+8] = far-ptr segment
 *   Body reads [bp+6]=word arg and LES far ptr from [bp+8] (CX=off, ES=seg),
 *   calls near 0AF8:03D3, then on success pops BP and RETF 0x0006.
 *   Evidence: src/vm/pr_borland_rtl.c:566-568 case 0x0265 ends
 *   `pr_vm_retf(vm, 0x0006u);` in pr_vm_body_res_0af8_0254 (body 521-590,
 *   entry 0x0254, reachable_end 0x026E, 26 code B). Registered as
 *   { "RES_0AF8_0254", 0x0AF8u, 0x0254u, 26u, 6u, pr_vm_body_res_0af8_0254 }
 *   at src/vm/pr_borland_rtl.c:5991.
 *   Call site 1 (loop, lift 0x002D -> 0032): pushes [6DBD] (seg), [6DBB] (off),
 *     AX=0x0013, then CALL FAR 0AF8:0254. 3 words = 6 bytes.
 *   Call site 2 (exit, lift 0x004D -> 0052): pushes [6718] (seg), [6716] (off),
 *     AX=0x04E9, then CALL FAR 0AF8:0254. 3 words = 6 bytes.
 *
 * - 0464:2595 (FAR call, 1 far-ptr arg = 2 words = 4 bytes):
 *   Arg layout at callee entry: [sp+4] = ptr offset, [sp+6] = ptr segment.
 *   Header: include/poolrad/recovered/resident_0464_bitmap_release_2595_cpu.h:14
 *   "Original [2595,2632): far Pascal pointer-to-pointer argument, RETF4."
 *   Model return: src/recovered/resident_0464_bitmap_release_2595_cpu.c:96-99
 *   epilogue restores BP, pops far return, then SP += 8 (RETF 4).
 *   Call site (lift 0x005F -> 0064): pushes DS (seg), DI=0x6E36 (off), then
 *   CALL FAR 0464:2595. 2 words = 4 bytes.
 *
 * - 03E0:002F (FAR call, no args, RETF 0):
 *   Stub mapping: src/vm/pr_borland_rtl.c:395 maps
 *   { 0x03E0u, 0x002Fu, 0x03C6u, 0x0105u }.
 *   Target 03C6:0105 own return: src/recovered/overlay_u3c6_0105_cpu.c:324
 *   `return retf(&m, 0u, 0x0126u);` (RETF 0).
 *   Call site (lift 0x0064 -> 0069): CALL FAR 03E0:002F with no args pushed.
 */
#include "poolrad/recovered/overlay_u2f_handler_0000.h"
#include "poolrad/batch16a_vm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RAM_SIZE PR_U2F_0000_RAM_SIZE
#define CS0 0xF000u

typedef struct {
    pr_u2f_0000_target target;
    uint16_t cs;
    uint16_t ip;
    uint16_t sp;
    uint16_t ax;
    uint16_t dx;
    uint16_t flags;
    uint16_t stack[8]; /* words at ss:sp: ret_ip,ret_cs + up to 6 arg words */
    /* globals observed at call entry (placement/every-store pinning) */
    uint16_t g_6dbb;
    uint16_t g_6dbd;
    uint16_t g_6716;
    uint16_t g_6718;
    uint16_t g_6b84;
    uint16_t g_6b86;
    uint16_t local_bp_m4; /* [BP-4] at call entry */
    uint16_t local_bp_m2; /* [BP-2] at call entry */
} call_rec;

typedef struct {
    unsigned count;
    unsigned overflow;
    unsigned n0af8;
    unsigned n0464;
    unsigned n03e0;
    call_rec rec[8];
    /* per-call return scribble (distinct values) */
    uint16_t ret_ax[8];
    uint16_t ret_bx[8];
    uint16_t ret_cx[8];
    uint16_t ret_dx[8];
    uint16_t ret_si[8];
    uint16_t ret_di[8];
    uint16_t ret_es[8];
    uint16_t ret_ds[8];
    uint16_t ret_flags[8];
    /* globals scribbled by stub on entry (to expose moved/missing stores) */
    uint16_t scribble_6dbb[8];
    uint16_t scribble_6dbd[8];
    uint16_t scribble_6716[8];
    uint16_t scribble_6718[8];
    uint16_t scribble_6b84[8];
    uint16_t scribble_6b86[8];
} stub_state;

static size_t phys(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4u) + off) & (RAM_SIZE - 1u);
}

static uint8_t rd8(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    return ram[phys(seg, off)];
}

static uint16_t rd16(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    size_t a = phys(seg, off);
    return (uint16_t)(ram[a] | ((uint16_t)ram[(a + 1u) & (RAM_SIZE - 1u)] << 8u));
}

static void wr16(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t v)
{
    size_t a = phys(seg, off);
    ram[a] = (uint8_t)v;
    ram[(a + 1u) & (RAM_SIZE - 1u)] = (uint8_t)(v >> 8u);
}

static uint16_t pop16_raw(const uint8_t *ram, uint16_t *sp, uint16_t ss)
{
    uint16_t v = rd16(ram, ss, *sp);
    *sp = (uint16_t)(*sp + 2u);
    return v;
}

static void snapshot_stack(const uint8_t *ram, uint16_t ss, uint16_t sp,
                           uint16_t *out, unsigned n)
{
    unsigned i;
    for (i = 0; i < n; ++i)
        out[i] = rd16(ram, ss, (uint16_t)(sp + i * 2u));
}

static void record_globals(call_rec *r, const uint8_t *ram, uint16_t ds,
                           uint16_t ss, uint16_t bp)
{
    r->g_6dbb = rd16(ram, ds, 0x6DBBu);
    r->g_6dbd = rd16(ram, ds, 0x6DBDu);
    r->g_6716 = rd16(ram, ds, 0x6716u);
    r->g_6718 = rd16(ram, ds, 0x6718u);
    r->g_6b84 = rd16(ram, ds, 0x6B84u);
    r->g_6b86 = rd16(ram, ds, 0x6B86u);
    r->local_bp_m4 = rd16(ram, ss, (uint16_t)(bp + 0xFFFcu));
    r->local_bp_m2 = rd16(ram, ss, (uint16_t)(bp + 0xFFFEu));
}

static void record_call(stub_state *s, pr_u2f_0000_target target,
                        const uint8_t *ram, uint16_t ss, uint16_t sp,
                        uint16_t cs, uint16_t ip, uint16_t ax, uint16_t dx,
                        uint16_t flags, uint16_t ds, uint16_t bp)
{
    call_rec *r;
    if (s->count >= 8u) {
        s->overflow = s->count + 1u;
        return;
    }
    r = &s->rec[s->count++];
    r->target = target;
    r->cs = cs;
    r->ip = ip;
    r->sp = sp;
    r->ax = ax;
    r->dx = dx;
    r->flags = flags;
    snapshot_stack(ram, ss, sp, r->stack, 8);
    record_globals(r, ram, ds, ss, bp);
}

static void scribble_globals(uint8_t *ram, uint16_t ds, stub_state *s, unsigned idx)
{
    /* Scribble globals the routine stores around calls to expose moved/missing
     * stores. Initial RAM and initial global values are chosen different from
     * both scribbled and final values. */
    wr16(ram, ds, 0x6DBBu, s->scribble_6dbb[idx]);
    wr16(ram, ds, 0x6DBDu, s->scribble_6dbd[idx]);
    wr16(ram, ds, 0x6716u, s->scribble_6716[idx]);
    wr16(ram, ds, 0x6718u, s->scribble_6718[idx]);
    wr16(ram, ds, 0x6B84u, s->scribble_6b84[idx]);
    wr16(ram, ds, 0x6B86u, s->scribble_6b86[idx]);
}

static void apply_stub_return(stub_state *s, unsigned idx,
                              uint16_t *ax, uint16_t *bx, uint16_t *cx,
                              uint16_t *dx, uint16_t *si, uint16_t *di,
                              uint16_t *es, uint16_t *ds, uint16_t *flags)
{
    *ax = s->ret_ax[idx];
    *bx = s->ret_bx[idx];
    *cx = s->ret_cx[idx];
    *dx = s->ret_dx[idx];
    *si = s->ret_si[idx];
    *di = s->ret_di[idx];
    *es = s->ret_es[idx];
    *ds = s->ret_ds[idx];
    *flags = s->ret_flags[idx];
}

/* 0AF8:0254: FAR, RETF 6 (3 arg words). */
static void apply_0af8_0254(stub_state *s, uint8_t *ram, uint16_t ss,
                             uint16_t *sp, uint16_t *cs, uint16_t *ip,
                             uint16_t *ax, uint16_t *bx, uint16_t *cx,
                             uint16_t *dx, uint16_t *si, uint16_t *di,
                             uint16_t *es, uint16_t *ds, uint16_t *flags)
{
    unsigned idx = s->count - 1u;
    s->n0af8++;
    scribble_globals(ram, *ds, s, idx);
    apply_stub_return(s, idx, ax, bx, cx, dx, si, di, es, ds, flags);
    *ip = pop16_raw(ram, sp, ss);
    *cs = pop16_raw(ram, sp, ss);
    *sp = (uint16_t)(*sp + 0x0006u); /* RETF 6 */
}

/* 0464:2595: FAR, RETF 4 (1 far-ptr arg). */
static void apply_0464_2595(stub_state *s, uint8_t *ram, uint16_t ss,
                             uint16_t *sp, uint16_t *cs, uint16_t *ip,
                             uint16_t *ax, uint16_t *bx, uint16_t *cx,
                             uint16_t *dx, uint16_t *si, uint16_t *di,
                             uint16_t *es, uint16_t *ds, uint16_t *flags)
{
    unsigned idx = s->count - 1u;
    s->n0464++;
    scribble_globals(ram, *ds, s, idx);
    apply_stub_return(s, idx, ax, bx, cx, dx, si, di, es, ds, flags);
    *ip = pop16_raw(ram, sp, ss);
    *cs = pop16_raw(ram, sp, ss);
    *sp = (uint16_t)(*sp + 0x0004u); /* RETF 4 */
}

/* 03E0:002F (stub -> 03C6:0105): FAR, RETF 0. */
static void apply_03e0_002f(stub_state *s, uint8_t *ram, uint16_t ss,
                             uint16_t *sp, uint16_t *cs, uint16_t *ip,
                             uint16_t *ax, uint16_t *bx, uint16_t *cx,
                             uint16_t *dx, uint16_t *si, uint16_t *di,
                             uint16_t *es, uint16_t *ds, uint16_t *flags)
{
    unsigned idx = s->count - 1u;
    s->n03e0++;
    scribble_globals(ram, *ds, s, idx);
    apply_stub_return(s, idx, ax, bx, cx, dx, si, di, es, ds, flags);
    *ip = pop16_raw(ram, sp, ss);
    *cs = pop16_raw(ram, sp, ss);
    /* RETF 0 */
}

/* --- model side --- */

static int model_call(void *context, pr_u2f_0000_target target,
                      uint8_t *ram, size_t ram_size, pr_u2f_0000_cpu *cpu)
{
    stub_state *s = (stub_state *)context;
    (void)ram_size;
    record_call(s, target, ram, cpu->ss, cpu->sp, cpu->cs, cpu->ip,
                cpu->ax, cpu->dx, cpu->flags, cpu->ds, cpu->bp);
    if (s->overflow) {
        fprintf(stderr, "  call overflow: count=%u (max 8)\n", s->overflow);
        return 0;
    }
    switch (target) {
    case PR_U2F_0000_TARGET_0AF8_0254:
        apply_0af8_0254(s, ram, cpu->ss, &cpu->sp, &cpu->cs, &cpu->ip,
                        &cpu->ax, &cpu->bx, &cpu->cx, &cpu->dx,
                        &cpu->si, &cpu->di, &cpu->es, &cpu->ds, &cpu->flags);
        return 1;
    case PR_U2F_0000_TARGET_0464_2595:
        apply_0464_2595(s, ram, cpu->ss, &cpu->sp, &cpu->cs, &cpu->ip,
                        &cpu->ax, &cpu->bx, &cpu->cx, &cpu->dx,
                        &cpu->si, &cpu->di, &cpu->es, &cpu->ds, &cpu->flags);
        return 1;
    case PR_U2F_0000_TARGET_03E0_002F:
        apply_03e0_002f(s, ram, cpu->ss, &cpu->sp, &cpu->cs, &cpu->ip,
                        &cpu->ax, &cpu->bx, &cpu->cx, &cpu->dx,
                        &cpu->si, &cpu->di, &cpu->es, &cpu->ds, &cpu->flags);
        return 1;
    default:
        return 0;
    }
}

/* --- lift side --- */

static pr_vm_status vm_fallback(pr_vm *vm, uint16_t canonical_seg,
                                uint16_t target_cs, uint16_t target_ip,
                                int is_far, void *user_ctx)
{
    stub_state *s = (stub_state *)user_ctx;
    pr_u2f_0000_target target;
    uint16_t sp, ss, cs, ip, ax, bx, cx, dx, si, di, es, ds_reg, flags, bp;
    uint8_t *ram;
    (void)target_cs;
    (void)is_far;

    if (canonical_seg == 0x0AF8u && target_ip == 0x0254u)
        target = PR_U2F_0000_TARGET_0AF8_0254;
    else if (canonical_seg == 0x0464u && target_ip == 0x2595u)
        target = PR_U2F_0000_TARGET_0464_2595;
    else if (canonical_seg == 0x03E0u && target_ip == 0x002Fu)
        target = PR_U2F_0000_TARGET_03E0_002F;
    else {
        fprintf(stderr, "unexpected call canonical=%04X cs=%04X ip=%04X far=%d\n",
                canonical_seg, target_cs, target_ip, is_far);
        return PR_VM_ERR_UNMAPPED_CALL;
    }

    ram = vm->bus->ram;
    ss = vm->cpu.ss;
    sp = vm->cpu.sp;
    cs = vm->cpu.cs;
    ip = vm->cpu.ip;
    ax = vm->cpu.ax;
    bx = vm->cpu.bx;
    cx = vm->cpu.cx;
    dx = vm->cpu.dx;
    si = vm->cpu.si;
    di = vm->cpu.di;
    es = vm->cpu.es;
    ds_reg = vm->cpu.ds;
    flags = vm->cpu.flags;
    bp = vm->cpu.bp;

    record_call(s, target, ram, ss, sp, cs, ip, ax, dx, flags, ds_reg, bp);
    if (s->overflow) {
        fprintf(stderr, "  call overflow: count=%u (max 8)\n", s->overflow);
        return PR_VM_ERR_UNMAPPED_CALL;
    }

    switch (target) {
    case PR_U2F_0000_TARGET_0AF8_0254:
        apply_0af8_0254(s, ram, ss, &sp, &cs, &ip, &ax, &bx, &cx, &dx,
                        &si, &di, &es, &ds_reg, &flags);
        break;
    case PR_U2F_0000_TARGET_0464_2595:
        apply_0464_2595(s, ram, ss, &sp, &cs, &ip, &ax, &bx, &cx, &dx,
                        &si, &di, &es, &ds_reg, &flags);
        break;
    case PR_U2F_0000_TARGET_03E0_002F:
        apply_03e0_002f(s, ram, ss, &sp, &cs, &ip, &ax, &bx, &cx, &dx,
                        &si, &di, &es, &ds_reg, &flags);
        break;
    default:
        return PR_VM_ERR_UNMAPPED_CALL;
    }

    vm->cpu.sp = sp;
    vm->cpu.cs = cs;
    vm->cpu.ip = ip;
    vm->cpu.ax = ax;
    vm->cpu.bx = bx;
    vm->cpu.cx = cx;
    vm->cpu.dx = dx;
    vm->cpu.si = si;
    vm->cpu.di = di;
    vm->cpu.es = es;
    vm->cpu.ds = ds_reg;
    vm->cpu.flags = flags;
    return PR_VM_OK;
}

typedef struct {
    const char *name;
    uint16_t sp;
    uint16_t bp;
    uint16_t ds;
    uint16_t ss;
    uint16_t ax;
    uint16_t bx;
    uint16_t cx;
    uint16_t dx;
    uint16_t si;
    uint16_t di;
    uint16_t es;
    uint16_t flags;
    uint16_t ret_ip;
    uint16_t ret_cs;
    uint16_t load_base;

    /* initial globals */
    uint16_t init_6dbb;
    uint16_t init_6dbd;
    uint16_t init_6716;
    uint16_t init_6718;
    uint16_t init_6b84;
    uint16_t init_6b86;

    /* node chain (up to 2 nodes) */
    int node_a_valid;
    uint16_t node_a_seg;
    uint16_t node_a_off;
    uint16_t node_a_next_off; /* [node_a + 4] */
    uint16_t node_a_next_seg; /* [node_a + 6] */
    int node_b_valid;
    uint16_t node_b_seg;
    uint16_t node_b_off;
    uint16_t node_b_next_off;
    uint16_t node_b_next_seg;

    /* stub returns per call (up to 8 calls) */
    uint16_t ret_ax[8];
    uint16_t ret_bx[8];
    uint16_t ret_cx[8];
    uint16_t ret_dx[8];
    uint16_t ret_si[8];
    uint16_t ret_di[8];
    uint16_t ret_es[8];
    uint16_t ret_ds[8];
    uint16_t ret_flags[8];
    uint16_t scribble_6dbb[8];
    uint16_t scribble_6dbd[8];
    uint16_t scribble_6716[8];
    uint16_t scribble_6718[8];
    uint16_t scribble_6b84[8];
    uint16_t scribble_6b86[8];
} case_def;

static void setup_ram(uint8_t *ram, const case_def *c)
{
    memset(ram, 0xA5, RAM_SIZE);

    /* far return frame at ss:sp */
    wr16(ram, c->ss, c->sp, c->ret_ip);
    wr16(ram, c->ss, (uint16_t)(c->sp + 2u), c->ret_cs);

    /* globals in DS */
    wr16(ram, c->ds, 0x6DBBu, c->init_6dbb);
    wr16(ram, c->ds, 0x6DBDu, c->init_6dbd);
    wr16(ram, c->ds, 0x6716u, c->init_6716);
    wr16(ram, c->ds, 0x6718u, c->init_6718);
    wr16(ram, c->ds, 0x6B84u, c->init_6b84);
    wr16(ram, c->ds, 0x6B86u, c->init_6b86);

    /* node chain */
    if (c->node_a_valid) {
        wr16(ram, c->node_a_seg, (uint16_t)(c->node_a_off + 0x0004u), c->node_a_next_off);
        wr16(ram, c->node_a_seg, (uint16_t)(c->node_a_off + 0x0006u), c->node_a_next_seg);
    }
    if (c->node_b_valid) {
        wr16(ram, c->node_b_seg, (uint16_t)(c->node_b_off + 0x0004u), c->node_b_next_off);
        wr16(ram, c->node_b_seg, (uint16_t)(c->node_b_off + 0x0006u), c->node_b_next_seg);
    }
}

static void setup_model_cpu(pr_u2f_0000_cpu *cpu, const case_def *c)
{
    memset(cpu, 0, sizeof(*cpu));
    cpu->ax = c->ax; cpu->bx = c->bx; cpu->cx = c->cx; cpu->dx = c->dx;
    cpu->si = c->si; cpu->di = c->di; cpu->bp = c->bp; cpu->sp = c->sp;
    cpu->cs = CS0; cpu->ip = 0x0000u;
    cpu->ds = c->ds; cpu->es = c->es; cpu->ss = c->ss; cpu->flags = c->flags;
}

static void setup_vm_cpu(pr_cpu *cpu, const case_def *c)
{
    memset(cpu, 0, sizeof(*cpu));
    cpu->ax = c->ax; cpu->bx = c->bx; cpu->cx = c->cx; cpu->dx = c->dx;
    cpu->si = c->si; cpu->di = c->di; cpu->bp = c->bp; cpu->sp = c->sp;
    cpu->cs = CS0; cpu->ip = 0x0000u;
    cpu->ds = c->ds; cpu->es = c->es; cpu->ss = c->ss; cpu->flags = c->flags;
}

static void setup_stub(stub_state *s, const case_def *c)
{
    memset(s, 0, sizeof(*s));
    memcpy(s->ret_ax, c->ret_ax, sizeof(c->ret_ax));
    memcpy(s->ret_bx, c->ret_bx, sizeof(c->ret_bx));
    memcpy(s->ret_cx, c->ret_cx, sizeof(c->ret_cx));
    memcpy(s->ret_dx, c->ret_dx, sizeof(c->ret_dx));
    memcpy(s->ret_si, c->ret_si, sizeof(c->ret_si));
    memcpy(s->ret_di, c->ret_di, sizeof(c->ret_di));
    memcpy(s->ret_es, c->ret_es, sizeof(c->ret_es));
    memcpy(s->ret_ds, c->ret_ds, sizeof(c->ret_ds));
    memcpy(s->ret_flags, c->ret_flags, sizeof(c->ret_flags));
    memcpy(s->scribble_6dbb, c->scribble_6dbb, sizeof(c->scribble_6dbb));
    memcpy(s->scribble_6dbd, c->scribble_6dbd, sizeof(c->scribble_6dbd));
    memcpy(s->scribble_6716, c->scribble_6716, sizeof(c->scribble_6716));
    memcpy(s->scribble_6718, c->scribble_6718, sizeof(c->scribble_6718));
    memcpy(s->scribble_6b84, c->scribble_6b84, sizeof(c->scribble_6b84));
    memcpy(s->scribble_6b86, c->scribble_6b86, sizeof(c->scribble_6b86));
}

static int compare_cpu(const pr_u2f_0000_cpu *m, const pr_cpu *v, const char *name)
{
    int ok = 1;
#define CMPF(f) if (m->f != v->f) { \
    fprintf(stderr, "  %s: %-4s model=%04X lift=%04X\n", name, #f, m->f, v->f); ok = 0; }
    CMPF(ax); CMPF(bx); CMPF(cx); CMPF(dx);
    CMPF(si); CMPF(di); CMPF(bp); CMPF(sp);
    CMPF(cs); CMPF(ip); CMPF(ds); CMPF(es); CMPF(ss); CMPF(flags);
#undef CMPF
    return ok;
}

static int compare_ram(const uint8_t *mr, const uint8_t *vr, const char *name)
{
    size_t i;
    int diffs = 0;
    for (i = 0; i < RAM_SIZE; ++i) {
        if (mr[i] != vr[i]) {
            if (diffs < 20)
                fprintf(stderr, "  %s: ram[%05zX] model=%02X lift=%02X\n",
                        name, i, mr[i], vr[i]);
            diffs++;
        }
    }
    if (diffs > 20)
        fprintf(stderr, "  %s: ... %d total byte diffs\n", name, diffs);
    return diffs == 0;
}

static const char *target_name(pr_u2f_0000_target t)
{
    switch (t) {
    case PR_U2F_0000_TARGET_0AF8_0254: return "0AF8:0254 (RETF 6)";
    case PR_U2F_0000_TARGET_0464_2595: return "0464:2595 (RETF 4)";
    case PR_U2F_0000_TARGET_03E0_002F: return "03E0:002F (RETF 0)";
    default: return "?";
    }
}

static int compare_calls(const stub_state *ms, const stub_state *vs, const char *name)
{
    unsigned i, j;
    int ok = 1;
    if (ms->count != vs->count) {
        fprintf(stderr, "  %s: call count model=%u lift=%u\n", name, ms->count, vs->count);
        return 0;
    }
    for (i = 0; i < ms->count; ++i) {
        const call_rec *a = &ms->rec[i];
        const call_rec *b = &vs->rec[i];
        if (a->target != b->target || a->cs != b->cs || a->ip != b->ip ||
            a->sp != b->sp || a->ax != b->ax || a->dx != b->dx ||
            a->flags != b->flags) {
            fprintf(stderr,
                "  %s: call[%u] model(t=%s cs=%04X ip=%04X sp=%04X ax=%04X dx=%04X fl=%04X)\n"
                "             lift (t=%s cs=%04X ip=%04X sp=%04X ax=%04X dx=%04X fl=%04X)\n",
                name, i,
                target_name(a->target), a->cs, a->ip, a->sp, a->ax, a->dx, a->flags,
                target_name(b->target), b->cs, b->ip, b->sp, b->ax, b->dx, b->flags);
            ok = 0;
        }
        for (j = 0; j < 8; ++j) {
            if (a->stack[j] != b->stack[j]) {
                fprintf(stderr, "  %s: call[%u] stack[%u] model=%04X lift=%04X\n",
                        name, i, j, a->stack[j], b->stack[j]);
                ok = 0;
            }
        }
        if (a->g_6dbb != b->g_6dbb || a->g_6dbd != b->g_6dbd ||
            a->g_6716 != b->g_6716 || a->g_6718 != b->g_6718 ||
            a->g_6b84 != b->g_6b84 || a->g_6b86 != b->g_6b86) {
            fprintf(stderr,
                "  %s: call[%u] globals model(6DBB=%04X 6DBD=%04X 6716=%04X 6718=%04X 6B84=%04X 6B86=%04X)\n"
                "                 lift (6DBB=%04X 6DBD=%04X 6716=%04X 6718=%04X 6B84=%04X 6B86=%04X)\n",
                name, i, a->g_6dbb, a->g_6dbd, a->g_6716, a->g_6718, a->g_6b84, a->g_6b86,
                b->g_6dbb, b->g_6dbd, b->g_6716, b->g_6718, b->g_6b84, b->g_6b86);
            ok = 0;
        }
        if (a->local_bp_m4 != b->local_bp_m4 || a->local_bp_m2 != b->local_bp_m2) {
            fprintf(stderr,
                "  %s: call[%u] locals model(bp-4=%04X bp-2=%04X) lift(bp-4=%04X bp-2=%04X)\n",
                name, i, a->local_bp_m4, a->local_bp_m2, b->local_bp_m4, b->local_bp_m2);
            ok = 0;
        }
    }
    return ok;
}

static void print_calls(const stub_state *s, const char *label)
{
    unsigned i, j;
    printf("  %s calls (%u):\n", label, s->count);
    for (i = 0; i < s->count; ++i) {
        const call_rec *r = &s->rec[i];
        printf("    [%u] %s cs=%04X ip=%04X sp=%04X ax=%04X dx=%04X fl=%04X\n",
               i, target_name(r->target), r->cs, r->ip, r->sp, r->ax, r->dx, r->flags);
        printf("         stack:");
        for (j = 0; j < 8; ++j) printf(" %04X", r->stack[j]);
        printf("\n");
        printf("         globals 6DBB=%04X 6DBD=%04X 6716=%04X 6718=%04X 6B84=%04X 6B86=%04X locals bp-4=%04X bp-2=%04X\n",
               r->g_6dbb, r->g_6dbd, r->g_6716, r->g_6718, r->g_6b84, r->g_6b86,
               r->local_bp_m4, r->local_bp_m2);
    }
}

static int run_case(const case_def *c)
{
    uint8_t *model_ram = (uint8_t *)malloc(RAM_SIZE);
    uint8_t *vm_ram = (uint8_t *)malloc(RAM_SIZE);
    pr_u2f_0000_cpu mcpu;
    pr_cpu vcpu;
    pr_bus bus;
    pr_vm vm;
    stub_state ms, vs;
    pr_u2f_0000_status mst;
    pr_vm_status vst;
    int ok;

    if (!model_ram || !vm_ram) {
        fprintf(stderr, "  %s: OOM\n", c->name);
        free(model_ram); free(vm_ram);
        return 0;
    }

    setup_ram(model_ram, c);
    setup_ram(vm_ram, c);
    setup_model_cpu(&mcpu, c);
    setup_vm_cpu(&vcpu, c);
    setup_stub(&ms, c);
    setup_stub(&vs, c);

    mst = pr_u2f_handler_0000(model_ram, RAM_SIZE, &mcpu, c->load_base, model_call, &ms);

    memset(&bus, 0, sizeof(bus));
    bus.ram = vm_ram;
    pr_vm_init(&vm, &bus, 1000000u);
    vm.cpu = vcpu;
    vm.load_base = c->load_base;
    {
        const pr_vm_seg_binding binding = { CS0, 0x002Fu };
        vm.seg_bindings = &binding;
        vm.seg_binding_count = 1u;
        vm.on_unmapped_call = vm_fallback;
        vm.fallback_ctx = &vs;
        vst = pr_vm_body_ovl_002f_0000(&vm);
        vcpu = vm.cpu;
    }

    ok = 1;
    if (mst != PR_U2F_0000_OK) {
        fprintf(stderr, "  %s: model status %d\n", c->name, (int)mst);
        ok = 0;
    }
    if (vst != PR_VM_OK) {
        fprintf(stderr, "  %s: lift status %d (fault %04X:%04X)\n",
                c->name, (int)vst, vm.fault_cs, vm.fault_ip);
        ok = 0;
    }

    ok &= compare_cpu(&mcpu, &vcpu, c->name);
    ok &= compare_ram(model_ram, vm_ram, c->name);
    ok &= compare_calls(&ms, &vs, c->name);
    if (ms.overflow) {
        fprintf(stderr, "  %s: model call overflow (count=%u max 8)\n", c->name, ms.overflow);
        ok = 0;
    }
    if (vs.overflow) {
        fprintf(stderr, "  %s: lift call overflow (count=%u max 8)\n", c->name, vs.overflow);
        ok = 0;
    }

    print_calls(&ms, c->name);

    if (ok)
        printf("  OK  %s (calls=%u)\n", c->name, ms.count);
    else
        printf("  FAIL  %s\n", c->name);

    free(model_ram);
    free(vm_ram);
    return ok;
}

int main(void)
{
    /* OVL_002F_0000 has one conditional branch (JZ at 000Dh, lift case 0x000Du:
     * pc = pr_cc_e(&vm->cpu) ? 0x0041u : 0x000Fu). No other Jcc/JMP/LOOP.
     * 003Fh is an unconditional JMP to 0006h.
     *
     * JZ both directions:
     * - taken (ZF set, [6DBB]|[6DBD] == 0): jumps to 0041h exit path.
     * - not taken (ZF clear): falls to 000Fh loop body.
     *
     * Four far calls:
     * 1. 002D -> 0032: 0AF8:0254 (RETF 6), args [6DBD],[6DBB],0x0013
     * 2. 004D -> 0052: 0AF8:0254 (RETF 6), args [6718],[6716],0x04E9
     * 3. 005F -> 0064: 0464:2595 (RETF 4), args DS,DI(0x6E36)
     * 4. 0064 -> 0069: 03E0:002F (RETF 0), no args (stub -> 03C6:0105)
     *
     * Null test at 0006h-000Dh (lift cases 0006/0009/000D):
     *   AX = [6DBBh] (offset); AX = OR(AX, [6DBDh]) (segment); JZ 0041h.
     * ZF is set only when offset|segment == 0000h. A half-zero pointer
     * (offset==0000h,segment!=0000h OR offset!=0000h,segment==0000h) must
     * NOT be treated as null. Cases below pin both half-zero forms on the
     * first pass and the offset-zero/segment-nonzero form on a second pass.
     */
    const case_def cases[] = {
        {
            "zero_ptr_exit_jz_taken",
            0x0100u, 0xAAAAu,  /* sp, bp */
            0x1000u, 0x3000u,  /* ds, ss */
            0xB3C1u, 0x2222u, 0x3333u, 0x4444u, 0x5555u, 0x6666u, 0x7777u, 0x0202u,
            0x9ABCu, 0xDEF0u,  /* ret_ip, ret_cs */
            0x1234u,           /* load_base */
            /* init globals */
            0x0000u, 0x0000u,  /* 6DBB, 6DBD = null ptr => JZ taken */
            0x1234u, 0x5678u,  /* 6716, 6718 */
            0xDEADu, 0xBEEFu,  /* 6B84, 6B86 (overwritten at 006F/0072) */
            /* node A: not used */
            0, 0, 0, 0, 0,
            /* node B: not used */
            0, 0, 0, 0, 0,
            /* stub returns per call: [0]=0AF8:0254 exit, [1]=0464:2595, [2]=03E0:002F */
            { 0xA101u, 0xA202u, 0xA303u }, /* ret_ax */
            { 0xB101u, 0xB202u, 0xB303u }, /* ret_bx */
            { 0xC101u, 0xC202u, 0xC303u }, /* ret_cx */
            { 0xD101u, 0xD202u, 0xD303u }, /* ret_dx */
            { 0x5101u, 0x5202u, 0x5303u }, /* ret_si */
            { 0x6101u, 0x6202u, 0x6303u }, /* ret_di */
            { 0x7101u, 0x7202u, 0x7303u }, /* ret_es */
            { 0x1000u, 0x1000u, 0x1000u }, /* ret_ds = keep DS */
            { 0x0212u, 0x0283u, 0x0313u }, /* ret_flags */
            /* scribble globals per call */
            { 0xE001u, 0xE002u, 0xE003u }, /* scribble_6dbb */
            { 0xF001u, 0xF002u, 0xF003u }, /* scribble_6dbd */
            { 0xAAAAu, 0xAAA1u, 0xAAA2u }, /* scribble_6716 (call0 must differ from 0) */
            { 0xBBBBu, 0xBBB1u, 0xBBB2u }, /* scribble_6718 (call0 must differ from 0) */
            { 0xCCCCu, 0x1111u, 0x3333u }, /* scribble_6b84 */
            { 0xDDDDu, 0x2222u, 0x4444u }  /* scribble_6b86 */
        },
        {
            "two_iterations_then_exit_jz_not_taken_then_taken",
            0x0180u, 0xBBB0u,  /* sp, bp */
            0x1000u, 0x3000u,  /* ds, ss */
            0x7E5Du, 0x1111u, 0x9999u, 0x8888u, 0x4444u, 0x5555u, 0x6666u, 0x0013u,
            0x1357u, 0x2468u,  /* ret_ip, ret_cs */
            0x0001u,           /* load_base */
            /* init globals */
            0x1000u, 0x2000u,  /* 6DBB, 6DBD = node A (nonzero => JZ not taken) */
            0x4321u, 0x8765u,  /* 6716, 6718 */
            0x1111u, 0x2222u,  /* 6B84, 6B86 */
            /* node A at 2000:1000, next = 4000:3000 (node B) */
            1, 0x2000u, 0x1000u, 0x3000u, 0x4000u,
            /* node B at 4000:3000, next = 0000:0000 (null => loop exits) */
            1, 0x4000u, 0x3000u, 0x0000u, 0x0000u,
            /* stub returns per call:
             * [0]=0AF8:0254 loop nodeA, [1]=0AF8:0254 loop nodeB,
             * [2]=0AF8:0254 exit, [3]=0464:2595, [4]=03E0:002F */
            { 0xA111u, 0xA222u, 0xA333u, 0xA444u, 0xA555u }, /* ret_ax */
            { 0xB111u, 0xB222u, 0xB333u, 0xB444u, 0xB555u }, /* ret_bx */
            { 0xC111u, 0xC222u, 0xC333u, 0xC444u, 0xC555u }, /* ret_cx */
            { 0xD111u, 0xD222u, 0xD333u, 0xD444u, 0xD555u }, /* ret_dx */
            { 0x5111u, 0x5222u, 0x5333u, 0x5444u, 0x5555u }, /* ret_si */
            { 0x6111u, 0x6222u, 0x6333u, 0x6444u, 0x6555u }, /* ret_di */
            { 0x7111u, 0x7222u, 0x7333u, 0x7444u, 0x7555u }, /* ret_es */
            { 0x1000u, 0x1000u, 0x1000u, 0x1000u, 0x1000u }, /* ret_ds = keep DS */
            { 0x0012u, 0x0083u, 0x0213u, 0x0312u, 0x0046u }, /* ret_flags */
            /* scribble globals per call */
            { 0xDEADu, 0xCAFEu, 0xE003u, 0xE004u, 0xE005u }, /* scribble_6dbb */
            { 0xBEEFu, 0xBABEu, 0xF003u, 0xF004u, 0xF005u }, /* scribble_6dbd */
            { 0xAA01u, 0xAA02u, 0xAAAAu, 0xAA04u, 0xAA05u }, /* scribble_6716 */
            { 0xBB01u, 0xBB02u, 0xBBBBu, 0xBB04u, 0xBB05u }, /* scribble_6718 */
            { 0xCC01u, 0xCC02u, 0xCC03u, 0x1111u, 0x3333u }, /* scribble_6b84 */
            { 0xDD01u, 0xDD02u, 0xDD03u, 0x2222u, 0x4444u }  /* scribble_6b86 */
        },
        {
            /* Pass 1: offset=0000h, segment=2000h => OR 0000h|2000h=2000h, ZF=0
             * (JZ not taken, loop runs). Node at 2000h:0000h has next 0000:0000.
             * Pass 2: offset=0000h, segment=0000h => OR 0000h|0000h=0000h, ZF=1
             * (JZ taken, exit). Pins that the OR reads the segment word. */
            "offset_zero_seg_nonzero_jz_not_taken",
            0x0200u, 0xCCCCu,  /* sp, bp */
            0x1000u, 0x3000u,  /* ds, ss */
            0x5A5Au, 0x1111u, 0x2222u, 0x3333u, 0x4444u, 0x5555u, 0x6666u, 0x0282u,
            0x5555u, 0x6666u,  /* ret_ip, ret_cs */
            0x00ABu,           /* load_base */
            /* init globals */
            0x0000u, 0x2000u,  /* 6DBB=offset zero, 6DBD=segment nonzero */
            0x3344u, 0x7788u,  /* 6716, 6718 */
            0xDEADu, 0xBEEFu,  /* 6B84, 6B86 */
            /* node A at 2000:0000, next = 0000:0000 (null) */
            1, 0x2000u, 0x0000u, 0x0000u, 0x0000u,
            /* node B: not used */
            0, 0, 0, 0, 0,
            /* stub returns per call: [0]=0AF8 loop, [1]=0AF8 exit, [2]=0464, [3]=03E0 */
            { 0xA101u, 0xA202u, 0xA303u, 0xA404u }, /* ret_ax */
            { 0xB101u, 0xB202u, 0xB303u, 0xB404u }, /* ret_bx */
            { 0xC101u, 0xC202u, 0xC303u, 0xC404u }, /* ret_cx */
            { 0xD101u, 0xD202u, 0xD303u, 0xD404u }, /* ret_dx */
            { 0x5101u, 0x5202u, 0x5303u, 0x5404u }, /* ret_si */
            { 0x6101u, 0x6202u, 0x6303u, 0x6404u }, /* ret_di */
            { 0x7101u, 0x7202u, 0x7303u, 0x7404u }, /* ret_es */
            { 0x1000u, 0x1000u, 0x1000u, 0x1000u }, /* ret_ds = keep DS */
            { 0x0212u, 0x0283u, 0x0313u, 0x0056u }, /* ret_flags */
            /* scribble globals per call */
            { 0xDE11u, 0xDE22u, 0xDE33u, 0xDE44u }, /* scribble_6dbb */
            { 0xBE11u, 0xBE22u, 0xBE33u, 0xBE44u }, /* scribble_6dbd */
            { 0xAA11u, 0xAAAAu, 0xAA33u, 0xAA44u }, /* scribble_6716 */
            { 0xBB11u, 0xBBBBu, 0xBB33u, 0xBB44u }, /* scribble_6718 */
            { 0xCC11u, 0xCC22u, 0x1111u, 0x3333u }, /* scribble_6b84 */
            { 0xDD11u, 0xDD22u, 0x2222u, 0x4444u }  /* scribble_6b86 */
        },
        {
            /* Pass 1: offset=0600h, segment=0000h => OR 0600h|0000h=0600h, ZF=0
             * (JZ not taken, loop runs). Node at 0000h:0600h has next 0000:0000.
             * Pass 2: offset=0000h, segment=0000h => OR 0000h|0000h=0000h, ZF=1
             * (JZ taken, exit). Pins that the OR reads the offset word.
             *
             * Placement (case ii): node is at 0000h:0600h (phys 0x00600); the
             * next-pointer words read by the lift are at 0000h:0604h/0606h
             * (phys 0x00604-0x00607). This is above the real-mode IVT
             * (0x00000h-0x003FFh) and below DS globals (0x16716h-0x16DBDh,
             * DS=1000h) and the SS stack (0x301F0h-0x30224h, SS=3000h,
             * SP=0220h). It does not overlap the IVT, the stack, the globals,
             * or code. Safe on the model side (phys() computes 0x00600-0x00607
             * explicitly) and on the lift side (pr_vm_rd16/pr_vm_wr16 use the
             * same linear address; the lift executes from a C switch, not RAM).
             */
            "offset_nonzero_seg_zero_jz_not_taken",
            0x0220u, 0xDDDDu,  /* sp, bp */
            0x1000u, 0x3000u,  /* ds, ss */
            0x6B6Bu, 0x1212u, 0x2323u, 0x3434u, 0x4545u, 0x5656u, 0x6767u, 0x0246u,
            0x7777u, 0x8888u,  /* ret_ip, ret_cs */
            0x0055u,           /* load_base */
            /* init globals */
            0x0600u, 0x0000u,  /* 6DBB=offset nonzero, 6DBD=segment zero */
            0x5566u, 0x99AAu,  /* 6716, 6718 */
            0x0BADu, 0xF00Du,  /* 6B84, 6B86 */
            /* node A at 0000:0600, next = 0000:0000 (null) */
            1, 0x0000u, 0x0600u, 0x0000u, 0x0000u,
            /* node B: not used */
            0, 0, 0, 0, 0,
            /* stub returns per call: [0]=0AF8 loop, [1]=0AF8 exit, [2]=0464, [3]=03E0 */
            { 0xA111u, 0xA212u, 0xA313u, 0xA414u }, /* ret_ax */
            { 0xB111u, 0xB212u, 0xB313u, 0xB414u }, /* ret_bx */
            { 0xC111u, 0xC212u, 0xC313u, 0xC414u }, /* ret_cx */
            { 0xD111u, 0xD212u, 0xD313u, 0xD414u }, /* ret_dx */
            { 0x5111u, 0x5212u, 0x5313u, 0x5414u }, /* ret_si */
            { 0x6111u, 0x6212u, 0x6313u, 0x6414u }, /* ret_di */
            { 0x7111u, 0x7212u, 0x7313u, 0x7414u }, /* ret_es */
            { 0x1000u, 0x1000u, 0x1000u, 0x1000u }, /* ret_ds = keep DS */
            { 0x0212u, 0x0283u, 0x0313u, 0x0056u }, /* ret_flags */
            /* scribble globals per call */
            { 0xDE11u, 0xDE22u, 0xDE33u, 0xDE44u }, /* scribble_6dbb */
            { 0xBE11u, 0xBE22u, 0xBE33u, 0xBE44u }, /* scribble_6dbd */
            { 0xAA11u, 0xAAAAu, 0xAA33u, 0xAA44u }, /* scribble_6716 */
            { 0xBB11u, 0xBBBBu, 0xBB33u, 0xBB44u }, /* scribble_6718 */
            { 0xCC11u, 0xCC22u, 0x1111u, 0x3333u }, /* scribble_6b84 */
            { 0xDD11u, 0xDD22u, 0x2222u, 0x4444u }  /* scribble_6b86 */
        },
        {
            /* Pass 1: offset=0200h, segment=5000h => OR 0200h|5000h=5200h, ZF=0
             * (JZ not taken, loop runs). Node at 5000h:0200h has next 0000:0000.
             * Pass 2: offset=0000h, segment=0000h => OR 0000h|0000h=0000h, ZF=1
             * (JZ taken, exit). One iteration, both words nonzero, values
             * different from two_iterations_then_exit_jz_not_taken_then_taken. */
            "one_iteration_both_nonzero_jz_not_taken",
            0x0240u, 0xEEEEu,  /* sp, bp */
            0x1000u, 0x3000u,  /* ds, ss */
            0x3C3Cu, 0x1357u, 0x2468u, 0x3579u, 0x468Au, 0x579Bu, 0x68ACu, 0x0312u,
            0xABCDu, 0xDCBAu,  /* ret_ip, ret_cs */
            0x0010u,           /* load_base */
            /* init globals */
            0x0200u, 0x5000u,  /* 6DBB=offset nonzero, 6DBD=segment nonzero */
            0x1122u, 0x3344u,  /* 6716, 6718 */
            0x5566u, 0x7788u,  /* 6B84, 6B86 */
            /* node A at 5000:0200, next = 0000:0000 (null) */
            1, 0x5000u, 0x0200u, 0x0000u, 0x0000u,
            /* node B: not used */
            0, 0, 0, 0, 0,
            /* stub returns per call: [0]=0AF8 loop, [1]=0AF8 exit, [2]=0464, [3]=03E0 */
            { 0xA119u, 0xA229u, 0xA339u, 0xA449u }, /* ret_ax */
            { 0xB119u, 0xB229u, 0xB339u, 0xB449u }, /* ret_bx */
            { 0xC119u, 0xC229u, 0xC339u, 0xC449u }, /* ret_cx */
            { 0xD119u, 0xD229u, 0xD339u, 0xD449u }, /* ret_dx */
            { 0x5119u, 0x5229u, 0x5339u, 0x5449u }, /* ret_si */
            { 0x6119u, 0x6229u, 0x6339u, 0x6449u }, /* ret_di */
            { 0x7119u, 0x7229u, 0x7339u, 0x7449u }, /* ret_es */
            { 0x1000u, 0x1000u, 0x1000u, 0x1000u }, /* ret_ds = keep DS */
            { 0x0212u, 0x0283u, 0x0313u, 0x0056u }, /* ret_flags */
            /* scribble globals per call */
            { 0xDE19u, 0xDE29u, 0xDE39u, 0xDE49u }, /* scribble_6dbb */
            { 0xBE19u, 0xBE29u, 0xBE39u, 0xBE49u }, /* scribble_6dbd */
            { 0xAA19u, 0xAAAAu, 0xAA39u, 0xAA49u }, /* scribble_6716 */
            { 0xBB19u, 0xBBBBu, 0xBB39u, 0xBB49u }, /* scribble_6718 */
            { 0xCC19u, 0xCC29u, 0x1111u, 0x3333u }, /* scribble_6b84 */
            { 0xDD19u, 0xDD29u, 0x2222u, 0x4444u }  /* scribble_6b86 */
        },
        {
            /* Pass 1: offset=0100h, segment=2000h => OR 0100h|2000h=2100h, ZF=0
             * (JZ not taken). Node A at 2000h:0100h has next 0000:5000.
             * Pass 2: offset=0000h, segment=5000h => OR 0000h|5000h=5000h, ZF=0
             * (JZ not taken) -- half-zero next pointer must loop again.
             * Node B at 5000h:0000h has next 0000:0000.
             * Pass 3: offset=0000h, segment=0000h => OR 0000h|0000h=0000h, ZF=1
             * (JZ taken, exit). Pins the offset-zero/segment-nonzero case on a
             * second pass (next pointer), not just the initial pointer. */
            "second_pass_offset_zero_seg_nonzero",
            0x0280u, 0x9999u,  /* sp, bp */
            0x1000u, 0x3000u,  /* ds, ss */
            0x4D4Du, 0x147Au, 0x258Bu, 0x369Cu, 0x47ADu, 0x58BEu, 0x69CFu, 0x0086u,
            0x2468u, 0x1357u,  /* ret_ip, ret_cs */
            0x0007u,           /* load_base */
            /* init globals */
            0x0100u, 0x2000u,  /* 6DBB=offset nonzero, 6DBD=segment nonzero */
            0x5A6Bu, 0x7C8Du,  /* 6716, 6718 */
            0x9E0Fu, 0x1A2Bu,  /* 6B84, 6B86 */
            /* node A at 2000:0100, next = 0000:5000 (offset zero, seg nonzero) */
            1, 0x2000u, 0x0100u, 0x0000u, 0x5000u,
            /* node B at 5000:0000, next = 0000:0000 (null) */
            1, 0x5000u, 0x0000u, 0x0000u, 0x0000u,
            /* stub returns per call:
             * [0]=loop nodeA, [1]=loop nodeB, [2]=exit, [3]=0464, [4]=03E0 */
            { 0xA1A1u, 0xA2A2u, 0xA3A3u, 0xA4A4u, 0xA5A5u }, /* ret_ax */
            { 0xB1B1u, 0xB2B2u, 0xB3B3u, 0xB4B4u, 0xB5B5u }, /* ret_bx */
            { 0xC1C1u, 0xC2C2u, 0xC3C3u, 0xC4C4u, 0xC5C5u }, /* ret_cx */
            { 0xD1D1u, 0xD2D2u, 0xD3D3u, 0xD4D4u, 0xD5D5u }, /* ret_dx */
            { 0x51A1u, 0x52A2u, 0x53A3u, 0x54A4u, 0x55A5u }, /* ret_si */
            { 0x61A1u, 0x62A2u, 0x63A3u, 0x64A4u, 0x65A5u }, /* ret_di */
            { 0x71A1u, 0x72A2u, 0x73A3u, 0x74A4u, 0x75A5u }, /* ret_es */
            { 0x1000u, 0x1000u, 0x1000u, 0x1000u, 0x1000u }, /* ret_ds */
            { 0x0012u, 0x0083u, 0x0213u, 0x0312u, 0x0046u }, /* ret_flags */
            /* scribble globals per call */
            { 0xDEADu, 0xCAFEu, 0xE003u, 0xE004u, 0xE005u }, /* scribble_6dbb */
            { 0xBEEFu, 0xBABEu, 0xF003u, 0xF004u, 0xF005u }, /* scribble_6dbd */
            { 0xAA01u, 0xAA02u, 0xAAAAu, 0xAA04u, 0xAA05u }, /* scribble_6716 */
            { 0xBB01u, 0xBB02u, 0xBBBBu, 0xBB04u, 0xBB05u }, /* scribble_6718 */
            { 0xCC01u, 0xCC02u, 0xCC03u, 0x1111u, 0x3333u }, /* scribble_6b84 */
            { 0xDD01u, 0xDD02u, 0xDD03u, 0x2222u, 0x4444u }  /* scribble_6b86 */
        }
    };
    size_t i;
    int failed = 0;

    for (i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        if (!run_case(&cases[i]))
            failed++;
    }

    if (failed) {
        fprintf(stderr, "%d case(s) FAILED\n", failed);
        return 1;
    }
    printf("All %zu cases passed.\n", sizeof(cases) / sizeof(cases[0]));
    return 0;
}
