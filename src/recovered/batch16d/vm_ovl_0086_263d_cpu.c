#include "poolrad/batch16d_vm.h"

/* OVL_0086_263D: canonical_seg=0x0086 entry=0x263D reachable_end=0x266A (45 code B, 46 bound B) */
pr_vm_status pr_vm_body_ovl_0086_263d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x263Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x263Du:
            vm->cpu.ip = 0x263Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x263Eu; break;
        case 0x263Eu:
            vm->cpu.ip = 0x263Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2640u; break;
        case 0x2640u:
            vm->cpu.ip = 0x2640u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x2643u; break;
        case 0x2643u:
            vm->cpu.ip = 0x2643u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2646u; break;
        case 0x2646u:
            vm->cpu.ip = 0x2646u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2647u; break;
        case 0x2647u:
            vm->cpu.ip = 0x2647u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2649u; break;
        case 0x2649u:
            vm->cpu.ip = 0x2649u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x264Au; break;
        case 0x264Au:
            vm->cpu.ip = 0x264Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x264Cu; break;
        case 0x264Cu:
            vm->cpu.ip = 0x264Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x264Du; break;
        case 0x264Du:
            vm->cpu.ip = 0x264Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x264Fu; break;
        case 0x264Fu:
            vm->cpu.ip = 0x264Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2650u; break;
        case 0x2650u:
            vm->cpu.ip = 0x2650u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2652u; break;
        case 0x2652u:
            vm->cpu.ip = 0x2652u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2653u; break;
        case 0x2653u:
            vm->cpu.ip = 0x2653u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x2656u; break;
        case 0x2656u:
            vm->cpu.ip = 0x2656u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2657u; break;
        case 0x2657u:
            vm->cpu.ip = 0x2657u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2658u; break;
        case 0x2658u:
            vm->cpu.ip = 0x2658u;
            vm->cpu.di = (uint16_t)(0x2631u);
            pc = 0x265Bu; break;
        case 0x265Bu:
            vm->cpu.ip = 0x265Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x265Cu; break;
        case 0x265Cu:
            vm->cpu.ip = 0x265Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x265Du; break;
        case 0x265Du:
            vm->cpu.ip = 0x265Du;
            st = pr_vm_call_far(vm, 0x2662u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2662u:
            vm->cpu.ip = 0x2662u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2663u; break;
        case 0x2663u:
            vm->cpu.ip = 0x2663u;
            st = pr_vm_call_near(vm, 0x2666u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2666u:
            vm->cpu.ip = 0x2666u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2668u; break;
        case 0x2668u:
            vm->cpu.ip = 0x2668u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2669u; break;
        case 0x2669u:
            vm->cpu.ip = 0x2669u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_263d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_263d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
