#include "poolrad/batch16d_vm.h"

/* OVL_0086_234C: canonical_seg=0x0086 entry=0x234C reachable_end=0x2379 (45 code B, 57 bound B) */
pr_vm_status pr_vm_body_ovl_0086_234c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x234Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x234Cu:
            vm->cpu.ip = 0x234Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x234Du; break;
        case 0x234Du:
            vm->cpu.ip = 0x234Du;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x234Fu; break;
        case 0x234Fu:
            vm->cpu.ip = 0x234Fu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x2352u; break;
        case 0x2352u:
            vm->cpu.ip = 0x2352u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2355u; break;
        case 0x2355u:
            vm->cpu.ip = 0x2355u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2356u; break;
        case 0x2356u:
            vm->cpu.ip = 0x2356u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2358u; break;
        case 0x2358u:
            vm->cpu.ip = 0x2358u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2359u; break;
        case 0x2359u:
            vm->cpu.ip = 0x2359u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x235Bu; break;
        case 0x235Bu:
            vm->cpu.ip = 0x235Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x235Cu; break;
        case 0x235Cu:
            vm->cpu.ip = 0x235Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x235Eu; break;
        case 0x235Eu:
            vm->cpu.ip = 0x235Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x235Fu; break;
        case 0x235Fu:
            vm->cpu.ip = 0x235Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2361u; break;
        case 0x2361u:
            vm->cpu.ip = 0x2361u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2362u; break;
        case 0x2362u:
            vm->cpu.ip = 0x2362u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x2365u; break;
        case 0x2365u:
            vm->cpu.ip = 0x2365u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2366u; break;
        case 0x2366u:
            vm->cpu.ip = 0x2366u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2367u; break;
        case 0x2367u:
            vm->cpu.ip = 0x2367u;
            vm->cpu.di = (uint16_t)(0x2340u);
            pc = 0x236Au; break;
        case 0x236Au:
            vm->cpu.ip = 0x236Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x236Bu; break;
        case 0x236Bu:
            vm->cpu.ip = 0x236Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x236Cu; break;
        case 0x236Cu:
            vm->cpu.ip = 0x236Cu;
            st = pr_vm_call_far(vm, 0x2371u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2371u:
            vm->cpu.ip = 0x2371u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2372u; break;
        case 0x2372u:
            vm->cpu.ip = 0x2372u;
            st = pr_vm_call_near(vm, 0x2375u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2375u:
            vm->cpu.ip = 0x2375u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2377u; break;
        case 0x2377u:
            vm->cpu.ip = 0x2377u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2378u; break;
        case 0x2378u:
            vm->cpu.ip = 0x2378u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_234c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_234c(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
