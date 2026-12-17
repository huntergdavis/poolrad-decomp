#include "poolrad/batch15a_vm.h"

/* OVL_009E_0DE3: canonical_seg=0x009E entry=0x0DE3 reachable_end=0x0E2E (75 code B, 75 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0de3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0DE3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0DE3u:
            vm->cpu.ip = 0x0DE3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0DE4u; break;
        case 0x0DE4u:
            vm->cpu.ip = 0x0DE4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0DE6u; break;
        case 0x0DE6u:
            vm->cpu.ip = 0x0DE6u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x0DE9u; break;
        case 0x0DE9u:
            vm->cpu.ip = 0x0DE9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0DEDu; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DF1u; break;
        case 0x0DF1u:
            vm->cpu.ip = 0x0DF1u;
            pc = pr_cc_be(&vm->cpu) ? 0x0E1Fu : 0x0DF3u; break;
        case 0x0DF3u:
            vm->cpu.ip = 0x0DF3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0DF6u; break;
        case 0x0DF6u:
            vm->cpu.ip = 0x0DF6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DF9u; break;
        case 0x0DF9u:
            vm->cpu.ip = 0x0DF9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DFBu; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0DFEu; break;
        case 0x0DFEu:
            vm->cpu.ip = 0x0DFEu;
            pc = pr_cc_a(&vm->cpu) ? 0x0E1Fu : 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            pc = 0x0E08u; break;
        case 0x0E05u:
            vm->cpu.ip = 0x0E05u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0E08u; break;
        case 0x0E08u:
            vm->cpu.ip = 0x0E08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0E0Bu; break;
        case 0x0E0Bu:
            vm->cpu.ip = 0x0E0Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0E0Du; break;
        case 0x0E0Du:
            vm->cpu.ip = 0x0E0Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E0Eu; break;
        case 0x0E0Eu:
            vm->cpu.ip = 0x0E0Eu;
            st = pr_vm_call_far(vm, 0x0E13u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E13u:
            vm->cpu.ip = 0x0E13u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0E14u; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x0E17u; break;
        case 0x0E17u:
            vm->cpu.ip = 0x0E17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0E1Au; break;
        case 0x0E1Au:
            vm->cpu.ip = 0x0E1Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0E1Du; break;
        case 0x0E1Du:
            vm->cpu.ip = 0x0E1Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E05u : 0x0E1Fu; break;
        case 0x0E1Fu:
            vm->cpu.ip = 0x0E1Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E25u; break;
        case 0x0E25u:
            vm->cpu.ip = 0x0E25u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0E28u; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0E2Au; break;
        case 0x0E2Au:
            vm->cpu.ip = 0x0E2Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0E2Bu; break;
        case 0x0E2Bu:
            vm->cpu.ip = 0x0E2Bu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0de3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_0de3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
