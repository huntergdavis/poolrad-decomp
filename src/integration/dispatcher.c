/* Trial dispatcher; see dispatcher.h and docs/integration/CALLS.md. */
#include "dispatcher.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* The shared register file: pr_dos16_cpu and pr_cpu must be the same 14 words in the same order. */
#include <stddef.h>
#define PR_IX_SAME(field) \
    _Static_assert(offsetof(pr_dos16_cpu, field) == offsetof(pr_cpu, field), "register layout: " #field)
PR_IX_SAME(ax); PR_IX_SAME(bx); PR_IX_SAME(cx); PR_IX_SAME(dx); PR_IX_SAME(si); PR_IX_SAME(di); PR_IX_SAME(bp);
PR_IX_SAME(sp); PR_IX_SAME(cs); PR_IX_SAME(ip); PR_IX_SAME(ds); PR_IX_SAME(es); PR_IX_SAME(ss); PR_IX_SAME(flags);
_Static_assert(sizeof(pr_dos16_cpu) == sizeof(pr_cpu), "register file size");
_Static_assert(PR_DOS16_RAM_SIZE == PR_BUS_RAM_SIZE, "one RAM size");

static uint16_t rd16(const pr_ix_machine *mx, uint16_t seg, uint16_t off)
{
    size_t a = (((size_t)seg << 4) + off) & (PR_DOS16_RAM_SIZE - 1u);
    size_t b = (((size_t)seg << 4) + (uint16_t)(off + 1u)) & (PR_DOS16_RAM_SIZE - 1u);
    return (uint16_t)(mx->ram[a] | (uint16_t)mx->ram[b] << 8);
}

const char *pr_ix_library_name(uint16_t seg)
{
    /* docs/re/FUNCTION_CEILING_CENSUS.md: the library tier is excluded from the count at segment level. */
    switch (seg) {
    case 0x0AF8u: return "Turbo Pascal SYSTEM runtime (library, outside the 771)";
    case 0x0A40u: return "Turbo Pascal CRT unit (library, outside the 771)";
    case 0x0AA2u: return "overlay manager (library, outside the 771)";
    case 0x0A32u: return "Turbo Pascal DOS unit (library, outside the 771)";
    default: return NULL;
    }
}

void pr_ix_note(pr_ix_machine *mx, const char *fmt, ...)
{
    size_t used = strlen(mx->report);
    va_list ap;
    if (used >= sizeof(mx->report) - 1u)
        return;
    va_start(ap, fmt);
    vsnprintf(mx->report + used, sizeof(mx->report) - used, fmt, ap);
    va_end(ap);
}

static uint16_t runtime_cs(const pr_ix_machine *mx, uint16_t canonical)
{
    size_t i;
    for (i = 0; i < mx->segment_count; ++i)
        if (mx->segments[i].canonical == canonical)
            return mx->segments[i].runtime_cs;
    return canonical; /* residents in the trial run at their file segment */
}

static const pr_ix_stub *find_stub(const pr_ix_machine *mx, uint16_t seg, uint16_t off)
{
    size_t i;
    for (i = 0; i < mx->stub_count; ++i)
        if (mx->stubs[i].stub_seg == seg && mx->stubs[i].stub_off == off)
            return &mx->stubs[i];
    return NULL;
}

const pr_ix_entry *pr_ix_resolve(const pr_ix_machine *mx, uint16_t seg, uint16_t off, uint16_t *unit, uint16_t *entry_off)
{
    const pr_ix_stub *stub = find_stub(mx, seg, off);
    size_t i;
    if (stub) {
        seg = stub->unit;
        off = stub->off;
    }
    if (unit)
        *unit = seg;
    if (entry_off)
        *entry_off = off;
    for (i = 0; i < mx->entry_count; ++i)
        if (mx->entries[i].seg == seg && mx->entries[i].off == off)
            return &mx->entries[i];
    return NULL;
}

static void chain(pr_ix_machine *mx)
{
    size_t i;
    pr_ix_note(mx, " Call chain: root");
    for (i = 0; i < mx->depth; ++i)
        pr_ix_note(mx, " > %s%s", mx->frames[i].entry->id,
                   (mx->frames[i].entry->flags & PR_IX_FLAG_INFRA_UNVERIFIED) ? " (infrastructure, not verified)" : "");
    pr_ix_note(mx, ".");
}

static const char *caller_id(const pr_ix_machine *mx)
{
    return mx->depth ? mx->frames[mx->depth - 1u].entry->id : "root";
}

static pr_ix_status stop(pr_ix_machine *mx, pr_ix_status status)
{
    if (mx->status == PR_IX_OK)
        mx->status = status;
    return mx->status;
}

static pr_ix_status dispatch(pr_ix_machine *mx, pr_dos16_cpu *cpu, uint16_t seg, uint16_t off, int far_frame);

/* DOS16 call callback: seg 0 is a near call inside the caller's unit (PUSH CS + CALL near, a far frame). */
static int dos16_call(void *context, uint16_t seg, uint16_t off, uint8_t *ram, pr_dos16_cpu *cpu)
{
    pr_ix_machine *mx = context;
    (void)ram;
    if (seg == 0u)
        seg = mx->depth ? mx->frames[mx->depth - 1u].entry->seg : 0u;
    return dispatch(mx, cpu, seg, off, 1) == PR_IX_OK;
}

/* pr_vm unmapped-call hook: every pr_vm call comes here, because the pr_vm registry is kept empty. */
static pr_vm_status vm_call(pr_vm *vm, uint16_t canonical_seg, uint16_t target_cs, uint16_t target_ip, int is_far,
                            void *context)
{
    pr_ix_machine *mx = context;
    pr_dos16_cpu cpu;
    pr_ix_status st;
    (void)target_cs;
    memcpy(&cpu, &vm->cpu, sizeof cpu);
    st = dispatch(mx, &cpu, canonical_seg, target_ip, is_far);
    memcpy(&vm->cpu, &cpu, sizeof cpu);
    if (st == PR_IX_OK)
        return PR_VM_OK;
    vm->callee_seg = canonical_seg;
    vm->callee_off = target_ip;
    return PR_VM_ERR_UNMAPPED_CALL;
}

static pr_ix_status run_entry(pr_ix_machine *mx, const pr_ix_entry *e, pr_dos16_cpu *cpu)
{
    if (e->kind == PR_IX_DOS16 && e->dos16) {
        pr_dos16_status st = e->dos16(mx->ram, PR_DOS16_RAM_SIZE, cpu, dos16_call, mx);
        if (st == PR_DOS16_OK)
            return PR_IX_OK;
        if (mx->status != PR_IX_OK)
            return mx->status; /* a callee stopped the run; the DOS16 caller gave up as documented */
        pr_ix_note(mx, "STOP: %s (DOS16) returned status %d at %04X:%04X.", e->id, (int)st, cpu->cs, cpu->ip);
        chain(mx);
        return stop(mx, PR_IX_CALLEE_FAILED);
    }
    if (e->kind == PR_IX_VM && e->vm) {
        pr_vm vm;
        pr_vm_status st;
        pr_vm_init(&vm, &mx->bus, mx->vm_step_budget);
        memcpy(&vm.cpu, cpu, sizeof *cpu);
        vm.seg_bindings = mx->bindings;
        vm.seg_binding_count = mx->binding_count;
        vm.on_unmapped_call = vm_call;
        vm.fallback_ctx = mx;
        st = e->vm(&vm);
        memcpy(cpu, &vm.cpu, sizeof *cpu);
        if (st == PR_VM_OK)
            return PR_IX_OK;
        if (mx->status != PR_IX_OK)
            return mx->status;
        if (st == PR_VM_ERR_UNMAPPED_CALL && mx->status == PR_IX_OK && vm.callee_seg != 0u) {
            /* A JMP out of the body (RunError exits, shared tails). pr_vm reports it like an unmapped call. The stack
             * is as the routine left it, so the target returns to the routine's own caller: hand over as a tail call. */
            pr_ix_status tst;
            mx->tail_jumps++;
            mx->in_tail = 1;
            tst = dispatch(mx, cpu, vm.callee_seg, vm.callee_off, 1);
            return tst;
        }
        if (st == PR_VM_ERR_UNMAPPED_CALL)
            pr_ix_note(mx, "STOP: %s (pr_vm) ended in an unmapped call.", e->id);
        else
            pr_ix_note(mx, "STOP: %s (pr_vm) returned status %d at %04X:%04X.", e->id, (int)st, vm.fault_cs, vm.fault_ip);
        chain(mx);
        return stop(mx, PR_IX_CALLEE_FAILED);
    }
    if (e->kind == PR_IX_ADAPTER && e->adapter) {
        pr_ix_status st = e->adapter(mx, e, cpu);
        if (st != PR_IX_OK) {
            chain(mx);
            return stop(mx, st);
        }
        return PR_IX_OK;
    }
    pr_ix_note(mx, "STOP: %s has no callable C for its kind.", e->id);
    return stop(mx, PR_IX_ARGUMENT);
}

static pr_ix_status dispatch(pr_ix_machine *mx, pr_dos16_cpu *cpu, uint16_t seg, uint16_t off, int far_frame)
{
    uint16_t unit = seg, entry_off = off;
    const pr_ix_entry *e;
    pr_ix_frame *f;
    pr_ix_status st;
    uint16_t ret_ip = rd16(mx, cpu->ss, cpu->sp);
    uint16_t ret_cs;
    int was_tail = mx->in_tail;

    mx->in_tail = 0;
    if (mx->status != PR_IX_OK)
        return mx->status;
    e = pr_ix_resolve(mx, seg, off, &unit, &entry_off);
    if (e)
        far_frame = !(e->flags & PR_IX_FLAG_NEAR_RET);
    ret_cs = far_frame ? rd16(mx, cpu->ss, (uint16_t)(cpu->sp + 2u)) : cpu->cs;
    if (!e) {
        const char *lib = pr_ix_library_name(seg);
        const pr_ix_stub *stub = find_stub(mx, seg, off);
        mx->stop_seg = seg;
        mx->stop_off = off;
        if (was_tail)
            pr_ix_note(mx, "STOP: unknown target. %s jumped (tail jump, no return to it; the original returns to "
                           "%04X:%04X) to %04X:%04X", caller_id(mx), ret_cs, ret_ip, seg, off);
        else
            pr_ix_note(mx, "STOP: unknown target. %s (returns to %04X:%04X) called %04X:%04X", caller_id(mx), ret_cs,
                       ret_ip, seg, off);
        if (lib)
            pr_ix_note(mx, ", %s", lib);
        else if (stub)
            pr_ix_note(mx, ", the overlay stub of OVL_%04X_%04X", stub->unit, stub->off);
        else {
            size_t i;
            for (i = 0; i < mx->stub_count; ++i)
                if (mx->stubs[i].stub_seg == seg) {
                    pr_ix_note(mx, ", an overlay stub segment with no entry slot at that offset");
                    break;
                }
        }
        pr_ix_note(mx, "; no recovered C routine is registered for it.");
        chain(mx);
        return stop(mx, PR_IX_UNKNOWN_TARGET);
    }
    if (mx->depth >= PR_IX_MAX_DEPTH) {
        pr_ix_note(mx, "STOP: call depth over %u at %s.", PR_IX_MAX_DEPTH, e->id);
        return stop(mx, PR_IX_DEPTH);
    }
    if (mx->edge_count < sizeof mx->edges / sizeof mx->edges[0]) {
        mx->edges[mx->edge_count].caller = caller_id(mx);
        mx->edges[mx->edge_count].callee = e->id;
        mx->edge_count++;
    }
    if (e->flags & PR_IX_FLAG_INFRA_UNVERIFIED)
        mx->unverified_calls++;
    mx->call_count++;
    f = &mx->frames[mx->depth++];
    if (mx->depth > mx->max_depth)
        mx->max_depth = mx->depth;
    f->entry = e;
    f->ret_cs = ret_cs;
    f->ret_ip = ret_ip;
    f->entry_sp = cpu->sp;
    f->entry_bp = cpu->bp;
    f->far_frame = far_frame;
    cpu->cs = runtime_cs(mx, e->seg); /* where the stub's far JMP (or the far call) lands */
    cpu->ip = e->off;
    st = run_entry(mx, e, cpu);
    if (st == PR_IX_OK) {
        int sp_known = e->ret_pop != PR_IX_RET_UNKNOWN;
        uint16_t want_sp = (uint16_t)(f->entry_sp + (far_frame ? 4u : 2u) + (sp_known ? e->ret_pop : 0u));
        if (!sp_known) {
            mx->unchecked_sp++;
            want_sp = cpu->sp;
        }
        if (cpu->ip != f->ret_ip || (far_frame && cpu->cs != f->ret_cs) || cpu->bp != f->entry_bp ||
            cpu->sp != want_sp) {
            pr_ix_note(mx, "STOP: bad return. %s came back to %04X:%04X BP=%04X SP=%04X; the original returns to "
                           "%04X:%04X BP=%04X SP=%04X.", e->id, cpu->cs, cpu->ip, cpu->bp, cpu->sp,
                       far_frame ? f->ret_cs : cpu->cs, f->ret_ip, f->entry_bp, want_sp);
            chain(mx);
            st = stop(mx, PR_IX_BAD_RETURN);
        }
    }
    mx->depth--;
    return st;
}

pr_ix_status pr_ix_init(pr_ix_machine *mx, uint8_t *ram, size_t ram_size, const pr_ix_entry *entries,
                        size_t entry_count, const pr_ix_stub *stubs, size_t stub_count,
                        const pr_ix_segment *segments, size_t segment_count)
{
    size_t i;
    if (!mx || !ram || ram_size != PR_DOS16_RAM_SIZE || !entries ||
        segment_count > sizeof mx->bindings / sizeof mx->bindings[0])
        return PR_IX_ARGUMENT;
    memset(mx, 0, sizeof *mx);
    mx->ram = ram;
    mx->bus.ram = ram;
    mx->entries = entries;
    mx->entry_count = entry_count;
    mx->stubs = stubs;
    mx->stub_count = stub_count;
    mx->segments = segments;
    mx->segment_count = segment_count;
    for (i = 0; i < segment_count; ++i) {
        mx->bindings[i].runtime_cs = segments[i].runtime_cs;
        mx->bindings[i].canonical_seg = segments[i].canonical;
    }
    mx->binding_count = segment_count;
    mx->vm_step_budget = 1u << 20;
    return PR_IX_OK;
}

pr_ix_status pr_ix_call_far(pr_ix_machine *mx, pr_dos16_cpu *cpu, uint16_t seg, uint16_t off)
{
    if (!mx || !cpu || !mx->ram)
        return PR_IX_ARGUMENT;
    if (pr_vm_registered_count() != 0u) {
        pr_ix_note(mx, "STOP: the pr_vm registry is not empty; registered bodies would bypass the dispatcher.");
        return stop(mx, PR_IX_ARGUMENT);
    }
    mx->status = PR_IX_OK;
    mx->report[0] = '\0';
    mx->depth = 0;
    mx->edge_count = 0;
    mx->call_count = 0;
    mx->tail_jumps = 0;
    mx->in_tail = 0;
    mx->max_depth = 0;
    mx->unverified_calls = 0;
    mx->unchecked_sp = 0;
    return dispatch(mx, cpu, seg, off, 1);
}
