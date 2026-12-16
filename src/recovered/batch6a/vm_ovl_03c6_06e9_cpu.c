#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C6_06E9: canonical_seg=0x03C6 entry=0x06E9 reachable_end=0x071A (49 code B, 49 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_06e9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x06E9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x06EAu; break;
        case 0x06EAu:
            vm->cpu.ip = 0x06EAu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x06ECu; break;
        case 0x06ECu:
            vm->cpu.ip = 0x06ECu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x06F3u; break;
        case 0x06F3u:
            vm->cpu.ip = 0x06F3u;
            pc = pr_cc_l(&vm->cpu) ? 0x0707u : 0x06F5u; break;
        case 0x06F5u:
            vm->cpu.ip = 0x06F5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x06F9u; break;
        case 0x06F9u:
            vm->cpu.ip = 0x06F9u;
            pc = pr_cc_g(&vm->cpu) ? 0x0707u : 0x06FBu; break;
        case 0x06FBu:
            vm->cpu.ip = 0x06FBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x06FFu; break;
        case 0x06FFu:
            vm->cpu.ip = 0x06FFu;
            pc = pr_cc_l(&vm->cpu) ? 0x0707u : 0x0701u; break;
        case 0x0701u:
            vm->cpu.ip = 0x0701u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0705u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            pc = pr_cc_le(&vm->cpu) ? 0x070Du : 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            pc = 0x0711u; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0711u; break;
        case 0x0711u:
            vm->cpu.ip = 0x0711u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0714u; break;
        case 0x0714u:
            vm->cpu.ip = 0x0714u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0716u; break;
        case 0x0716u:
            vm->cpu.ip = 0x0716u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0717u; break;
        case 0x0717u:
            vm->cpu.ip = 0x0717u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_06e9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c6_06e9(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
