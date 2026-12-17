#include "poolrad/batch16d_vm.h"

/* OVL_0086_2604: canonical_seg=0x0086 entry=0x2604 reachable_end=0x2631 (45 code B, 57 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2604(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2604u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2604u:
            vm->cpu.ip = 0x2604u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2605u; break;
        case 0x2605u:
            vm->cpu.ip = 0x2605u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2607u; break;
        case 0x2607u:
            vm->cpu.ip = 0x2607u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x260Au; break;
        case 0x260Au:
            vm->cpu.ip = 0x260Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x260Du; break;
        case 0x260Du:
            vm->cpu.ip = 0x260Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x260Eu; break;
        case 0x260Eu:
            vm->cpu.ip = 0x260Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2610u; break;
        case 0x2610u:
            vm->cpu.ip = 0x2610u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2611u; break;
        case 0x2611u:
            vm->cpu.ip = 0x2611u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2613u; break;
        case 0x2613u:
            vm->cpu.ip = 0x2613u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2614u; break;
        case 0x2614u:
            vm->cpu.ip = 0x2614u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2616u; break;
        case 0x2616u:
            vm->cpu.ip = 0x2616u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2617u; break;
        case 0x2617u:
            vm->cpu.ip = 0x2617u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2619u; break;
        case 0x2619u:
            vm->cpu.ip = 0x2619u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x261Au; break;
        case 0x261Au:
            vm->cpu.ip = 0x261Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x261Du; break;
        case 0x261Du:
            vm->cpu.ip = 0x261Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x261Eu; break;
        case 0x261Eu:
            vm->cpu.ip = 0x261Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x261Fu; break;
        case 0x261Fu:
            vm->cpu.ip = 0x261Fu;
            vm->cpu.di = (uint16_t)(0x25F3u);
            pc = 0x2622u; break;
        case 0x2622u:
            vm->cpu.ip = 0x2622u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2623u; break;
        case 0x2623u:
            vm->cpu.ip = 0x2623u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2624u; break;
        case 0x2624u:
            vm->cpu.ip = 0x2624u;
            st = pr_vm_call_far(vm, 0x2629u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2629u:
            vm->cpu.ip = 0x2629u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x262Au; break;
        case 0x262Au:
            vm->cpu.ip = 0x262Au;
            st = pr_vm_call_near(vm, 0x262Du, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x262Du:
            vm->cpu.ip = 0x262Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x262Fu; break;
        case 0x262Fu:
            vm->cpu.ip = 0x262Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2630u; break;
        case 0x2630u:
            vm->cpu.ip = 0x2630u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2604(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2604(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
