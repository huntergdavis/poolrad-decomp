#include "poolrad/vm.h"

#include <string.h>

#include <stdlib.h>

/* Entries are registered and executed on the same worker thread. */
static _Thread_local pr_vm_entry *g_registry;
static _Thread_local size_t g_registry_count;
static _Thread_local size_t g_registry_capacity;

static uint16_t parity_flag(uint8_t low_byte)
{
    uint8_t p = low_byte;
    p ^= (uint8_t)(p >> 4u);
    p ^= (uint8_t)(p >> 2u);
    p ^= (uint8_t)(p >> 1u);
    return ((p & 1u) == 0u) ? PR_FLAG_PF : 0u;
}

static void set_szp8(pr_cpu *c, uint8_t r)
{
    c->flags &= (uint16_t)~(PR_FLAG_SF | PR_FLAG_ZF | PR_FLAG_PF);
    if (r == 0u) c->flags |= PR_FLAG_ZF;
    if (r & 0x80u) c->flags |= PR_FLAG_SF;
    c->flags |= parity_flag(r);
    c->flags |= PR_FLAG_R1;
}

static void set_szp16(pr_cpu *c, uint16_t r)
{
    c->flags &= (uint16_t)~(PR_FLAG_SF | PR_FLAG_ZF | PR_FLAG_PF);
    if (r == 0u) c->flags |= PR_FLAG_ZF;
    if (r & 0x8000u) c->flags |= PR_FLAG_SF;
    c->flags |= parity_flag((uint8_t)r);
    c->flags |= PR_FLAG_R1;
}

void pr_vm_cld(pr_vm *vm) { vm->cpu.flags = (uint16_t)((vm->cpu.flags & ~PR_FLAG_DF) | PR_FLAG_R1); }
void pr_vm_std(pr_vm *vm) { vm->cpu.flags = (uint16_t)(vm->cpu.flags | PR_FLAG_DF | PR_FLAG_R1); }
void pr_vm_clc(pr_vm *vm) { vm->cpu.flags = (uint16_t)((vm->cpu.flags & ~PR_FLAG_CF) | PR_FLAG_R1); }
void pr_vm_stc(pr_vm *vm) { vm->cpu.flags = (uint16_t)(vm->cpu.flags | PR_FLAG_CF | PR_FLAG_R1); }
void pr_vm_cmc(pr_vm *vm) { vm->cpu.flags = (uint16_t)((vm->cpu.flags ^ PR_FLAG_CF) | PR_FLAG_R1); }

void pr_vm_init(pr_vm *vm, pr_bus *bus, uint64_t step_budget)
{
    memset(vm, 0, sizeof(*vm));
    vm->bus = bus;
    vm->step_budget = step_budget;
    vm->cpu.flags = 0x0002u;
}

void pr_vm_registry_clear(void)
{
    free(g_registry);
    g_registry = NULL;
    g_registry_capacity = 0u;
    g_registry_count = 0u;
}

int pr_vm_register(const pr_vm_entry *entry)
{
    size_t i;
    if (!entry || !entry->fn) return -1;
    for (i = 0u; i < g_registry_count; ++i) {
        if (g_registry[i].canonical_seg == entry->canonical_seg &&
            g_registry[i].offset == entry->offset) {
            g_registry[i] = *entry;
            return 0;
        }
    }
    if (g_registry_count == g_registry_capacity) {
        if (g_registry_capacity > SIZE_MAX / sizeof(*g_registry) / 2u) return -1;
        size_t capacity = g_registry_capacity ? 2u * g_registry_capacity : 32u;
        pr_vm_entry *entries = realloc(g_registry, capacity * sizeof(*entries));
        if (!entries) return -1;
        g_registry = entries;
        g_registry_capacity = capacity;
    }
    g_registry[g_registry_count++] = *entry;
    return 0;
}

const pr_vm_entry *pr_vm_lookup(uint16_t canonical_seg, uint16_t offset)
{
    size_t i;
    for (i = 0u; i < g_registry_count; ++i) {
        if (g_registry[i].canonical_seg == canonical_seg &&
            g_registry[i].offset == offset) {
            return &g_registry[i];
        }
    }
    return NULL;
}

size_t pr_vm_registered_count(void)
{
    return g_registry_count;
}

const pr_vm_entry *pr_vm_registered_at(size_t index)
{
    return (index < g_registry_count) ? &g_registry[index] : NULL;
}

uint16_t pr_vm_canonical_seg(const pr_vm *vm, uint16_t runtime_cs)
{
    size_t i;
    if (vm) {
        for (i = 0u; i < vm->seg_binding_count; ++i) {
            if (vm->seg_bindings[i].runtime_cs == runtime_cs) {
                return vm->seg_bindings[i].canonical_seg;
            }
        }
        if (vm->load_base != 0u && runtime_cs >= vm->load_base) {
            return (uint16_t)(runtime_cs - vm->load_base);
        }
    }
    return runtime_cs;
}

uint16_t pr_vm_runtime_cs(const pr_vm *vm, uint16_t canonical_seg)
{
    size_t i;
    if (vm) {
        for (i = 0u; i < vm->seg_binding_count; ++i) {
            if (vm->seg_bindings[i].canonical_seg == canonical_seg) {
                return vm->seg_bindings[i].runtime_cs;
            }
        }
        if (vm->load_base != 0u) {
            return (uint16_t)(canonical_seg + vm->load_base);
        }
    }
    return canonical_seg;
}

/* Memory & Stack */
uint8_t pr_vm_rd8(pr_vm *vm, uint16_t seg, uint16_t off)
{
    return pr_bus_read8(vm->bus, pr_vm_phys(seg, off));
}

