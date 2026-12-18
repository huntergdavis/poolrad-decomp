#include "poolrad/recovered/overlay_u25_entry18_1a6f.h"

enum {
    MODE = 6, WALK_RECORD = -4, NEW_RECORD = -8, TEMPLATE = -12,
    AUX_SOURCE = -16, PREVIOUS_AUX = -20, CAPTION = -29,
    CURRENT_RECORD_PTR = 0x49D6, TEMPLATE_PTR = 0x5D92, RECORD_LIST_PTR = 0x5D96,
    DISPLAY_VALUE = 0x6F83, DIRTY = 0x84D4,
    MODE_FIELD = 0x05CC, RECORD_NEXT = 0x0104, RECORD_MARK = 0x010D,
    RECORD_AUX = 0x00C8, AUX_NEXT = 0x002A,
    RECORD_SIZE = 0x011D, AUX_SIZE = 0x003F,
    SYSTEM = 0x0AF8, STRCMP = 0x0C10, STRLOAD = 0x0B0B, STRSTORE = 0x0B25,
    GETMEM = 0x023F, MOVE = 0x0A3F
};

static uint16_t frame(const pr_vm *vm, int displacement)
{
    return (uint16_t)(vm->cpu.bp + displacement);
}

/* Far pairs in memory are offset followed by segment, live in AX:DX here. */
static void read_pair(pr_vm *vm, uint16_t seg, uint16_t off)
{
    vm->cpu.ax = pr_vm_rd16(vm, seg, off);
    vm->cpu.dx = pr_vm_rd16(vm, seg, (uint16_t)(off + 2u));
}

static void write_pair(pr_vm *vm, uint16_t seg, uint16_t off)
{
    pr_vm_wr16(vm, seg, off, vm->cpu.ax);
    pr_vm_wr16(vm, seg, (uint16_t)(off + 2u), vm->cpu.dx);
}

static int pair_is_zero(pr_vm *vm, uint16_t seg, uint16_t off)
{
    pr_cpu *c = &vm->cpu;
    c->ax = pr_vm_rd16(vm, seg, off);
    c->ax = pr_vm_or16(vm, c->ax, pr_vm_rd16(vm, seg, (uint16_t)(off + 2u)));
    return pr_cc_e(c);
}

static uint16_t di_at(const pr_vm *vm, uint16_t off)
{
    return (uint16_t)(vm->cpu.di + off);
}

static void read_local_pair(pr_vm *vm, int local)
{
    read_pair(vm, vm->cpu.ss, frame(vm, local));
}

static void write_local_pair(pr_vm *vm, int local)
{
    write_pair(vm, vm->cpu.ss, frame(vm, local));
}

static void load_local_pointer(pr_vm *vm, int local)
{
    vm->cpu.di = pr_vm_les(vm, vm->cpu.ss, frame(vm, local));
}

static void load_indirect_pointer(pr_vm *vm, uint16_t field)
{
    vm->cpu.di = pr_vm_les(vm, vm->cpu.es, di_at(vm, field));
}

static void read_field_pair(pr_vm *vm, uint16_t field)
{
    read_pair(vm, vm->cpu.es, di_at(vm, field));
}

static void write_field_pair(pr_vm *vm, uint16_t field)
{
    write_pair(vm, vm->cpu.es, di_at(vm, field));
}

static void clear_field_pair(pr_vm *vm, uint16_t field)
{
    pr_cpu *c = &vm->cpu;
    c->ax = pr_vm_xor16(vm, c->ax, c->ax);
    pr_vm_wr16(vm, c->es, di_at(vm, field), c->ax);
    pr_vm_wr16(vm, c->es, di_at(vm, (uint16_t)(field + 2u)), c->ax);
}

static void write_record_byte(pr_vm *vm, int local, uint16_t field, uint8_t value)
{
    load_local_pointer(vm, local);
    pr_vm_wr8(vm, vm->cpu.es, di_at(vm, field), value);
}

static void push_pointed(pr_vm *vm)
{
    pr_vm_push16(vm, vm->cpu.es);
    pr_vm_push16(vm, vm->cpu.di);
}

static void push_local_pointer(pr_vm *vm, int local)
{
    load_local_pointer(vm, local);
    push_pointed(vm);
}

static void push_cs_literal(pr_vm *vm, uint16_t off)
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

