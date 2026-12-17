#include "poolrad/batch16d_vm.h"

/* OVL_0086_302A: canonical_seg=0x0086 entry=0x302A reachable_end=0x3057 (45 code B, 46 bound B) */
pr_vm_status pr_vm_body_ovl_0086_302a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x302Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x302Au:
            vm->cpu.ip = 0x302Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x302Bu; break;
        case 0x302Bu:
            vm->cpu.ip = 0x302Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x302Du; break;
        case 0x302Du:
            vm->cpu.ip = 0x302Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x3030u; break;
        case 0x3030u:
            vm->cpu.ip = 0x3030u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x3033u; break;
        case 0x3033u:
            vm->cpu.ip = 0x3033u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3034u; break;
        case 0x3034u:
            vm->cpu.ip = 0x3034u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3036u; break;
        case 0x3036u:
            vm->cpu.ip = 0x3036u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3037u; break;
        case 0x3037u:
            vm->cpu.ip = 0x3037u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3039u; break;
        case 0x3039u:
            vm->cpu.ip = 0x3039u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x303Au; break;
        case 0x303Au:
            vm->cpu.ip = 0x303Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x303Cu; break;
        case 0x303Cu:
            vm->cpu.ip = 0x303Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x303Du; break;
        case 0x303Du:
            vm->cpu.ip = 0x303Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x303Fu; break;
        case 0x303Fu:
            vm->cpu.ip = 0x303Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3040u; break;
        case 0x3040u:
            vm->cpu.ip = 0x3040u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x3043u; break;
        case 0x3043u:
            vm->cpu.ip = 0x3043u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3044u; break;
        case 0x3044u:
            vm->cpu.ip = 0x3044u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3045u; break;
        case 0x3045u:
            vm->cpu.ip = 0x3045u;
            vm->cpu.di = (uint16_t)(0x301Du);
            pc = 0x3048u; break;
        case 0x3048u:
            vm->cpu.ip = 0x3048u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3049u; break;
        case 0x3049u:
            vm->cpu.ip = 0x3049u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x304Au; break;
        case 0x304Au:
            vm->cpu.ip = 0x304Au;
            st = pr_vm_call_far(vm, 0x304Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x304Fu:
            vm->cpu.ip = 0x304Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3050u; break;
        case 0x3050u:
            vm->cpu.ip = 0x3050u;
            st = pr_vm_call_near(vm, 0x3053u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3053u:
            vm->cpu.ip = 0x3053u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3055u; break;
        case 0x3055u:
            vm->cpu.ip = 0x3055u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3056u; break;
        case 0x3056u:
            vm->cpu.ip = 0x3056u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_302a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_302a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