uint16_t pr_vm_rd16(pr_vm *vm, uint16_t seg, uint16_t off)
{
    size_t p0 = pr_vm_phys(seg, off);
    size_t p1 = (p0 + 1u) & (PR_BUS_RAM_SIZE - 1u);
    uint8_t lo = pr_bus_read8(vm->bus, p0);
    uint8_t hi = pr_bus_read8(vm->bus, p1);
    return (uint16_t)(lo | ((uint16_t)hi << 8u));
}

void pr_vm_wr8(pr_vm *vm, uint16_t seg, uint16_t off, uint8_t val)
{
    pr_bus_write8(vm->bus, pr_vm_phys(seg, off), val);
}

void pr_vm_wr16(pr_vm *vm, uint16_t seg, uint16_t off, uint16_t val)
{
    size_t p0 = pr_vm_phys(seg, off);
    size_t p1 = (p0 + 1u) & (PR_BUS_RAM_SIZE - 1u);
    pr_bus_write8(vm->bus, p0, (uint8_t)(val & 0xFFu));
    pr_bus_write8(vm->bus, p1, (uint8_t)(val >> 8u));
}

void pr_vm_push16(pr_vm *vm, uint16_t val)
{
    vm->cpu.sp = (uint16_t)(vm->cpu.sp - 2u);
    pr_vm_wr16(vm, vm->cpu.ss, vm->cpu.sp, val);
}

uint16_t pr_vm_pop16(pr_vm *vm)
{
    uint16_t val = pr_vm_rd16(vm, vm->cpu.ss, vm->cpu.sp);
    vm->cpu.sp = (uint16_t)(vm->cpu.sp + 2u);
    return val;
}

uint16_t pr_vm_les(pr_vm *vm, uint16_t seg, uint16_t off)
{
    uint16_t ptr_off = pr_vm_rd16(vm, seg, off);
    uint16_t ptr_seg = pr_vm_rd16(vm, seg, (uint16_t)(off + 2u));
    vm->cpu.es = ptr_seg;
    return ptr_off;
}

uint16_t pr_vm_lds(pr_vm *vm, uint16_t seg, uint16_t off)
{
    uint16_t ptr_off = pr_vm_rd16(vm, seg, off);
    uint16_t ptr_seg = pr_vm_rd16(vm, seg, (uint16_t)(off + 2u));
    vm->cpu.ds = ptr_seg;
    return ptr_off;
}

pr_vm_status pr_vm_out(pr_vm *vm, uint16_t port, uint16_t val, unsigned size)
{
    if (pr_bus_out(vm->bus, port, val, size, vm->cpu.cs, vm->cpu.ip) != 0) {
        vm->fault_cs = vm->cpu.cs;
        vm->fault_ip = vm->cpu.ip;
        return PR_VM_ERR_PORT;
    }
    return PR_VM_OK;
}

pr_vm_status pr_vm_in(pr_vm *vm, uint16_t port, unsigned size, uint16_t *out_val)
{
    if (!vm->bus || !vm->bus->ports || !vm->bus->ports->in) {
        vm->fault_cs = vm->cpu.cs;
        vm->fault_ip = vm->cpu.ip;
        return PR_VM_ERR_PORT;
    }
    if (vm->bus->ports->in(vm->bus->ports->ctx, port, size,
                           vm->cpu.cs, vm->cpu.ip, out_val) != 0) {
        vm->fault_cs = vm->cpu.cs;
        vm->fault_ip = vm->cpu.ip;
        return PR_VM_ERR_PORT;
    }
    return PR_VM_OK;
}

pr_vm_status pr_vm_int(pr_vm *vm, uint8_t intno)
{
    pr_cpu at_int;
    pr_vm_status st = pr_vm_tick(vm, 1u);
    if (st != PR_VM_OK) return st;
    if (!vm->on_int) {
        vm->fault_cs = vm->cpu.cs;
        vm->fault_ip = vm->cpu.ip;
        return PR_VM_ERR_UNSUPPORTED;
    }
    at_int = vm->cpu;
    if (vm->on_int(vm, intno, &at_int, vm->int_ctx) != 0) {
        vm->fault_cs = vm->cpu.cs;
        vm->fault_ip = vm->cpu.ip;
        return PR_VM_ERR_ARG;
    }
    vm->cpu = at_int;
    return PR_VM_OK;
}

/* Arithmetic & Logic */
static uint8_t add8_core(pr_cpu *c, uint8_t a, uint8_t b, uint8_t cf_in)
{
    uint16_t sum = (uint16_t)a + (uint16_t)b + (uint16_t)cf_in;
    uint8_t r = (uint8_t)sum;
    c->flags &= (uint16_t)~0x08D5u;
    if (sum > 0xFFu) c->flags |= PR_FLAG_CF;
    if (((a ^ b ^ r) & 0x10u) != 0u) c->flags |= PR_FLAG_AF;
    if (((~(a ^ b) & (a ^ r)) & 0x80u) != 0u) c->flags |= PR_FLAG_OF;
    set_szp8(c, r);
    return r;
}

static uint16_t add16_core(pr_cpu *c, uint16_t a, uint16_t b, uint16_t cf_in)
{
    uint32_t sum = (uint32_t)a + (uint32_t)b + (uint32_t)cf_in;
    uint16_t r = (uint16_t)sum;
    c->flags &= (uint16_t)~0x08D5u;
    if (sum > 0xFFFFu) c->flags |= PR_FLAG_CF;
    if (((a ^ b ^ r) & 0x10u) != 0u) c->flags |= PR_FLAG_AF;
    if (((~(a ^ b) & (a ^ r)) & 0x8000u) != 0u) c->flags |= PR_FLAG_OF;
    set_szp16(c, r);
    return r;
}

