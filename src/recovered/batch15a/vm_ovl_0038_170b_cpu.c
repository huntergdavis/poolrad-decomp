#include "poolrad/batch15a_vm.h"

/* OVL_0038_170B: canonical_seg=0x0038 entry=0x170B reachable_end=0x171F (20 code B, 20 bound B) */
pr_vm_status pr_vm_body_ovl_0038_170b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x170Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x170Bu:
            vm->cpu.ip = 0x170Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x170Cu; break;
        case 0x170Cu:
            vm->cpu.ip = 0x170Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x170Eu; break;
        case 0x170Eu:
            vm->cpu.ip = 0x170Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1711u; break;
        case 0x1711u:
            vm->cpu.ip = 0x1711u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1714u; break;
        case 0x1714u:
            vm->cpu.ip = 0x1714u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFEu));
            pc = 0x1716u; break;
        case 0x1716u:
            vm->cpu.ip = 0x1716u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1717u; break;
        case 0x1717u:
            vm->cpu.ip = 0x1717u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1718u; break;
        case 0x1718u:
            vm->cpu.ip = 0x1718u;
            st = pr_vm_call_near(vm, 0x171Bu, 0x1545u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x171Bu:
            vm->cpu.ip = 0x171Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x171Cu; break;
        case 0x171Cu:
            vm->cpu.ip = 0x171Cu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_170b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_170b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
