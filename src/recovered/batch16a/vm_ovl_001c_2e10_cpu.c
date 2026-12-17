#include "poolrad/batch16a_vm.h"

/* OVL_001C_2E10: canonical_seg=0x001C entry=0x2E10 reachable_end=0x2E7D (109 code B, 109 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2e10(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2E10u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2E10u:
            vm->cpu.ip = 0x2E10u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2E11u; break;
        case 0x2E11u:
            vm->cpu.ip = 0x2E11u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2E13u; break;
        case 0x2E13u:
            vm->cpu.ip = 0x2E13u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x2E16u; break;
        case 0x2E16u:
            vm->cpu.ip = 0x2E16u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4430u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2E1Bu; break;
        case 0x2E1Bu:
            vm->cpu.ip = 0x2E1Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x2E30u : 0x2E1Du; break;
        case 0x2E1Du:
            vm->cpu.ip = 0x2E1Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4436u)));
            pc = 0x2E20u; break;
        case 0x2E20u:
            vm->cpu.ip = 0x2E20u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4438u)));
            pc = 0x2E24u; break;
        case 0x2E24u:
            vm->cpu.ip = 0x2E24u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x2E27u; break;
        case 0x2E27u:
            vm->cpu.ip = 0x2E27u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x2E2Bu; break;
        case 0x2E2Bu:
            vm->cpu.ip = 0x2E2Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4430u), (uint8_t)(0x00u));
            pc = 0x2E30u; break;
        case 0x2E30u:
            vm->cpu.ip = 0x2E30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2E32u; break;
        case 0x2E32u:
            vm->cpu.ip = 0x2E32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E33u; break;
        case 0x2E33u:
            vm->cpu.ip = 0x2E33u;
            st = pr_vm_call_far(vm, 0x2E38u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E38u:
            vm->cpu.ip = 0x2E38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2E3Au; break;
        case 0x2E3Au:
            vm->cpu.ip = 0x2E3Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E3Bu; break;
        case 0x2E3Bu:
            vm->cpu.ip = 0x2E3Bu;
            st = pr_vm_call_far(vm, 0x2E40u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E40u:
            vm->cpu.ip = 0x2E40u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2E43u; break;
        case 0x2E43u:
            vm->cpu.ip = 0x2E43u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2E46u; break;
        case 0x2E46u:
            vm->cpu.ip = 0x2E46u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x2E48u; break;
        case 0x2E48u:
            vm->cpu.ip = 0x2E48u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2E56u : 0x2E4Au; break;
        case 0x2E4Au:
            vm->cpu.ip = 0x2E4Au;
            st = pr_vm_call_far(vm, 0x2E4Fu, 0x0078u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E4Fu:
            vm->cpu.ip = 0x2E4Fu;
            st = pr_vm_call_far(vm, 0x2E54u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E54u:
            vm->cpu.ip = 0x2E54u;
            pc = 0x2E79u; break;
        case 0x2E56u:
            vm->cpu.ip = 0x2E56u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x2E58u; break;
        case 0x2E58u:
            vm->cpu.ip = 0x2E58u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2E61u : 0x2E5Au; break;
        case 0x2E5Au:
            vm->cpu.ip = 0x2E5Au;
            st = pr_vm_call_far(vm, 0x2E5Fu, 0x0082u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E5Fu:
            vm->cpu.ip = 0x2E5Fu;
            pc = 0x2E79u; break;
        case 0x2E61u:
            vm->cpu.ip = 0x2E61u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x2E63u; break;
        case 0x2E63u:
            vm->cpu.ip = 0x2E63u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2E79u : 0x2E65u; break;
        case 0x2E65u:
            vm->cpu.ip = 0x2E65u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49EDu)));
            pc = 0x2E68u; break;
        case 0x2E68u:
            vm->cpu.ip = 0x2E68u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.ax));
            pc = 0x2E6Bu; break;
        case 0x2E6Bu:
            vm->cpu.ip = 0x2E6Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E6Cu; break;
        case 0x2E6Cu:
            vm->cpu.ip = 0x2E6Cu;
            st = pr_vm_call_near(vm, 0x2E6Fu, 0x2DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E6Fu:
            vm->cpu.ip = 0x2E6Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x2E72u; break;
        case 0x2E72u:
            vm->cpu.ip = 0x2E72u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49EDu), (uint16_t)(vm->cpu.ax));
            pc = 0x2E75u; break;
        case 0x2E75u:
            vm->cpu.ip = 0x2E75u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E76u; break;
        case 0x2E76u:
            vm->cpu.ip = 0x2E76u;
            st = pr_vm_call_near(vm, 0x2E79u, 0x0001u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E79u:
            vm->cpu.ip = 0x2E79u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2E7Bu; break;
        case 0x2E7Bu:
            vm->cpu.ip = 0x2E7Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2E7Cu; break;
        case 0x2E7Cu:
            vm->cpu.ip = 0x2E7Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2e10(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_2e10(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
