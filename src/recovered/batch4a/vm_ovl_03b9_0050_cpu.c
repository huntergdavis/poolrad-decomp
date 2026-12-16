#include "poolrad/recovered/batch4a_vm.h"

/* OVL_03B9_0050: canonical_seg=0x03B9 entry=0x0050 reachable_end=0x0070 (32 code B, 32 bound B) */
pr_vm_status pr_vm_body_ovl_03b9_0050(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0050u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0050u:
            vm->cpu.ip = 0x0050u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0053u; break;
        case 0x0053u:
            vm->cpu.ip = 0x0053u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0056u; break;
        case 0x0056u:
            vm->cpu.ip = 0x0056u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x005Eu; break;
        case 0x005Eu:
            vm->cpu.ip = 0x005Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0061u; break;
        case 0x0061u:
            vm->cpu.ip = 0x0061u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0062u; break;
        case 0x0062u:
            vm->cpu.ip = 0x0062u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0065u; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0069u; break;
        case 0x0069u:
            vm->cpu.ip = 0x0069u;
            st = pr_vm_call_near(vm, 0x006Cu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x006Cu:
            vm->cpu.ip = 0x006Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x006Du; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b9_0050(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_03b9_0050(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
