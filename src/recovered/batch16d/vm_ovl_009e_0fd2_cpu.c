#include "poolrad/batch16d_vm.h"

/* OVL_009E_0FD2: canonical_seg=0x009E entry=0x0FD2 reachable_end=0x100A (56 code B, 56 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0fd2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0FD2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0FD2u:
            vm->cpu.ip = 0x0FD2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0FD3u; break;
        case 0x0FD3u:
            vm->cpu.ip = 0x0FD3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0FD5u; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x0FD8u; break;
        case 0x0FD8u:
            vm->cpu.ip = 0x0FD8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0FDBu; break;
        case 0x0FDBu:
            vm->cpu.ip = 0x0FDBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FDEu; break;
        case 0x0FDEu:
            vm->cpu.ip = 0x0FDEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x0FE0u; break;
        case 0x0FE0u:
            vm->cpu.ip = 0x0FE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FE1u; break;
        case 0x0FE1u:
            vm->cpu.ip = 0x0FE1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0FE4u; break;
        case 0x0FE4u:
            vm->cpu.ip = 0x0FE4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FE5u; break;
        case 0x0FE5u:
            vm->cpu.ip = 0x0FE5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FE6u; break;
        case 0x0FE6u:
            vm->cpu.ip = 0x0FE6u;
            st = pr_vm_call_far(vm, 0x0FEBu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FEBu:
            vm->cpu.ip = 0x0FEBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0FEDu; break;
        case 0x0FEDu:
            vm->cpu.ip = 0x0FEDu;
            pc = pr_cc_e(&vm->cpu) ? 0x1004u : 0x0FEFu; break;
        case 0x0FEFu:
            vm->cpu.ip = 0x0FEFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0FF2u; break;
        case 0x0FF2u:
            vm->cpu.ip = 0x0FF2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FF5u; break;
        case 0x0FF5u:
            vm->cpu.ip = 0x0FF5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FF8u; break;
        case 0x0FF8u:
            vm->cpu.ip = 0x0FF8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0FFBu; break;
        case 0x0FFBu:
            vm->cpu.ip = 0x0FFBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0FFEu; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FFFu; break;
        case 0x0FFFu:
            vm->cpu.ip = 0x0FFFu;
            st = pr_vm_call_near(vm, 0x1002u, 0x0026u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1002u:
            vm->cpu.ip = 0x1002u;
            pc = 0x0FD8u; break;
        case 0x1004u:
            vm->cpu.ip = 0x1004u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1006u; break;
        case 0x1006u:
            vm->cpu.ip = 0x1006u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1007u; break;
        case 0x1007u:
            vm->cpu.ip = 0x1007u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0fd2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_0fd2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