static uint8_t sub8_core(pr_cpu *c, uint8_t a, uint8_t b, uint8_t cf_in)
{
    uint16_t rhs = (uint16_t)b + (uint16_t)cf_in;
    uint8_t r = (uint8_t)((uint16_t)a - rhs);
    c->flags &= (uint16_t)~0x08D5u;
    if ((uint16_t)a < rhs) c->flags |= PR_FLAG_CF;
    if (((a ^ b ^ r) & 0x10u) != 0u) c->flags |= PR_FLAG_AF;
    if ((((a ^ b) & (a ^ r)) & 0x80u) != 0u) c->flags |= PR_FLAG_OF;
    set_szp8(c, r);
    return r;
}

static uint16_t sub16_core(pr_cpu *c, uint16_t a, uint16_t b, uint16_t cf_in)
{
    uint32_t rhs = (uint32_t)b + (uint32_t)cf_in;
    uint16_t r = (uint16_t)((uint32_t)a - rhs);
    c->flags &= (uint16_t)~0x08D5u;
    if ((uint32_t)a < rhs) c->flags |= PR_FLAG_CF;
    if (((a ^ b ^ r) & 0x10u) != 0u) c->flags |= PR_FLAG_AF;
    if ((((a ^ b) & (a ^ r)) & 0x8000u) != 0u) c->flags |= PR_FLAG_OF;
    set_szp16(c, r);
    return r;
}

uint8_t  pr_vm_add8(pr_vm *vm, uint8_t a, uint8_t b)   { return add8_core(&vm->cpu, a, b, 0u); }
uint16_t pr_vm_add16(pr_vm *vm, uint16_t a, uint16_t b){ return add16_core(&vm->cpu, a, b, 0u); }
uint8_t  pr_vm_adc8(pr_vm *vm, uint8_t a, uint8_t b)   { return add8_core(&vm->cpu, a, b, (uint8_t)(vm->cpu.flags & 1u)); }
uint16_t pr_vm_adc16(pr_vm *vm, uint16_t a, uint16_t b){ return add16_core(&vm->cpu, a, b, (uint16_t)(vm->cpu.flags & 1u)); }
uint8_t  pr_vm_sub8(pr_vm *vm, uint8_t a, uint8_t b)   { return sub8_core(&vm->cpu, a, b, 0u); }
uint16_t pr_vm_sub16(pr_vm *vm, uint16_t a, uint16_t b){ return sub16_core(&vm->cpu, a, b, 0u); }
uint8_t  pr_vm_sbb8(pr_vm *vm, uint8_t a, uint8_t b)   { return sub8_core(&vm->cpu, a, b, (uint8_t)(vm->cpu.flags & 1u)); }
uint16_t pr_vm_sbb16(pr_vm *vm, uint16_t a, uint16_t b){ return sub16_core(&vm->cpu, a, b, (uint16_t)(vm->cpu.flags & 1u)); }
void     pr_vm_cmp8(pr_vm *vm, uint8_t a, uint8_t b)   { (void)sub8_core(&vm->cpu, a, b, 0u); }
void     pr_vm_cmp16(pr_vm *vm, uint16_t a, uint16_t b){ (void)sub16_core(&vm->cpu, a, b, 0u); }

uint8_t pr_vm_inc8(pr_vm *vm, uint8_t a)
{
    uint16_t cf = vm->cpu.flags & PR_FLAG_CF;
    uint8_t r = add8_core(&vm->cpu, a, 1u, 0u);
    vm->cpu.flags = (uint16_t)((vm->cpu.flags & ~PR_FLAG_CF) | cf);
    return r;
}

uint16_t pr_vm_inc16(pr_vm *vm, uint16_t a)
{
    uint16_t cf = vm->cpu.flags & PR_FLAG_CF;
    uint16_t r = add16_core(&vm->cpu, a, 1u, 0u);
    vm->cpu.flags = (uint16_t)((vm->cpu.flags & ~PR_FLAG_CF) | cf);
    return r;
}

uint8_t pr_vm_dec8(pr_vm *vm, uint8_t a)
{
    uint16_t cf = vm->cpu.flags & PR_FLAG_CF;
    uint8_t r = sub8_core(&vm->cpu, a, 1u, 0u);
    vm->cpu.flags = (uint16_t)((vm->cpu.flags & ~PR_FLAG_CF) | cf);
    return r;
}

uint16_t pr_vm_dec16(pr_vm *vm, uint16_t a)
{
    uint16_t cf = vm->cpu.flags & PR_FLAG_CF;
    uint16_t r = sub16_core(&vm->cpu, a, 1u, 0u);
    vm->cpu.flags = (uint16_t)((vm->cpu.flags & ~PR_FLAG_CF) | cf);
    return r;
}

uint8_t  pr_vm_neg8(pr_vm *vm, uint8_t a)  { return sub8_core(&vm->cpu, 0u, a, 0u); }
uint16_t pr_vm_neg16(pr_vm *vm, uint16_t a){ return sub16_core(&vm->cpu, 0u, a, 0u); }

static void logic8_flags(pr_cpu *c, uint8_t r)
{
    c->flags &= (uint16_t)~0x08D5u;
    set_szp8(c, r);
}

static void logic16_flags(pr_cpu *c, uint16_t r)
{
    c->flags &= (uint16_t)~0x08D5u;
    set_szp16(c, r);
}

