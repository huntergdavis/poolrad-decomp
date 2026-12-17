#include "poolrad/batch16d_vm.h"

/* OVL_03C6_00E3: canonical_seg=0x03C6 entry=0x00E3 reachable_end=0x0105 (34 code B, 34 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_00e3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x00E3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x00E3u:
            vm->cpu.ip = 0x00E3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x00E4u; break;
        case 0x00E4u:
            vm->cpu.ip = 0x00E4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x00E9u; break;
        case 0x00E9u:
            vm->cpu.ip = 0x00E9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0103u : 0x00EDu; break;
        case 0x00EDu:
            vm->cpu.ip = 0x00EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x00F2u; break;
        case 0x00F2u:
            vm->cpu.ip = 0x00F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            st = pr_vm_call_far(vm, 0x00F8u, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x00FAu; break;
        case 0x00FAu:
            vm->cpu.ip = 0x00FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00FDu; break;
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            st = pr_vm_call_far(vm, 0x0103u, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0104u; break;
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_00e3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_03c6_00e3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
