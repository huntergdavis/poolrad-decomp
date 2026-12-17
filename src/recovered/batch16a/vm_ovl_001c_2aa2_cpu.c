#include "poolrad/batch16a_vm.h"

/* OVL_001C_2AA2: canonical_seg=0x001C entry=0x2AA2 reachable_end=0x2AC1 (31 code B, 31 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2aa2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2AA2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2AA2u:
            vm->cpu.ip = 0x2AA2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2AA3u; break;
        case 0x2AA3u:
            vm->cpu.ip = 0x2AA3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2AA5u; break;
        case 0x2AA5u:
            vm->cpu.ip = 0x2AA5u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49EDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x2AA9u; break;
        case 0x2AA9u:
            vm->cpu.ip = 0x2AA9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2AAEu; break;
        case 0x2AAEu:
            vm->cpu.ip = 0x2AAEu;
            pc = pr_cc_e(&vm->cpu) ? 0x2ABFu : 0x2AB0u; break;
        case 0x2AB0u:
            vm->cpu.ip = 0x2AB0u;
            st = pr_vm_call_far(vm, 0x2AB5u, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AB5u:
            vm->cpu.ip = 0x2AB5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E3u), (uint8_t)(0x00u));
            pc = 0x2ABAu; break;
        case 0x2ABAu:
            vm->cpu.ip = 0x2ABAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x00u));
            pc = 0x2ABFu; break;
        case 0x2ABFu:
            vm->cpu.ip = 0x2ABFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2AC0u; break;
        case 0x2AC0u:
            vm->cpu.ip = 0x2AC0u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2aa2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_2aa2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