uint8_t  pr_vm_and8(pr_vm *vm, uint8_t a, uint8_t b)    { uint8_t r = (uint8_t)(a & b); logic8_flags(&vm->cpu, r); return r; }
uint16_t pr_vm_and16(pr_vm *vm, uint16_t a, uint16_t b) { uint16_t r = (uint16_t)(a & b); logic16_flags(&vm->cpu, r); return r; }
uint8_t  pr_vm_or8(pr_vm *vm, uint8_t a, uint8_t b)     { uint8_t r = (uint8_t)(a | b); logic8_flags(&vm->cpu, r); return r; }
uint16_t pr_vm_or16(pr_vm *vm, uint16_t a, uint16_t b)  { uint16_t r = (uint16_t)(a | b); logic16_flags(&vm->cpu, r); return r; }
uint8_t  pr_vm_xor8(pr_vm *vm, uint8_t a, uint8_t b)    { uint8_t r = (uint8_t)(a ^ b); logic8_flags(&vm->cpu, r); return r; }
uint16_t pr_vm_xor16(pr_vm *vm, uint16_t a, uint16_t b) { uint16_t r = (uint16_t)(a ^ b); logic16_flags(&vm->cpu, r); return r; }
void     pr_vm_test8(pr_vm *vm, uint8_t a, uint8_t b)   { logic8_flags(&vm->cpu, (uint8_t)(a & b)); }
void     pr_vm_test16(pr_vm *vm, uint16_t a, uint16_t b){ logic16_flags(&vm->cpu, (uint16_t)(a & b)); }

/* Shifts & Rotates (matching Unicorn 2.1.4 & house convention) */
uint8_t pr_vm_shl8(pr_vm *vm, uint8_t v, uint8_t count)
{
    uint8_t c = (uint8_t)(count & 0x1Fu);
    uint8_t r, cf;
    if (c == 0u) return v;
    cf = (c <= 8u) ? (uint8_t)((v >> (8u - c)) & 1u) : 0u;
    r = (c < 8u) ? (uint8_t)(v << c) : 0u;
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    if (c == 1u && (((r >> 7u) & 1u) ^ cf)) vm->cpu.flags |= PR_FLAG_OF;
    set_szp8(&vm->cpu, r);
    return r;
}

uint16_t pr_vm_shl16(pr_vm *vm, uint16_t v, uint8_t count)
{
    uint8_t c = (uint8_t)(count & 0x1Fu);
    uint16_t r, cf;
    if (c == 0u) return v;
    cf = (c <= 16u) ? (uint16_t)((v >> (16u - c)) & 1u) : 0u;
    r = (c < 16u) ? (uint16_t)(v << c) : 0u;
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    if (c == 1u && (((r >> 15u) & 1u) ^ cf)) vm->cpu.flags |= PR_FLAG_OF;
    set_szp16(&vm->cpu, r);
    return r;
}

uint8_t pr_vm_shr8(pr_vm *vm, uint8_t v, uint8_t count)
{
    uint8_t c = (uint8_t)(count & 0x1Fu);
    uint8_t r, cf;
    if (c == 0u) return v;
    cf = (c <= 8u) ? (uint8_t)((v >> (c - 1u)) & 1u) : 0u;
    r = (c < 8u) ? (uint8_t)(v >> c) : 0u;
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    if (c == 1u && (v & 0x80u)) vm->cpu.flags |= PR_FLAG_OF;
    set_szp8(&vm->cpu, r);
    return r;
}

uint16_t pr_vm_shr16(pr_vm *vm, uint16_t v, uint8_t count)
{
    uint8_t c = (uint8_t)(count & 0x1Fu);
    uint16_t r, cf;
    if (c == 0u) return v;
    cf = (c <= 16u) ? (uint16_t)((v >> (c - 1u)) & 1u) : 0u;
    r = (c < 16u) ? (uint16_t)(v >> c) : 0u;
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    if (c == 1u && (v & 0x8000u)) vm->cpu.flags |= PR_FLAG_OF;
    set_szp16(&vm->cpu, r);
    return r;
}

uint8_t pr_vm_sar8(pr_vm *vm, uint8_t v, uint8_t count)
{
    uint8_t c = (uint8_t)(count & 0x1Fu);
    int8_t sv = (int8_t)v;
    uint8_t r, cf;
    if (c == 0u) return v;
    if (c >= 8u) {
        r = (v & 0x80u) ? 0xFFu : 0x00u;
        cf = (v & 0x80u) ? 1u : 0u;
    } else {
        cf = (uint8_t)((v >> (c - 1u)) & 1u);
        r = (uint8_t)(sv >> c);
    }
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    set_szp8(&vm->cpu, r);
    return r;
}

uint16_t pr_vm_sar16(pr_vm *vm, uint16_t v, uint8_t count)
{
    uint8_t c = (uint8_t)(count & 0x1Fu);
    int16_t sv = (int16_t)v;
    uint16_t r, cf;
    if (c == 0u) return v;
    if (c >= 16u) {
        r = (v & 0x8000u) ? 0xFFFFu : 0x0000u;
        cf = (v & 0x8000u) ? 1u : 0u;
    } else {
        cf = (uint16_t)((v >> (c - 1u)) & 1u);
        r = (uint16_t)(sv >> c);
    }
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    set_szp16(&vm->cpu, r);
    return r;
}

uint8_t pr_vm_rol8(pr_vm *vm, uint8_t v, uint8_t count)
{
    uint8_t raw = (uint8_t)(count & 0x1Fu);
    uint8_t c = (uint8_t)(raw & 7u);
    uint8_t r;
    if (raw == 0u) return v;
    r = c ? (uint8_t)((v << c) | (v >> (8u - c))) : v;
    vm->cpu.flags &= (uint16_t)~(PR_FLAG_CF | PR_FLAG_OF);
    if (r & 1u) vm->cpu.flags |= PR_FLAG_CF;
    if (raw == 1u && (((r >> 7u) ^ r) & 1u)) vm->cpu.flags |= PR_FLAG_OF;
    return r;
}

uint16_t pr_vm_rol16(pr_vm *vm, uint16_t v, uint16_t count)
{
    uint8_t raw = (uint8_t)(count & 0x1Fu);
    uint8_t c = (uint8_t)(raw & 15u);
    uint16_t r;
    if (raw == 0u) return v;
    r = c ? (uint16_t)((v << c) | (v >> (16u - c))) : v;
    vm->cpu.flags &= (uint16_t)~(PR_FLAG_CF | PR_FLAG_OF);
    if (r & 1u) vm->cpu.flags |= PR_FLAG_CF;
    if (raw == 1u && (((r >> 15u) ^ r) & 1u)) vm->cpu.flags |= PR_FLAG_OF;
    return r;
}

