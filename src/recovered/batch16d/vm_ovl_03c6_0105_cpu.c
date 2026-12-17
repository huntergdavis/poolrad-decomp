#include "poolrad/batch16d_vm.h"

/* OVL_03C6_0105: canonical_seg=0x03C6 entry=0x0105 reachable_end=0x0127 (34 code B, 34 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_0105(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0105u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0106u; break;
        case 0x0106u:
            vm->cpu.ip = 0x0106u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0108u; break;
        case 0x0108u:
            vm->cpu.ip = 0x0108u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x010Bu; break;
        case 0x010Bu:
            vm->cpu.ip = 0x010Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0125u : 0x010Fu; break;
        case 0x010Fu:
            vm->cpu.ip = 0x010Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0111u; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0112u; break;
        case 0x0112u:
            vm->cpu.ip = 0x0112u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0114u; break;
        case 0x0114u:
            vm->cpu.ip = 0x0114u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0115u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            st = pr_vm_call_far(vm, 0x011Au, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x011Au:
            vm->cpu.ip = 0x011Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x011Cu; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x011Du; break;
        case 0x011Du:
            vm->cpu.ip = 0x011Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x011Fu; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0120u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            st = pr_vm_call_far(vm, 0x0125u, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0125u:
            vm->cpu.ip = 0x0125u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0126u; break;
        case 0x0126u:
            vm->cpu.ip = 0x0126u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_0105(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_03c6_0105(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
