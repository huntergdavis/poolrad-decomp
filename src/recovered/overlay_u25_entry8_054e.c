#include "poolrad/recovered/overlay_u25_entry8_054e.h"

enum {
    STATE_PTR = 6, ENTRY_MODE = 10, SECONDARY_ARG = 12, PRIMARY_ARG = 14,
    DISPLAY_ARG = -9, PRIMARY_TEXT = -15, SECONDARY_TEXT = -13,
    DISPLAY_MODE = 0x49FA, SECONDARY_ENABLE = 0x49F6,
    RECORD_PTR = 0x49D6, RECORD_VALUE = 0x05C2,
    REFRESH_PENDING = 0x6AAC, DISPLAY_RECORD = 0x6ABE,
    DISPLAY_PTR_OFF = 0x6AC4, DISPLAY_PTR_SEG = 0x6AC6,
    SECONDARY_DIRTY = 0x84E0, SECONDARY_STATUS = 0x84E1,
    PRIMARY_DIRTY = 0x84E3, SECONDARY_LOCK = 0x84E9, LAST_VALUE = 0x84EA
};

static uint16_t frame(const pr_vm *vm, int displacement)
{
    return (uint16_t)(vm->cpu.bp + displacement);
}

static uint8_t local8(pr_vm *vm, int displacement)
{
    return pr_vm_rd8(vm, vm->cpu.ss, frame(vm, displacement));
}

static uint8_t data8(pr_vm *vm, uint16_t off)
{
    return pr_vm_rd8(vm, vm->cpu.ds, off);
}

static void set_data8(pr_vm *vm, uint16_t off, uint8_t value)
{
    pr_vm_wr8(vm, vm->cpu.ds, off, value);
}

static void load_state_pointer(pr_vm *vm)
{
    vm->cpu.di = pr_vm_les(vm, vm->cpu.ss, frame(vm, STATE_PTR));
}

static void load_record_pointer(pr_vm *vm)
{
    vm->cpu.di = pr_vm_les(vm, vm->cpu.ds, RECORD_PTR);
}

static uint16_t di_at(const pr_vm *vm, uint16_t displacement)
{
    return (uint16_t)(vm->cpu.di + displacement);
}

static uint8_t pointed8(pr_vm *vm, uint16_t displacement)
{
    return pr_vm_rd8(vm, vm->cpu.es, di_at(vm, displacement));
}

static void set_state_byte(pr_vm *vm, uint16_t displacement)
{
    load_state_pointer(vm);
    pr_vm_wr8(vm, vm->cpu.es, di_at(vm, displacement), 1);
}

static int equal8(pr_vm *vm, uint8_t value, uint8_t expected)
{
    pr_vm_cmp8(vm, value, expected);
    return value == expected;
}

static int equal16(pr_vm *vm, uint16_t value, uint16_t expected)
{
    pr_vm_cmp16(vm, value, expected);
    return value == expected;
}

static void clear_ah_with_flags(pr_vm *vm)
{
    uint8_t ah = pr_cpu_ah(&vm->cpu);
    pr_cpu_set_ah(&vm->cpu, pr_vm_xor8(vm, ah, ah));
}

static pr_vm_status call_far(pr_vm *vm, uint16_t site, uint16_t seg, uint16_t off)
{
    vm->cpu.ip = site;
    return pr_vm_call_far(vm, (uint16_t)(site + 5), seg, off);
}

static pr_vm_status refresh(pr_vm *vm, uint16_t site)
{
    return call_far(vm, site, 0x03CA, 0x0025);
}

static pr_vm_status load_text(pr_vm *vm, uint16_t site, int local, uint16_t text)
{
    pr_cpu *c = &vm->cpu;
    c->di = frame(vm, local);
    pr_vm_push16(vm, c->ss);
    pr_vm_push16(vm, c->di);
    c->di = text;
    pr_vm_push16(vm, c->cs);
    pr_vm_push16(vm, c->di);
    return call_far(vm, site, 0x0AF8, 0x0B0B);
}

/* Every byte argument is passed by setting AL and pushing all of AX. */
static void push_byte(pr_vm *vm, uint8_t byte)
{
    pr_cpu_set_al(&vm->cpu, byte);
    pr_vm_push16(vm, vm->cpu.ax);
}

static void push_display_pointer(pr_vm *vm)
{
    vm->cpu.di = DISPLAY_RECORD;
    pr_vm_push16(vm, vm->cpu.ds);
    pr_vm_push16(vm, vm->cpu.di);
}

static pr_vm_status prepare_display(pr_vm *vm, uint16_t site, int arg, uint8_t channel)
{
    push_byte(vm, local8(vm, arg));
    push_byte(vm, channel);
    push_display_pointer(vm);
    return call_far(vm, site, 0x03D0, 0x002A);
}