uint8_t pr_vm_ror8(pr_vm *vm, uint8_t v, uint8_t count)
{
    uint8_t raw = (uint8_t)(count & 0x1Fu);
    uint8_t c = (uint8_t)(raw & 7u);
    uint8_t r;
    if (raw == 0u) return v;
    r = c ? (uint8_t)((v >> c) | (v << (8u - c))) : v;
    vm->cpu.flags &= (uint16_t)~(PR_FLAG_CF | PR_FLAG_OF);
    if (r & 0x80u) vm->cpu.flags |= PR_FLAG_CF;
    if (raw == 1u && (((r >> 7u) ^ (r >> 6u)) & 1u)) vm->cpu.flags |= PR_FLAG_OF;
    return r;
}

uint16_t pr_vm_ror16(pr_vm *vm, uint16_t v, uint16_t count)
{
    uint8_t raw = (uint8_t)(count & 0x1Fu);
    uint8_t c = (uint8_t)(raw & 15u);
    uint16_t r;
    if (raw == 0u) return v;
    r = c ? (uint16_t)((v >> c) | (v << (16u - c))) : v;
    vm->cpu.flags &= (uint16_t)~(PR_FLAG_CF | PR_FLAG_OF);
    if (r & 0x8000u) vm->cpu.flags |= PR_FLAG_CF;
    if (raw == 1u && (((r >> 15u) ^ (r >> 14u)) & 1u)) vm->cpu.flags |= PR_FLAG_OF;
    return r;
}

uint8_t pr_vm_rcl8(pr_vm *vm, uint8_t v, uint8_t count)
{
    uint8_t raw = (uint8_t)(count & 0x1Fu);
    uint8_t i, r = v, cf = (uint8_t)(vm->cpu.flags & 1u);
    if (raw == 0u) return v;
    for (i = 0u; i < (raw % 9u); ++i) {
        uint8_t next_cf = (uint8_t)((r >> 7u) & 1u);
        r = (uint8_t)((r << 1u) | cf);
        cf = next_cf;
    }
    vm->cpu.flags &= (uint16_t)~(PR_FLAG_CF | PR_FLAG_OF);
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    if (raw == 1u && (((r >> 7u) & 1u) ^ cf)) vm->cpu.flags |= PR_FLAG_OF;
    return r;
}

uint16_t pr_vm_rcl16(pr_vm *vm, uint16_t v, uint8_t count)
{
    uint8_t raw = (uint8_t)(count & 0x1Fu);
    uint8_t i;
    uint16_t r = v, cf = (uint16_t)(vm->cpu.flags & 1u);
    if (raw == 0u) return v;
    for (i = 0u; i < (raw % 17u); ++i) {
        uint16_t next_cf = (uint16_t)((r >> 15u) & 1u);
        r = (uint16_t)((r << 1u) | cf);
        cf = next_cf;
    }
    vm->cpu.flags &= (uint16_t)~(PR_FLAG_CF | PR_FLAG_OF);
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    if (raw == 1u && (((r >> 15u) & 1u) ^ cf)) vm->cpu.flags |= PR_FLAG_OF;
    return r;
}

uint8_t pr_vm_rcr8(pr_vm *vm, uint8_t v, uint8_t count)
{
    uint8_t raw = (uint8_t)(count & 0x1Fu);
    uint8_t i, r = v, cf = (uint8_t)(vm->cpu.flags & 1u);
    if (raw == 0u) return v;
    if (raw == 1u) {
        vm->cpu.flags &= (uint16_t)~PR_FLAG_OF;
        if (((r >> 7u) & 1u) ^ cf) vm->cpu.flags |= PR_FLAG_OF;
    }
    for (i = 0u; i < (raw % 9u); ++i) {
        uint8_t next_cf = (uint8_t)(r & 1u);
        r = (uint8_t)((r >> 1u) | (cf << 7u));
        cf = next_cf;
    }
    vm->cpu.flags &= (uint16_t)~PR_FLAG_CF;
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    return r;
}

uint16_t pr_vm_rcr16(pr_vm *vm, uint16_t v, uint8_t count)
{
    uint8_t raw = (uint8_t)(count & 0x1Fu);
    uint8_t i;
    uint16_t r = v, cf = (uint16_t)(vm->cpu.flags & 1u);
    if (raw == 0u) return v;
    if (raw == 1u) {
        vm->cpu.flags &= (uint16_t)~PR_FLAG_OF;
        if (((r >> 15u) & 1u) ^ cf) vm->cpu.flags |= PR_FLAG_OF;
    }
    for (i = 0u; i < (raw % 17u); ++i) {
        uint16_t next_cf = (uint16_t)(r & 1u);
        r = (uint16_t)((r >> 1u) | (cf << 15u));
        cf = next_cf;
    }
    vm->cpu.flags &= (uint16_t)~PR_FLAG_CF;
    if (cf) vm->cpu.flags |= PR_FLAG_CF;
    return r;
}

/* Multiply / Divide / Sign Extend */
void pr_vm_mul8(pr_vm *vm, uint8_t src)
{
    uint16_t res = (uint16_t)pr_cpu_al(&vm->cpu) * (uint16_t)src;
    vm->cpu.ax = res;
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if ((res >> 8u) != 0u) vm->cpu.flags |= (PR_FLAG_CF | PR_FLAG_OF);
    set_szp8(&vm->cpu, (uint8_t)res);
}

