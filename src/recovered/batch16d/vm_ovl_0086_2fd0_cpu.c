#include "poolrad/batch16d_vm.h"

/* OVL_0086_2FD0: canonical_seg=0x0086 entry=0x2FD0 reachable_end=0x301D (77 code B, 90 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2fd0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2FD0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2FD0u:
            vm->cpu.ip = 0x2FD0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2FD1u; break;
        case 0x2FD1u:
            vm->cpu.ip = 0x2FD1u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2FD3u; break;
        case 0x2FD3u:
            vm->cpu.ip = 0x2FD3u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x2FD6u; break;
        case 0x2FD6u:
            vm->cpu.ip = 0x2FD6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2FDAu; break;
        case 0x2FDAu:
            vm->cpu.ip = 0x2FDAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2FDEu; break;
        case 0x2FDEu:
            vm->cpu.ip = 0x2FDEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x2FE0u; break;
        case 0x2FE0u:
            vm->cpu.ip = 0x2FE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FE1u; break;
        case 0x2FE1u:
            vm->cpu.ip = 0x2FE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2FE3u; break;
        case 0x2FE3u:
            vm->cpu.ip = 0x2FE3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FE4u; break;
        case 0x2FE4u:
            vm->cpu.ip = 0x2FE4u;
            st = pr_vm_call_far(vm, 0x2FE9u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FE9u:
            vm->cpu.ip = 0x2FE9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2FEBu; break;
        case 0x2FEBu:
            vm->cpu.ip = 0x2FEBu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x2FECu; break;
        case 0x2FECu:
            vm->cpu.ip = 0x2FECu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x2FEDu; break;
        case 0x2FEDu:
            vm->cpu.ip = 0x2FEDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FEEu; break;
        case 0x2FEEu:
            vm->cpu.ip = 0x2FEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2FF0u; break;
        case 0x2FF0u:
            vm->cpu.ip = 0x2FF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FF1u; break;
        case 0x2FF1u:
            vm->cpu.ip = 0x2FF1u;
            st = pr_vm_call_far(vm, 0x2FF6u, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FF6u:
            vm->cpu.ip = 0x2FF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2FF8u; break;
        case 0x2FF8u:
            vm->cpu.ip = 0x2FF8u;
            pc = pr_cc_e(&vm->cpu) ? 0x3019u : 0x2FFAu; break;
        case 0x2FFAu:
            vm->cpu.ip = 0x2FFAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2FFEu; break;
        case 0x2FFEu:
            vm->cpu.ip = 0x2FFEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x3002u; break;
        case 0x3002u:
            vm->cpu.ip = 0x3002u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3004u; break;
        case 0x3004u:
            vm->cpu.ip = 0x3004u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3005u; break;
        case 0x3005u:
            vm->cpu.ip = 0x3005u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x3008u; break;
        case 0x3008u:
            vm->cpu.ip = 0x3008u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3009u; break;
        case 0x3009u:
            vm->cpu.ip = 0x3009u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x300Au; break;
        case 0x300Au:
            vm->cpu.ip = 0x300Au;
            vm->cpu.di = (uint16_t)(0x2FC6u);
            pc = 0x300Du; break;
        case 0x300Du:
            vm->cpu.ip = 0x300Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x300Eu; break;
        case 0x300Eu:
            vm->cpu.ip = 0x300Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x300Fu; break;
        case 0x300Fu:
            vm->cpu.ip = 0x300Fu;
            st = pr_vm_call_far(vm, 0x3014u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3014u:
            vm->cpu.ip = 0x3014u;
            st = pr_vm_call_far(vm, 0x3019u, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3019u:
            vm->cpu.ip = 0x3019u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x301Bu; break;
        case 0x301Bu:
            vm->cpu.ip = 0x301Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x301Cu; break;
        case 0x301Cu:
            vm->cpu.ip = 0x301Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2fd0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2fd0(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
