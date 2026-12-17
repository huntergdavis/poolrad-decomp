#include "poolrad/batch16d_vm.h"

/* OVL_0086_2F4D: canonical_seg=0x0086 entry=0x2F4D reachable_end=0x2F8C (63 code B, 76 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2f4d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2F4Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2F4Du:
            vm->cpu.ip = 0x2F4Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2F4Eu; break;
        case 0x2F4Eu:
            vm->cpu.ip = 0x2F4Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2F50u; break;
        case 0x2F50u:
            vm->cpu.ip = 0x2F50u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x2F53u; break;
        case 0x2F53u:
            vm->cpu.ip = 0x2F53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x2F56u; break;
        case 0x2F56u:
            vm->cpu.ip = 0x2F56u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F57u; break;
        case 0x2F57u:
            vm->cpu.ip = 0x2F57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2F5Au; break;
        case 0x2F5Au:
            vm->cpu.ip = 0x2F5Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F5Bu; break;
        case 0x2F5Bu:
            vm->cpu.ip = 0x2F5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2F5Du; break;
        case 0x2F5Du:
            vm->cpu.ip = 0x2F5Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F5Eu; break;
        case 0x2F5Eu:
            vm->cpu.ip = 0x2F5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x2F60u; break;
        case 0x2F60u:
            vm->cpu.ip = 0x2F60u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F61u; break;
        case 0x2F61u:
            vm->cpu.ip = 0x2F61u;
            st = pr_vm_call_far(vm, 0x2F66u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F66u:
            vm->cpu.ip = 0x2F66u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2F68u; break;
        case 0x2F68u:
            vm->cpu.ip = 0x2F68u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0014u));
            pc = 0x2F6Bu; break;
        case 0x2F6Bu:
            vm->cpu.ip = 0x2F6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F6Cu; break;
        case 0x2F6Cu:
            vm->cpu.ip = 0x2F6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2F6Eu; break;
        case 0x2F6Eu:
            vm->cpu.ip = 0x2F6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F6Fu; break;
        case 0x2F6Fu:
            vm->cpu.ip = 0x2F6Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x2F72u; break;
        case 0x2F72u:
            vm->cpu.ip = 0x2F72u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F73u; break;
        case 0x2F73u:
            vm->cpu.ip = 0x2F73u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F74u; break;
        case 0x2F74u:
            vm->cpu.ip = 0x2F74u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F75u; break;
        case 0x2F75u:
            vm->cpu.ip = 0x2F75u;
            st = pr_vm_call_near(vm, 0x2F78u, 0x28BCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F78u:
            vm->cpu.ip = 0x2F78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x2F7Au; break;
        case 0x2F7Au:
            vm->cpu.ip = 0x2F7Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F7Bu; break;
        case 0x2F7Bu:
            vm->cpu.ip = 0x2F7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x2F7Du; break;
        case 0x2F7Du:
            vm->cpu.ip = 0x2F7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F7Eu; break;
        case 0x2F7Eu:
            vm->cpu.ip = 0x2F7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2F80u; break;
        case 0x2F80u:
            vm->cpu.ip = 0x2F80u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F81u; break;
        case 0x2F81u:
            vm->cpu.ip = 0x2F81u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2F83u; break;
        case 0x2F83u:
            vm->cpu.ip = 0x2F83u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F84u; break;
        case 0x2F84u:
            vm->cpu.ip = 0x2F84u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F85u; break;
        case 0x2F85u:
            vm->cpu.ip = 0x2F85u;
            st = pr_vm_call_near(vm, 0x2F88u, 0x295Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F88u:
            vm->cpu.ip = 0x2F88u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2F8Au; break;
        case 0x2F8Au:
            vm->cpu.ip = 0x2F8Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2F8Bu; break;
        case 0x2F8Bu:
            vm->cpu.ip = 0x2F8Bu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2f4d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2f4d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
