#include "poolrad/batch10a_vm.h"

/* RES_0A40_02FD: canonical_seg=0x0A40 entry=0x02FD reachable_end=0x030F (18 code B, 52 bound B) */
pr_vm_status pr_vm_body_res_0a40_02fd(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02FDu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02FDu:
            vm->cpu.ip = 0x02FDu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x8501u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0302u; break;
        case 0x0302u:
            vm->cpu.ip = 0x0302u;
            pc = pr_cc_ne(&vm->cpu) ? 0x030Cu : 0x0304u; break;
        case 0x0304u:
            vm->cpu.ip = 0x0304u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            vm->cpu.ip = 0x0308u;
            st = pr_vm_int(vm, 0x16u);
            if (st != PR_VM_OK) return st;
            pc = 0x0308u; break;
        case 0x0308u:
            vm->cpu.ip = 0x0308u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x030Au; break;
        case 0x030Au:
            vm->cpu.ip = 0x030Au;
            pc = pr_cc_e(&vm->cpu) ? 0x030Eu : 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x030Eu; break;
        case 0x030Eu:
            vm->cpu.ip = 0x030Eu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0a40_02fd(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0A40u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0a40_02fd(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