void pr_vm_mul16(pr_vm *vm, uint16_t src)
{
    uint32_t res = (uint32_t)vm->cpu.ax * (uint32_t)src;
    vm->cpu.ax = (uint16_t)res;
    vm->cpu.dx = (uint16_t)(res >> 16u);
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (vm->cpu.dx != 0u) vm->cpu.flags |= (PR_FLAG_CF | PR_FLAG_OF);
    set_szp16(&vm->cpu, vm->cpu.ax);
}

void pr_vm_imul8(pr_vm *vm, uint8_t src)
{
    int16_t res = (int16_t)(int8_t)pr_cpu_al(&vm->cpu) * (int16_t)(int8_t)src;
    vm->cpu.ax = (uint16_t)res;
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (res != (int16_t)(int8_t)(uint8_t)res) vm->cpu.flags |= (PR_FLAG_CF | PR_FLAG_OF);
    set_szp8(&vm->cpu, (uint8_t)res);
}

void pr_vm_imul16(pr_vm *vm, uint16_t src)
{
    int32_t res = (int32_t)(int16_t)vm->cpu.ax * (int32_t)(int16_t)src;
    vm->cpu.ax = (uint16_t)res;
    vm->cpu.dx = (uint16_t)((uint32_t)res >> 16u);
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (res != (int32_t)(int16_t)vm->cpu.ax) vm->cpu.flags |= (PR_FLAG_CF | PR_FLAG_OF);
    set_szp16(&vm->cpu, vm->cpu.ax);
}

uint16_t pr_vm_imul16_3(pr_vm *vm, uint16_t src, int16_t imm)
{
    int32_t res = (int32_t)(int16_t)src * (int32_t)imm;
    uint16_t lo = (uint16_t)res;
    vm->cpu.flags &= (uint16_t)~0x08D5u;
    if (res != (int32_t)(int16_t)lo) vm->cpu.flags |= (PR_FLAG_CF | PR_FLAG_OF);
    set_szp16(&vm->cpu, lo);
    return lo;
}

pr_vm_status pr_vm_div8(pr_vm *vm, uint8_t src)
{
    uint16_t num, q, r;
    if (src == 0u) return PR_VM_ERR_DIV_ZERO;
    num = vm->cpu.ax;
    q = num / src;
    if (q > 0xFFu) return PR_VM_ERR_DIV_ZERO;
    r = num % src;
    vm->cpu.ax = (uint16_t)((r << 8u) | (q & 0xFFu));
    return PR_VM_OK;
}

pr_vm_status pr_vm_div16(pr_vm *vm, uint16_t src)
{
    uint32_t num, q, r;
    if (src == 0u) return PR_VM_ERR_DIV_ZERO;
    num = ((uint32_t)vm->cpu.dx << 16u) | vm->cpu.ax;
    q = num / src;
    if (q > 0xFFFFu) return PR_VM_ERR_DIV_ZERO;
    r = num % src;
    vm->cpu.ax = (uint16_t)q;
    vm->cpu.dx = (uint16_t)r;
    return PR_VM_OK;
}

pr_vm_status pr_vm_idiv8(pr_vm *vm, uint8_t src)
{
    int16_t num, s, q, r;
    if (src == 0u) return PR_VM_ERR_DIV_ZERO;
    num = (int16_t)vm->cpu.ax;
    s = (int16_t)(int8_t)src;
    if (num == -32768 && s == -1) return PR_VM_ERR_DIV_ZERO;
    q = (int16_t)(num / s);
    if (q < -128 || q > 127) return PR_VM_ERR_DIV_ZERO;
    r = (int16_t)(num % s);
    vm->cpu.ax = (uint16_t)(((uint16_t)(uint8_t)r << 8u) | (uint8_t)q);
    return PR_VM_OK;
}

pr_vm_status pr_vm_idiv16(pr_vm *vm, uint16_t src)
{
    int32_t num, s, q, r;
    if (src == 0u) return PR_VM_ERR_DIV_ZERO;
    num = (int32_t)(((uint32_t)vm->cpu.dx << 16u) | vm->cpu.ax);
    s = (int32_t)(int16_t)src;
    if (num == (-2147483647 - 1) && s == -1) return PR_VM_ERR_DIV_ZERO;
    q = num / s;
    if (q < -32768 || q > 32767) return PR_VM_ERR_DIV_ZERO;
    r = num % s;
    vm->cpu.ax = (uint16_t)(int16_t)q;
    vm->cpu.dx = (uint16_t)(int16_t)r;
    return PR_VM_OK;
}

void pr_vm_cbw(pr_vm *vm)
{
    vm->cpu.ax = (uint16_t)(int16_t)(int8_t)(vm->cpu.ax & 0xFFu);
}

void pr_vm_cwd(pr_vm *vm)
{
    vm->cpu.dx = (vm->cpu.ax & 0x8000u) ? 0xFFFFu : 0x0000u;
}

/* String Instructions */
static uint16_t resolve_src_seg(const pr_vm *vm, int seg_ovr)
{
    switch (seg_ovr) {
    case 0: return vm->cpu.es;
    case 1: return vm->cpu.cs;
    case 2: return vm->cpu.ss;
    case 3: return vm->cpu.ds;
    default: return vm->cpu.ds;
    }
}

static int16_t str_step(const pr_vm *vm, unsigned size)
{
    return (vm->cpu.flags & PR_FLAG_DF) ? -(int16_t)size : (int16_t)size;
}

pr_vm_status pr_vm_movs(pr_vm *vm, unsigned size, int seg_ovr, int rep)
{
    uint16_t sseg = resolve_src_seg(vm, seg_ovr);
    int16_t delta = str_step(vm, size);
    if (rep && vm->cpu.cx == 0u) return PR_VM_OK;
    do {
        pr_vm_status st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        if (size == 1u) {
            pr_vm_wr8(vm, vm->cpu.es, vm->cpu.di, pr_vm_rd8(vm, sseg, vm->cpu.si));
        } else {
            pr_vm_wr16(vm, vm->cpu.es, vm->cpu.di, pr_vm_rd16(vm, sseg, vm->cpu.si));
        }
        vm->cpu.si = (uint16_t)(vm->cpu.si + delta);
        vm->cpu.di = (uint16_t)(vm->cpu.di + delta);
        if (rep) vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
    } while (rep && vm->cpu.cx != 0u);
    return PR_VM_OK;
}

