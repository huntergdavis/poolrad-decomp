#include "poolrad/batch16d_vm.h"

/* OVL_0086_2E4D: canonical_seg=0x0086 entry=0x2E4D reachable_end=0x2ED9 (140 code B, 152 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2e4d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2E4Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2E4Du:
            vm->cpu.ip = 0x2E4Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2E4Eu; break;
        case 0x2E4Eu:
            vm->cpu.ip = 0x2E4Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2E50u; break;
        case 0x2E50u:
            vm->cpu.ip = 0x2E50u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x2E53u; break;
        case 0x2E53u:
            vm->cpu.ip = 0x2E53u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2E57u; break;
        case 0x2E57u:
            vm->cpu.ip = 0x2E57u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2E5Bu; break;
        case 0x2E5Bu:
            vm->cpu.ip = 0x2E5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x37u));
            pc = 0x2E5Du; break;
        case 0x2E5Du:
            vm->cpu.ip = 0x2E5Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E5Eu; break;
        case 0x2E5Eu:
            vm->cpu.ip = 0x2E5Eu;
            st = pr_vm_call_far(vm, 0x2E63u, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E63u:
            vm->cpu.ip = 0x2E63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2E65u; break;
        case 0x2E65u:
            vm->cpu.ip = 0x2E65u;
            pc = pr_cc_e(&vm->cpu) ? 0x2E89u : 0x2E67u; break;
        case 0x2E67u:
            vm->cpu.ip = 0x2E67u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x01u));
            pc = 0x2E6Cu; break;
        case 0x2E6Cu:
            vm->cpu.ip = 0x2E6Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2E70u; break;
        case 0x2E70u:
            vm->cpu.ip = 0x2E70u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2E74u; break;
        case 0x2E74u:
            vm->cpu.ip = 0x2E74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x2E76u; break;
        case 0x2E76u:
            vm->cpu.ip = 0x2E76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E77u; break;
        case 0x2E77u:
            vm->cpu.ip = 0x2E77u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2E79u; break;
        case 0x2E79u:
            vm->cpu.ip = 0x2E79u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2E7Bu; break;
        case 0x2E7Bu:
            vm->cpu.ip = 0x2E7Bu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2E7Cu; break;
        case 0x2E7Cu:
            vm->cpu.ip = 0x2E7Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E7Du; break;
        case 0x2E7Du:
            vm->cpu.ip = 0x2E7Du;
            st = pr_vm_call_far(vm, 0x2E82u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E82u:
            vm->cpu.ip = 0x2E82u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x00u));
            pc = 0x2E87u; break;
        case 0x2E87u:
            vm->cpu.ip = 0x2E87u;
            pc = 0x2ED5u; break;
        case 0x2E89u:
            vm->cpu.ip = 0x2E89u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E8Au; break;
        case 0x2E8Au:
            vm->cpu.ip = 0x2E8Au;
            st = pr_vm_call_near(vm, 0x2E8Du, 0x228Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E8Du:
            vm->cpu.ip = 0x2E8Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2E8Fu; break;
        case 0x2E8Fu:
            vm->cpu.ip = 0x2E8Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2ED5u : 0x2E91u; break;
        case 0x2E91u:
            vm->cpu.ip = 0x2E91u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2E95u; break;
        case 0x2E95u:
            vm->cpu.ip = 0x2E95u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2E99u; break;
        case 0x2E99u:
            vm->cpu.ip = 0x2E99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2E9Bu; break;
        case 0x2E9Bu:
            vm->cpu.ip = 0x2E9Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E9Cu; break;
        case 0x2E9Cu:
            vm->cpu.ip = 0x2E9Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2E9Eu; break;
        case 0x2E9Eu:
            vm->cpu.ip = 0x2E9Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E9Fu; break;
        case 0x2E9Fu:
            vm->cpu.ip = 0x2E9Fu;
            st = pr_vm_call_far(vm, 0x2EA4u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2EA4u:
            vm->cpu.ip = 0x2EA4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2EA6u; break;
        case 0x2EA6u:
            vm->cpu.ip = 0x2EA6u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0008u));
            pc = 0x2EA9u; break;
        case 0x2EA9u:
            vm->cpu.ip = 0x2EA9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EAAu; break;
        case 0x2EAAu:
            vm->cpu.ip = 0x2EAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2EACu; break;
        case 0x2EACu:
            vm->cpu.ip = 0x2EACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EADu; break;
        case 0x2EADu:
            vm->cpu.ip = 0x2EADu;
            st = pr_vm_call_far(vm, 0x2EB2u, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2EB2u:
            vm->cpu.ip = 0x2EB2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2EB4u; break;
        case 0x2EB4u:
            vm->cpu.ip = 0x2EB4u;
            pc = pr_cc_e(&vm->cpu) ? 0x2ED5u : 0x2EB6u; break;
        case 0x2EB6u:
            vm->cpu.ip = 0x2EB6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2EBAu; break;
        case 0x2EBAu:
            vm->cpu.ip = 0x2EBAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2EBEu; break;
        case 0x2EBEu:
            vm->cpu.ip = 0x2EBEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2EC0u; break;
        case 0x2EC0u:
            vm->cpu.ip = 0x2EC0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EC1u; break;
        case 0x2EC1u:
            vm->cpu.ip = 0x2EC1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x2EC4u; break;
        case 0x2EC4u:
            vm->cpu.ip = 0x2EC4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2EC5u; break;
        case 0x2EC5u:
            vm->cpu.ip = 0x2EC5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2EC6u; break;
        case 0x2EC6u:
            vm->cpu.ip = 0x2EC6u;
            vm->cpu.di = (uint16_t)(0x2E43u);
            pc = 0x2EC9u; break;
        case 0x2EC9u:
            vm->cpu.ip = 0x2EC9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2ECAu; break;
        case 0x2ECAu:
            vm->cpu.ip = 0x2ECAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2ECBu; break;
        case 0x2ECBu:
            vm->cpu.ip = 0x2ECBu;
            st = pr_vm_call_far(vm, 0x2ED0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ED0u:
            vm->cpu.ip = 0x2ED0u;
            st = pr_vm_call_far(vm, 0x2ED5u, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ED5u:
            vm->cpu.ip = 0x2ED5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2ED7u; break;
        case 0x2ED7u:
            vm->cpu.ip = 0x2ED7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2ED8u; break;
        case 0x2ED8u:
            vm->cpu.ip = 0x2ED8u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2e4d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2e4d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
