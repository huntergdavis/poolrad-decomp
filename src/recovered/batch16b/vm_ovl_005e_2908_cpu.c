#include "poolrad/batch16b_vm.h"

/* OVL_005E_2908: canonical_seg=0x005E entry=0x2908 reachable_end=0x298A (130 code B, 144 bound B) */
pr_vm_status pr_vm_body_ovl_005e_2908(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2908u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2908u:
            vm->cpu.ip = 0x2908u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2909u; break;
        case 0x2909u:
            vm->cpu.ip = 0x2909u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x290Bu; break;
        case 0x290Bu:
            vm->cpu.ip = 0x290Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x290Eu; break;
        case 0x290Eu:
            vm->cpu.ip = 0x290Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x2912u; break;
        case 0x2912u:
            vm->cpu.ip = 0x2912u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x2915u; break;
        case 0x2915u:
            vm->cpu.ip = 0x2915u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x2919u; break;
        case 0x2919u:
            vm->cpu.ip = 0x2919u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x291Cu; break;
        case 0x291Cu:
            vm->cpu.ip = 0x291Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.dx));
            pc = 0x291Fu; break;
        case 0x291Fu:
            vm->cpu.ip = 0x291Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2922u; break;
        case 0x2922u:
            vm->cpu.ip = 0x2922u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2925u; break;
        case 0x2925u:
            vm->cpu.ip = 0x2925u;
            pc = pr_cc_e(&vm->cpu) ? 0x297Bu : 0x2927u; break;
        case 0x2927u:
            vm->cpu.ip = 0x2927u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x292Au; break;
        case 0x292Au:
            vm->cpu.ip = 0x292Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x292Du; break;
        case 0x292Du:
            vm->cpu.ip = 0x292Du;
            st = pr_vm_call_far(vm, 0x2932u, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2932u:
            vm->cpu.ip = 0x2932u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2935u; break;
        case 0x2935u:
            vm->cpu.ip = 0x2935u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu)));
            pc = 0x293Au; break;
        case 0x293Au:
            vm->cpu.ip = 0x293Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2966u : 0x293Cu; break;
        case 0x293Cu:
            vm->cpu.ip = 0x293Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x293Fu; break;
        case 0x293Fu:
            vm->cpu.ip = 0x293Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2945u; break;
        case 0x2945u:
            vm->cpu.ip = 0x2945u;
            pc = pr_cc_e(&vm->cpu) ? 0x2966u : 0x2947u; break;
        case 0x2947u:
            vm->cpu.ip = 0x2947u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x294Au; break;
        case 0x294Au:
            vm->cpu.ip = 0x294Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x294Du; break;
        case 0x294Du:
            vm->cpu.ip = 0x294Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x294Eu; break;
        case 0x294Eu:
            vm->cpu.ip = 0x294Eu;
            st = pr_vm_call_near(vm, 0x2951u, 0x0123u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2951u:
            vm->cpu.ip = 0x2951u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2953u; break;
        case 0x2953u:
            vm->cpu.ip = 0x2953u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2955u; break;
        case 0x2955u:
            vm->cpu.ip = 0x2955u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2958u; break;
        case 0x2958u:
            vm->cpu.ip = 0x2958u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x295Bu; break;
        case 0x295Bu:
            vm->cpu.ip = 0x295Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x295Eu; break;
        case 0x295Eu:
            vm->cpu.ip = 0x295Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x2966u : 0x2960u; break;
        case 0x2960u:
            vm->cpu.ip = 0x2960u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2963u; break;
        case 0x2963u:
            vm->cpu.ip = 0x2963u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2966u; break;
        case 0x2966u:
            vm->cpu.ip = 0x2966u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2969u; break;
        case 0x2969u:
            vm->cpu.ip = 0x2969u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x296Eu; break;
        case 0x296Eu:
            vm->cpu.ip = 0x296Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x2973u; break;
        case 0x2973u:
            vm->cpu.ip = 0x2973u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x2976u; break;
        case 0x2976u:
            vm->cpu.ip = 0x2976u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.dx));
            pc = 0x2979u; break;
        case 0x2979u:
            vm->cpu.ip = 0x2979u;
            pc = 0x291Fu; break;
        case 0x297Bu:
            vm->cpu.ip = 0x297Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x297Eu; break;
        case 0x297Eu:
            vm->cpu.ip = 0x297Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2981u; break;
        case 0x2981u:
            vm->cpu.ip = 0x2981u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2984u; break;
        case 0x2984u:
            vm->cpu.ip = 0x2984u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2986u; break;
        case 0x2986u:
            vm->cpu.ip = 0x2986u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2987u; break;
        case 0x2987u:
            vm->cpu.ip = 0x2987u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_2908(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_2908(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
