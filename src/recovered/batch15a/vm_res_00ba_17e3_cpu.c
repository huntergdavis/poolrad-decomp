#include "poolrad/batch15a_vm.h"

/* RES_00BA_17E3: canonical_seg=0x00BA entry=0x17E3 reachable_end=0x1813 (48 code B, 51 bound B) */
pr_vm_status pr_vm_body_res_00ba_17e3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x17E3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x17E3u:
            vm->cpu.ip = 0x17E3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x17E4u; break;
        case 0x17E4u:
            vm->cpu.ip = 0x17E4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x17E6u; break;
        case 0x17E6u:
            vm->cpu.ip = 0x17E6u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x17EBu; break;
        case 0x17EBu:
            vm->cpu.ip = 0x17EBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1800u : 0x17EDu; break;
        case 0x17EDu:
            vm->cpu.ip = 0x17EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x17EFu; break;
        case 0x17EFu:
            vm->cpu.ip = 0x17EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17F0u; break;
        case 0x17F0u:
            vm->cpu.ip = 0x17F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x17F2u; break;
        case 0x17F2u:
            vm->cpu.ip = 0x17F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17F3u; break;
        case 0x17F3u:
            vm->cpu.ip = 0x17F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x17F5u; break;
        case 0x17F5u:
            vm->cpu.ip = 0x17F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17F6u; break;
        case 0x17F6u:
            vm->cpu.ip = 0x17F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x17F8u; break;
        case 0x17F8u:
            vm->cpu.ip = 0x17F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17F9u; break;
        case 0x17F9u:
            vm->cpu.ip = 0x17F9u;
            st = pr_vm_call_far(vm, 0x17FEu, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17FEu:
            vm->cpu.ip = 0x17FEu;
            pc = 0x1811u; break;
        case 0x1800u:
            vm->cpu.ip = 0x1800u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1802u; break;
        case 0x1802u:
            vm->cpu.ip = 0x1802u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1803u; break;
        case 0x1803u:
            vm->cpu.ip = 0x1803u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x1805u; break;
        case 0x1805u:
            vm->cpu.ip = 0x1805u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1806u; break;
        case 0x1806u:
            vm->cpu.ip = 0x1806u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1808u; break;
        case 0x1808u:
            vm->cpu.ip = 0x1808u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1809u; break;
        case 0x1809u:
            vm->cpu.ip = 0x1809u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x180Bu; break;
        case 0x180Bu:
            vm->cpu.ip = 0x180Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x180Cu; break;
        case 0x180Cu:
            vm->cpu.ip = 0x180Cu;
            st = pr_vm_call_far(vm, 0x1811u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1811u:
            vm->cpu.ip = 0x1811u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1812u; break;
        case 0x1812u:
            vm->cpu.ip = 0x1812u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_17e3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_17e3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
