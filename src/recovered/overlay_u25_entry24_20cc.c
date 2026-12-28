/* SUPERSEDED for OVL_0025_20CC by src/game/encounters/show_ecl_damage_notice_and_forward_amount.c; kept for its own tests and audits. */ #include "poolrad/recovered/overlay_u25_entry24_20cc.h"

enum {
    RECORD = 6, AMOUNT = 10,
    WORK_STRING = -0x206, PROMPT_STRING = -0x129,
    DID_PROMPT = -0x106, NUMBER_STRING = -0x105, MESSAGE = -0x101,
    RECORD_TYPE = 0x010C, RECORD_LIMIT = 0x011B,
    TEXT_COLUMN = 0x5E24, TEXT_ROW = 0x5E25,
    DISPLAY_PTR_OFF = 0x5D92, DISPLAY_PTR_SEG = 0x5D94,
    SYSTEM = 0x0AF8, STR = 0x1366, STRLOAD = 0x0B0B, STRCAT = 0x0B98, STRSTORE = 0x0B25
};

static uint16_t frame(const pr_vm *vm, int displacement)
{
    return (uint16_t)(vm->cpu.bp + displacement);
}

static uint16_t word_arg(pr_vm *vm, int displacement)
{
    return pr_vm_rd16(vm, vm->cpu.ss, frame(vm, displacement));
}

static uint8_t byte_arg(pr_vm *vm, int displacement)
{
    return pr_vm_rd8(vm, vm->cpu.ss, frame(vm, displacement));
}

static void set_local8(pr_vm *vm, int displacement, uint8_t value)
{
    pr_vm_wr8(vm, vm->cpu.ss, frame(vm, displacement), value);
}

static void load_record(pr_vm *vm)
{
    vm->cpu.di = pr_vm_les(vm, vm->cpu.ss, frame(vm, RECORD));
}

static uint8_t record_byte(pr_vm *vm, uint16_t off)
{
    return pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + off));
}

static void push_byte(pr_vm *vm, uint8_t byte)
{
    pr_cpu_set_al(&vm->cpu, byte);
    pr_vm_push16(vm, vm->cpu.ax);
}

static void push_local(pr_vm *vm, int displacement)
{
    vm->cpu.di = frame(vm, displacement);
    pr_vm_push16(vm, vm->cpu.ss);
    pr_vm_push16(vm, vm->cpu.di);
}

static void push_literal(pr_vm *vm, uint16_t off)
{
    vm->cpu.di = off;
    pr_vm_push16(vm, vm->cpu.cs);
    pr_vm_push16(vm, vm->cpu.di);
}

static pr_vm_status call_far(pr_vm *vm, uint16_t site, uint16_t seg, uint16_t off)
{
    vm->cpu.ip = site;
    return pr_vm_call_far(vm, (uint16_t)(site + 5u), seg, off);
}

static pr_vm_status call_system(pr_vm *vm, uint16_t site, uint16_t off)
{
    return call_far(vm, site, SYSTEM, off);
}

static pr_vm_status load_literal(pr_vm *vm, uint16_t site, int local, uint16_t text)
{
    push_local(vm, local);
    push_literal(vm, text);
    return call_system(vm, site, STRLOAD);
}

static pr_vm_status append_literal(pr_vm *vm, uint16_t site, uint16_t text)
{
    push_literal(vm, text);
    return call_system(vm, site, STRCAT);
}

static pr_vm_status format_amount(pr_vm *vm)
{
    pr_cpu *c = &vm->cpu;
    c->ax = word_arg(vm, AMOUNT);
    c->dx = pr_vm_xor16(vm, c->dx, c->dx);
    pr_vm_push16(vm, c->dx);
    pr_vm_push16(vm, c->ax);
    c->ax = pr_vm_xor16(vm, c->ax, c->ax);
    pr_vm_push16(vm, c->ax);
    push_local(vm, NUMBER_STRING);
    c->ax = 3;
    pr_vm_push16(vm, c->ax);
    return call_system(vm, 0x20FA, STR);
}

