#include "poolrad/recovered/batch4a_vm.h"

/* OVL_03B9_0070: canonical_seg=0x03B9 entry=0x0070 reachable_end=0x0093 (35 code B, 50 bound B) */
pr_vm_status pr_vm_body_ovl_03b9_0070(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0070u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0071u; break;
        case 0x0071u:
            vm->cpu.ip = 0x0071u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0073u; break;
        case 0x0073u:
            vm->cpu.ip = 0x0073u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0076u; break;
        case 0x0076u:
            vm->cpu.ip = 0x0076u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0078u; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0079u; break;
        case 0x0079u:
            vm->cpu.ip = 0x0079u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x007Cu; break;
        case 0x007Cu:
            vm->cpu.ip = 0x007Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x007Eu; break;
        case 0x007Eu:
            vm->cpu.ip = 0x007Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0005u));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0084u; break;
        case 0x0084u:
            vm->cpu.ip = 0x0084u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0088u; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            st = pr_vm_call_near(vm, 0x008Fu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x008Fu:
            vm->cpu.ip = 0x008Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0090u; break;
        case 0x0090u:
            vm->cpu.ip = 0x0090u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b9_0070(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B9u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b9_0070(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
