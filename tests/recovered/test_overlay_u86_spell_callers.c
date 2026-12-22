/* Shared parity test for the 16 U86 spell callers.
 * Runs the hand-written C model and the generated VM lift on identical state
 * with identical stubs and compares all 14 CPU fields, full 1 MiB RAM, and the
 * +08C3 call record. Adding a row needs a row entry and a wrapper pair.
 */
#include "poolrad/batch16c_vm.h"
#include "poolrad/batch16d_vm.h"
#include "poolrad/recovered/overlay_u86_detection_10e9_cpu.h"
#include "poolrad/recovered/overlay_u86_protection_1123_cpu.h"
#include "poolrad/recovered/overlay_u86_silence_1822_cpu.h"
#include "poolrad/recovered/overlay_u86_resist_fire_17e9_cpu.h"
#include "poolrad/recovered/overlay_u86_invisibility_1a16_cpu.h"
#include "poolrad/recovered/overlay_u86_knock_1a4f_cpu.h"
#include "poolrad/recovered/overlay_u86_ray_of_enfeeblement_1acc_cpu.h"
#include "poolrad/recovered/overlay_u86_cause_blindness_225d_cpu.h"
#include "poolrad/recovered/overlay_u86_cause_disease_234c_cpu.h"
#include "poolrad/recovered/overlay_u86_bestow_curse_2604_cpu.h"
#include "poolrad/recovered/overlay_u86_paralysis_message_2f99_cpu.h"
#include "poolrad/recovered/overlay_u86_invisibility_message_302a_cpu.h"
#include "poolrad/recovered/overlay_u86_reading_message_30a2_cpu.h"
#include "poolrad/recovered/overlay_u86_status_1162_full.h"
#include "poolrad/recovered/overlay_u86_status_1499_full.h"
#include "poolrad/recovered/overlay_u86_status_263d_full.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RAM_SIZE PR_SYSTEM_LEAF_RAM_SIZE
#define CANON_CS 0x0086u
#define STRLOAD_CANON 0x0AF8u
#define STRLOAD_IP 0x0B0Bu
#define WORKER_IP 0x08C3u
#define STACK_REC_WORDS 12u

typedef struct {
    uint16_t ax, bx, cx, dx, si, di, bp, sp, cs, ip, ds, es, ss, flags;
} cpu14;

typedef struct {
    unsigned count;
    unsigned overflow;
    uint16_t cs[4], ip[4], sp[4], bp[4];
    uint16_t ax[4], bx[4], cx[4], dx[4], si[4], di[4], ds[4], es[4], ss[4], flags[4];
    uint16_t stack[4][STACK_REC_WORDS];
} stub_rec;

typedef struct {
    const char *name;
    uint16_t entry_ip;
    uint16_t locals;      /* sub sp, locals */
    uint16_t str_src;     /* DS:DI source offset in caller */
    uint16_t far_site;    /* offset of 9A 0B 0B <seg> */
    uint16_t far_ret;     /* return ip after far call */
    uint16_t near_site;   /* offset of E8 disp16 */
    uint16_t near_disp;   /* displacement word checked by model */
    uint16_t near_ret;    /* return ip after near call */
    uint16_t min_sp;
    uint16_t dst_bp_delta; /* e.g. 0xFFF4 for bp-0x0C */
    uint8_t ids[2];        /* spell IDs for the default case set */
} row_def;

typedef struct {
    const char *label;
    uint16_t load_base;
    uint16_t ss, ds, es;
    uint16_t sp, bp;
    uint16_t ax, bx, cx, dx, si, di, flags;
    uint16_t ret_ip, ret_cs;
    uint8_t spell_id;
    uint8_t str_len;      /* byte stored at str_src */
} case_def;

static size_t phys(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4u) + off) & (RAM_SIZE - 1u);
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

static void cpu_from_leaf(cpu14 *o, const pr_system_leaf_cpu *c)
{
    o->ax=c->ax; o->bx=c->bx; o->cx=c->cx; o->dx=c->dx; o->si=c->si; o->di=c->di;
    o->bp=c->bp; o->sp=c->sp; o->cs=c->cs; o->ip=c->ip; o->ds=c->ds; o->es=c->es;
    o->ss=c->ss; o->flags=c->flags;
}
static void leaf_from_cpu(pr_system_leaf_cpu *o, const cpu14 *c)
{
    o->ax=c->ax; o->bx=c->bx; o->cx=c->cx; o->dx=c->dx; o->si=c->si; o->di=c->di;
    o->bp=c->bp; o->sp=c->sp; o->cs=c->cs; o->ip=c->ip; o->ds=c->ds; o->es=c->es;
    o->ss=c->ss; o->flags=c->flags;
}
static void cpu_from_pr(cpu14 *o, const pr_cpu *c)
{
    o->ax=c->ax; o->bx=c->bx; o->cx=c->cx; o->dx=c->dx; o->si=c->si; o->di=c->di;
    o->bp=c->bp; o->sp=c->sp; o->cs=c->cs; o->ip=c->ip; o->ds=c->ds; o->es=c->es;
    o->ss=c->ss; o->flags=c->flags;
}
static void pr_from_cpu(pr_cpu *o, const cpu14 *c)
{
    o->ax=c->ax; o->bx=c->bx; o->cx=c->cx; o->dx=c->dx; o->si=c->si; o->di=c->di;
    o->bp=c->bp; o->sp=c->sp; o->cs=c->cs; o->ip=c->ip; o->ds=c->ds; o->es=c->es;
    o->ss=c->ss; o->flags=c->flags;
}

static void record_stub(stub_rec *r, const uint8_t *ram, const cpu14 *cpu)
{
    unsigned idx = r->count++;
    if (idx >= 4u) { r->overflow = r->count; return; }
    r->cs[idx]=cpu->cs; r->ip[idx]=cpu->ip; r->sp[idx]=cpu->sp; r->bp[idx]=cpu->bp;
    r->ax[idx]=cpu->ax; r->bx[idx]=cpu->bx; r->cx[idx]=cpu->cx; r->dx[idx]=cpu->dx;
    r->si[idx]=cpu->si; r->di[idx]=cpu->di; r->ds[idx]=cpu->ds; r->es[idx]=cpu->es;
    r->ss[idx]=cpu->ss; r->flags[idx]=cpu->flags;
    for (unsigned i = 0; i < STACK_REC_WORDS; ++i)
        r->stack[idx][i] = rd16(ram, cpu->ss, (uint16_t)(cpu->sp + i * 2u));
}

/* Stub for +08C3. Records entry, scribbles registers/flags, writes one RAM
 * byte, and performs RETF 0Eh (pop IP, pop CS, SP += 0x0E). */
