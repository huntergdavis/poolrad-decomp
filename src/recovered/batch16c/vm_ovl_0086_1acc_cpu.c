#include "poolrad/batch16c_vm.h"

/* OVL_0086_1ACC: canonical_seg=0x0086 entry=0x1ACC reachable_end=0x1AF9 (45 code B, 69 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1acc(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1ACCu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1ACCu:
            vm->cpu.ip = 0x1ACCu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1ACDu; break;
        case 0x1ACDu:
            vm->cpu.ip = 0x1ACDu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1ACFu; break;
        case 0x1ACFu:
            vm->cpu.ip = 0x1ACFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x1AD2u; break;
        case 0x1AD2u:
            vm->cpu.ip = 0x1AD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1AD5u; break;
        case 0x1AD5u:
            vm->cpu.ip = 0x1AD5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AD6u; break;
        case 0x1AD6u:
            vm->cpu.ip = 0x1AD6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1AD8u; break;
        case 0x1AD8u:
            vm->cpu.ip = 0x1AD8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AD9u; break;
        case 0x1AD9u:
            vm->cpu.ip = 0x1AD9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1ADBu; break;
        case 0x1ADBu:
            vm->cpu.ip = 0x1ADBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1ADCu; break;
        case 0x1ADCu:
            vm->cpu.ip = 0x1ADCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1ADEu; break;
        case 0x1ADEu:
            vm->cpu.ip = 0x1ADEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1ADFu; break;
        case 0x1ADFu:
            vm->cpu.ip = 0x1ADFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1AE1u; break;
        case 0x1AE1u:
            vm->cpu.ip = 0x1AE1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AE2u; break;
        case 0x1AE2u:
            vm->cpu.ip = 0x1AE2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x1AE5u; break;
        case 0x1AE5u:
            vm->cpu.ip = 0x1AE5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AE6u; break;
        case 0x1AE6u:
            vm->cpu.ip = 0x1AE6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AE7u; break;
        case 0x1AE7u:
            vm->cpu.ip = 0x1AE7u;
            vm->cpu.di = (uint16_t)(0x1AC0u);
            pc = 0x1AEAu; break;
        case 0x1AEAu:
            vm->cpu.ip = 0x1AEAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AEBu; break;
        case 0x1AEBu:
            vm->cpu.ip = 0x1AEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AECu; break;
        case 0x1AECu:
            vm->cpu.ip = 0x1AECu;
            st = pr_vm_call_far(vm, 0x1AF1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AF1u:
            vm->cpu.ip = 0x1AF1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AF2u; break;
        case 0x1AF2u:
            vm->cpu.ip = 0x1AF2u;
            st = pr_vm_call_near(vm, 0x1AF5u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AF5u:
            vm->cpu.ip = 0x1AF5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1AF7u; break;
        case 0x1AF7u:
            vm->cpu.ip = 0x1AF7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1AF8u; break;
        case 0x1AF8u:
            vm->cpu.ip = 0x1AF8u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1acc(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1acc(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
