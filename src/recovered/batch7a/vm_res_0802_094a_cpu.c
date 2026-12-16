#include "poolrad/batch7a_vm.h"

/* RES_0802_094A: canonical_seg=0x0802 entry=0x094A reachable_end=0x095D (19 code B, 19 bound B) */
pr_vm_status pr_vm_body_res_0802_094a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x094Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x094Bu; break;
        case 0x094Bu:
            vm->cpu.ip = 0x094Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5377u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0953u; break;
        case 0x0953u:
            vm->cpu.ip = 0x0953u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0956u; break;
        case 0x0956u:
            vm->cpu.ip = 0x0956u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5376u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x095Au; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0802_094a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0802u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0802_094a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
