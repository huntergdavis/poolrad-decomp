/* Focused test for GAME.OVR U3B9 +04F9 (214 code bytes, RETF 0000h).
 * Runs the readable model and the VM lift on identical state with identical
 * callee stubs and compares all registers, FLAGS, SP, full 1 MiB RAM, and the
 * call sequence with arguments (stack words at call boundary).
 *
 * Two conditional jumps gate a main body:
 *   CMP byte [ES:DI+0BBh],00h ; JE  exit   (object.+0BB == 0)
 *   CMP byte [ES:DI+0BCh],00h ; JNE body   (object.+0BC != 0)
 * Both sides of both jumps are covered.
 *
 * All six callees stay stub boundaries (host supplies the complete return):
 * - 0AF8:0B0B  RETF 4    (2 arg words)
 * - 03F1:02E8  RETF 10h  (8 arg words)
 * - 0AF8:1366  RETF 0Ch  (6 arg words)  [called twice]
 * - 03B9:05D9  RETF 4    (2 arg words)  [near call, far frame]
 * - 03B9:0697  RETF 6    (3 arg words)  [near call, far frame]
 */
#include "poolrad/recovered/overlay_u3b9_handler_04f9.h"
#include "poolrad/batch16d_vm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RAM_SIZE PR_U3B9_04F9_RAM_SIZE
#define CS0 0x0F00u

#define STATE_SEG 0x4000u
#define STATE_OFF 0x0100u

typedef struct {
    pr_u3b9_04f9_target target;
    uint16_t cs;
    uint16_t ip;
    uint16_t sp;
    uint16_t ax;
    uint16_t bx;
    uint16_t cx;
    uint16_t dx;
    uint16_t si;
    uint16_t di;
    uint16_t es;
    uint16_t ds;
    uint16_t flags;
    uint16_t stack[16]; /* words at ss:sp */
} call_rec;

typedef struct {
    unsigned count;
    unsigned overflow;
    call_rec rec[8];
} stub_state;

static size_t phys(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4u) + off) & (RAM_SIZE - 1u);
}

static uint16_t rd16(const uint8_t *ram, uint16_t seg, uint16_t off)
{
    size_t a = phys(seg, off);
    return (uint16_t)(ram[a] | ((uint16_t)ram[(a + 1u) & (RAM_SIZE - 1u)] << 8u));
}

static void wr8(uint8_t *ram, uint16_t seg, uint16_t off, uint8_t v)
{
    ram[phys(seg, off)] = v;
}

static void wr16(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t v)
{
    size_t a = phys(seg, off);
    ram[a] = (uint8_t)v;
    ram[(a + 1u) & (RAM_SIZE - 1u)] = (uint8_t)(v >> 8u);
}

static void snapshot_stack(const uint8_t *ram, uint16_t ss, uint16_t sp,
                           uint16_t *out, unsigned n)
{
    unsigned i;
    for (i = 0; i < n; ++i)
        out[i] = rd16(ram, ss, (uint16_t)(sp + i * 2u));
}

static void record_call(stub_state *s, pr_u3b9_04f9_target target,
                        const uint8_t *ram, uint16_t ss, uint16_t sp,
                        uint16_t cs, uint16_t ip, uint16_t ax, uint16_t bx,
                        uint16_t cx, uint16_t dx, uint16_t si, uint16_t di,
                        uint16_t es, uint16_t ds, uint16_t flags)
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
    r->bx = bx;
    r->cx = cx;
    r->dx = dx;
    r->si = si;
    r->di = di;
    r->es = es;
    r->ds = ds;
    r->flags = flags;
    snapshot_stack(ram, ss, sp, r->stack, 16);
}

static uint16_t target_pop_bytes(pr_u3b9_04f9_target t)
{
    switch (t) {
    case PR_U3B9_04F9_TARGET_0AF8_0B0B: return 4u;
    case PR_U3B9_04F9_TARGET_03F1_02E8: return 16u;
    case PR_U3B9_04F9_TARGET_0AF8_1366: return 12u;
    case PR_U3B9_04F9_TARGET_03B9_05D9: return 4u;
    case PR_U3B9_04F9_TARGET_03B9_0697: return 6u;
    default: return 0u;
    }
}