pr_vm_status pr_vm_stos(pr_vm *vm, unsigned size, int rep)
{
    int16_t delta = str_step(vm, size);
    if (rep && vm->cpu.cx == 0u) return PR_VM_OK;
    do {
        pr_vm_status st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        if (size == 1u) {
            pr_vm_wr8(vm, vm->cpu.es, vm->cpu.di, pr_cpu_al(&vm->cpu));
        } else {
            pr_vm_wr16(vm, vm->cpu.es, vm->cpu.di, vm->cpu.ax);
        }
        vm->cpu.di = (uint16_t)(vm->cpu.di + delta);
        if (rep) vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
    } while (rep && vm->cpu.cx != 0u);
    return PR_VM_OK;
}

pr_vm_status pr_vm_lods(pr_vm *vm, unsigned size, int seg_ovr, int rep)
{
    uint16_t sseg = resolve_src_seg(vm, seg_ovr);
    int16_t delta = str_step(vm, size);
    if (rep && vm->cpu.cx == 0u) return PR_VM_OK;
    do {
        pr_vm_status st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        if (size == 1u) {
            pr_cpu_set_al(&vm->cpu, pr_vm_rd8(vm, sseg, vm->cpu.si));
        } else {
            vm->cpu.ax = pr_vm_rd16(vm, sseg, vm->cpu.si);
        }
        vm->cpu.si = (uint16_t)(vm->cpu.si + delta);
        if (rep) vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
    } while (rep && vm->cpu.cx != 0u);
    return PR_VM_OK;
}

pr_vm_status pr_vm_cmps(pr_vm *vm, unsigned size, int seg_ovr, int rep_mode)
{
    uint16_t sseg = resolve_src_seg(vm, seg_ovr);
    int16_t delta = str_step(vm, size);
    if (rep_mode && vm->cpu.cx == 0u) return PR_VM_OK;
    do {
        pr_vm_status st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        if (size == 1u) {
            pr_vm_cmp8(vm, pr_vm_rd8(vm, sseg, vm->cpu.si), pr_vm_rd8(vm, vm->cpu.es, vm->cpu.di));
        } else {
            pr_vm_cmp16(vm, pr_vm_rd16(vm, sseg, vm->cpu.si), pr_vm_rd16(vm, vm->cpu.es, vm->cpu.di));
        }
        vm->cpu.si = (uint16_t)(vm->cpu.si + delta);
        vm->cpu.di = (uint16_t)(vm->cpu.di + delta);
        if (rep_mode) {
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            if (rep_mode == 1 && !pr_cc_e(&vm->cpu)) break;
            if (rep_mode == 2 && pr_cc_e(&vm->cpu)) break;
        }
    } while (rep_mode && vm->cpu.cx != 0u);
    return PR_VM_OK;
}

pr_vm_status pr_vm_scas(pr_vm *vm, unsigned size, int rep_mode)
{
    int16_t delta = str_step(vm, size);
    if (rep_mode && vm->cpu.cx == 0u) return PR_VM_OK;
    do {
        pr_vm_status st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        if (size == 1u) {
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, vm->cpu.di));
        } else {
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, vm->cpu.di));
        }
        vm->cpu.di = (uint16_t)(vm->cpu.di + delta);
        if (rep_mode) {
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            if (rep_mode == 1 && !pr_cc_e(&vm->cpu)) break;
            if (rep_mode == 2 && pr_cc_e(&vm->cpu)) break;
        }
    } while (rep_mode && vm->cpu.cx != 0u);
    return PR_VM_OK;
}

static pr_vm_status dispatch_registered_callee(
    pr_vm *vm,
    const pr_vm_entry *e,
    uint16_t caller_cs,
    uint16_t caller_ip)
{
    pr_vm_status st;
    int is_stub = (e->id && strcmp(e->id, "BORLAND_INT3F_STUB") == 0);
    if (!is_stub && vm->on_call_trace) {
        vm->on_call_trace(vm, caller_cs, caller_ip, e->canonical_seg, e->offset, 0, vm->call_trace_ctx);
    }
    st = e->fn(vm);
    if (st == PR_VM_OK && !is_stub && vm->on_call_trace) {
        vm->on_call_trace(vm, vm->cpu.cs, vm->cpu.ip, e->canonical_seg, e->offset, 1, vm->call_trace_ctx);
    }
    return st;
}

/* Control-Flow & Dispatch */
pr_vm_status pr_vm_call_near(pr_vm *vm, uint16_t return_ip, uint16_t target_ip)
{
    uint16_t caller_cs = vm->cpu.cs;
    uint16_t caller_ip = vm->cpu.ip;
    uint16_t cseg = pr_vm_canonical_seg(vm, vm->cpu.cs);
    const pr_vm_entry *e;
    pr_vm_status st = pr_vm_tick(vm, 1u);
    if (st != PR_VM_OK) return st;

    pr_vm_push16(vm, return_ip);
    vm->cpu.ip = target_ip;
    e = pr_vm_lookup(cseg, target_ip);
    if (e && e->fn) {
        return dispatch_registered_callee(vm, e, caller_cs, caller_ip);
    }
    if (vm->on_unmapped_call) {
        return vm->on_unmapped_call(vm, cseg, vm->cpu.cs, target_ip, 0, vm->fallback_ctx);
    }
    vm->fault_cs = vm->cpu.cs;
    vm->fault_ip = return_ip;
    vm->callee_seg = cseg;
    vm->callee_off = target_ip;
    return PR_VM_ERR_UNMAPPED_CALL;
}

