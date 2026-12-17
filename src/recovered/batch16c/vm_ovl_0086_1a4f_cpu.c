#include "poolrad/batch16c_vm.h"

/* OVL_0086_1A4F: canonical_seg=0x0086 entry=0x1A4F reachable_end=0x1A7C (45 code B, 59 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1a4f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1A4Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1A4Fu:
            vm->cpu.ip = 0x1A4Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1A50u; break;
        case 0x1A50u:
            vm->cpu.ip = 0x1A50u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1A52u; break;
        case 0x1A52u:
            vm->cpu.ip = 0x1A52u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x1A55u; break;
        case 0x1A55u:
            vm->cpu.ip = 0x1A55u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1A58u; break;
        case 0x1A58u:
            vm->cpu.ip = 0x1A58u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A59u; break;
        case 0x1A59u:
            vm->cpu.ip = 0x1A59u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A5Bu; break;
        case 0x1A5Bu:
            vm->cpu.ip = 0x1A5Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A5Cu; break;
        case 0x1A5Cu:
            vm->cpu.ip = 0x1A5Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A5Eu; break;
        case 0x1A5Eu:
            vm->cpu.ip = 0x1A5Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A5Fu; break;
        case 0x1A5Fu:
            vm->cpu.ip = 0x1A5Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A61u; break;
        case 0x1A61u:
            vm->cpu.ip = 0x1A61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A62u; break;
        case 0x1A62u:
            vm->cpu.ip = 0x1A62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A64u; break;
        case 0x1A64u:
            vm->cpu.ip = 0x1A64u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A65u; break;
        case 0x1A65u:
            vm->cpu.ip = 0x1A65u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x1A68u; break;
        case 0x1A68u:
            vm->cpu.ip = 0x1A68u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A69u; break;
        case 0x1A69u:
            vm->cpu.ip = 0x1A69u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A6Au; break;
        case 0x1A6Au:
            vm->cpu.ip = 0x1A6Au;
            vm->cpu.di = (uint16_t)(0x1A43u);
            pc = 0x1A6Du; break;
        case 0x1A6Du:
            vm->cpu.ip = 0x1A6Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A6Eu; break;
        case 0x1A6Eu:
            vm->cpu.ip = 0x1A6Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A6Fu; break;
        case 0x1A6Fu:
            vm->cpu.ip = 0x1A6Fu;
            st = pr_vm_call_far(vm, 0x1A74u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A74u:
            vm->cpu.ip = 0x1A74u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A75u; break;
        case 0x1A75u:
            vm->cpu.ip = 0x1A75u;
            st = pr_vm_call_near(vm, 0x1A78u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A78u:
            vm->cpu.ip = 0x1A78u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1A7Au; break;
        case 0x1A7Au:
            vm->cpu.ip = 0x1A7Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1A7Bu; break;
        case 0x1A7Bu:
            vm->cpu.ip = 0x1A7Bu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1a4f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1a4f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