static pr_vm_status call_getmem(pr_vm *vm, uint16_t site, uint16_t size)
{
    vm->cpu.ax = size;
    pr_vm_push16(vm, vm->cpu.ax);
    return call_system(vm, site, GETMEM);
}

static pr_vm_status call_move(pr_vm *vm, uint16_t site, uint16_t size)
{
    vm->cpu.ax = size;
    pr_vm_push16(vm, vm->cpu.ax);
    return call_system(vm, site, MOVE);
}

static pr_vm_status loop_tick(pr_vm *vm, uint16_t site)
{
    vm->cpu.ip = site;
    return pr_vm_tick(vm, 1u);
}

static pr_vm_status mark_records(pr_vm *vm)
{
    pr_vm_status st;
    for (;;) {
        st = loop_tick(vm, 0x1AA1);
        if (st != PR_VM_OK)
            return st;
        if (pair_is_zero(vm, vm->cpu.ss, frame(vm, WALK_RECORD)))
            return PR_VM_OK;

        push_local_pointer(vm, WALK_RECORD);
        push_local_pointer(vm, TEMPLATE);
        st = call_system(vm, 0x1AB3, STRCMP);
        if (st != PR_VM_OK)
            return st;
        if (!pr_cc_e(&vm->cpu))
            write_record_byte(vm, WALK_RECORD, RECORD_MARK, 0);
        load_local_pointer(vm, WALK_RECORD);
        read_field_pair(vm, RECORD_NEXT);
        write_local_pair(vm, WALK_RECORD);
    }
}

static pr_vm_status append_record(pr_vm *vm)
{
    pr_cpu *c = &vm->cpu;
    pr_vm_status st;

    c->di = frame(vm, CAPTION);
    pr_vm_push16(vm, c->ss);
    pr_vm_push16(vm, c->di);
    push_cs_literal(vm, 0x1A65);
    st = call_system(vm, 0x1AEB, STRLOAD);
    if (st != PR_VM_OK)
        return st;
    /* StrLoad retains its destination pointer as the first overlay argument. */
    pr_cpu_set_al(c, 0x0B);
    pr_vm_push16(vm, c->ax);
    pr_cpu_set_al(c, pr_vm_rd8(vm, c->ds, DISPLAY_VALUE));
    pr_vm_push16(vm, c->ax);
    st = call_far(vm, 0x1AF7, 0x03E9, 0x0034);
    if (st != PR_VM_OK)
        return st;

    /* The overlay may have changed the list head. Follow it to the tail. */
    read_pair(vm, c->ds, RECORD_LIST_PTR);
    write_local_pair(vm, WALK_RECORD);
    for (;;) {
        st = loop_tick(vm, 0x1B09);
        if (st != PR_VM_OK)
            return st;
        load_local_pointer(vm, WALK_RECORD);
        if (pair_is_zero(vm, c->es, di_at(vm, RECORD_NEXT)))
            break;
        load_local_pointer(vm, WALK_RECORD);
        read_field_pair(vm, RECORD_NEXT);
        write_local_pair(vm, WALK_RECORD);
    }

    st = call_getmem(vm, 0x1B31, RECORD_SIZE);
    if (st != PR_VM_OK)
        return st;
    write_local_pair(vm, NEW_RECORD);
    push_local_pointer(vm, TEMPLATE);
    push_local_pointer(vm, NEW_RECORD);
    st = call_move(vm, 0x1B4A, RECORD_SIZE);
    if (st != PR_VM_OK)
        return st;
    write_record_byte(vm, NEW_RECORD, RECORD_MARK, 1);
    load_local_pointer(vm, NEW_RECORD);
    clear_field_pair(vm, RECORD_NEXT);

    push_cs_literal(vm, 0x1A6A);
    push_local_pointer(vm, NEW_RECORD);
    c->ax = 0x0F;
    pr_vm_push16(vm, c->ax);
    st = call_system(vm, 0x1B75, STRSTORE);
    if (st != PR_VM_OK)
        return st;
    write_record_byte(vm, NEW_RECORD, 0x010F, 1);
    write_record_byte(vm, NEW_RECORD, 0x010E, 1);
    write_record_byte(vm, NEW_RECORD, 0x0084, 0xB2);
    pr_cpu_set_al(c, pr_vm_rd8(vm, c->ds, DISPLAY_VALUE));
    write_record_byte(vm, NEW_RECORD, 0x00BF, pr_cpu_al(c));

    load_local_pointer(vm, NEW_RECORD);
    clear_field_pair(vm, 0x007F);
    load_local_pointer(vm, NEW_RECORD);
    clear_field_pair(vm, RECORD_AUX);

    read_local_pair(vm, NEW_RECORD);
    load_local_pointer(vm, WALK_RECORD);
    write_field_pair(vm, RECORD_NEXT);
    load_local_pointer(vm, WALK_RECORD);
    read_field_pair(vm, RECORD_NEXT);
    write_local_pair(vm, WALK_RECORD);
    return PR_VM_OK;
}

