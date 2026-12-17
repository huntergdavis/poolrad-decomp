#include "poolrad/batch16d_vm.h"

/* OVL_0086_2E02: canonical_seg=0x0086 entry=0x2E02 reachable_end=0x2E43 (65 code B, 75 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2e02(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2E02u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2E02u:
            vm->cpu.ip = 0x2E02u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2E03u; break;
        case 0x2E03u:
            vm->cpu.ip = 0x2E03u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2E05u; break;
        case 0x2E05u:
            vm->cpu.ip = 0x2E05u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x2E08u; break;
        case 0x2E08u:
            vm->cpu.ip = 0x2E08u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2E0Cu; break;
        case 0x2E0Cu:
            vm->cpu.ip = 0x2E0Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2E10u; break;
        case 0x2E10u:
            vm->cpu.ip = 0x2E10u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Au));
            pc = 0x2E12u; break;
        case 0x2E12u:
            vm->cpu.ip = 0x2E12u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E13u; break;
        case 0x2E13u:
            vm->cpu.ip = 0x2E13u;
            st = pr_vm_call_far(vm, 0x2E18u, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E18u:
            vm->cpu.ip = 0x2E18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2E1Au; break;
        case 0x2E1Au:
            vm->cpu.ip = 0x2E1Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2E3Fu : 0x2E1Cu; break;
        case 0x2E1Cu:
            vm->cpu.ip = 0x2E1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2E1Fu; break;
        case 0x2E1Fu:
            vm->cpu.ip = 0x2E1Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E20u; break;
        case 0x2E20u:
            vm->cpu.ip = 0x2E20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2E22u; break;
        case 0x2E22u:
            vm->cpu.ip = 0x2E22u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E23u; break;
        case 0x2E23u:
            vm->cpu.ip = 0x2E23u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2E25u; break;
        case 0x2E25u:
            vm->cpu.ip = 0x2E25u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E26u; break;
        case 0x2E26u:
            vm->cpu.ip = 0x2E26u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2E28u; break;
        case 0x2E28u:
            vm->cpu.ip = 0x2E28u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E29u; break;
        case 0x2E29u:
            vm->cpu.ip = 0x2E29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2E2Bu; break;
        case 0x2E2Bu:
            vm->cpu.ip = 0x2E2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E2Cu; break;
        case 0x2E2Cu:
            vm->cpu.ip = 0x2E2Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x2E2Fu; break;
        case 0x2E2Fu:
            vm->cpu.ip = 0x2E2Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2E30u; break;
        case 0x2E30u:
            vm->cpu.ip = 0x2E30u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E31u; break;
        case 0x2E31u:
            vm->cpu.ip = 0x2E31u;
            vm->cpu.di = (uint16_t)(0x2DF8u);
            pc = 0x2E34u; break;
        case 0x2E34u:
            vm->cpu.ip = 0x2E34u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E35u; break;
        case 0x2E35u:
            vm->cpu.ip = 0x2E35u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E36u; break;
        case 0x2E36u:
            vm->cpu.ip = 0x2E36u;
            st = pr_vm_call_far(vm, 0x2E3Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E3Bu:
            vm->cpu.ip = 0x2E3Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E3Cu; break;
        case 0x2E3Cu:
            vm->cpu.ip = 0x2E3Cu;
            st = pr_vm_call_near(vm, 0x2E3Fu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E3Fu:
            vm->cpu.ip = 0x2E3Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2E41u; break;
        case 0x2E41u:
            vm->cpu.ip = 0x2E41u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2E42u; break;
        case 0x2E42u:
            vm->cpu.ip = 0x2E42u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2e02(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_2e02(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
