#include "poolrad/batch16b_vm.h"

/* OVL_0038_1086: canonical_seg=0x0038 entry=0x1086 reachable_end=0x10C1 (59 code B, 59 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1086(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1086u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1086u:
            vm->cpu.ip = 0x1086u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1087u; break;
        case 0x1087u:
            vm->cpu.ip = 0x1087u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1089u; break;
        case 0x1089u:
            vm->cpu.ip = 0x1089u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x108Du; break;
        case 0x108Du:
            vm->cpu.ip = 0x108Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1091u; break;
        case 0x1091u:
            vm->cpu.ip = 0x1091u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1092u; break;
        case 0x1092u:
            vm->cpu.ip = 0x1092u;
            st = pr_vm_call_near(vm, 0x1095u, 0x101Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1095u:
            vm->cpu.ip = 0x1095u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1097u; break;
        case 0x1097u:
            vm->cpu.ip = 0x1097u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BDu : 0x1099u; break;
        case 0x1099u:
            vm->cpu.ip = 0x1099u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x10A1u; break;
        case 0x10A1u:
            vm->cpu.ip = 0x10A1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10A2u; break;
        case 0x10A2u:
            vm->cpu.ip = 0x10A2u;
            st = pr_vm_call_near(vm, 0x10A5u, 0x101Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10A5u:
            vm->cpu.ip = 0x10A5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x10A7u; break;
        case 0x10A7u:
            vm->cpu.ip = 0x10A7u;
            vm->cpu.es = (uint16_t)(vm->cpu.dx);
            pc = 0x10A9u; break;
        case 0x10A9u:
            vm->cpu.ip = 0x10A9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x10AEu; break;
        case 0x10AEu:
            vm->cpu.ip = 0x10AEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x10BDu : 0x10B0u; break;
        case 0x10B0u:
            vm->cpu.ip = 0x10B0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x10B3u; break;
        case 0x10B3u:
            vm->cpu.ip = 0x10B3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x10B6u; break;
        case 0x10B6u:
            vm->cpu.ip = 0x10B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x10B8u; break;
        case 0x10B8u:
            vm->cpu.ip = 0x10B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10B9u; break;
        case 0x10B9u:
            vm->cpu.ip = 0x10B9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10BAu; break;
        case 0x10BAu:
            vm->cpu.ip = 0x10BAu;
            st = pr_vm_call_near(vm, 0x10BDu, 0x0FACu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10BDu:
            vm->cpu.ip = 0x10BDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10BEu; break;
        case 0x10BEu:
            vm->cpu.ip = 0x10BEu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1086(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_1086(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