static pr_vm_status build_message(pr_vm *vm)
{
    pr_cpu *c = &vm->cpu;
    pr_vm_status st;

    load_record(vm);
    pr_cpu_set_al(c, record_byte(vm, RECORD_LIMIT));
    uint8_t ah = pr_cpu_ah(c);
    pr_cpu_set_ah(c, pr_vm_xor8(vm, ah, ah));
    c->ax = pr_vm_add16(vm, c->ax, 10);
    pr_vm_cmp16(vm, c->ax, word_arg(vm, AMOUNT));
    const int include_amount = pr_cc_ae(c);

    /* StrLoad and successive StrCat calls keep WORK_STRING on the stack;
     * StrStore consumes that pointer with the message pointer and limit. */
    st = load_literal(vm, include_amount ? 0x2151 : 0x211C, WORK_STRING, 0x207E);
    if (st != PR_VM_OK)
        return st;
    load_record(vm);
    pr_vm_push16(vm, c->es);
    pr_vm_push16(vm, c->di);
    st = call_system(vm, include_amount ? 0x215B : 0x2126, STRCAT);
    if (st != PR_VM_OK)
        return st;
    if (include_amount) {
        st = append_literal(vm, 0x2165, 0x2089);
        if (st != PR_VM_OK)
            return st;
        push_local(vm, NUMBER_STRING);
        st = call_system(vm, 0x2170, STRCAT);
        if (st != PR_VM_OK)
            return st;
        st = append_literal(vm, 0x217A, 0x2096);
    } else {
        st = append_literal(vm, 0x2130, 0x2081);
    }
    if (st != PR_VM_OK)
        return st;
    push_local(vm, MESSAGE);
    c->ax = 0xFF;
    pr_vm_push16(vm, c->ax);
    return call_system(vm, include_amount ? 0x2189 : 0x213F, STRSTORE);
}

static pr_vm_status prompt_if_needed(pr_vm *vm)
{
    pr_cpu *c = &vm->cpu;
    pr_vm_status st;
    pr_vm_cmp8(vm, pr_vm_rd8(vm, c->ds, TEXT_ROW), 0x16);
    if (pr_cc_be(c)) {
        set_local8(vm, DID_PROMPT, 0);
        return PR_VM_OK;
    }

    pr_vm_wr8(vm, c->ds, TEXT_ROW, 0x11);
    set_local8(vm, DID_PROMPT, 1);
    push_byte(vm, 0x0F);
    st = load_literal(vm, 0x21AD, PROMPT_STRING, 0x20A9);
    if (st != PR_VM_OK)
        return st;
    return call_far(vm, 0x21B2, 0x0709, 0x0BF5);
}

static pr_vm_status display_and_update(pr_vm *vm)
{
    pr_vm_status st;
    pr_vm_wr8(vm, vm->cpu.ds, TEXT_COLUMN, 0x26);
    push_byte(vm, 1);
    push_byte(vm, 0x11);
    push_byte(vm, 0x26);
    push_byte(vm, 0x16);
    push_byte(vm, 0x0F);
    push_byte(vm, byte_arg(vm, DID_PROMPT));
    push_local(vm, MESSAGE);
    st = call_far(vm, 0x21DD, 0x0709, 0x0768);
    if (st != PR_VM_OK)
        return st;

    pr_vm_push16(vm, word_arg(vm, RECORD + 2));
    pr_vm_push16(vm, word_arg(vm, RECORD));
    push_byte(vm, byte_arg(vm, AMOUNT));
    st = call_far(vm, 0x21EC, 0x00BA, 0x2228);
    if (st != PR_VM_OK)
        return st;

    push_byte(vm, 0x11);
    push_byte(vm, 1);
    push_byte(vm, 0x26);
    push_byte(vm, 0x0F);
    st = call_far(vm, 0x21FD, 0x0709, 0x0DD3);
    if (st != PR_VM_OK)
        return st;

    pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, DISPLAY_PTR_SEG));
    pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, DISPLAY_PTR_OFF));
    return call_far(vm, 0x220A, 0x00BA, 0x0767);
}

pr_vm_status pr_u25_entry24_20cc(pr_vm *vm)
{
    const pr_bus *bus = vm ? vm->bus : NULL;
    if (!bus || !bus->ram)
        return PR_VM_ERR_ARG;

    pr_vm_status st;
    pr_tp_enter(vm, 0x206);
    load_record(vm);
    pr_vm_cmp8(vm, record_byte(vm, RECORD_TYPE), 6);
    if (!pr_cc_e(&vm->cpu)) {
        set_local8(vm, DID_PROMPT, 0);
        st = format_amount(vm);
        if (st != PR_VM_OK)
            return st;
        st = build_message(vm);
        if (st != PR_VM_OK)
            return st;
        st = prompt_if_needed(vm);
        if (st != PR_VM_OK)
            return st;
        st = display_and_update(vm);
        if (st != PR_VM_OK)
            return st;
    }
    pr_tp_leave_retf(vm, 6);
    return PR_VM_OK;
}
