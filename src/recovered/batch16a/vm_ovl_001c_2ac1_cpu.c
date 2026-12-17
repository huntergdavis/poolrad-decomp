#include "poolrad/batch16a_vm.h"

/* OVL_001C_2AC1: canonical_seg=0x001C entry=0x2AC1 reachable_end=0x2AEB (42 code B, 42 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2ac1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2AC1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2AC1u:
            vm->cpu.ip = 0x2AC1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2AC2u; break;
        case 0x2AC2u:
            vm->cpu.ip = 0x2AC2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2AC4u; break;
        case 0x2AC4u:
            vm->cpu.ip = 0x2AC4u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x2AC7u; break;
        case 0x2AC7u:
            vm->cpu.ip = 0x2AC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2AC9u; break;
        case 0x2AC9u:
            vm->cpu.ip = 0x2AC9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2ACAu; break;
        case 0x2ACAu:
            vm->cpu.ip = 0x2ACAu;
            st = pr_vm_call_far(vm, 0x2ACFu, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ACFu:
            vm->cpu.ip = 0x2ACFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2AD2u; break;
        case 0x2AD2u:
            vm->cpu.ip = 0x2AD2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AD3u; break;
        case 0x2AD3u:
            vm->cpu.ip = 0x2AD3u;
            st = pr_vm_call_far(vm, 0x2AD8u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AD8u:
            vm->cpu.ip = 0x2AD8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2ADBu; break;
        case 0x2ADBu:
            vm->cpu.ip = 0x2ADBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2ADEu; break;
        case 0x2ADEu:
            vm->cpu.ip = 0x2ADEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2ADFu; break;
        case 0x2ADFu:
            vm->cpu.ip = 0x2ADFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2AE1u; break;
        case 0x2AE1u:
            vm->cpu.ip = 0x2AE1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AE2u; break;
        case 0x2AE2u:
            vm->cpu.ip = 0x2AE2u;
            st = pr_vm_call_far(vm, 0x2AE7u, 0x008Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AE7u:
            vm->cpu.ip = 0x2AE7u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2AE9u; break;
        case 0x2AE9u:
            vm->cpu.ip = 0x2AE9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2AEAu; break;
        case 0x2AEAu:
            vm->cpu.ip = 0x2AEAu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2ac1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_2ac1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