pr_vm_status pr_vm_call_far(pr_vm *vm, uint16_t return_ip, uint16_t canonical_seg, uint16_t target_ip)
{
    uint16_t caller_cs = vm->cpu.cs;
    uint16_t caller_ip = vm->cpu.ip;
    uint16_t runtime_target_cs = pr_vm_runtime_cs(vm, canonical_seg);
    const pr_vm_entry *e;
    pr_vm_status st = pr_vm_tick(vm, 1u);
    if (st != PR_VM_OK) return st;

    pr_vm_push16(vm, vm->cpu.cs);
    pr_vm_push16(vm, return_ip);
    vm->cpu.cs = runtime_target_cs;
    vm->cpu.ip = target_ip;

    e = pr_vm_lookup(canonical_seg, target_ip);
    if (e && e->fn) {
        return dispatch_registered_callee(vm, e, caller_cs, caller_ip);
    }
    if (vm->on_unmapped_call) {
        return vm->on_unmapped_call(vm, canonical_seg, runtime_target_cs, target_ip, 1, vm->fallback_ctx);
    }
    vm->fault_cs = runtime_target_cs;
    vm->fault_ip = target_ip;
    vm->callee_seg = canonical_seg;
    vm->callee_off = target_ip;
    return PR_VM_ERR_UNMAPPED_CALL;
}

pr_vm_status pr_vm_call_far_ptr(pr_vm *vm, uint16_t return_ip, uint16_t runtime_cs, uint16_t target_ip)
{
    uint16_t caller_cs = vm->cpu.cs;
    uint16_t caller_ip = vm->cpu.ip;
    uint16_t canonical_seg = pr_vm_canonical_seg(vm, runtime_cs);
    const pr_vm_entry *e;
    pr_vm_status st = pr_vm_tick(vm, 1u);
    if (st != PR_VM_OK) return st;

    pr_vm_push16(vm, vm->cpu.cs);
    pr_vm_push16(vm, return_ip);
    vm->cpu.cs = runtime_cs;
    vm->cpu.ip = target_ip;

    e = pr_vm_lookup(canonical_seg, target_ip);
    if (e && e->fn) {
        return dispatch_registered_callee(vm, e, caller_cs, caller_ip);
    }
    if (vm->on_unmapped_call) {
        return vm->on_unmapped_call(vm, canonical_seg, runtime_cs, target_ip, 1, vm->fallback_ctx);
    }
    vm->fault_cs = runtime_cs;
    vm->fault_ip = target_ip;
    vm->callee_seg = canonical_seg;
    vm->callee_off = target_ip;
    return PR_VM_ERR_UNMAPPED_CALL;
}

void pr_vm_retf(pr_vm *vm, uint16_t pop_bytes)
{
    uint16_t ip = pr_vm_pop16(vm);
    uint16_t cs = pr_vm_pop16(vm);
    vm->cpu.sp = (uint16_t)(vm->cpu.sp + pop_bytes);
    vm->cpu.cs = cs;
    vm->cpu.ip = ip;
}

void pr_vm_retn(pr_vm *vm, uint16_t pop_bytes)
{
    uint16_t ip = pr_vm_pop16(vm);
    vm->cpu.sp = (uint16_t)(vm->cpu.sp + pop_bytes);
    vm->cpu.ip = ip;
}

/* Turbo Pascal 4.0 / 5.0 ABI Helpers */
void pr_tp_enter(pr_vm *vm, uint16_t local_bytes)
{
    pr_vm_push16(vm, vm->cpu.bp);
    vm->cpu.bp = vm->cpu.sp;
    if (local_bytes > 0u) {
        vm->cpu.sp = pr_vm_sub16(vm, vm->cpu.sp, local_bytes);
    }
}

void pr_tp_leave_retf(pr_vm *vm, uint16_t pop_bytes)
{
    vm->cpu.sp = vm->cpu.bp;
    vm->cpu.bp = pr_vm_pop16(vm);
    pr_vm_retf(vm, pop_bytes);
}

void pr_tp_leave_retn(pr_vm *vm, uint16_t pop_bytes)
{
    vm->cpu.sp = vm->cpu.bp;
    vm->cpu.bp = pr_vm_pop16(vm);
    pr_vm_retn(vm, pop_bytes);
}

uint16_t pr_tp_arg16(pr_vm *vm, uint16_t bp_offset)
{
    return pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + bp_offset));
}

void pr_tp_arg_far(pr_vm *vm, uint16_t bp_offset, uint16_t *out_seg, uint16_t *out_off)
{
    uint16_t off = pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + bp_offset));
    uint16_t seg = pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + bp_offset + 2u));
    if (out_off) *out_off = off;
    if (out_seg) *out_seg = seg;
}

uint8_t pr_tp_read_pstr(pr_vm *vm, uint16_t seg, uint16_t off, char *buf, size_t cap)
{
    uint8_t len = pr_vm_rd8(vm, seg, off);
    uint8_t i;
    if (buf && cap > 0u) {
        size_t n = (len < cap - 1u) ? len : (cap - 1u);
        for (i = 0u; i < (uint8_t)n; ++i) {
            buf[i] = (char)pr_vm_rd8(vm, seg, (uint16_t)(off + 1u + i));
        }
        buf[n] = '\0';
    }
    return len;
}

void pr_tp_write_pstr(pr_vm *vm, uint16_t seg, uint16_t off, uint8_t max_len, const char *str, size_t len)
{
    uint8_t actual = (len > max_len) ? max_len : (uint8_t)len;
    uint8_t i;
    pr_vm_wr8(vm, seg, off, actual);
    for (i = 0u; i < actual; ++i) {
        pr_vm_wr8(vm, seg, (uint16_t)(off + 1u + i), (uint8_t)str[i]);
    }
}
