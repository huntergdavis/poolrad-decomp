#include "poolrad/batch15a_vm.h"

/* OVL_0038_1685: canonical_seg=0x0038 entry=0x1685 reachable_end=0x1699 (20 code B, 20 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1685(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1685u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1685u:
            vm->cpu.ip = 0x1685u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1686u; break;
        case 0x1686u:
            vm->cpu.ip = 0x1686u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1688u; break;
        case 0x1688u:
            vm->cpu.ip = 0x1688u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x168Bu; break;
        case 0x168Bu:
            vm->cpu.ip = 0x168Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x168Eu; break;
        case 0x168Eu:
            vm->cpu.ip = 0x168Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1690u; break;
        case 0x1690u:
            vm->cpu.ip = 0x1690u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1691u; break;
        case 0x1691u:
            vm->cpu.ip = 0x1691u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1692u; break;
        case 0x1692u:
            vm->cpu.ip = 0x1692u;
            st = pr_vm_call_near(vm, 0x1695u, 0x1545u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1696u; break;
        case 0x1696u:
            vm->cpu.ip = 0x1696u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1685(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1685(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
