#include "poolrad/recovered/batch4b_vm.h"

/* OVL_03C6_12FB: canonical_seg=0x03C6 entry=0x12FB reachable_end=0x1300 (5 code B, 5 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_12fb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x12FBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x12FBu:
            vm->cpu.ip = 0x12FBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x12FCu; break;
        case 0x12FCu:
            vm->cpu.ip = 0x12FCu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x12FEu; break;
        case 0x12FEu:
            vm->cpu.ip = 0x12FEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x12FFu; break;
        case 0x12FFu:
            vm->cpu.ip = 0x12FFu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_12fb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c6_12fb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
