#include "poolrad/batch16c_vm.h"

/* OVL_0086_1040: canonical_seg=0x0086 entry=0x1040 reachable_end=0x106B (43 code B, 43 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1040(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1040u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1040u:
            vm->cpu.ip = 0x1040u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1041u; break;
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1043u; break;
        case 0x1043u:
            vm->cpu.ip = 0x1043u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x1046u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x104Au; break;
        case 0x104Au:
            vm->cpu.ip = 0x104Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x104Eu; break;
        case 0x104Eu:
            vm->cpu.ip = 0x104Eu;
            st = pr_vm_call_far(vm, 0x1053u, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1053u:
            vm->cpu.ip = 0x1053u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1054u; break;
        case 0x1054u:
            vm->cpu.ip = 0x1054u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x1057u; break;
        case 0x1057u:
            vm->cpu.ip = 0x1057u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1058u; break;
        case 0x1058u:
            vm->cpu.ip = 0x1058u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1059u; break;
        case 0x1059u:
            vm->cpu.ip = 0x1059u;
            vm->cpu.di = (uint16_t)(0x1036u);
            pc = 0x105Cu; break;
        case 0x105Cu:
            vm->cpu.ip = 0x105Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x105Du; break;
        case 0x105Du:
            vm->cpu.ip = 0x105Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x105Eu; break;
        case 0x105Eu:
            vm->cpu.ip = 0x105Eu;
            st = pr_vm_call_far(vm, 0x1063u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1063u:
            vm->cpu.ip = 0x1063u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1064u; break;
        case 0x1064u:
            vm->cpu.ip = 0x1064u;
            st = pr_vm_call_near(vm, 0x1067u, 0x0F4Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1067u:
            vm->cpu.ip = 0x1067u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1069u; break;
        case 0x1069u:
            vm->cpu.ip = 0x1069u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x106Au; break;
        case 0x106Au:
            vm->cpu.ip = 0x106Au;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1040(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1040(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
