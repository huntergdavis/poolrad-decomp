#include "poolrad/batch7a_vm.h"

/* RES_0899_0104: canonical_seg=0x0899 entry=0x0104 reachable_end=0x0122 (30 code B, 30 bound B) */
pr_vm_status pr_vm_body_res_0899_0104(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0104u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0107u; break;
        case 0x0107u:
            vm->cpu.ip = 0x0107u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x010Au; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            pc = 0x011Eu; break;
        case 0x011Eu:
            vm->cpu.ip = 0x011Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0120u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0121u; break;
        case 0x0121u:
            vm->cpu.ip = 0x0121u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0899_0104(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0899u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0899_0104(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