static void apply_stub(stub_rec *r, uint8_t *ram, cpu14 *cpu)
{
    record_stub(r, ram, cpu);
    /* scribble a RAM byte at ss:sp-8 to prove the stub ran */
    ram[phys(cpu->ss, (uint16_t)(cpu->sp - 8u))] ^= 0x5Au;
    /* recognisable return values */
    cpu->ax = 0xA501u ^ (uint16_t)r->count;
    cpu->bx = 0x5A02u ^ (uint16_t)r->count;
    cpu->cx = 0x3C03u;
    cpu->dx = 0x0F04u;
    cpu->si = 0xC0D5u;
    cpu->di = 0xBEE6u;
    cpu->es = (uint16_t)(cpu->es ^ 0x00F0u);
    cpu->ds = (uint16_t)(cpu->ds ^ 0x0007u);
    cpu->flags = 0x0C15u; /* CF PF AF ZF OF set, others clear */
    /* RETF 0Eh */
    {
        uint16_t ip = rd16(ram, cpu->ss, cpu->sp);
        uint16_t cs = rd16(ram, cpu->ss, (uint16_t)(cpu->sp + 2u));
        cpu->ip = ip;
        cpu->cs = cs;
        cpu->sp = (uint16_t)(cpu->sp + 4u + 0x0Eu);
    }
}

/* A callee that breaks its contract. "at" is the call it applies to: 1 is the
 * string copy, 2 the worker. It is 0 in the parity cases. */
typedef enum { F_NONE, F_IP, F_CS, F_SS, F_SP, F_BP, F_SP_BP, F_BODY, F_DISP, F_CALL, F_STOP } fault_kind;
static struct { int at; fault_kind kind; uint16_t body, near_disp_at; } fault;

/* Applied to the state a host hands back. "on_stack": the model performs the
 * return itself, so a wrong return address is still on the stack. */
static int inject_fault(int at, int on_stack, uint8_t *ram, cpu14 *c, uint16_t body_cs)
{
    const uint16_t ip = rd16(ram, c->ss, c->sp);
    const uint16_t cs = rd16(ram, c->ss, (uint16_t)(c->sp + 2u));

    if (fault.at != at) return 0;
    switch (fault.kind) {
    case F_NONE: case F_CALL: break;
    case F_IP: if (on_stack) wr16(ram, c->ss, c->sp, (uint16_t)(ip ^ 1u)); else c->ip ^= 1u; break;
    case F_CS: if (on_stack) wr16(ram, c->ss, (uint16_t)(c->sp + 2u), (uint16_t)(cs ^ 1u)); else c->cs ^= 1u; break;
    case F_BP: c->bp = (uint16_t)(c->bp + 2u); break;
    case F_BODY: ram[phys(body_cs, fault.body)] ^= 0xFFu; break;
    case F_DISP: wr16(ram, body_cs, fault.near_disp_at,
                      (uint16_t)(rd16(ram, body_cs, fault.near_disp_at) + 1u)); break;
    case F_STOP: return 1;
    /* The next three keep a valid return address at the moved stack top, so
     * only a check of SS or SP itself can notice them. */
    case F_SS: c->ss ^= 1u; break;
    case F_SP: c->sp = (uint16_t)(c->sp - 2u); break;
    case F_SP_BP: c->sp = (uint16_t)(c->sp - 2u); c->bp = (uint16_t)(c->bp - 2u); break;
    }
    if (on_stack && (fault.kind == F_SS || fault.kind == F_SP || fault.kind == F_SP_BP)) {
        wr16(ram, c->ss, c->sp, ip);
        wr16(ram, c->ss, (uint16_t)(c->sp + 2u), cs);
    }
    return 0;
}

/* --- model side wrappers --- */
typedef int (*model_host_fn)(void *ctx, uint8_t *ram, size_t ram_size, pr_system_leaf_cpu *cpu);

static int model_host_10e9(void *ctx, uint8_t *ram, size_t ram_size, pr_u86_10e9_cpu *cpu)
{
    cpu14 c; stub_rec *r = (stub_rec *)ctx; (void)ram_size;
    int stop;
    cpu_from_leaf(&c, cpu); apply_stub(r, ram, &c); stop = inject_fault(2, 0, ram, &c, cpu->cs);
    leaf_from_cpu(cpu, &c); return stop;
}
static int model_host_1123(void *ctx, uint8_t *ram, size_t ram_size, pr_u86_1123_cpu *cpu)
{
    cpu14 c; stub_rec *r = (stub_rec *)ctx; (void)ram_size;
    int stop;
    cpu_from_leaf(&c, cpu); apply_stub(r, ram, &c); stop = inject_fault(2, 0, ram, &c, cpu->cs);
    leaf_from_cpu(cpu, &c); return stop;
}
static int model_host_1822(void *ctx, uint8_t *ram, size_t ram_size, pr_u86_1822_cpu *cpu)
{
    cpu14 c; stub_rec *r = (stub_rec *)ctx; (void)ram_size;
    int stop;
    cpu_from_leaf(&c, cpu); apply_stub(r, ram, &c); stop = inject_fault(2, 0, ram, &c, cpu->cs);
    leaf_from_cpu(cpu, &c); return stop;
}

static int run_model_10e9(uint8_t *ram, cpu14 *cpu, stub_rec *rec)
{
    pr_u86_10e9_cpu m; pr_u86_10e9_status st;
    leaf_from_cpu(&m, cpu);
    st = pr_u86_detection_10e9_cpu(ram, RAM_SIZE, &m, model_host_10e9, rec);
    cpu_from_leaf(cpu, &m);
    return (int)st;
}
static int run_model_1123(uint8_t *ram, cpu14 *cpu, stub_rec *rec)
{
    pr_u86_1123_cpu m; pr_u86_1123_status st;
    leaf_from_cpu(&m, cpu);
    st = pr_u86_protection_1123_cpu(ram, RAM_SIZE, &m, model_host_1123, rec);
    cpu_from_leaf(cpu, &m);
    return (int)st;
}
static int run_model_1822(uint8_t *ram, cpu14 *cpu, stub_rec *rec)
{
    pr_u86_1822_cpu m; pr_u86_1822_status st;
    leaf_from_cpu(&m, cpu);
    st = pr_u86_silence_1822_cpu(ram, RAM_SIZE, &m, model_host_1822, rec);
    cpu_from_leaf(cpu, &m);
    return (int)st;
}

/* Wrappers for the other rows. The _cpu models take a worker that performs its
 * own RETF 0Eh, like the three above. */
