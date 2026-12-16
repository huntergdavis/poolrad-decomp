#include "poolrad/vm_harness.h"

#include <string.h>

typedef struct {
    pr_vm_io_trace *io;
    pr_vm *vm;
} harness_bus_ctx;

static int trace_port_out(void *ctx, uint16_t port, uint16_t value,
                          unsigned size, uint16_t cs, uint16_t ip)
{
    harness_bus_ctx *h = (harness_bus_ctx *)ctx;
    pr_vm_io_trace *tr = h ? h->io : NULL;
    if (!tr) return 0;
    if (tr->count < tr->capacity) {
        pr_vm_io_event *ev = &tr->events[tr->count++];
        ev->addr = port;
        ev->value = (size == 1u) ? (uint16_t)(value & 0xFFu) : value;
        ev->size = (uint8_t)size;
        ev->kind = PR_VM_DEV_PORT_OUT;
        ev->cs = cs;
        ev->ip = ip;
    } else {
        tr->overflow++;
    }
    return 0;
}

static int trace_port_in(void *ctx, uint16_t port, unsigned size,
                         uint16_t cs, uint16_t ip, uint16_t *value)
{
    harness_bus_ctx *h = (harness_bus_ctx *)ctx;
    pr_vm_io_trace *tr = h ? h->io : NULL;
    uint16_t v = 0u;
    if (!tr) return -1;
    if (tr->in_cursor < tr->in_count) {
        v = tr->in_fifo[tr->in_cursor++];
    }
    if (size == 1u) v &= 0xFFu;
    *value = v;
    if (tr->count < tr->capacity) {
        pr_vm_io_event *ev = &tr->events[tr->count++];
        ev->addr = port;
        ev->value = v;
        ev->size = (uint8_t)size;
        ev->kind = PR_VM_DEV_PORT_IN;
        ev->cs = cs;
        ev->ip = ip;
    } else {
        tr->overflow++;
    }
    return 0;
}

static void trace_vram_write(void *ctx, uint16_t offset, uint8_t value)
{
    harness_bus_ctx *h = (harness_bus_ctx *)ctx;
    pr_vm_io_trace *tr = h ? h->io : NULL;
    if (!tr) return;
    if (tr->count < tr->capacity) {
        pr_vm_io_event *ev = &tr->events[tr->count++];
        ev->addr = offset;
        ev->value = value;
        ev->size = 1u;
        ev->kind = PR_VM_DEV_VRAM_WRITE;
        ev->cs = h->vm ? h->vm->cpu.cs : 0u;
        ev->ip = h->vm ? h->vm->cpu.ip : 0u;
    } else {
        tr->overflow++;
    }
}

static void trace_call_event(
    pr_vm *vm,
    uint16_t site_cs,
    uint16_t site_ip,
    uint16_t callee_canonical_seg,
    uint16_t callee_offset,
    int is_return,
    void *user_ctx)
{
    pr_vm_call_trace *ct = (pr_vm_call_trace *)user_ctx;
    (void)vm;
    if (!ct) return;
    if (ct->count < ct->capacity) {
        pr_vm_call_event *ev = &ct->events[ct->count++];
        ev->site_cs = site_cs;
        ev->site_ip = site_ip;
        ev->callee_seg = callee_canonical_seg;
        ev->callee_off = callee_offset;
        ev->is_return = (uint8_t)(is_return ? 1u : 0u);
        ev->reserved = 0u;
    } else {
        ct->overflow++;
    }
}

int pr_vm_harness_exec(
    uint16_t canonical_seg,
    uint16_t entry_offset,
    uint16_t load_base,
    const pr_vm_harness_binding *bindings,
    size_t binding_count,
    pr_cpu *cpu_inout,
    uint8_t *ram,
    pr_ega *ega_opt,
    pr_vm_io_trace *io_opt,
    pr_vm_call_trace *calls_opt,
    uint64_t step_budget,
    pr_vm_fallback_fn fallback_opt,
    void *fallback_ctx,
    pr_vm_int_service_fn int_service_opt,
    void *int_service_ctx,
    uint16_t *out_callee_seg,
    uint16_t *out_callee_off)
{
    const pr_vm_entry *entry;
    harness_bus_ctx hctx;
    pr_port_env penv;
    pr_bus bus;
    pr_vm vm;
    pr_vm_status st;

    if (!cpu_inout || !ram) return (int)PR_VM_ERR_ARG;
    entry = pr_vm_lookup(canonical_seg, entry_offset);
    if (!entry || !entry->fn) return (int)PR_VM_ERR_UNMAPPED_CALL;

    memset(&hctx, 0, sizeof(hctx));
    memset(&bus, 0, sizeof(bus));
    bus.ram = ram;
    bus.ega = ega_opt;

    pr_vm_init(&vm, &bus, step_budget);
    hctx.io = io_opt;
    hctx.vm = &vm;

    if (io_opt) {
        io_opt->count = 0u;
        io_opt->overflow = 0u;
        memset(&penv, 0, sizeof(penv));
        penv.ctx = &hctx;
        penv.out = trace_port_out;
        penv.in = trace_port_in;
        bus.ports = &penv;
        if (ega_opt) {
            bus.on_vram_write = trace_vram_write;
            bus.ctx = &hctx;
        }
    }
    if (calls_opt) {
        calls_opt->count = 0u;
        calls_opt->overflow = 0u;
        vm.on_call_trace = trace_call_event;
        vm.call_trace_ctx = calls_opt;
    }

    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    vm.on_unmapped_call = fallback_opt;
    vm.fallback_ctx = fallback_ctx;
    vm.on_int = int_service_opt;
    vm.int_ctx = int_service_ctx;

    vm.seg_bindings = bindings;
    vm.seg_binding_count = binding_count;

    st = entry->fn(&vm);
    *cpu_inout = vm.cpu;
    if (out_callee_seg) *out_callee_seg = vm.callee_seg;
    if (out_callee_off) *out_callee_off = vm.callee_off;
    return (int)st;
}