/* Apply the callee's complete return: deterministic register effect, a marker
 * RAM write, then RETF-style cleanup (pop IP, pop CS, skip arg words). DS, BP,
 * SS are left untouched (the routine re-reads DS:5D92h after the first two
 * calls and relies on its own DS throughout). */
static void apply_stub(stub_state *s, uint8_t *ram, uint16_t ss, uint16_t *sp,
                       uint16_t *cs, uint16_t *ip, uint16_t *ax, uint16_t *bx,
                       uint16_t *cx, uint16_t *dx, uint16_t *si, uint16_t *di,
                       uint16_t *es, uint16_t *flags, uint16_t pop_bytes)
{
    unsigned idx = s->count - 1u;
    uint16_t w0 = rd16(ram, ss, (uint16_t)(*sp + 4u));
    uint16_t w1 = rd16(ram, ss, (uint16_t)(*sp + 6u));
    uint16_t w2 = rd16(ram, ss, (uint16_t)(*sp + 8u));
    uint16_t w3 = rd16(ram, ss, (uint16_t)(*sp + 10u));
    uint16_t marker_seg = 0x5000u;
    uint16_t marker_off = (uint16_t)(0x0200u + idx * 2u);
    uint16_t marker = (uint16_t)(0x9A00u ^ w0 ^ w1 ^ w2 ^ w3 ^ (uint16_t)idx);
    if (marker == 0xA5A5u) marker ^= 0x0001u;
    wr16(ram, marker_seg, marker_off, marker);

    *ax = (uint16_t)(0xA100u ^ w0 ^ w1 ^ (uint16_t)idx);
    *bx = (uint16_t)(0xB100u ^ w2 ^ w3);
    *cx = (uint16_t)(0xC100u ^ w1 ^ w2);
    *dx = (uint16_t)(0xD200u ^ w3 ^ w0);
    *si = (uint16_t)(0x5100u ^ w0 ^ w3);
    *di = (uint16_t)(0x6100u ^ w1 ^ w2);
    *es = (uint16_t)(0xE100u + (uint16_t)idx);
    *flags = (uint16_t)(0x0202u | (*ax & 0x00C1u));

    *ip = rd16(ram, ss, *sp);
    *cs = rd16(ram, ss, (uint16_t)(*sp + 2u));
    *sp = (uint16_t)(*sp + 4u + pop_bytes);
}

/* --- model side --- */

static int model_call(void *context, pr_u3b9_04f9_target target,
                      uint8_t *ram, size_t ram_size, pr_u3b9_04f9_cpu *cpu)
{
    stub_state *s = (stub_state *)context;
    (void)ram_size;
    record_call(s, target, ram, cpu->ss, cpu->sp, cpu->cs, cpu->ip,
                cpu->ax, cpu->bx, cpu->cx, cpu->dx, cpu->si, cpu->di,
                cpu->es, cpu->ds, cpu->flags);
    if (s->overflow) {
        fprintf(stderr, "  call overflow: count=%u (max 8)\n", s->overflow);
        return 0;
    }
    apply_stub(s, ram, cpu->ss, &cpu->sp, &cpu->cs, &cpu->ip,
               &cpu->ax, &cpu->bx, &cpu->cx, &cpu->dx, &cpu->si, &cpu->di,
               &cpu->es, &cpu->flags, target_pop_bytes(target));
    return 1;
}

/* --- lift side --- */

