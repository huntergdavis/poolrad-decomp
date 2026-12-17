#include "poolrad/batch16b_vm.h"

/* OVL_0038_23C2: canonical_seg=0x0038 entry=0x23C2 reachable_end=0x23E0 (30 code B, 42 bound B) */
pr_vm_status pr_vm_body_ovl_0038_23c2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x23C2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x23C2u:
            vm->cpu.ip = 0x23C2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x23C3u; break;
        case 0x23C3u:
            vm->cpu.ip = 0x23C3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x23C5u; break;
        case 0x23C5u:
            vm->cpu.ip = 0x23C5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x23C8u; break;
        case 0x23C8u:
            vm->cpu.ip = 0x23C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x23CDu; break;
        case 0x23CDu:
            vm->cpu.ip = 0x23CDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x23D1u; break;
        case 0x23D1u:
            vm->cpu.ip = 0x23D1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x23D5u; break;
        case 0x23D5u:
            vm->cpu.ip = 0x23D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x23D7u; break;
        case 0x23D7u:
            vm->cpu.ip = 0x23D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23D8u; break;
        case 0x23D8u:
            vm->cpu.ip = 0x23D8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x23D9u; break;
        case 0x23D9u:
            vm->cpu.ip = 0x23D9u;
            st = pr_vm_call_near(vm, 0x23DCu, 0x2122u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23DCu:
            vm->cpu.ip = 0x23DCu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x23DDu; break;
        case 0x23DDu:
            vm->cpu.ip = 0x23DDu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_23c2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_23c2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