static pr_vm_status update_primary(pr_vm *vm)
{
    pr_vm_status st;
    load_state_pointer(vm);
    if (!equal8(vm, pointed8(vm, 1), 0))
        return PR_VM_OK;

    load_state_pointer(vm);
    if (equal8(vm, pointed8(vm, 0), 0)) {
        if (!equal8(vm, data8(vm, REFRESH_PENDING), 0)) {
            set_data8(vm, REFRESH_PENDING, 0);
            st = refresh(vm, 0x0594);
            if (st != PR_VM_OK)
                return st;
        }
        st = load_text(vm, 0x05A3, PRIMARY_TEXT, 0x0544);
        if (st != PR_VM_OK)
            return st;
        st = prepare_display(vm, 0x05B4, PRIMARY_ARG, 1);
        if (st != PR_VM_OK)
            return st;
        set_state_byte(vm, 0);
        set_data8(vm, PRIMARY_DIRTY, 1);
    }

    const int mode_one = equal8(vm, data8(vm, DISPLAY_MODE), 1);
    push_byte(vm, mode_one ? local8(vm, DISPLAY_ARG) : 2);
    push_display_pointer(vm);
    return call_far(vm, mode_one ? 0x05D5 : 0x05E4, 0x03D0, 0x0043);
}

static pr_vm_status update_secondary(pr_vm *vm)
{
    pr_cpu *c = &vm->cpu;
    pr_vm_status st;
    load_state_pointer(vm);
    if (!equal8(vm, pointed8(vm, 1), 0)) {
        pr_cpu_set_al(c, data8(vm, LAST_VALUE));
        clear_ah_with_flags(vm);
        load_record_pointer(vm);
        if (equal16(vm, c->ax, pr_vm_rd16(vm, c->es, di_at(vm, RECORD_VALUE))))
            return PR_VM_OK;
    }
    if (!equal8(vm, local8(vm, ENTRY_MODE), 0) ||
        !equal8(vm, data8(vm, DISPLAY_MODE), 1) ||
        (!equal8(vm, data8(vm, SECONDARY_LOCK), 0) &&
         equal8(vm, data8(vm, SECONDARY_ENABLE), 0)))
        return PR_VM_OK;

    load_record_pointer(vm);
    pr_cpu_set_al(c, pointed8(vm, RECORD_VALUE));
    set_data8(vm, LAST_VALUE, pr_cpu_al(c));
    set_data8(vm, SECONDARY_DIRTY, 1);

    /* Reload after the stores: these are live segment:offset operands. */
    load_record_pointer(vm);
    if (equal16(vm, pr_vm_rd16(vm, c->es, di_at(vm, RECORD_VALUE)), 0x00FF)) {
        st = load_text(vm, 0x0652, SECONDARY_TEXT, 0x054A);
        if (st != PR_VM_OK)
            return st;
        st = prepare_display(vm, 0x0663, SECONDARY_ARG, 0);
        if (st != PR_VM_OK)
            return st;
        set_state_byte(vm, 1);
        c->ax = 3;
        pr_vm_push16(vm, c->ax);
        pr_vm_push16(vm, c->ax);
        push_byte(vm, 1);
        pr_vm_push16(vm, pr_vm_rd16(vm, c->ds, DISPLAY_PTR_SEG));
        pr_vm_push16(vm, pr_vm_rd16(vm, c->ds, DISPLAY_PTR_OFF));
        return call_far(vm, 0x0683, 0x03D0, 0x0025);
    }

    load_record_pointer(vm);
    push_byte(vm, pointed8(vm, RECORD_VALUE));
    push_byte(vm, local8(vm, SECONDARY_ARG));
    pr_vm_push16(vm, c->cs);
    c->ip = 0x0699;
    st = pr_vm_call_near(vm, 0x069C, 0x0511);
    if (st != PR_VM_OK)
        return st;
    set_state_byte(vm, 1);
    set_data8(vm, SECONDARY_STATUS, 0);
    return PR_VM_OK;
}

pr_vm_status pr_u25_entry8_054e(pr_vm *vm)
{
    const pr_bus *bus = vm ? vm->bus : NULL;
    if (!bus || !bus->ram)
        return PR_VM_ERR_ARG;

    pr_cpu *c = &vm->cpu;
    pr_vm_status st;
    pr_tp_enter(vm, 16);

    load_state_pointer(vm);
    if (equal8(vm, pointed8(vm, 1), 0)) {
        load_state_pointer(vm);
        if (!equal8(vm, pointed8(vm, 0), 0)) {
            st = refresh(vm, 0x0567);
            if (st != PR_VM_OK)
                return st;
        }
    }

    pr_cpu_set_al(c, local8(vm, ENTRY_MODE));
    clear_ah_with_flags(vm);
    c->ax = pr_vm_inc16(vm, c->ax);
    pr_vm_wr8(vm, c->ss, frame(vm, DISPLAY_ARG), pr_cpu_al(c));

    st = update_primary(vm);
    if (st != PR_VM_OK)
        return st;
    st = update_secondary(vm);
    if (st != PR_VM_OK)
        return st;
    pr_tp_leave_retf(vm, 10);
    return PR_VM_OK;
}
