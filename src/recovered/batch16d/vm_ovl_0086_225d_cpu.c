#include "poolrad/batch16d_vm.h"

/* OVL_0086_225D: canonical_seg=0x0086 entry=0x225D reachable_end=0x228A (45 code B, 45 bound B) */
pr_vm_status pr_vm_body_ovl_0086_225d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x225Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x225Du:
            vm->cpu.ip = 0x225Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x225Eu; break;
        case 0x225Eu:
            vm->cpu.ip = 0x225Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2260u; break;
        case 0x2260u:
            vm->cpu.ip = 0x2260u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x2263u; break;
        case 0x2263u:
            vm->cpu.ip = 0x2263u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2266u; break;
        case 0x2266u:
            vm->cpu.ip = 0x2266u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2267u; break;
        case 0x2267u:
            vm->cpu.ip = 0x2267u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2269u; break;
        case 0x2269u:
            vm->cpu.ip = 0x2269u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x226Au; break;
        case 0x226Au:
            vm->cpu.ip = 0x226Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x226Cu; break;
        case 0x226Cu:
            vm->cpu.ip = 0x226Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x226Du; break;
        case 0x226Du:
            vm->cpu.ip = 0x226Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x226Fu; break;
        case 0x226Fu:
            vm->cpu.ip = 0x226Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2270u; break;
        case 0x2270u:
            vm->cpu.ip = 0x2270u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2272u; break;
        case 0x2272u:
            vm->cpu.ip = 0x2272u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2273u; break;
        case 0x2273u:
            vm->cpu.ip = 0x2273u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x2276u; break;
        case 0x2276u:
            vm->cpu.ip = 0x2276u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2277u; break;
        case 0x2277u:
            vm->cpu.ip = 0x2277u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2278u; break;
        case 0x2278u:
            vm->cpu.ip = 0x2278u;
            vm->cpu.di = (uint16_t)(0x2254u);
            pc = 0x227Bu; break;
        case 0x227Bu:
            vm->cpu.ip = 0x227Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x227Cu; break;
        case 0x227Cu:
            vm->cpu.ip = 0x227Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x227Du; break;
        case 0x227Du:
            vm->cpu.ip = 0x227Du;
            st = pr_vm_call_far(vm, 0x2282u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2282u:
            vm->cpu.ip = 0x2282u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2283u; break;
        case 0x2283u:
            vm->cpu.ip = 0x2283u;
            st = pr_vm_call_near(vm, 0x2286u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2286u:
            vm->cpu.ip = 0x2286u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2288u; break;
        case 0x2288u:
            vm->cpu.ip = 0x2288u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2289u; break;
        case 0x2289u:
            vm->cpu.ip = 0x2289u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_225d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_225d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
