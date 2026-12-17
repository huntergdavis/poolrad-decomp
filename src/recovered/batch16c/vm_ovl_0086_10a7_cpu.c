#include "poolrad/batch16c_vm.h"

/* OVL_0086_10A7: canonical_seg=0x0086 entry=0x10A7 reachable_end=0x10DD (54 code B, 66 bound B) */
pr_vm_status pr_vm_body_ovl_0086_10a7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10A7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10A7u:
            vm->cpu.ip = 0x10A7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10A8u; break;
        case 0x10A8u:
            vm->cpu.ip = 0x10A8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10AAu; break;
        case 0x10AAu:
            vm->cpu.ip = 0x10AAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x10ADu; break;
        case 0x10ADu:
            vm->cpu.ip = 0x10ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x10B0u; break;
        case 0x10B0u:
            vm->cpu.ip = 0x10B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10B1u; break;
        case 0x10B1u:
            vm->cpu.ip = 0x10B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x10B3u; break;
        case 0x10B3u:
            vm->cpu.ip = 0x10B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10B4u; break;
        case 0x10B4u:
            vm->cpu.ip = 0x10B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x10B6u; break;
        case 0x10B6u:
            vm->cpu.ip = 0x10B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10B7u; break;
        case 0x10B7u:
            vm->cpu.ip = 0x10B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x10B9u; break;
        case 0x10B9u:
            vm->cpu.ip = 0x10B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10BAu; break;
        case 0x10BAu:
            vm->cpu.ip = 0x10BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x10BCu; break;
        case 0x10BCu:
            vm->cpu.ip = 0x10BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10BDu; break;
        case 0x10BDu:
            vm->cpu.ip = 0x10BDu;
            st = pr_vm_call_far(vm, 0x10C2u, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10C2u:
            vm->cpu.ip = 0x10C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10C3u; break;
        case 0x10C3u:
            vm->cpu.ip = 0x10C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x10C5u; break;
        case 0x10C5u:
            vm->cpu.ip = 0x10C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10C6u; break;
        case 0x10C6u:
            vm->cpu.ip = 0x10C6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x10C9u; break;
        case 0x10C9u:
            vm->cpu.ip = 0x10C9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10CAu; break;
        case 0x10CAu:
            vm->cpu.ip = 0x10CAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10CBu; break;
        case 0x10CBu:
            vm->cpu.ip = 0x10CBu;
            vm->cpu.di = (uint16_t)(0x10A6u);
            pc = 0x10CEu; break;
        case 0x10CEu:
            vm->cpu.ip = 0x10CEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10CFu; break;
        case 0x10CFu:
            vm->cpu.ip = 0x10CFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10D0u; break;
        case 0x10D0u:
            vm->cpu.ip = 0x10D0u;
            st = pr_vm_call_far(vm, 0x10D5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10D5u:
            vm->cpu.ip = 0x10D5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10D6u; break;
        case 0x10D6u:
            vm->cpu.ip = 0x10D6u;
            st = pr_vm_call_near(vm, 0x10D9u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10D9u:
            vm->cpu.ip = 0x10D9u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10DBu; break;
        case 0x10DBu:
            vm->cpu.ip = 0x10DBu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10DCu; break;
        case 0x10DCu:
            vm->cpu.ip = 0x10DCu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_10a7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_10a7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
