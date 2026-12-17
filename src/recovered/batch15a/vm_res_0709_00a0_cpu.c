#include "poolrad/batch15a_vm.h"

/* RES_0709_00A0: canonical_seg=0x0709 entry=0x00A0 reachable_end=0x00B7 (23 code B, 23 bound B) */
pr_vm_status pr_vm_body_res_0709_00a0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x00A0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x00A1u; break;
        case 0x00A1u:
            vm->cpu.ip = 0x00A1u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x00A3u; break;
        case 0x00A3u:
            vm->cpu.ip = 0x00A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x00A6u; break;
        case 0x00A6u:
            vm->cpu.ip = 0x00A6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00A8u; break;
        case 0x00A8u:
            vm->cpu.ip = 0x00A8u;
            vm->cpu.cx = (uint16_t)(0x0009u);
            pc = 0x00ABu; break;
        case 0x00ABu:
            vm->cpu.ip = 0x00ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x00ADu; break;
        case 0x00ADu:
            vm->cpu.ip = 0x00ADu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0xA000u));
            pc = 0x00B0u; break;
        case 0x00B0u:
            vm->cpu.ip = 0x00B0u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4A18u), (uint16_t)(vm->cpu.ax));
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x00B4u; break;
        case 0x00B4u:
            vm->cpu.ip = 0x00B4u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0709_00a0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_0709_00a0(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