#define MODEL_CPU(E, FN) \
static int model_host_##E(void *ctx, uint8_t *ram, size_t ram_size, pr_u86_##E##_cpu *cpu) \
{ \
    cpu14 c; int stop; (void)ram_size; \
    cpu_from_leaf(&c, cpu); apply_stub((stub_rec *)ctx, ram, &c); \
    stop = inject_fault(2, 0, ram, &c, cpu->cs); leaf_from_cpu(cpu, &c); \
    return stop; \
} \
static int run_model_##E(uint8_t *ram, cpu14 *cpu, stub_rec *rec) \
{ \
    pr_u86_##E##_cpu m; int st; \
    leaf_from_cpu(&m, cpu); \
    st = (int)FN(ram, RAM_SIZE, &m, model_host_##E, rec); \
    cpu_from_leaf(cpu, &m); \
    return st; \
}

MODEL_CPU(17e9, pr_u86_resist_fire_17e9_cpu)
MODEL_CPU(1a16, pr_u86_invisibility_1a16_cpu)
MODEL_CPU(1a4f, pr_u86_knock_1a4f_cpu)
MODEL_CPU(1acc, pr_u86_ray_of_enfeeblement_1acc_cpu)
MODEL_CPU(225d, pr_u86_cause_blindness_225d_cpu)
MODEL_CPU(234c, pr_u86_cause_disease_234c_cpu)
MODEL_CPU(2604, pr_u86_bestow_curse_2604_cpu)
MODEL_CPU(2f99, pr_u86_paralysis_message_2f99_cpu)
MODEL_CPU(302a, pr_u86_invisibility_message_302a_cpu)
MODEL_CPU(30a2, pr_u86_reading_message_30a2_cpu)

/* The _full models take one hook for both calls. For StrLoad the hook runs the
 * whole callee. For the worker the model performs RETF 0Eh itself, so the hook
 * keeps the entry CS:IP and SP. A nonzero abort_at makes that hook call fail. */
#define COPY14(d, s) \
    do { \
        (d)->ax=(s)->ax; (d)->bx=(s)->bx; (d)->cx=(s)->cx; (d)->dx=(s)->dx; \
        (d)->si=(s)->si; (d)->di=(s)->di; (d)->bp=(s)->bp; (d)->sp=(s)->sp; \
        (d)->cs=(s)->cs; (d)->ip=(s)->ip; (d)->ds=(s)->ds; (d)->es=(s)->es; \
        (d)->ss=(s)->ss; (d)->flags=(s)->flags; \
    } while (0)

typedef struct { stub_rec *rec; int calls; int abort_at; } full_ctx;

static int full_hook(full_ctx *fc, uint8_t *ram, cpu14 *c, int is_worker)
{
    if (++fc->calls == fc->abort_at) return 0;
    if (!is_worker) {
        pr_system_leaf_cpu leaf;
        if (c->ip != STRLOAD_IP) return 0;
        leaf_from_cpu(&leaf, c);
        if (pr_system_strload_0b0b(ram, RAM_SIZE, &leaf) != PR_SYSTEM_LEAF_RETURNED) return 0;
        cpu_from_leaf(c, &leaf);
        (void)inject_fault(1, 0, ram, c, c->cs);
    } else {
        const cpu14 entry = *c;
        apply_stub(fc->rec, ram, c);
        c->cs = entry.cs; c->ip = entry.ip; c->sp = entry.sp;
        (void)inject_fault(2, 1, ram, c, c->cs);
    }
    return 1;
}

#define MODEL_FULL(E, U) \
static int model_host_##E(void *ctx, uint8_t *ram, size_t ram_size, \
                          pr_u86_##E##_full_cpu *cpu, pr_u86_##E##_full_call call) \
{ \
    cpu14 c; int ok; (void)ram_size; \
    COPY14(&c, cpu); \
    ok = full_hook((full_ctx *)ctx, ram, &c, call == PR_U86_##U##_FULL_08C3); \
    COPY14(cpu, &c); \
    return ok; \
} \
static int run_full_##E(uint8_t *ram, cpu14 *cpu, full_ctx *fc) \
{ \
    pr_u86_##E##_full_cpu m; int st; \
    COPY14(&m, cpu); \
    st = (int)pr_u86_status_##E##_full(ram, RAM_SIZE, &m, model_host_##E, fc); \
    COPY14(cpu, &m); \
    return st; \
} \
static int run_model_##E(uint8_t *ram, cpu14 *cpu, stub_rec *rec) \
{ \
    full_ctx fc = { rec, 0, 0 }; \
    return run_full_##E(ram, cpu, &fc); \
} \
static int bad_arguments_##E(uint8_t *ram) \
{ \
    pr_u86_##E##_full_cpu m; \
    memset(&m, 0, sizeof m); m.sp = 0x100u; \
    return pr_u86_status_##E##_full(NULL, RAM_SIZE, &m, model_host_##E, NULL) == 1 && \
           pr_u86_status_##E##_full(ram, RAM_SIZE, NULL, model_host_##E, NULL) == 1 && \
           pr_u86_status_##E##_full(ram, RAM_SIZE, &m, NULL, NULL) == 1 && \
           pr_u86_status_##E##_full(ram, RAM_SIZE - 1u, &m, model_host_##E, NULL) == 1; \
}

MODEL_FULL(1162, 1162)
MODEL_FULL(1499, 1499)
MODEL_FULL(263d, 263D)

/* --- lift side --- */
typedef struct { stub_rec *rec; const row_def *row; } lift_ctx;

static pr_vm_status lift_fallback(pr_vm *vm, uint16_t canonical_seg,
                                  uint16_t target_cs, uint16_t target_ip,
                                  int is_far, void *user_ctx)
{
    lift_ctx *lc = (lift_ctx *)user_ctx;
    (void)target_cs;
    if (canonical_seg == STRLOAD_CANON && target_ip == STRLOAD_IP && is_far) {
        pr_system_leaf_cpu leaf;
        cpu14 c;
        cpu_from_pr(&c, &vm->cpu);
        leaf_from_cpu(&leaf, &c);
        if (pr_system_strload_0b0b(vm->bus->ram, RAM_SIZE, &leaf) != PR_SYSTEM_LEAF_RETURNED)
            return PR_VM_ERR_UNMAPPED_CALL;
        cpu_from_leaf(&c, &leaf);
        pr_from_cpu(&vm->cpu, &c);
        return PR_VM_OK;
    }
    if (canonical_seg == CANON_CS && target_ip == WORKER_IP && !is_far) {
        cpu14 c;
        cpu_from_pr(&c, &vm->cpu);
        apply_stub(lc->rec, vm->bus->ram, &c);
        pr_from_cpu(&vm->cpu, &c);
        return PR_VM_OK;
    }
    fprintf(stderr, "unexpected call canon=%04X cs=%04X ip=%04X far=%d\n",
            canonical_seg, target_cs, target_ip, is_far);
    return PR_VM_ERR_UNMAPPED_CALL;
}

static int run_lift_10e9(uint8_t *ram, cpu14 *cpu, uint16_t load_base, stub_rec *rec, const row_def *row)
{
    pr_bus bus; pr_cpu c; pr_vm_status st; lift_ctx lc;
    memset(&bus, 0, sizeof(bus)); bus.ram = ram;
    pr_from_cpu(&c, cpu); lc.rec = rec; lc.row = row;
    /* run function sets up vm; but we need fallback on the vm. The run_*
     * helpers create their own vm and don't expose fallback, so call body
     * directly with a vm we control. */
    {
        pr_vm vm;
        const pr_vm_seg_binding binding = { c.cs, CANON_CS };
        pr_vm_init(&vm, &bus, 1000000u);
        vm.cpu = c;
        vm.load_base = load_base;
        vm.seg_bindings = &binding;
        vm.seg_binding_count = 1u;
        vm.on_unmapped_call = lift_fallback;
        vm.fallback_ctx = &lc;
        st = pr_vm_body_ovl_0086_10e9(&vm);
        cpu_from_pr(cpu, &vm.cpu);
        if (st != PR_VM_OK)
            fprintf(stderr, "  lift status %d fault=%04X:%04X\n", (int)st, vm.fault_cs, vm.fault_ip);
    }
    return (int)st;
}
static int run_lift_1123(uint8_t *ram, cpu14 *cpu, uint16_t load_base, stub_rec *rec, const row_def *row)
{
    pr_bus bus; pr_cpu c; pr_vm_status st; lift_ctx lc;
    memset(&bus, 0, sizeof(bus)); bus.ram = ram;
    pr_from_cpu(&c, cpu); lc.rec = rec; lc.row = row;
    {
        pr_vm vm;
        const pr_vm_seg_binding binding = { c.cs, CANON_CS };
        pr_vm_init(&vm, &bus, 1000000u);
        vm.cpu = c;
        vm.load_base = load_base;
        vm.seg_bindings = &binding;
        vm.seg_binding_count = 1u;
        vm.on_unmapped_call = lift_fallback;
        vm.fallback_ctx = &lc;
        st = pr_vm_body_ovl_0086_1123(&vm);
        cpu_from_pr(cpu, &vm.cpu);
        if (st != PR_VM_OK)
            fprintf(stderr, "  lift status %d fault=%04X:%04X\n", (int)st, vm.fault_cs, vm.fault_ip);
    }
    return (int)st;
}
static int run_lift_1822(uint8_t *ram, cpu14 *cpu, uint16_t load_base, stub_rec *rec, const row_def *row)
{
    pr_bus bus; pr_cpu c; pr_vm_status st; lift_ctx lc;
    memset(&bus, 0, sizeof(bus)); bus.ram = ram;
    pr_from_cpu(&c, cpu); lc.rec = rec; lc.row = row;
    {
        pr_vm vm;
        const pr_vm_seg_binding binding = { c.cs, CANON_CS };
        pr_vm_init(&vm, &bus, 1000000u);
        vm.cpu = c;
        vm.load_base = load_base;
        vm.seg_bindings = &binding;
        vm.seg_binding_count = 1u;
        vm.on_unmapped_call = lift_fallback;
        vm.fallback_ctx = &lc;
        st = pr_vm_body_ovl_0086_1822(&vm);
        cpu_from_pr(cpu, &vm.cpu);
        if (st != PR_VM_OK)
            fprintf(stderr, "  lift status %d fault=%04X:%04X\n", (int)st, vm.fault_cs, vm.fault_ip);
    }
    return (int)st;
}

#define LIFT(E) \
static int run_lift_##E(uint8_t *ram, cpu14 *cpu, uint16_t load_base, stub_rec *rec, const row_def *row) \
{ \
    pr_bus bus; pr_vm vm; pr_vm_status st; \
    lift_ctx lc = { rec, row }; \
    const pr_vm_seg_binding binding = { cpu->cs, CANON_CS }; \
    memset(&bus, 0, sizeof(bus)); bus.ram = ram; \
    pr_vm_init(&vm, &bus, 1000000u); \
    pr_from_cpu(&vm.cpu, cpu); \
    vm.load_base = load_base; \
    vm.seg_bindings = &binding; \
    vm.seg_binding_count = 1u; \
    vm.on_unmapped_call = lift_fallback; \
    vm.fallback_ctx = &lc; \
    st = pr_vm_body_ovl_0086_##E(&vm); \
    cpu_from_pr(cpu, &vm.cpu); \
    if (st != PR_VM_OK) \
        fprintf(stderr, "  lift status %d fault=%04X:%04X\n", (int)st, vm.fault_cs, vm.fault_ip); \
    return (int)st; \
}

LIFT(17e9)
LIFT(1a16)
LIFT(1a4f)
LIFT(1acc)
LIFT(225d)
LIFT(234c)
LIFT(2604)
LIFT(2f99)
LIFT(302a)
LIFT(30a2)
LIFT(1162)
LIFT(1499)
LIFT(263d)

static void setup_case(uint8_t *ram, const row_def *row, const case_def *c, cpu14 *cpu)
{
    uint16_t caller_cs = (uint16_t)(CANON_CS + c->load_base);
    uint16_t strload_cs = (uint16_t)(STRLOAD_CANON + c->load_base);
    memset(ram, 0xA5, RAM_SIZE);

    /* far return frame at ss:sp */
    wr16(ram, c->ss, c->sp, c->ret_ip);
    wr16(ram, c->ss, (uint16_t)(c->sp + 2u), c->ret_cs);

    /* synthetic far call: 9A 0B 0B <strload_cs> */
    ram[phys(caller_cs, row->far_site)] = 0x9Au;
    wr16(ram, caller_cs, (uint16_t)(row->far_site + 1u), STRLOAD_IP);
    wr16(ram, caller_cs, (uint16_t)(row->far_site + 3u), strload_cs);

    /* synthetic near call: E8 <disp16> */
    ram[phys(caller_cs, row->near_site)] = 0xE8u;
    wr16(ram, caller_cs, (uint16_t)(row->near_site + 1u), row->near_disp);

    /* string source: length byte + payload (synthetic, not game bytes) */
    ram[phys(caller_cs, row->str_src)] = c->str_len;
    for (uint16_t i = 0; i < c->str_len; ++i)
        ram[phys(caller_cs, (uint16_t)(row->str_src + 1u + i))] = (uint8_t)('A' + (i % 23u));

    /* spell id */
    ram[phys(c->ds, 0x681Bu)] = c->spell_id;

    memset(cpu, 0, sizeof(*cpu));
    cpu->ax = c->ax; cpu->bx = c->bx; cpu->cx = c->cx; cpu->dx = c->dx;
    cpu->si = c->si; cpu->di = c->di; cpu->bp = c->bp; cpu->sp = c->sp;
    cpu->cs = caller_cs; cpu->ip = row->entry_ip;
    cpu->ds = c->ds; cpu->es = c->es; cpu->ss = c->ss; cpu->flags = c->flags;
}

static int compare_cpu(const cpu14 *m, const cpu14 *v, const char *label)
{
    int ok = 1;
#define CMPF(f) if (m->f != v->f) { fprintf(stderr, "  %s: %-5s model=%04X lift=%04X\n", label, #f, m->f, v->f); ok = 0; }
    CMPF(ax); CMPF(bx); CMPF(cx); CMPF(dx); CMPF(si); CMPF(di); CMPF(bp); CMPF(sp);
    CMPF(cs); CMPF(ip); CMPF(ds); CMPF(es); CMPF(ss); CMPF(flags);
#undef CMPF
    return ok;
}

static int compare_ram(const uint8_t *mr, const uint8_t *vr, const char *label)
{
    int diffs = 0;
    for (size_t i = 0; i < RAM_SIZE; ++i) {
        if (mr[i] != vr[i]) {
            if (diffs < 20)
                fprintf(stderr, "  %s: ram[%05zX] model=%02X lift=%02X\n", label, i, mr[i], vr[i]);
            diffs++;
        }
    }
    if (diffs > 20) fprintf(stderr, "  %s: ... %d total byte diffs\n", label, diffs);
    return diffs == 0;
}

static int compare_stub(const stub_rec *ms, const stub_rec *vs, const char *label)
{
    int ok = 1;
    if (ms->count != vs->count) {
        fprintf(stderr, "  %s: stub count model=%u lift=%u\n", label, ms->count, vs->count);
        return 0;
    }
    if (ms->overflow || vs->overflow) {
        fprintf(stderr, "  %s: stub overflow model=%u lift=%u\n", label, ms->overflow, vs->overflow);
        ok = 0;
    }
    for (unsigned i = 0; i < ms->count && i < 4u; ++i) {
#define CMPS(f) if (ms->f[i] != vs->f[i]) { fprintf(stderr, "  %s: stub[%u].%s model=%04X lift=%04X\n", label, i, #f, ms->f[i], vs->f[i]); ok = 0; }
        CMPS(cs); CMPS(ip); CMPS(sp); CMPS(bp);
        CMPS(ax); CMPS(bx); CMPS(cx); CMPS(dx); CMPS(si); CMPS(di);
        CMPS(ds); CMPS(es); CMPS(ss); CMPS(flags);
#undef CMPS
        for (unsigned j = 0; j < STACK_REC_WORDS; ++j) {
            if (ms->stack[i][j] != vs->stack[i][j]) {
                fprintf(stderr, "  %s: stub[%u].stack[%u] model=%04X lift=%04X\n",
                        label, i, j, ms->stack[i][j], vs->stack[i][j]);
                ok = 0;
            }
        }
    }
    return ok;
}

typedef int (*model_run_fn)(uint8_t *ram, cpu14 *cpu, stub_rec *rec);
typedef int (*lift_run_fn)(uint8_t *ram, cpu14 *cpu, uint16_t load_base, stub_rec *rec, const row_def *row);

static int run_one(const row_def *row, const case_def *c,
                   model_run_fn model_run, lift_run_fn lift_run)
{
    uint8_t *mram = (uint8_t *)malloc(RAM_SIZE);
    uint8_t *vram = (uint8_t *)malloc(RAM_SIZE);
    cpu14 mcpu, vcpu;
    stub_rec ms, vs;
    int mst, vst, ok;
    char label[160];

    if (!mram || !vram) { fprintf(stderr, "OOM\n"); free(mram); free(vram); return 0; }
    snprintf(label, sizeof(label), "%s/%s", row->name, c->label);
    memset(&ms, 0, sizeof(ms)); memset(&vs, 0, sizeof(vs));
    setup_case(mram, row, c, &mcpu);
    setup_case(vram, row, c, &vcpu);

    mst = model_run(mram, &mcpu, &ms);
    vst = lift_run(vram, &vcpu, c->load_base, &vs, row);

    ok = 1;
    if (mst != 0) { fprintf(stderr, "  %s: model status %d\n", label, mst); ok = 0; }
    if (vst != 0) { fprintf(stderr, "  %s: lift status %d\n", label, vst); ok = 0; }
    ok &= compare_cpu(&mcpu, &vcpu, label);
    ok &= compare_ram(mram, vram, label);
    ok &= compare_stub(&ms, &vs, label);

    if (ok) printf("  OK  %s (stub_calls=%u)\n", label, ms.count);
    else    printf("  FAIL  %s\n", label);

    free(mram); free(vram);
    return ok;
}

static const row_def ROWS[] = {
    { "10E9", 0x10E9u, 0x000Cu, 0x10DDu, 0x1109u, 0x110Eu, 0x110Fu, 0xF7B1u, 0x1112u, 0x0024u, 0xFFF4u, { 0u, 0u } },
    { "1123", 0x1123u, 0x000Eu, 0x1116u, 0x1143u, 0x1148u, 0x1149u, 0xF777u, 0x114Cu, 0x0026u, 0xFFF3u, { 0u, 0u } },
    { "1822", 0x1822u, 0x000Cu, 0x1816u, 0x1842u, 0x1847u, 0x1848u, 0xF078u, 0x184Bu, 0x0024u, 0xFFF4u, { 25u, 25u } },
    /* Same 45-byte layout, so every site follows from the entry offset. */
#define ROW(NAME, ENTRY, FRAME, LITERAL, DEST, ID_A, ID_B) \
    { NAME, ENTRY, FRAME, LITERAL, (ENTRY) + 0x20u, (ENTRY) + 0x25u, (ENTRY) + 0x26u, \
      (uint16_t)(WORKER_IP - ((ENTRY) + 0x29u)), (ENTRY) + 0x29u, (FRAME) + 0x18u, \
      (uint16_t)(0u - (DEST)), { ID_A, ID_B } }
    ROW("17E9", 0x17E9u, 0x12u, 0x17D7u, 0x12u, 24u, 24u),
    ROW("1A16", 0x1A16u, 0x0Eu, 0x1A09u, 0x0Du, 30u, 50u),
    ROW("1A4F", 0x1A4Fu, 0x0Cu, 0x1A43u, 0x0Cu, 31u, 31u),
    ROW("1ACC", 0x1ACCu, 0x0Cu, 0x1AC0u, 0x0Cu, 33u, 33u),
    ROW("225D", 0x225Du, 0x0Au, 0x2254u, 0x09u, 38u, 38u),
    ROW("234C", 0x234Cu, 0x0Cu, 0x2340u, 0x0Cu, 40u, 40u),
    ROW("2604", 0x2604u, 0x12u, 0x25F3u, 0x11u, 44u, 44u),
    ROW("2F99", 0x2F99u, 0x0Eu, 0x2F8Cu, 0x0Du, 61u, 61u),
    ROW("302A", 0x302Au, 0x0Eu, 0x301Du, 0x0Du, 63u, 63u),
    ROW("30A2", 0x30A2u, 0x0Cu, 0x3097u, 0x0Bu, 67u, 67u),
    ROW("1162", 0x1162u, 0x12u, 0x1150u, 0x12u, 8u, 8u),
    ROW("1499", 0x1499u, 0x0Cu, 0x148Du, 0x0Cu, 19u, 19u),
    ROW("263D", 0x263Du, 0x0Cu, 0x2631u, 0x0Cu, 45u, 45u),
};

static int row_max_len(const row_def *r)
{
    uint16_t space = (uint16_t)(0u - r->dst_bp_delta); /* dest to BP */
    uint16_t by_locals = (uint16_t)(r->locals - 1u);
    return (space < by_locals) ? space : by_locals;
}

/* 9 cases per row. Covers: spell_id 0/FF/row IDs, AH nonzero, str_len 0/1/max,
 * min SP, different SS/DS/SP, flags all-arithmetic-set and all-clear, and
 * load_base 0 plus two other values. */
static void fill_cases(const row_def *row, case_def out[9])
{
    uint8_t maxl = (uint8_t)row_max_len(row);
    /* case 0: base=0, spell_id=0, AH!=0, len=0, min SP, flags all arithmetic set */
    out[0] = (case_def){ "base0_sid0_len0_minsp_flags_all", 0x0000u, 0x3000u, 0x2000u, 0x4000u,
        row->min_sp, row->min_sp, 0xBEEF, 0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x08D7u,
        0x9ABCu, 0x1234u, 0x00u, 0u };
    /* case 1: base=0x1234, spell_id=FF, AH!=0, len=1, flags clear */
    out[1] = (case_def){ "base1234_sidFF_len1_flagsclear", 0x1234u, 0x2A00u, 0x1B00u, 0x3C00u,
        0x0400u, 0x0400u, 0x12FF, 0xAAAA, 0xBBBB, 0xCCCC, 0xDDDD, 0xEEEE, 0x0002u,
        0x1357u, 0x2468u, 0xFFu, 1u };
    /* case 2: base=0x0010, row ID A, max len, AH!=0, flags all arithmetic set */
    out[2] = (case_def){ "base0010_sidA_maxlen_flags_all", 0x0010u, 0x5000u, 0x6000u, 0x7000u,
        0x0200u, 0x0200u, 0x7A05, 0x0101, 0x0202, 0x0303, 0x0404, 0x0505, 0x08D7u,
        0xDEADu, 0xBEEFu, 0x00u, maxl };
    /* case 3: base=0, row ID B, len=0, AH!=0, flags clear, different regs */
    out[3] = (case_def){ "base0_sidB_len0_flagsclear", 0x0000u, 0x1100u, 0x2200u, 0x3300u,
        0x0180u, 0x0180u, 0x5C11, 0xF00D, 0x0BAD, 0xCAFE, 0xFACE, 0xC0DE, 0x0002u,
        0x1111u, 0x2222u, 0x00u, 0u };
    /* case 4: base=0x00AB, row ID C, len=1, AH!=0, flags all arithmetic set */
    out[4] = (case_def){ "base00AB_sidC_len1_flags_all", 0x00ABu, 0x2500u, 0x3500u, 0x4500u,
        0x0300u, 0x0300u, 0xA312, 0x9999, 0x8888, 0x7777, 0x6666, 0x5555, 0x08D7u,
        0x3333u, 0x4444u, 0x00u, 1u };
    /* case 5: base=0x1234, row ID D, max len, AH!=0, flags clear */
    out[5] = (case_def){ "base1234_sidD_maxlen_flagsclear", 0x1234u, 0x1800u, 0x2800u, 0x3800u,
        0x0220u, 0x0220u, 0xE116, 0x1234, 0x5678, 0x9ABC, 0xDEF0, 0x1357, 0x0002u,
        0x5555u, 0x6666u, 0x00u, maxl };
    /* case 6: base=0x0010, row ID E, len=0, AH!=0, flags all arithmetic set */
    out[6] = (case_def){ "base0010_sidE_len0_flags_all", 0x0010u, 0x2100u, 0x3100u, 0x4100u,
        0x01C0u, 0x01C0u, 0x991D, 0x2468, 0xACE0, 0xBDF1, 0x0ECA, 0xFDB9, 0x08D7u,
        0x7777u, 0x8888u, 0x00u, 0u };
    /* case 7: base=0, row ID F, len=1, AH!=0, flags clear, min-like but safe SP */
    out[7] = (case_def){ "base0_sidF_len1_flagsclear", 0x0000u, 0x1500u, 0x2600u, 0x3700u,
        0x0100u, 0x0100u, 0xD234, 0xBEEF, 0xDEAD, 0xFACE, 0xBABE, 0xCAFE, 0x0002u,
        0xAAAAu, 0xBBBBu, 0x00u, 1u };
    /* case 8: base=0x00AB, row ID G, max len, AH!=0, flags clear */
    out[8] = (case_def){ "base00AB_sidG_maxlen_flagsclear", 0x00ABu, 0x3200u, 0x4200u, 0x5200u,
        0x0280u, 0x0280u, 0x8135, 0x0F0F, 0xF0F0, 0x5A5A, 0xA5A5, 0x3C3C, 0x0002u,
        0xCCCCu, 0xDDDDu, 0x00u, maxl };

    /* Fill row-specific spell IDs (covers required 0, FF and row IDs). */
    if (strcmp(row->name, "10E9") == 0) {
        out[2].spell_id = 5;   out[3].spell_id = 11;  out[4].spell_id = 18;
        out[5].spell_id = 22;  out[6].spell_id = 29;  out[7].spell_id = 0;
        out[8].spell_id = 0xFFu;
        out[7].label = "base0_sid0_len1_flagsclear";
        out[8].label = "base00AB_sidFF_maxlen_flagsclear";
    } else if (strcmp(row->name, "1123") == 0) {
        out[2].spell_id = 6;   out[3].spell_id = 7;   out[4].spell_id = 16;
        out[5].spell_id = 17;  out[6].spell_id = 52;  out[7].spell_id = 53;
        out[8].spell_id = 54;
    } else { /* one or two IDs */
        out[2].spell_id = row->ids[0];  out[3].spell_id = 0;   out[4].spell_id = 0xFFu;
        out[5].spell_id = row->ids[0];  out[6].spell_id = 0;   out[7].spell_id = row->ids[1];
        out[8].spell_id = 0xFFu;
        out[3].label = "base0_sid0b_len0_flagsclear";
        out[4].label = "base00AB_sidFF_len1_flags_all";
    }
}

static int check_arg_code(const row_def *row, model_run_fn model_run)
{
    uint8_t *ram = (uint8_t *)malloc(RAM_SIZE);
    cpu14 cpu;
    stub_rec rec;
    case_def c;
    int st;
    int ok = 1;

    if (!ram) { fprintf(stderr, "OOM\n"); return 0; }

    /* wrong entry IP -> ARGUMENT */
    memset(&c, 0, sizeof(c));
    c.load_base = 0; c.ss = 0x3000; c.ds = 0x2000; c.es = 0x4000;
    c.sp = row->min_sp; c.bp = row->min_sp;
    c.ax = 0xBEEF; c.flags = 0x0002; /* arithmetic flags clear, reserved bit 1 */ c.ret_ip = 0x1111; c.ret_cs = 0x2222;
    c.spell_id = 0; c.str_len = 0;
    memset(&rec, 0, sizeof(rec));
    setup_case(ram, row, &c, &cpu);
    cpu.ip = (uint16_t)(row->entry_ip + 1u); /* wrong */
    st = model_run(ram, &cpu, &rec);
    if (st != 1) { /* PR_U86_*_ARGUMENT == 1 */
        fprintf(stderr, "  %s: wrong-ip expected ARGUMENT(1) got %d\n", row->name, st);
        ok = 0;
    } else {
        printf("  OK  %s/wrong_ip_argument status=%d\n", row->name, st);
    }

    /* wrong call byte -> CODE */
    memset(&rec, 0, sizeof(rec));
    setup_case(ram, row, &c, &cpu);
    /* corrupt the far call opcode (9A -> 90) */
    {
        uint16_t caller_cs = (uint16_t)(CANON_CS + c.load_base);
        ram[phys(caller_cs, row->far_site)] = 0x90u;
    }
    st = model_run(ram, &cpu, &rec);
    if (st != 2) { /* PR_U86_*_CODE == 2 */
        fprintf(stderr, "  %s: bad-call-byte expected CODE(2) got %d\n", row->name, st);
        ok = 0;
    } else {
        printf("  OK  %s/bad_far_call_byte_code status=%d\n", row->name, st);
    }

    free(ram);
    return ok;
}

/* The _full models have no entry IP or call opcode check. Check that a failed
 * hook stops the model, and that the state is the one at that call. */
typedef int (*full_run_fn)(uint8_t *ram, cpu14 *cpu, full_ctx *fc);

static int check_abort(const row_def *row, full_run_fn full_run)
{
    static const case_def c = { "abort", 0u, 0x3000u, 0x2000u, 0x4000u, 0x0100u, 0x0100u,
        0xBEEF, 1, 2, 3, 4, 5, 0x0002u, 0x1111u, 0x2222u, 0u, 0u };
    uint8_t *ram = (uint8_t *)malloc(RAM_SIZE);
    int ok = 1;

    if (!ram) { fprintf(stderr, "OOM\n"); return 0; }
    for (int at = 1; at <= 2; ++at) {
        stub_rec rec;
        full_ctx fc = { &rec, 0, at };
        cpu14 cpu;
        int st;
        const uint16_t ip = at == 1 ? STRLOAD_IP : WORKER_IP;
        const uint16_t ret = at == 1 ? row->far_ret : row->near_ret;

        memset(&rec, 0, sizeof(rec));
        setup_case(ram, row, &c, &cpu);
        st = full_run(ram, &cpu, &fc);
        if (st != 2 || fc.calls != at || rec.count != 0u || cpu.ip != ip ||
            rd16(ram, cpu.ss, cpu.sp) != ret) {
            fprintf(stderr, "  %s: abort at call %d: status=%d calls=%d ip=%04X\n",
                    row->name, at, st, fc.calls, cpu.ip);
            ok = 0;
        } else {
            printf("  OK  %s/abort_at_call_%d status=%d\n", row->name, at, st);
        }
    }
    free(ram);
    return ok;
}

static int stop_checks, stop_failures;

static void expect(const row_def *row, const char *what, int got, int want)
{
    ++stop_checks;
    if (got == want) { printf("  OK  %s/%s status=%d\n", row->name, what, got); return; }
    ++stop_failures;
    fprintf(stderr, "  %s/%s: status %d, expected %d\n", row->name, what, got, want);
}

static int run_fault(const row_def *row, model_run_fn run, int at, fault_kind kind,
                     uint16_t ss, uint16_t sp, stub_rec *rec)
{
    case_def c = { "fault", 0u, 0x3000u, 0x2000u, 0x4000u, 0x0100u, 0x0100u,
        0xBEEF, 1, 2, 3, 4, 5, 0x0002u, 0x1111u, 0x2222u, 0u, 0u };
    uint8_t *ram = (uint8_t *)malloc(RAM_SIZE);
    cpu14 cpu;
    int st;

    if (!ram) { fprintf(stderr, "OOM\n"); exit(1); }
    if (sp != 0u) { c.ss = ss; c.sp = sp; }
    memset(rec, 0, sizeof *rec);
    setup_case(ram, row, &c, &cpu);
    fault.at = at; fault.kind = kind;
    fault.body = row->entry_ip; fault.near_disp_at = (uint16_t)(row->near_site + 1u);
    /* At 0 the worker call itself is damaged before the model starts. */
    if (at == 0 && kind == F_DISP)
        wr16(ram, cpu.cs, fault.near_disp_at, (uint16_t)(row->near_disp + 1u));
    if (at == 0 && kind == F_CALL)
        ram[phys(cpu.cs, row->near_site)] = 0x90u;
    st = run(ram, &cpu, rec);
    fault.at = 0; fault.kind = F_NONE;
    free(ram);
    /* A bad copy must stop the model before it calls the worker, and a refused
     * entry before it calls anything. */
    if (st != 0 && at < 2 && rec->count != 0u) return -2;
    return st;
}

/* Every documented way a model stops because of what a callee did. */
static void check_stops(const row_def *row, model_run_fn run, int (*bad_arguments)(uint8_t *))
{
    static const struct { const char *what; int at; fault_kind kind; } contract[] = {
        { "copy_changed_ss", 1, F_SS }, { "copy_changed_sp", 1, F_SP },
        { "worker_changed_ss", 2, F_SS }, { "worker_changed_sp", 2, F_SP },
        { "worker_changed_bp", 2, F_BP }, { "worker_changed_sp_and_bp", 2, F_SP_BP },
    };
    const uint16_t cs = CANON_CS;
    const int is_full = bad_arguments != NULL;
    const int transfer = is_full ? 3 : 4;
    stub_rec rec;

    expect(row, "worker_returned_to_other_ip", run_fault(row, run, 2, F_IP, 0, 0, &rec), transfer);
    expect(row, "worker_returned_to_other_cs", run_fault(row, run, 2, F_CS, 0, 0, &rec), transfer);
    if (!is_full) {
        expect(row, "worker_stopped", run_fault(row, run, 2, F_STOP, 0, 0, &rec), 3);
        expect(row, "bad_near_call_byte", run_fault(row, run, 0, F_CALL, 0, 0, &rec), 2);
        expect(row, "bad_near_call_target", run_fault(row, run, 0, F_DISP, 0, 0, &rec), 2);
        return;
    }
    {
        uint8_t *ram = (uint8_t *)malloc(RAM_SIZE);
        if (!ram) { fprintf(stderr, "OOM\n"); exit(1); }
        expect(row, "bad_arguments", bad_arguments(ram) ? 1 : -1, 1);
        free(ram);
    }
    expect(row, "copy_returned_to_other_ip", run_fault(row, run, 1, F_IP, 0, 0, &rec), transfer);
    expect(row, "copy_returned_to_other_cs", run_fault(row, run, 1, F_CS, 0, 0, &rec), transfer);
    expect(row, "copy_patched_worker_call", run_fault(row, run, 1, F_DISP, 0, 0, &rec), 0);
    expect(row, "patched_worker_entry", rec.ip[0], WORKER_IP + 1);
    if (strcmp(row->name, "1162") == 0)
        return; /* its header documents no stack or code checks */
    for (size_t i = 0; i < sizeof contract / sizeof contract[0]; ++i)
        expect(row, contract[i].what,
               run_fault(row, run, contract[i].at, contract[i].kind, 0, 0, &rec), transfer);
    expect(row, "copy_changed_body", run_fault(row, run, 1, F_BODY, 0, 0, &rec), 5);
    expect(row, "worker_changed_body", run_fault(row, run, 2, F_BODY, 0, 0, &rec), 5);
    expect(row, "sp_below_window", run_fault(row, run, 0, F_NONE, 0x3000u, 0x0023u, &rec), 4);
    expect(row, "sp_lowest", run_fault(row, run, 0, F_NONE, 0x3000u, 0x0024u, &rec), 0);
    expect(row, "sp_highest", run_fault(row, run, 0, F_NONE, 0x3000u, 0xFFFCu, &rec), 0);
    expect(row, "sp_above_window", run_fault(row, run, 0, F_NONE, 0x3000u, 0xFFFDu, &rec), 4);
    expect(row, "stack_reaches_first_body_byte",
           run_fault(row, run, 0, F_NONE, cs, (uint16_t)(row->entry_ip - 3u), &rec), 5);
    expect(row, "stack_reaches_last_body_byte",
           run_fault(row, run, 0, F_NONE, cs, (uint16_t)(row->entry_ip + 44u + 0x24u), &rec), 5);
}

int main(void)
{
    struct { const row_def *row; model_run_fn mr; lift_run_fn lr; full_run_fn fr;
             int (*bad_arguments)(uint8_t *); } rows[] = {
        { &ROWS[0], run_model_10e9, run_lift_10e9, NULL, NULL },
        { &ROWS[1], run_model_1123, run_lift_1123, NULL, NULL },
        { &ROWS[2], run_model_1822, run_lift_1822, NULL, NULL },
        { &ROWS[3], run_model_17e9, run_lift_17e9, NULL, NULL },
        { &ROWS[4], run_model_1a16, run_lift_1a16, NULL, NULL },
        { &ROWS[5], run_model_1a4f, run_lift_1a4f, NULL, NULL },
        { &ROWS[6], run_model_1acc, run_lift_1acc, NULL, NULL },
        { &ROWS[7], run_model_225d, run_lift_225d, NULL, NULL },
        { &ROWS[8], run_model_234c, run_lift_234c, NULL, NULL },
        { &ROWS[9], run_model_2604, run_lift_2604, NULL, NULL },
        { &ROWS[10], run_model_2f99, run_lift_2f99, NULL, NULL },
        { &ROWS[11], run_model_302a, run_lift_302a, NULL, NULL },
        { &ROWS[12], run_model_30a2, run_lift_30a2, NULL, NULL },
        { &ROWS[13], run_model_1162, run_lift_1162, run_full_1162, bad_arguments_1162 },
        { &ROWS[14], run_model_1499, run_lift_1499, run_full_1499, bad_arguments_1499 },
        { &ROWS[15], run_model_263d, run_lift_263d, run_full_263d, bad_arguments_263d },
    };
    int failed = 0;
    int total = 0;

    for (size_t r = 0; r < sizeof(rows) / sizeof(rows[0]); ++r) {
        case_def cases[9];
        fill_cases(rows[r].row, cases);
        printf("Row %s\n", rows[r].row->name);
        for (int i = 0; i < 9; ++i) {
            total++;
            if (!run_one(rows[r].row, &cases[i], rows[r].mr, rows[r].lr))
                failed++;
        }
        /* two error checks */
        total += 2;
        if (!(rows[r].fr ? check_abort(rows[r].row, rows[r].fr)
                         : check_arg_code(rows[r].row, rows[r].mr)))
            failed++;
        check_stops(rows[r].row, rows[r].mr, rows[r].bad_arguments);
    }

    total += stop_checks;
    failed += stop_failures;
    if (failed) {
        fprintf(stderr, "%d check(s) FAILED\n", failed);
        printf("TEST_EXIT:1\n");
        return 1;
    }
    printf("All %d checks passed (%zu rows x (9 parity + 2 error), and %d stop checks).\n",
           total, sizeof(rows) / sizeof(rows[0]), stop_checks);
    printf("TEST_EXIT:0\n");
    return 0;
}
