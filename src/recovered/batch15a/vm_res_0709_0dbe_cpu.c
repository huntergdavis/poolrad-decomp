#include "poolrad/batch15a_vm.h"

/* RES_0709_0DBE: canonical_seg=0x0709 entry=0x0DBE reachable_end=0x0DD3 (21 code B, 21 bound B) */
pr_vm_status pr_vm_body_res_0709_0dbe(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0DBEu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0DC1u; break;
        case 0x0DC1u:
            vm->cpu.ip = 0x0DC1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49E2u))));
            pc = 0x0DC4u; break;
        case 0x0DC4u:
            vm->cpu.ip = 0x0DC4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            vm->cpu.dx = (uint16_t)(0x00E1u);
            pc = 0x0DC9u; break;
        case 0x0DC9u:
            vm->cpu.ip = 0x0DC9u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0DCBu; break;
        case 0x0DCBu:
            vm->cpu.ip = 0x0DCBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DCCu; break;
        case 0x0DCCu:
            vm->cpu.ip = 0x0DCCu;
            st = pr_vm_call_far(vm, 0x0DD1u, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DD1u:
            vm->cpu.ip = 0x0DD1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0DD2u; break;
        case 0x0DD2u:
            vm->cpu.ip = 0x0DD2u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0709_0dbe(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0709u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0709_0dbe(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
