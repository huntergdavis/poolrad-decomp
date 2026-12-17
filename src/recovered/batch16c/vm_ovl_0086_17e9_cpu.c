#include "poolrad/batch16c_vm.h"

/* OVL_0086_17E9: canonical_seg=0x0086 entry=0x17E9 reachable_end=0x1816 (45 code B, 57 bound B) */
pr_vm_status pr_vm_body_ovl_0086_17e9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x17E9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x17E9u:
            vm->cpu.ip = 0x17E9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x17EAu; break;
        case 0x17EAu:
            vm->cpu.ip = 0x17EAu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x17ECu; break;
        case 0x17ECu:
            vm->cpu.ip = 0x17ECu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x17EFu; break;
        case 0x17EFu:
            vm->cpu.ip = 0x17EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x17F2u; break;
        case 0x17F2u:
            vm->cpu.ip = 0x17F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17F3u; break;
        case 0x17F3u:
            vm->cpu.ip = 0x17F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x17F5u; break;
        case 0x17F5u:
            vm->cpu.ip = 0x17F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17F6u; break;
        case 0x17F6u:
            vm->cpu.ip = 0x17F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x17F8u; break;
        case 0x17F8u:
            vm->cpu.ip = 0x17F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17F9u; break;
        case 0x17F9u:
            vm->cpu.ip = 0x17F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x17FBu; break;
        case 0x17FBu:
            vm->cpu.ip = 0x17FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17FCu; break;
        case 0x17FCu:
            vm->cpu.ip = 0x17FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x17FEu; break;
        case 0x17FEu:
            vm->cpu.ip = 0x17FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17FFu; break;
        case 0x17FFu:
            vm->cpu.ip = 0x17FFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x1802u; break;
        case 0x1802u:
            vm->cpu.ip = 0x1802u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1803u; break;
        case 0x1803u:
            vm->cpu.ip = 0x1803u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1804u; break;
        case 0x1804u:
            vm->cpu.ip = 0x1804u;
            vm->cpu.di = (uint16_t)(0x17D7u);
            pc = 0x1807u; break;
        case 0x1807u:
            vm->cpu.ip = 0x1807u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1808u; break;
        case 0x1808u:
            vm->cpu.ip = 0x1808u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1809u; break;
        case 0x1809u:
            vm->cpu.ip = 0x1809u;
            st = pr_vm_call_far(vm, 0x180Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x180Eu:
            vm->cpu.ip = 0x180Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x180Fu; break;
        case 0x180Fu:
            vm->cpu.ip = 0x180Fu;
            st = pr_vm_call_near(vm, 0x1812u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1812u:
            vm->cpu.ip = 0x1812u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1814u; break;
        case 0x1814u:
            vm->cpu.ip = 0x1814u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1815u; break;
        case 0x1815u:
            vm->cpu.ip = 0x1815u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_17e9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_17e9(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