static pr_vm_status vm_fallback(pr_vm *vm, uint16_t canonical_seg,
                                uint16_t target_cs, uint16_t target_ip,
                                int is_far, void *user_ctx)
{
    stub_state *s = (stub_state *)user_ctx;
    pr_u3b9_04f9_target target;
    uint16_t sp, ss, cs, ip, ax, bx, cx, dx, si, di, es, ds_reg, flags;
    uint8_t *ram;

    (void)target_cs;
    if (canonical_seg == 0x0AF8u && target_ip == 0x0B0Bu && is_far == 1)
        target = PR_U3B9_04F9_TARGET_0AF8_0B0B;
    else if (canonical_seg == 0x03F1u && target_ip == 0x02E8u && is_far == 1)
        target = PR_U3B9_04F9_TARGET_03F1_02E8;
    else if (canonical_seg == 0x0AF8u && target_ip == 0x1366u && is_far == 1)
        target = PR_U3B9_04F9_TARGET_0AF8_1366;
    else if (canonical_seg == 0x03B9u && target_ip == 0x05D9u && is_far == 0)
        target = PR_U3B9_04F9_TARGET_03B9_05D9;
    else if (canonical_seg == 0x03B9u && target_ip == 0x0697u && is_far == 0)
        target = PR_U3B9_04F9_TARGET_03B9_0697;
    else {
        fprintf(stderr,
                "unexpected call canonical=%04X cs=%04X ip=%04X far=%d\n",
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

    record_call(s, target, ram, ss, sp, cs, ip, ax, bx, cx, dx, si, di,
                es, ds_reg, flags);
    if (s->overflow) {
        fprintf(stderr, "  call overflow: count=%u (max 8)\n", s->overflow);
        return PR_VM_ERR_UNMAPPED_CALL;
    }

    apply_stub(s, ram, ss, &sp, &cs, &ip, &ax, &bx, &cx, &dx, &si, &di,
               &es, &flags, target_pop_bytes(target));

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

/* --- case setup & comparison --- */

typedef struct {
    const char *name;
    uint16_t sp;
    uint16_t bp;
    uint16_t ss;
    uint16_t ds;
    uint16_t es;
    uint16_t ax;
    uint16_t bx;
    uint16_t cx;
    uint16_t dx;
    uint16_t si;
    uint16_t di;
    uint16_t flags;
    uint16_t ret_ip;
    uint16_t ret_cs;
    uint8_t bb_byte;
    uint8_t bc_byte;
    unsigned expected_calls;
} case_def;

static void setup_ram(uint8_t *ram, const case_def *c)
{
    unsigned i;
    memset(ram, 0xA5, RAM_SIZE);
    /* far return frame at ss:sp (RETF 0000h: IP, CS) */
    wr16(ram, c->ss, c->sp, c->ret_ip);
    wr16(ram, c->ss, (uint16_t)(c->sp + 2u), c->ret_cs);
    /* DS:5D92h -> far pointer to the object struct */
    wr16(ram, c->ds, 0x5D92u, STATE_OFF);
    wr16(ram, c->ds, 0x5D94u, STATE_SEG);
    /* object struct bytes (+0BB, +0BC) */
    wr8(ram, STATE_SEG, (uint16_t)(STATE_OFF + 0xBBu), c->bb_byte);
    wr8(ram, STATE_SEG, (uint16_t)(STATE_OFF + 0xBCu), c->bc_byte);
    /* lookup tables at DS:286Fh+i and DS:287Dh+i (byte index 0..255) */
    for (i = 0; i < 256; ++i) {
        wr8(ram, c->ds, (uint16_t)(0x286Fu + i), (uint8_t)(0x11u + i * 0x2Du));
        wr8(ram, c->ds, (uint16_t)(0x287Du + i), (uint8_t)(0x5Au ^ i));
    }
}

static void setup_model_cpu(pr_u3b9_04f9_cpu *cpu, const case_def *c)
{
    memset(cpu, 0, sizeof(*cpu));
    cpu->ax = c->ax; cpu->bx = c->bx; cpu->cx = c->cx; cpu->dx = c->dx;
    cpu->si = c->si; cpu->di = c->di; cpu->bp = c->bp; cpu->sp = c->sp;
    cpu->cs = CS0; cpu->ip = 0x04F9u;
    cpu->ds = c->ds; cpu->es = c->es; cpu->ss = c->ss; cpu->flags = c->flags;
}

static void setup_vm_cpu(pr_cpu *cpu, const case_def *c)
{
    memset(cpu, 0, sizeof(*cpu));
    cpu->ax = c->ax; cpu->bx = c->bx; cpu->cx = c->cx; cpu->dx = c->dx;
    cpu->si = c->si; cpu->di = c->di; cpu->bp = c->bp; cpu->sp = c->sp;
    cpu->cs = CS0; cpu->ip = 0x04F9u;
    cpu->ds = c->ds; cpu->es = c->es; cpu->ss = c->ss; cpu->flags = c->flags;
}

static int compare_cpu(const pr_u3b9_04f9_cpu *m, const pr_cpu *v, const char *name)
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

static int compare_calls(const stub_state *ms, const stub_state *vs, const char *name)
{
    unsigned i, j;
    if (ms->count != vs->count) {
        fprintf(stderr, "  %s: call count model=%u lift=%u\n", name, ms->count, vs->count);
        return 0;
    }
    for (i = 0; i < ms->count; ++i) {
        const call_rec *a = &ms->rec[i];
        const call_rec *b = &vs->rec[i];
        if (a->target != b->target || a->cs != b->cs || a->ip != b->ip ||
            a->sp != b->sp || a->ax != b->ax || a->bx != b->bx ||
            a->cx != b->cx || a->dx != b->dx || a->si != b->si ||
            a->di != b->di || a->es != b->es || a->ds != b->ds ||
            a->flags != b->flags) {
            fprintf(stderr, "  %s: call %u differs (target/cpu)\n", name, i);
            fprintf(stderr, "    model: t=%04X cs=%04X ip=%04X sp=%04X ax=%04X bx=%04X cx=%04X dx=%04X si=%04X di=%04X es=%04X ds=%04X fl=%04X\n",
                    (unsigned)a->target, a->cs, a->ip, a->sp, a->ax, a->bx, a->cx, a->dx, a->si, a->di, a->es, a->ds, a->flags);
            fprintf(stderr, "    lift:  t=%04X cs=%04X ip=%04X sp=%04X ax=%04X bx=%04X cx=%04X dx=%04X si=%04X di=%04X es=%04X ds=%04X fl=%04X\n",
                    (unsigned)b->target, b->cs, b->ip, b->sp, b->ax, b->bx, b->cx, b->dx, b->si, b->di, b->es, b->ds, b->flags);
            return 0;
        }
        for (j = 0; j < 16; ++j) {
            if (a->stack[j] != b->stack[j]) {
                fprintf(stderr, "  %s: call %u stack[%u] model=%04X lift=%04X\n",
                        name, i, j, a->stack[j], b->stack[j]);
                return 0;
            }
        }
    }
    return 1;
}

static const char *target_name(pr_u3b9_04f9_target t)
{
    switch (t) {
    case PR_U3B9_04F9_TARGET_0AF8_0B0B: return "0AF8:0B0B";
    case PR_U3B9_04F9_TARGET_03F1_02E8: return "03F1:02E8";
    case PR_U3B9_04F9_TARGET_0AF8_1366: return "0AF8:1366";
    case PR_U3B9_04F9_TARGET_03B9_05D9: return "03B9:05D9";
    case PR_U3B9_04F9_TARGET_03B9_0697: return "03B9:0697";
    default: return "?";
    }
}

static int run_case(const case_def *c)
{
    uint8_t *model_ram = (uint8_t *)malloc(RAM_SIZE);
    uint8_t *vm_ram = (uint8_t *)malloc(RAM_SIZE);
    pr_u3b9_04f9_cpu mcpu;
    pr_cpu vcpu;
    pr_bus bus;
    pr_vm vm;
    stub_state ms, vs;
    pr_u3b9_04f9_status mst;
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

    memset(&ms, 0, sizeof(ms));
    memset(&vs, 0, sizeof(vs));

    mst = pr_overlay_u3b9_handler_04f9(model_ram, RAM_SIZE, &mcpu, model_call, &ms);

    memset(&bus, 0, sizeof(bus));
    bus.ram = vm_ram;
    pr_vm_init(&vm, &bus, 1000000u);
    vm.cpu = vcpu;
    vm.load_base = 0;
    {
        const pr_vm_seg_binding binding = { CS0, 0x03B9u };
        vm.seg_bindings = &binding;
        vm.seg_binding_count = 1u;
        vm.on_unmapped_call = vm_fallback;
        vm.fallback_ctx = &vs;
        vst = pr_vm_body_ovl_03b9_04f9(&vm);
        vcpu = vm.cpu;
    }

    ok = 1;
    if (mst != PR_U3B9_04F9_OK) {
        fprintf(stderr, "  %s: model status %d\n", c->name, (int)mst);
        ok = 0;
    }
    if (vst != PR_VM_OK) {
        fprintf(stderr, "  %s: lift status %d (fault %04X:%04X)\n",
                c->name, (int)vst, vm.fault_cs, vm.fault_ip);
        ok = 0;
    }
    if (ms.count != c->expected_calls) {
        fprintf(stderr, "  %s: expected %u calls, model made %u\n",
                c->name, c->expected_calls, ms.count);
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

    if (ok) {
        printf("  OK  %s (calls=%u:", c->name, ms.count);
        {
            unsigned i;
            for (i = 0; i < ms.count; ++i)
                printf(" %s", target_name(ms.rec[i].target));
        }
        printf(")\n");
    } else {
        printf("  FAIL  %s\n", c->name);
    }

    free(model_ram);
    free(vm_ram);
    return ok;
}

int main(void)
{
    /* Two conditional jumps:
     *   JE  0517h  taken when object.+0BB == 0  -> exit (0 calls)
     *   JNE 051Ah  taken when object.+0BC != 0  -> body (6 calls)
     * Cases cover both sides of each jump and flag/register variety.
     */
    const case_def cases[] = {
        {
            "bb_zero_exit",         /* JE taken */
            0x0200u, 0x7788u, 0x2000u, 0x1000u, 0x3000u,
            0x11AAu, 0x22BBu, 0x33CCu, 0x44DDu, 0x55EEu, 0x66FFu, 0x0202u,
            0x1234u, CS0,
            0x00u, 0x01u, 0u
        },
        {
            "bc_zero_exit",         /* JNE not taken */
            0x0200u, 0x6677u, 0x2100u, 0x1100u, 0x3100u,
            0x1199u, 0x2288u, 0x3377u, 0x4466u, 0x5544u, 0x6633u, 0x0202u,
            0x2345u, CS0,
            0x01u, 0x00u, 0u
        },
        {
            "full_01_02",           /* JNE taken; smallest nonzero bytes */
            0x0200u, 0x5566u, 0x2200u, 0x1200u, 0x3200u,
            0x1A2Au, 0x2B3Bu, 0x3C4Cu, 0x4D5Du, 0x5E6Eu, 0x6F70u, 0x0202u,
            0x3456u, CS0,
            0x01u, 0x02u, 6u
        },
        {
            "full_80_ff",           /* SF set on both CMPs */
            0x0200u, 0x4455u, 0x2300u, 0x1300u, 0x3300u,
            0x1B2Cu, 0x2C3Du, 0x3D4Eu, 0x4E5Fu, 0x5F61u, 0x6172u, 0x0002u,
            0x4567u, CS0,
            0x80u, 0xFFu, 6u
        },
        {
            "full_ff_80_dirtyflags", /* dirty FLAGS; SF set on both CMPs */
            0x0200u, 0x3344u, 0x2400u, 0x1400u, 0x3400u,
            0x1C2Du, 0x2D3Eu, 0x3E4Fu, 0x4F51u, 0x5162u, 0x6273u, 0x0AD7u,
            0x5678u, CS0,
            0xFFu, 0x80u, 6u
        },
        {
            "full_7f_7f",           /* SF clear boundary */
            0x0200u, 0x2233u, 0x2500u, 0x1500u, 0x3500u,
            0x1D2Eu, 0x2E3Fu, 0x3F41u, 0x4152u, 0x5263u, 0x6374u, 0x0206u,
            0x6789u, CS0,
            0x7Fu, 0x7Fu, 6u
        }
    };
    size_t i;
    int failures = 0;

    for (i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        if (!run_case(&cases[i]))
            failures++;
    }

    if (failures) {
        fprintf(stderr, "%d case(s) FAILED\n", failures);
        return 1;
    }
    printf("ALL OK (%zu cases)\n", sizeof(cases) / sizeof(cases[0]));
    return 0;
}
