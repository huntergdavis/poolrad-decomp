#include "poolrad/recovered/batch5a_vm.h"

/* RPRO_08CB2: canonical_seg=0x08AE entry=0x01D2 reachable_end=0x01D7 (5 code B, 4522 bound B) */
pr_vm_status pr_vm_body_rpro_08cb2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x01D2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01D3u; break;
        case 0x01D3u:
            vm->cpu.ip = 0x01D3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x01D5u; break;
        case 0x01D5u:
            vm->cpu.ip = 0x01D5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x01D6u; break;
        case 0x01D6u:
            vm->cpu.ip = 0x01D6u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_rpro_08cb2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x08AEu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_rpro_08cb2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
