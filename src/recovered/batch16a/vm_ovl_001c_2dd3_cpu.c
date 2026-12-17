#include "poolrad/batch16a_vm.h"

/* OVL_001C_2DD3: canonical_seg=0x001C entry=0x2DD3 reachable_end=0x2E10 (61 code B, 61 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2dd3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2DD3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2DD3u:
            vm->cpu.ip = 0x2DD3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2DD4u; break;
        case 0x2DD4u:
            vm->cpu.ip = 0x2DD4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2DD6u; break;
        case 0x2DD6u:
            vm->cpu.ip = 0x2DD6u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x2DD9u; break;
        case 0x2DD9u:
            vm->cpu.ip = 0x2DD9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x2DDDu; break;
        case 0x2DDDu:
            vm->cpu.ip = 0x2DDDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E7u)));
            pc = 0x2DE1u; break;
        case 0x2DE1u:
            vm->cpu.ip = 0x2DE1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2DE2u; break;
        case 0x2DE2u:
            vm->cpu.ip = 0x2DE2u;
            st = pr_vm_call_near(vm, 0x2DE5u, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DE5u:
            vm->cpu.ip = 0x2DE5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x2DE8u; break;
        case 0x2DE8u:
            vm->cpu.ip = 0x2DE8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2DE9u; break;
        case 0x2DE9u:
            vm->cpu.ip = 0x2DE9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2DEAu; break;
        case 0x2DEAu:
            vm->cpu.ip = 0x2DEAu;
            st = pr_vm_call_far(vm, 0x2DEFu, 0x0075u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DEFu:
            vm->cpu.ip = 0x2DEFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2DF3u; break;
        case 0x2DF3u:
            vm->cpu.ip = 0x2DF3u;
            pc = pr_cc_e(&vm->cpu) ? 0x2E02u : 0x2DF5u; break;
        case 0x2DF5u:
            vm->cpu.ip = 0x2DF5u;
            st = pr_vm_call_far(vm, 0x2DFAu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DFAu:
            vm->cpu.ip = 0x2DFAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E9u)));
            pc = 0x2DFEu; break;
        case 0x2DFEu:
            vm->cpu.ip = 0x2DFEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2DFFu; break;
        case 0x2DFFu:
            vm->cpu.ip = 0x2DFFu;
            st = pr_vm_call_near(vm, 0x2E02u, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E02u:
            vm->cpu.ip = 0x2E02u;
            st = pr_vm_call_far(vm, 0x2E07u, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E07u:
            vm->cpu.ip = 0x2E07u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x557Du), (uint8_t)(0x00u));
            pc = 0x2E0Cu; break;
        case 0x2E0Cu:
            vm->cpu.ip = 0x2E0Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2E0Eu; break;
        case 0x2E0Eu:
            vm->cpu.ip = 0x2E0Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2E0Fu; break;
        case 0x2E0Fu:
            vm->cpu.ip = 0x2E0Fu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2dd3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_2dd3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