static pr_vm_status copy_auxiliary_records(pr_vm *vm)
{
    pr_cpu *c = &vm->cpu;
    pr_vm_status st;
    load_local_pointer(vm, TEMPLATE);
    read_field_pair(vm, RECORD_AUX);
    write_local_pair(vm, AUX_SOURCE);
    for (;;) {
        st = loop_tick(vm, 0x1BF6);
        if (st != PR_VM_OK)
            return st;
        if (pair_is_zero(vm, c->ss, frame(vm, AUX_SOURCE)))
            return PR_VM_OK;

        load_local_pointer(vm, WALK_RECORD);
        const int has_previous = !pair_is_zero(vm, c->es, di_at(vm, RECORD_AUX));
        if (has_previous) {
            load_local_pointer(vm, WALK_RECORD);
            read_field_pair(vm, RECORD_AUX);
            write_local_pair(vm, PREVIOUS_AUX);
        }
        st = call_getmem(vm, has_previous ? 0x1C69 : 0x1C14, AUX_SIZE);
        if (st != PR_VM_OK)
            return st;
        load_local_pointer(vm, WALK_RECORD);
        write_field_pair(vm, RECORD_AUX);

        push_local_pointer(vm, AUX_SOURCE);
        load_local_pointer(vm, WALK_RECORD);
        load_indirect_pointer(vm, RECORD_AUX);
        push_pointed(vm);
        st = call_move(vm, has_previous ? 0x1C8E : 0x1C39, AUX_SIZE);
        if (st != PR_VM_OK)
            return st;

        /* Prepend each copy, reversing the auxiliary chain. */
        if (has_previous)
            read_local_pair(vm, PREVIOUS_AUX);
        load_local_pointer(vm, WALK_RECORD);
        load_indirect_pointer(vm, RECORD_AUX);
        if (has_previous)
            write_field_pair(vm, AUX_NEXT);
        else
            clear_field_pair(vm, AUX_NEXT);

        load_local_pointer(vm, AUX_SOURCE);
        read_field_pair(vm, AUX_NEXT);
        write_local_pair(vm, AUX_SOURCE);
    }
}

pr_vm_status pr_u25_entry18_1a6f(pr_vm *vm)
{
    const pr_bus *bus = vm ? vm->bus : NULL;
    if (!bus || !bus->ram)
        return PR_VM_ERR_ARG;

    pr_cpu *c = &vm->cpu;
    pr_vm_status st;
    pr_tp_enter(vm, 0x1E);
    pr_vm_wr8(vm, c->ds, DIRTY, 1);
    pr_cpu_set_al(c, pr_vm_rd8(vm, c->ss, frame(vm, MODE)));
    pr_vm_cbw(vm);
    c->di = pr_vm_les(vm, c->ds, CURRENT_RECORD_PTR);
    pr_vm_wr16(vm, c->es, di_at(vm, MODE_FIELD), c->ax);

    read_pair(vm, c->ds, TEMPLATE_PTR);
    write_local_pair(vm, TEMPLATE);
    read_pair(vm, c->ds, RECORD_LIST_PTR);
    write_local_pair(vm, WALK_RECORD);
    st = mark_records(vm);
    if (st != PR_VM_OK)
        return st;

    pr_vm_cmp8(vm, pr_vm_rd8(vm, c->ss, frame(vm, MODE)), 0);
    if (!pr_cc_e(c)) {
        st = append_record(vm);
        if (st != PR_VM_OK)
            return st;
        st = copy_auxiliary_records(vm);
        if (st != PR_VM_OK)
            return st;
    }
    pr_tp_leave_retf(vm, 2);
    return PR_VM_OK;
}
