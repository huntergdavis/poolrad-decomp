#include "poolrad/batch16b_vm.h"

/* OVL_0038_1699: canonical_seg=0x0038 entry=0x1699 reachable_end=0x16BB (34 code B, 34 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1699(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1699u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1699u:
            vm->cpu.ip = 0x1699u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x169Au; break;
        case 0x169Au:
            vm->cpu.ip = 0x169Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x169Cu; break;
        case 0x169Cu:
            vm->cpu.ip = 0x169Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x169Fu; break;
        case 0x169Fu:
            vm->cpu.ip = 0x169Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x16A2u; break;
        case 0x16A2u:
            vm->cpu.ip = 0x16A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x16A4u; break;
        case 0x16A4u:
            vm->cpu.ip = 0x16A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16A5u; break;
        case 0x16A5u:
            vm->cpu.ip = 0x16A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x16A7u; break;
        case 0x16A7u:
            vm->cpu.ip = 0x16A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16A8u; break;
        case 0x16A8u:
            vm->cpu.ip = 0x16A8u;
            st = pr_vm_call_far(vm, 0x16ADu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16ADu:
            vm->cpu.ip = 0x16ADu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x16AFu; break;
        case 0x16AFu:
            vm->cpu.ip = 0x16AFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16B0u; break;
        case 0x16B0u:
            vm->cpu.ip = 0x16B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x16B2u; break;
        case 0x16B2u:
            vm->cpu.ip = 0x16B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16B3u; break;
        case 0x16B3u:
            vm->cpu.ip = 0x16B3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x16B4u; break;
        case 0x16B4u:
            vm->cpu.ip = 0x16B4u;
            st = pr_vm_call_near(vm, 0x16B7u, 0x15EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16B7u:
            vm->cpu.ip = 0x16B7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x16B8u; break;
        case 0x16B8u:
            vm->cpu.ip = 0x16B8u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1699(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_1699(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
