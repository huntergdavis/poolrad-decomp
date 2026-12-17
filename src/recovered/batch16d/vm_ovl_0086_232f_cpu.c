#include "poolrad/batch16d_vm.h"

/* OVL_0086_232F: canonical_seg=0x0086 entry=0x232F reachable_end=0x2340 (17 code B, 29 bound B) */
pr_vm_status pr_vm_body_ovl_0086_232f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x232Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x232Fu:
            vm->cpu.ip = 0x232Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2330u; break;
        case 0x2330u:
            vm->cpu.ip = 0x2330u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2332u; break;
        case 0x2332u:
            vm->cpu.ip = 0x2332u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x2335u; break;
        case 0x2335u:
            vm->cpu.ip = 0x2335u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2336u; break;
        case 0x2336u:
            vm->cpu.ip = 0x2336u;
            st = pr_vm_call_near(vm, 0x2339u, 0x228Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2339u:
            vm->cpu.ip = 0x2339u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x233Cu; break;
        case 0x233Cu:
            vm->cpu.ip = 0x233Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x233Eu; break;
        case 0x233Eu:
            vm->cpu.ip = 0x233Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x233Fu; break;
        case 0x233Fu:
            vm->cpu.ip = 0x233Fu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_232f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_232f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
