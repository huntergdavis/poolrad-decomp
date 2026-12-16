#include "poolrad/recovered/batch4a_vm.h"

/* RES_00BA_10AD: canonical_seg=0x00BA entry=0x10AD reachable_end=0x10E6 (57 code B, 57 bound B) */
pr_vm_status pr_vm_body_res_00ba_10ad(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10ADu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10ADu:
            vm->cpu.ip = 0x10ADu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10AEu; break;
        case 0x10AEu:
            vm->cpu.ip = 0x10AEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10B0u; break;
        case 0x10B0u:
            vm->cpu.ip = 0x10B0u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0100u));
            pc = 0x10B4u; break;
        case 0x10B4u:
            vm->cpu.ip = 0x10B4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x10B7u; break;
        case 0x10B7u:
            vm->cpu.ip = 0x10B7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x10BAu; break;
        case 0x10BAu:
            vm->cpu.ip = 0x10BAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x10BCu; break;
        case 0x10BCu:
            vm->cpu.ip = 0x10BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10BDu; break;
        case 0x10BDu:
            vm->cpu.ip = 0x10BDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x10C1u; break;
        case 0x10C1u:
            vm->cpu.ip = 0x10C1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10C2u; break;
        case 0x10C2u:
            vm->cpu.ip = 0x10C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10C3u; break;
        case 0x10C3u:
            vm->cpu.ip = 0x10C3u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x10C6u; break;
        case 0x10C6u:
            vm->cpu.ip = 0x10C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10C7u; break;
        case 0x10C7u:
            vm->cpu.ip = 0x10C7u;
            st = pr_vm_call_far(vm, 0x10CCu, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10CCu:
            vm->cpu.ip = 0x10CCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x10D0u; break;
        case 0x10D0u:
            vm->cpu.ip = 0x10D0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10D1u; break;
        case 0x10D1u:
            vm->cpu.ip = 0x10D1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10D2u; break;
        case 0x10D2u:
            vm->cpu.ip = 0x10D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x10D5u; break;
        case 0x10D5u:
            vm->cpu.ip = 0x10D5u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x10D6u; break;
        case 0x10D6u:
            vm->cpu.ip = 0x10D6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10D7u; break;
        case 0x10D7u:
            vm->cpu.ip = 0x10D7u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x10DAu; break;
        case 0x10DAu:
            vm->cpu.ip = 0x10DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10DBu; break;
        case 0x10DBu:
            vm->cpu.ip = 0x10DBu;
            st = pr_vm_call_far(vm, 0x10E0u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10E0u:
            vm->cpu.ip = 0x10E0u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10E2u; break;
        case 0x10E2u:
            vm->cpu.ip = 0x10E2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10E3u; break;
        case 0x10E3u:
            vm->cpu.ip = 0x10E3u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_10ad(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_10ad(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
