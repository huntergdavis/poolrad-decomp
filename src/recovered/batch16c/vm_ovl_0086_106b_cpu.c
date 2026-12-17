#include "poolrad/batch16c_vm.h"

/* OVL_0086_106B: canonical_seg=0x0086 entry=0x106B reachable_end=0x10A6 (59 code B, 60 bound B) */
pr_vm_status pr_vm_body_ovl_0086_106b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x106Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x106Bu:
            vm->cpu.ip = 0x106Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x106Cu; break;
        case 0x106Cu:
            vm->cpu.ip = 0x106Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x106Eu; break;
        case 0x106Eu:
            vm->cpu.ip = 0x106Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6C94u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1073u; break;
        case 0x1073u:
            vm->cpu.ip = 0x1073u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1077u : 0x1075u; break;
        case 0x1075u:
            vm->cpu.ip = 0x1075u;
            pc = 0x10A4u; break;
        case 0x1077u:
            vm->cpu.ip = 0x1077u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x107Bu; break;
        case 0x107Bu:
            vm->cpu.ip = 0x107Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x107Fu; break;
        case 0x107Fu:
            vm->cpu.ip = 0x107Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1081u; break;
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1082u; break;
        case 0x1082u:
            vm->cpu.ip = 0x1082u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1084u; break;
        case 0x1084u:
            vm->cpu.ip = 0x1084u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1085u; break;
        case 0x1085u:
            vm->cpu.ip = 0x1085u;
            st = pr_vm_call_far(vm, 0x108Au, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x108Au:
            vm->cpu.ip = 0x108Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x108Bu; break;
        case 0x108Bu:
            vm->cpu.ip = 0x108Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x108Du; break;
        case 0x108Du:
            vm->cpu.ip = 0x108Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x108Eu; break;
        case 0x108Eu:
            vm->cpu.ip = 0x108Eu;
            st = pr_vm_call_far(vm, 0x1093u, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1093u:
            vm->cpu.ip = 0x1093u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1095u; break;
        case 0x1095u:
            vm->cpu.ip = 0x1095u;
            pc = pr_cc_e(&vm->cpu) ? 0x10A4u : 0x1097u; break;
        case 0x1097u:
            vm->cpu.ip = 0x1097u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x109Bu; break;
        case 0x109Bu:
            vm->cpu.ip = 0x109Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x109Fu; break;
        case 0x109Fu:
            vm->cpu.ip = 0x109Fu;
            st = pr_vm_call_far(vm, 0x10A4u, 0x00BAu, 0x234Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10A4u:
            vm->cpu.ip = 0x10A4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10A5u; break;
        case 0x10A5u:
            vm->cpu.ip = 0x10A5u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_106b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_106b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
