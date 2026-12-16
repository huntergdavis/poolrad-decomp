#include "poolrad/recovered/batch4a_vm.h"

/* OVL_03BD_05F3: canonical_seg=0x03BD entry=0x05F3 reachable_end=0x05FD (10 code B, 10 bound B) */
pr_vm_status pr_vm_body_ovl_03bd_05f3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x05F3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x05F4u; break;
        case 0x05F4u:
            vm->cpu.ip = 0x05F4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x05F6u; break;
        case 0x05F6u:
            vm->cpu.ip = 0x05F6u;
            st = pr_vm_call_far(vm, 0x05FBu, 0x0464u, 0x1B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x05FCu; break;
        case 0x05FCu:
            vm->cpu.ip = 0x05FCu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03bd_05f3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03BDu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03bd_05f3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
