#include "poolrad/batch15a_vm.h"

/* OVL_0038_165D: canonical_seg=0x0038 entry=0x165D reachable_end=0x1671 (20 code B, 20 bound B) */
pr_vm_status pr_vm_body_ovl_0038_165d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x165Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x165Du:
            vm->cpu.ip = 0x165Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x165Eu; break;
        case 0x165Eu:
            vm->cpu.ip = 0x165Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1660u; break;
        case 0x1660u:
            vm->cpu.ip = 0x1660u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1663u; break;
        case 0x1663u:
            vm->cpu.ip = 0x1663u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1666u; break;
        case 0x1666u:
            vm->cpu.ip = 0x1666u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1668u; break;
        case 0x1668u:
            vm->cpu.ip = 0x1668u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1669u; break;
        case 0x1669u:
            vm->cpu.ip = 0x1669u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x166Au; break;
        case 0x166Au:
            vm->cpu.ip = 0x166Au;
            st = pr_vm_call_near(vm, 0x166Du, 0x1545u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x166Du:
            vm->cpu.ip = 0x166Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x166Eu; break;
        case 0x166Eu:
            vm->cpu.ip = 0x166Eu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_165d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_165d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
