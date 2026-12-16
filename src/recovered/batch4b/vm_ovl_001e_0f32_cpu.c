#include "poolrad/recovered/batch4b_vm.h"

/* OVL_001E_0F32: canonical_seg=0x001E entry=0x0F32 reachable_end=0x0F37 (5 code B, 5 bound B) */
pr_vm_status pr_vm_body_ovl_001e_0f32(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0F32u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0F32u:
            vm->cpu.ip = 0x0F32u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0F33u; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0F35u; break;
        case 0x0F35u:
            vm->cpu.ip = 0x0F35u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0F36u; break;
        case 0x0F36u:
            vm->cpu.ip = 0x0F36u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_0f32(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_0f32(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
